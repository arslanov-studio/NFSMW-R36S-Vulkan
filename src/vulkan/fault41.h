// Crash location for this process. Never resume a failed graphics call.
// The signal handler uses only precomputed, immutable module names and offsets.
#pragma once
#if defined(__aarch64__)
#include <link.h>
#include <signal.h>
#include <ucontext.h>
#include <cstring>
namespace trace41 {
struct Module { uintptr_t begin,end; char name[72]; };
static Module mods[192];
static unsigned used=0;
static int remember(dl_phdr_info *d,size_t,void*){
    if(used>=192)return 1;
    auto& m=mods[used];m.begin=d->dlpi_addr;m.end=m.begin;
    for(unsigned i=0;i<d->dlpi_phnum;i++) {
        const auto& p=d->dlpi_phdr[i];
        if(p.p_type==PT_LOAD && m.end<m.begin+p.p_vaddr+p.p_memsz)m.end=m.begin+p.p_vaddr+p.p_memsz;
    }
    const char* name=d->dlpi_name;
    if(!name||!*name)name="mw04.aarch64";
    if(auto slash=strrchr(name,'/'))name=slash+1;
    for(unsigned j=0;j<71&&name[j];j++)m.name[j]=name[j];
    ++used;return 0;
}
static char* append(char* dst,const char* s){while(*s)*dst++=*s++;return dst;}
static char* locate(char* dst,uintptr_t pc){
    for(unsigned i=0;i<used;i++)if(pc>=mods[i].begin&&pc<mods[i].end){
        dst=append(dst,mods[i].name);dst=append(dst,"+0x");
        uintptr_t offset=pc-mods[i].begin;
        for(int j=60;j>=0;j-=4)*dst++="0123456789abcdef"[(offset>>j)&15];
        return dst;
    }
    return append(dst,"unknown");
}
static void stop(int sig,siginfo_t*,void* raw){
    auto* u=(ucontext_t*)raw;char line[320];
    char *s=append(line,sig==SIGSEGV?"[MW41] SIGSEGV pc=":"[MW41] SIGBUS pc=");
    s=locate(s,u->uc_mcontext.pc);s=append(s," caller=");
    s=locate(s,u->uc_mcontext.regs[30]);*s++='\n';
    auto ignored=write(STDERR_FILENO,line,size_t(s-line));(void)ignored;
    _exit(128+sig);
}
static void install(){
    static bool done=false;if(done)return;done=true;
    dl_iterate_phdr(remember,nullptr);
    struct sigaction act{},old{};
    sigemptyset(&act.sa_mask);act.sa_flags=SA_SIGINFO|SA_RESETHAND;act.sa_sigaction=stop;
    for(int sig:{SIGSEGV,SIGBUS}){
        if(sigaction(sig,nullptr,&old)==0&&old.sa_handler==SIG_DFL)sigaction(sig,&act,nullptr);
    }
}
}
#else
namespace trace41 {static void install(){}}
#endif
