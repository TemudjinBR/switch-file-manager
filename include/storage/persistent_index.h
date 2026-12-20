#pragma once
#include "storage/tree_index.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <set>
#include <algorithm>
namespace sfm::storage {
// Acesso exclusivo da thread UI. FTP nunca acessa esta base.
class PersistentIndex {
public:
 struct Record { TreeSize size; int64_t modified=0,contentModified=0,checked=0; bool directory=false; };
private:
 struct Frame { std::string path; DIR* dir; Record sum; time_t before; };
 std::map<std::string,Record> records,staging;
 std::vector<Frame> stack;
 std::string root,base,excluded,scanRoot;
 std::set<std::string> queued;
 bool active=false,paused=false,dirty=false,failed=false;
 uint64_t visited=0; int code=0;
 std::chrono::steady_clock::time_point changed=std::chrono::steady_clock::now(),began=changed;
 static constexpr size_t maximum=50000,maximumBytes=16*1024*1024;
 static uint32_t crc(const std::string&s){uint32_t c=~0u;for(unsigned char b:s){c^=b;for(int n=0;n<8;++n)c=(c>>1)^(0xedb88320u&uint32_t(-int(c&1)));}return ~c;}
 bool within(const std::string&p,const std::string&b)const{return p==b||(p.size()>b.size()&&p.compare(0,b.size(),b)==0&&(b.back()=='/'||p[b.size()]=='/'));}
 bool safe(const std::string&p)const{return !p.empty()&&p.size()<=1024&&within(p,root)&&p.find("/../")==std::string::npos&&p.find("/./")==std::string::npos&&p.back()!='\n'&&p.substr(p.size()>2?p.size()-3:0)!="/.."&&!within(p,excluded);}
 void closeScan(){for(auto&f:stack)closedir(f.dir);stack.clear();active=false;}
 void fail(int e){code=e?e:EIO;failed=true;closeScan();staging.clear();}
 bool add(uint64_t&a,uint64_t b){if(b>UINT64_MAX-a){fail(EOVERFLOW);return false;}a+=b;return true;}
 bool read(const std::string&file,bool apply=true){
  std::ifstream in(file,std::ios::binary|std::ios::ate);if(!in)return false;
  auto length=in.tellg();if(length<0||uint64_t(length)>maximumBytes)return false;in.seekg(0);
  std::string magic;unsigned version;size_t count;uint32_t checksum;
  if(!(in>>magic>>version>>count>>checksum)||magic!="SFMIDX"||version!=1||count>maximum)return false;
  if(in.get()!='\n')return false;std::string body((std::istreambuf_iterator<char>(in)),{});if(crc(body)!=checksum)return false;
  std::istringstream data(body);std::map<std::string,Record> loaded;
  for(size_t i=0;i<count;++i){std::string p;Record r;unsigned dir;
   if(!(data>>std::quoted(p)>>dir>>r.size.bytes>>r.size.files>>r.size.dirs>>r.modified>>r.contentModified>>r.checked)||dir>1||!safe(p)||r.modified<0||r.contentModified<0||r.checked<0||loaded.count(p))return false;
   r.directory=dir;r.size.state=TreeState::Calculating;loaded.emplace(p,r);
  }
  data>>std::ws;if(!data.eof())return false;if(apply)records.swap(loaded);return true;
 }
 void enter(const std::string&p){
  if(!safe(p)){fail(EINVAL);return;}
  if(staging.size()+stack.size()>=maximum||p.size()>1024){fail(EOVERFLOW);return;}
  struct stat st{};if(lstat(p.c_str(),&st)){fail(errno);return;}++visited;Record r;r.directory=S_ISDIR(st.st_mode);r.modified=st.st_mtime>0?st.st_mtime:0;r.checked=std::time(nullptr);r.size.state=TreeState::Valid;
  if(S_ISLNK(st.st_mode)){fail(ELOOP);return;}
  if(r.directory){if(stack.size()>=64){fail(EOVERFLOW);return;}DIR*d=opendir(p.c_str());if(!d){fail(errno);return;}r.size.dirs=1;stack.push_back({p,d,r,st.st_mtime});return;}
  if(!S_ISREG(st.st_mode)){fail(EINVAL);return;}
  int flags=O_RDONLY;
#ifdef O_NOFOLLOW
  flags|=O_NOFOLLOW;
#endif
  int fd=open(p.c_str(),flags);if(fd<0){fail(errno);return;}struct stat actual{};int e=fstat(fd,&actual)?errno:0;if(close(fd)&&!e)e=errno;
  if(e||!S_ISREG(actual.st_mode)||actual.st_size<0){fail(e?e:EIO);return;}
  r.modified=actual.st_mtime>0?actual.st_mtime:0;r.contentModified=r.modified;r.size.bytes=uint64_t(actual.st_size);r.size.files=1;
  staging[p]=r;aggregate(r);
 }
 void aggregate(const Record&r){if(stack.empty())return;auto&s=stack.back().sum; if(!add(s.size.bytes,r.size.bytes))return;if(!add(s.size.files,r.size.files))return;if(!add(s.size.dirs,r.size.dirs))return;s.contentModified=std::max(s.contentModified,r.contentModified);}
public:
 PersistentIndex()=default;
 PersistentIndex(const PersistentIndex&)=delete;
 PersistentIndex& operator=(const PersistentIndex&)=delete;
 ~PersistentIndex(){closeScan();}
 void cancel(){closeScan();failed=true;code=ECANCELED;}
 void configure(std::string mount,std::string folder){closeScan();root=std::move(mount);excluded=std::move(folder);base=excluded+"/metadata-v1.idx";records.clear();struct stat folderInfo{};if(lstat(excluded.c_str(),&folderInfo)||!S_ISDIR(folderInfo.st_mode)){fail(errno?errno:ELOOP);return;}read(base)||read(base+".bak");start();}
 void startAt(const std::string&p){closeScan();staging.clear();scanRoot=p;began=std::chrono::steady_clock::now();visited=0;code=0;failed=false;paused=false;active=true;enter(p);}
 void start(){queued.clear();startAt(root);}
 void pause(){paused=true;}
 void resume(){if(failed||!active)start();else paused=false;}
 bool running()const{return active&&!paused;}
 bool pending()const{return active;}
 bool isPaused()const{return paused;}
 uint64_t discovered()const{return visited;}
 uint64_t elapsed()const{return std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now()-began).count();}
 int error()const{return code;}
 size_t size()const{return records.size();}
 bool configured()const{return !root.empty();}
 void invalidate(std::string p){if(root.empty()||!safe(p))return;
  struct stat present{};while(p!=root&&lstat(p.c_str(),&present)&&errno==ENOENT){auto slash=p.find_last_of('/');p=slash<root.size()?root:p.substr(0,slash);}
  for(auto&i:records)if(within(i.first,p)||within(p,i.first))i.second.size.state=TreeState::Calculating;
  dirty=true;changed=std::chrono::steady_clock::now();
  if(active&&within(p,scanRoot)){auto again=scanRoot;startAt(again);return;}
  if(active&&within(scanRoot,p)){startAt(p);return;}
  if(active){queued.insert(p);return;}startAt(p);
 }
 void merge(){
  if(scanRoot==root)records.swap(staging);
  else{
   for(auto i=records.begin();i!=records.end();)if(within(i->first,scanRoot))i=records.erase(i);else ++i;
   if(records.size()+staging.size()>maximum){fail(EOVERFLOW);return;}records.insert(staging.begin(),staging.end());
   std::vector<std::string> ancestors;for(auto&i:records)if(i.first!=scanRoot&&within(scanRoot,i.first))ancestors.push_back(i.first);
   std::sort(ancestors.begin(),ancestors.end(),[](const auto&a,const auto&b){return a.size()>b.size();});
   for(auto&p:ancestors){auto&r=records[p];struct stat own{};if(lstat(p.c_str(),&own)||!S_ISDIR(own.st_mode)){fail(errno?errno:EIO);return;}r.modified=own.st_mtime>0?own.st_mtime:0;r.size={};r.size.state=TreeState::Valid;r.size.dirs=1;r.contentModified=0;r.checked=std::time(nullptr);
    for(auto&i:records){const auto&c=i.first;if(c==p||!within(c,p))continue;auto rest=c.substr(p.size()+(p.back()=='/'?0:1));if(rest.find('/')!=std::string::npos)continue;
     if(i.second.size.state!=TreeState::Valid){r.size.state=TreeState::Calculating;continue;}
     if(!add(r.size.bytes,i.second.size.bytes)||!add(r.size.files,i.second.size.files)||!add(r.size.dirs,i.second.size.dirs))return;
     r.contentModified=std::max(r.contentModified,i.second.contentModified);
    }
   }
  }
  staging.clear();dirty=true;changed=std::chrono::steady_clock::now();
 }

 bool lookup(const std::string&p,Record&out)const{auto i=records.find(p);if(i==records.end())return false;out=i->second;return out.size.state==TreeState::Valid&&!failed&&!(active&&(within(p,scanRoot)||within(scanRoot,p)));}
 // Limite por frame: operações de metadados; nenhuma leitura de conteúdo.
 void step(unsigned budget=16){if(!running())return;
  while(budget--&&active&&!stack.empty()){
   auto&f=stack.back();errno=0;auto*d=readdir(f.dir);
   if(!d){int e=errno;struct stat after{};if(lstat(f.path.c_str(),&after)&&!e)e=errno;if(!e&&f.before>0&&after.st_mtime!=f.before)e=EAGAIN;
    Frame done=std::move(f);stack.pop_back();if(closedir(done.dir)&&!e)e=errno;if(e){fail(e);return;}
    staging[done.path]=done.sum;aggregate(done.sum);continue;}
   std::string name=d->d_name;if(name=="."||name=="..")continue;auto child=f.path+(f.path.back()=='/'?"":"/")+name;if(within(child,excluded))continue;
   enter(child);
  }
  if(active&&stack.empty()){active=false;merge();if(!queued.empty()){auto p=*queued.begin();queued.erase(queued.begin());startAt(p);}}
 }
 bool save(bool force=false){
  if(!dirty||active||failed||(!force&&std::chrono::steady_clock::now()-changed<std::chrono::seconds(3)))return false;
  changed=std::chrono::steady_clock::now();
  std::ostringstream data;for(const auto&i:records){const auto&r=i.second;data<<std::quoted(i.first)<<' '<<r.directory<<' '<<r.size.bytes<<' '<<r.size.files<<' '<<r.size.dirs<<' '<<r.modified<<' '<<r.contentModified<<' '<<r.checked<<'\n';}
  auto body=data.str();if(body.size()>maximumBytes-128){code=EFBIG;return false;}std::string bytes="SFMIDX 1 "+std::to_string(records.size())+" "+std::to_string(crc(body))+"\n"+body;
  struct stat check{};if(!lstat(excluded.c_str(),&check)&&!S_ISDIR(check.st_mode)){code=ELOOP;return false;}
  if(!lstat((base+".tmp").c_str(),&check)&&!S_ISREG(check.st_mode)){code=ELOOP;return false;}
  int fd=open((base+".tmp").c_str(),O_WRONLY|O_CREAT|O_TRUNC,0600);if(fd<0){code=errno;return false;}size_t done=0;int e=0;
  while(done<bytes.size()){auto n=write(fd,bytes.data()+done,bytes.size()-done);if(n<0&&errno==EINTR)continue;if(n<=0){e=errno?errno:EIO;break;}done+=size_t(n);}
  if(!e&&fsync(fd))e=errno;if(close(fd)&&!e)e=errno;
  if(e){code=e;return false;}
  if(!lstat(base.c_str(),&check)){
   if(!S_ISREG(check.st_mode)){code=ELOOP;return false;}
   if(!read(base,false)){if(unlink(base.c_str())){code=errno;return false;}}
   else if(rename(base.c_str(),(base+".bak").c_str())){
    int e=errno;if(e!=EEXIST&&e!=ENOTEMPTY){code=e;return false;}
    struct stat old{};if(lstat((base+".bak").c_str(),&old)||!S_ISREG(old.st_mode)||unlink((base+".bak").c_str())||rename(base.c_str(),(base+".bak").c_str())){code=errno?errno:EIO;return false;}
   }
  }
  if(rename((base+".tmp").c_str(),base.c_str())){int e=errno;rename((base+".bak").c_str(),base.c_str());code=e;return false;}

  dirty=false;return true;
 }
};
}
