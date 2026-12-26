// Linux ARM64 entry points for the NFSMW guest D3D9 bridge.
// Linked with the Android host-independent COM marshalling code and Linux SDL WSI.
#include <atomic>
#include <chrono>
#include <cstdio>
#include <vector>
#include "src/util/util_error.h"
#include "d3d9_bridge.cpp"
#include <unistd.h>
#include <time.h>
#include "fault41.h"
#include "mw06_stats.h"
static mw06::Driving driveStats;
static std::atomic<uint32_t> frames{0};
static uint64_t last=0, start=0, drivingNs=0;
static unsigned driveN=0,draws=0,prevDraws=0;
static int wasDrive=0;
static uint64_t clockNs(){timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return uint64_t(t.tv_sec)*1000000000ull+t.tv_nsec;}
static void onFrame(){
    auto t=clockNs();unsigned n=++frames;
    int drive=0;
#if defined(__aarch64__)
    // The game-mode flag is specific to the supported Linux build. The test program never sets this flag.
    static bool inGame=std::getenv("MW4_RACE_STATS")&&guestBase;
    if(inGame) drive=__atomic_load_n((uint8_t*)0xac243c0,__ATOMIC_RELAXED)==1;
#endif
    if(!last){start=t;fprintf(stderr,"[MW4] %s first successful D3D9 Present via DXVK Vulkan, draws=%u\n",std::getenv("MW4_PROBE")?"probe":"game",draws);}
    driveStats.sample(t-last,drive&&wasDrive&&last);
    if(drive&&wasDrive&&last){drivingNs+=t-last;driveN++;}
    if(n==2||n==5||n==15||n==30||n==60||n%120==1){
        fprintf(stderr,"[MW4] presents=%u draws=%u delta_draws=%u all_fps=%.2f drive_n=%u drive_fps=%.2f\n",n,draws,draws-prevDraws,t>start?1e9*(n-1)/(t-start):0,driveN,drivingNs?1e9*driveN/drivingNs:0);
        prevDraws=draws;
        driveStats.report(n);
    }
    if(!drive&&wasDrive)driveStats.report(n);
    last=t;wasDrive=drive;
}
static void fatal(const char* reason,uint32_t token){
    fprintf(stderr,"[MW4] stopped D3D9 token 0x%08x: %s\n",token,reason);fflush(stderr);_exit(81);
}
extern "C" {
ANativeWindow* dxvkCreateTestWindow(){return nullptr;}
void dxvkDestroyTestWindow(ANativeWindow*){}
void mw_config(void* base,uint32_t(*alloc)(uint32_t),void(*release)(uint32_t)){
    configureD3D9Bridge(base,alloc,release);
    fprintf(stderr,"[MW4] %s D3D9 guest bridge active\n",std::getenv("MW4_PROBE")?"probe":"game");
}
void mw_surface(void* window){setD3D9HostWindow((ANativeWindow*)window);}
void mw_size(unsigned w,unsigned h){setD3D9RenderSize(w,h);}
void mw_compat(bool cpu,unsigned buffers){setD3D9Compatibility(cpu,buffers);}
bool mw_req(){return d3d9RequestsSurface();}
void mw_ack(bool ok){acknowledgeD3D9Surface(ok);}
uint32_t mw_make(uint32_t sdk){
    try{auto addr=createGuestD3D9(sdk);if(addr)return addr;fatal("Direct3DCreate9 returned null",0);}
    catch(const dxvk::DxvkError& e){fatal(e.message().c_str(),0);}
    catch(const std::exception& e){fatal(e.what(),0);}catch(...){fatal("Direct3DCreate9 failed",0);}
    return 0;
}
uint32_t mw_call(uint32_t tok,const uint32_t* a,uint32_t* count){
    try {
        uint32_t r=dispatchGuestD3D9(tok,a,count);
        if(tok==0x7e001100u && !r)trace41::install();
        if((tok==0x7e002110u||tok==0x7e00d030u)&&r==0)onFrame();
        if(tok>=0x7e002510u&&tok<=0x7e002540u&&r==0)++draws;
        return r;
    }catch(const dxvk::DxvkError& e){fatal(e.message().c_str(),tok);}
    catch(const std::exception& e){fatal(e.what(),tok);}
    catch(...){fatal("D3D9 dispatch failed",tok);}
    return 0;
}
uint32_t mw_frames(){return frames.load();}
void mw_end(){
    if(guestBase){
        driveStats.report(frames.load());
        fprintf(stderr,"[MW4] finished presents=%u draws=%u\n",frames.load(),draws);
        try{shutdownD3D9Bridge();}catch(...){fatal("shutdown failed",0);}
        guestBase=nullptr;
    }
}
}
