#pragma once
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <chrono>
namespace mw06 {
inline std::atomic<unsigned> live{0}, warm{0}, slow{0}, failed{0};
inline std::atomic<uint64_t> liveUs{0}, warmUs{0};
inline thread_local bool warming=false;
struct Warming {
    bool prev=warming;
    Warming(){warming=true;}
    ~Warming(){warming=prev;}
};
struct Build {
    std::chrono::steady_clock::time_point start=std::chrono::steady_clock::now();
    void finish(bool ok) {
        auto us=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-start).count();
        if(!ok){++failed;return;}
        if(warming){warmUs+=us; ++warm;}
        else {liveUs+=us; if(us>=10000)++slow; ++live;}
    }
};
struct Driving {
    unsigned bins[1002]={};
    unsigned count=0,over50=0,over80=0,over100=0,withBuild=0,prevBuild=0;
    uint64_t worst=0;
    void sample(uint64_t ns,bool driving) {
        unsigned now=live.load(std::memory_order_relaxed);
        if(driving){
            ++count;
            if(ns>worst)worst=ns;
            auto ms=(ns+999999)/1000000;
            ++bins[ms>1000?1001:ms];
            if(ns>50000000){++over50; if(now!=prevBuild)++withBuild;}
            if(ns>80000000)++over80;
            if(ns>100000000)++over100;
        }
        prevBuild=now;
    }
    unsigned pct(unsigned p) const {
        if(!count)return 0;
        unsigned sum=0;
        for(unsigned i=0;i<1002;++i){sum+=bins[i];if(uint64_t(sum)*100>=uint64_t(p)*count)return i;}
        return 1001;
    }
    void report(unsigned n) const {
        std::fprintf(stderr,"[MW06] frames=%u live=%u warm=%u live_ms=%.1f warm_ms=%.1f live_ge10ms=%u failed=%u\n",
          n,live.load(),warm.load(),liveUs.load()/1000.,warmUs.load()/1000.,slow.load(),failed.load());
        if(count)std::fprintf(stderr,"[MW06] drive_n=%u p95_ms=%u p99_ms=%u max_ms=%.2f over50=%u over80=%u over100=%u over50_with_live=%u\n",
          count,pct(95),pct(99),worst/1000000.,over50,over80,over100,withBuild);
    }
};
}
