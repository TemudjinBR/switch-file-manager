#pragma once
#include <sys/stat.h>
#include <dirent.h>
#include <cerrno>
#include <fcntl.h>
#include <unistd.h>
#include <cstdint>
#include <chrono>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include <limits>
namespace sfm::storage {
enum class TreeState { Calculating, Valid, Incomplete, Error, Cancelled };
struct TreeSize { uint64_t bytes=0,files=0,dirs=0,visited=0; TreeState state=TreeState::Calculating; int error=0; bool cached=false; };
class TreeIndex {
    struct Cached { TreeSize value; std::chrono::steady_clock::time_point stamp; dev_t device; ino_t inode; };
    std::map<std::string,Cached> cache;
public:
    void clear(){cache.clear();}
    size_t size()const{return cache.size();}
    void invalidate(const std::string &path){
        for(auto i=cache.begin();i!=cache.end();) {
            auto inside=[](const std::string&a,const std::string&b){return a==b||(a.size()>b.size()&&a.compare(0,b.size(),b)==0&&(b.back()=='/'||a[b.size()]=='/'));};
            if(inside(path,i->first)||inside(i->first,path))i=cache.erase(i);else ++i;
        }
    }
    TreeSize get(const std::string &path,const std::function<bool(const TreeSize&)> &yield={},bool force=false){
        TreeSize out;
        if(path.empty()||path.size()>1024||path.find("/../")!=std::string::npos||path.find("/./")!=std::string::npos||path==".."||path.size()>=3&&path.substr(path.size()-3)=="/..") {out.state=TreeState::Error;out.error=EINVAL;return out;}
        struct stat root{};
        if(lstat(path.c_str(),&root)!=0){invalidate(path);out.state=TreeState::Error;out.error=errno;return out;}
        auto now=std::chrono::steady_clock::now();auto c=cache.find(path);
        if(!force&&c!=cache.end()&&root.st_dev==c->second.device&&root.st_ino==c->second.inode&&now-c->second.stamp<std::chrono::seconds(5)){out=c->second.value;out.cached=true;return out;}
        invalidate(path); // Recalcular também invalida totais ancestrais.
        struct Frame{std::string path; DIR* dir;};std::vector<Frame> stack;
        auto fail=[&](TreeState state,int error){out.state=state;out.error=error;};
        auto add=[&](uint64_t &n,uint64_t v){if(v>std::numeric_limits<uint64_t>::max()-n){fail(TreeState::Incomplete,EOVERFLOW);return false;} n+=v;return true;};
        auto visit=[&](const std::string &p,const struct stat &st){
            ++out.visited;
            if(S_ISLNK(st.st_mode)){fail(TreeState::Incomplete,ELOOP);return;}
            if(S_ISREG(st.st_mode)){
                int flags=O_RDONLY;
#ifdef O_NOFOLLOW
                flags|=O_NOFOLLOW;
#endif
                int fd=open(p.c_str(),flags);struct stat measured{};int error=fd<0?errno:0;
                if(fd>=0&&fstat(fd,&measured)!=0)error=errno;
                if(fd>=0&&close(fd)!=0&&!error)error=errno;
                if(error){fail(TreeState::Error,error);return;}
                if(!S_ISREG(measured.st_mode)||measured.st_size<0){fail(TreeState::Error,EIO);return;}
                if(add(out.bytes,uint64_t(measured.st_size)))add(out.files,1);return;
            }
            if(!S_ISDIR(st.st_mode)){fail(TreeState::Incomplete,EINVAL);return;}
            if(stack.size()>=64){fail(TreeState::Incomplete,EOVERFLOW);return;}
            DIR*d=opendir(p.c_str());if(!d){fail(TreeState::Error,errno);return;}add(out.dirs,1);stack.push_back({p,d});
        };
        visit(path,root);
        while(out.state==TreeState::Calculating&&!stack.empty()){
            if(yield&&!yield(out)){fail(TreeState::Cancelled,ECANCELED);break;}
            // Um lote limitado por retorno à UI; sem workers ou dados compartilhados.
            for(unsigned n=0;n<32&&out.state==TreeState::Calculating&&!stack.empty();++n){
                auto &f=stack.back();errno=0;dirent*e=readdir(f.dir);
                if(!e){int error=errno;DIR*d=f.dir;stack.pop_back();if(closedir(d)!=0&&!error)error=errno;if(error)fail(TreeState::Error,error);continue;}
                std::string name=e->d_name;if(name=="."||name=="..")continue;
                std::string child=f.path+(f.path.back()=='/'?"":"/")+name;
                if(child.size()>1024||out.visited>=100000){fail(TreeState::Incomplete,EOVERFLOW);break;}
                struct stat st{};if(lstat(child.c_str(),&st)!=0){fail(TreeState::Error,errno);break;}visit(child,st);
            }
        }
        for(auto &f:stack)closedir(f.dir);
        if(out.state==TreeState::Calculating)out.state=TreeState::Valid;
        if(yield&&out.state==TreeState::Valid&&!yield(out))fail(TreeState::Cancelled,ECANCELED);
        if(out.state==TreeState::Valid){if(cache.size()>=128)cache.clear();cache[path]={out,std::chrono::steady_clock::now(),root.st_dev,root.st_ino};}else invalidate(path);
        return out;
    }
};
}
