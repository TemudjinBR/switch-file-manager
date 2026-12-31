from pathlib import Path
import tempfile,subprocess,unittest
ROOT=Path(__file__).resolve().parents[1]
CPP=r'''
#include "storage/persistent_index.h"
#include <cassert>
#include <fstream>
using namespace sfm::storage;
extern "C" ssize_t __real_write(int,const void*,size_t);
extern "C" int __real_fsync(int);
extern "C" int __real_close(int);
extern "C" int __real_rename(const char*,const char*);
extern "C" struct dirent* __real_readdir(DIR*);
extern "C" int __real_fstat(int,struct stat*);
extern "C" int __real_lstat(const char*,struct stat*);
static bool fault(const char*n){auto v=getenv("INDEX_FAULT");return v&&std::string(v)==n;}
extern "C" struct dirent* __wrap_readdir(DIR*d){if(fault("read")){errno=EIO;return nullptr;}return __real_readdir(d);}
extern "C" int __wrap_fstat(int fd,struct stat*s){if(fault("stat")){errno=EACCES;return -1;}return __real_fstat(fd,s);}
extern "C" ssize_t __wrap_write(int f,const void*b,size_t n){if(fault("write")){errno=ENOSPC;return -1;}return __real_write(f,b,fault("partial")?std::min(n,size_t(3)):n);}
extern "C" int __wrap_fsync(int f){if(fault("sync")){errno=EIO;return -1;}return __real_fsync(f);}
extern "C" int __wrap_close(int f){int rc=__real_close(f);if(fault("close")){errno=EIO;return -1;}return rc;}
extern "C" int __wrap_rename(const char*a,const char*b){if(fault("rename")&&std::string(a).find(".tmp")!=std::string::npos){errno=EIO;return -1;}return __real_rename(a,b);}
extern "C" int __wrap_lstat(const char*p,struct stat*s){auto rc=__real_lstat(p,s);if(!rc&&S_ISDIR(s->st_mode))s->st_mtime=0;return rc;}

int main(int argc,char**argv){std::string root=argv[1],cache=root+"/cache";mkdir(root.c_str(),0700);mkdir(cache.c_str(),0700);mkdir((root+"/a").c_str(),0700);std::ofstream(root+"/a/data")<<"1234567";
if(argc>2){std::string mode=argv[2];
 if(mode=="large"){mkdir((root+"/flat").c_str(),0700);for(int n=0;n<20000;++n)std::ofstream(root+"/flat/"+std::to_string(n))<<"x";PersistentIndex many;many.configure(root,cache);unsigned steps=0;while(many.pending()){auto before=many.discovered();many.step(8);assert(many.discovered()-before<=8);++steps;}PersistentIndex::Record r;assert(steps>2000&&many.size()>20000&&many.lookup(root,r)&&r.size.bytes==20007);assert(many.save(true));return 0;}
 if(mode=="schemas"){for(auto bad:{"", "SFMIDX 9 0 0\n", "SFMIDX 1 99999999 0\n", "SFMIDX 1 0 0\nbad"}){std::ofstream(cache+"/metadata-v1.idx",std::ios::trunc)<<bad;std::ofstream(cache+"/metadata-v1.idx.bak",std::ios::trunc)<<bad;PersistentIndex invalid;invalid.configure(root,cache);assert(invalid.size()==0);while(invalid.pending())invalid.step(4);PersistentIndex::Record r;assert(invalid.lookup(root,r)&&r.size.bytes==7);assert(invalid.save(true));}return 0;}
 if(mode=="target"){mkdir((root+"/b").c_str(),0700);std::ofstream(root+"/b/other")<<"abc";PersistentIndex partial;partial.configure(root,cache);while(partial.pending())partial.step(8);std::ofstream(root+"/a/data",std::ios::trunc)<<"12345";partial.invalidate(root+"/a");PersistentIndex::Record r;assert(partial.lookup(root+"/b",r)&&!partial.lookup(root,r));while(partial.pending())partial.step(1);assert(partial.discovered()<6&&partial.lookup(root,r)&&r.size.bytes==8);unlink((root+"/a/data").c_str());rmdir((root+"/a").c_str());partial.invalidate(root+"/a");while(partial.pending())partial.step(4);assert(partial.lookup(root,r)&&r.size.bytes==3&&!partial.lookup(root+"/a",r));return 0;}
 if(mode=="depth"){auto dir=root;for(int n=0;n<68;++n){dir+="/deep";assert(!mkdir(dir.c_str(),0700));}PersistentIndex deep;deep.configure(root,cache);while(deep.pending())deep.step(16);PersistentIndex::Record r;assert(deep.error()==EOVERFLOW&&!deep.lookup(root,r)&&!deep.save(true));return 0;}
}
PersistentIndex x;x.configure(root,cache);assert(x.pending());x.step(1);x.pause();auto count=x.discovered();x.step(100);assert(x.discovered()==count);x.resume();while(x.pending())x.step(1);
PersistentIndex::Record r;assert(x.lookup(root,r)&&r.size.bytes==7&&r.size.files==1&&r.size.dirs==2);assert(r.modified==0&&r.contentModified>0);assert(x.save(true));
std::ifstream in(root+"/a/data");std::string data;in>>data;assert(data=="1234567");
PersistentIndex warm;warm.configure(root,cache);assert(warm.size()>0&&!warm.lookup(root,r));while(warm.pending())warm.step(1);assert(warm.lookup(root,r)&&r.size.bytes==7);
std::ofstream(root+"/a/data",std::ios::app)<<"external";warm.invalidate(root+"/a");assert(!warm.lookup(root,r));while(warm.pending())warm.step(1);assert(warm.lookup(root,r)&&r.size.bytes==15);assert(warm.save(true));
std::ofstream(cache+"/metadata-v1.idx",std::ios::trunc)<<"corrupt";PersistentIndex recover;recover.configure(root,cache);assert(recover.size()>0);while(recover.pending())recover.step(4);assert(recover.lookup(root,r)&&r.size.bytes==15);
for(const char* stage:{"write","sync","close","rename","partial"}){recover.invalidate(root);while(recover.pending())recover.step(16);setenv("INDEX_FAULT",stage,1);bool ok=recover.save(true);unsetenv("INDEX_FAULT");assert(ok==(std::string(stage)=="partial"));PersistentIndex restored;restored.configure(root,cache);assert(restored.size()>0);}
for(const char*stage:{"read","stat"}){recover.start();setenv("INDEX_FAULT",stage,1);while(recover.pending())recover.step(16);unsetenv("INDEX_FAULT");assert(recover.error()&&!recover.lookup(root,r)&&!recover.save(true));recover.resume();while(recover.pending())recover.step(16);}
assert(symlink(root.c_str(),(root+"/loop").c_str())==0);recover.start();while(recover.pending())recover.step(4);assert(recover.error()==ELOOP&&!recover.lookup(root,r)&&!recover.save(true));unlink((root+"/loop").c_str());recover.resume();while(recover.pending())recover.step(4);assert(recover.lookup(root,r));
PersistentIndex denied;denied.configure(root,root+"/missing/cache");while(denied.pending())denied.step(16);assert(!denied.save(true)&&denied.error());
}
'''
class PersistentIndexTests(unittest.TestCase):
 def run_index(self,mode="standard"):
  with tempfile.TemporaryDirectory() as d:
   p=Path(d);(p/'test.cpp').write_text(CPP)
   subprocess.run(['g++','-std=c++17','-I'+str(ROOT/'include'),str(p/'test.cpp'),'-Wl,--wrap=write,--wrap=fsync,--wrap=close,--wrap=rename,--wrap=lstat,--wrap=readdir,--wrap=fstat','-o',str(p/'test')],check=True,capture_output=True)
   subprocess.run([str(p/'test'),str(p/'sd'),mode],check=True,timeout=120)

 def test_boot_persistence_crc_backup_external_change_pause_io_links(self):self.run_index()
 def test_20000_items_incremental_budget_and_persistence(self):self.run_index("large")
 def test_corrupt_truncated_crc_and_old_schema_rebuild(self):self.run_index("schemas")
 def test_targeted_mutation_keeps_siblings_and_recalculates_ancestors(self):self.run_index("target")
 def test_depth_limit_never_confirms_partial_data(self):self.run_index("depth")
