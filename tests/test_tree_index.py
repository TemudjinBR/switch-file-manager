from pathlib import Path
import subprocess,tempfile,unittest,os
ROOT=Path(__file__).resolve().parents[1]
CPP=r'''
#include "storage/tree_index.h"
#include <fstream>
#include <thread>
#include <cassert>
#include <unistd.h>
using namespace sfm::storage;
extern "C" int __real_fstat(int,struct stat*);
extern "C" int __wrap_fstat(int fd,struct stat*s){int rc=__real_fstat(fd,s);if(!rc&&S_ISREG(s->st_mode)&&getenv("BIG"))s->st_size=INT64_MAX;return rc;}
extern "C" int __real_lstat(const char*,struct stat*);
extern "C" int __wrap_lstat(const char*p,struct stat*s){if(getenv("FAIL_STAT")){errno=EACCES;return -1;}int rc=__real_lstat(p,s);if(!rc&&S_ISREG(s->st_mode)&&getenv("BIG"))s->st_size=INT64_MAX;return rc;}
extern "C" dirent* __real_readdir(DIR*);
extern "C" dirent* __wrap_readdir(DIR*d){if(getenv("FAIL_READ")){errno=EIO;return nullptr;}return __real_readdir(d);}
int main(int argc,char**argv){
 std::string root=argv[1],mode=argv[2];TreeIndex index;
 auto r=index.get(root);assert(r.state==TreeState::Valid&&r.bytes==6000000009ULL&&r.files==3&&r.dirs==3);
 int calls=0;auto hot=index.get(root,[&](const TreeSize&){++calls;return true;});assert(hot.cached&&calls==0);
 std::this_thread::sleep_for(std::chrono::milliseconds(5050));assert(!index.get(root).cached);
 std::ofstream(root+"/a/small",std::ios::binary)<<"changed";
 index.invalidate(root+"/a/small");assert(index.size()==0);
 auto changed=index.get(root);assert(changed.bytes==6000000013ULL&&!changed.cached);
 auto cancelled=index.get(root,[](const TreeSize&){return false;},true);assert(cancelled.state==TreeState::Cancelled);
 assert(!index.get(root).cached);
 setenv("FAIL_READ","1",1);auto bad=index.get(root,{},true);assert(bad.state==TreeState::Error&&bad.error==EIO);unsetenv("FAIL_READ");
 setenv("BIG","1",1);assert(index.get(root,{},true).state==TreeState::Incomplete);unsetenv("BIG");
 setenv("FAIL_STAT","1",1);assert(index.get(root).state==TreeState::Error);unsetenv("FAIL_STAT");
 assert(index.get(root+"/missing").state==TreeState::Error);
 assert(index.get(root+"/../escape").state==TreeState::Error);
 assert(symlink(root.c_str(),(root+"/loop").c_str())==0);assert(index.get(root,{},true).state==TreeState::Incomplete);unlink((root+"/loop").c_str());
 std::string deep=root;for(int i=0;i<66;++i){deep+="/d";assert(mkdir(deep.c_str(),0700)==0);}assert(index.get(root,{},true).state==TreeState::Incomplete);
 index.clear();assert(index.size()==0);
 for(int i=0;i<150;++i){auto name=root+"/cache"+std::to_string(i);std::ofstream(name)<<"x";assert(index.get(name).state==TreeState::Valid);assert(index.size()<=128);}
}
'''
class TreeIndexTests(unittest.TestCase):
 def test_recursive_cache_64bit_invalidation_cancel_errors_links_depth(self):
  with tempfile.TemporaryDirectory() as t:
   d=Path(t);(d/'test.cpp').write_text(CPP)
   subprocess.run(['g++','-std=c++17','-Wall','-Wextra','-I'+str(ROOT/'include'),str(d/'test.cpp'),'-Wl,--wrap=readdir,--wrap=lstat,--wrap=fstat','-o',str(d/'test')],check=True,capture_output=True)
   root=d/'root';(root/'a').mkdir(parents=True);(root/'b').mkdir()
   (root/'a/small').write_bytes(b'123');(root/'zero').write_bytes(b'')
   with (root/'b/large').open('wb') as f:f.truncate(6000000006)
   subprocess.run([str(d/'test'),str(root),'all'],check=True,timeout=20)
