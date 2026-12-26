// MW 0.4 - Linux SDL2 WSI for DXVK Native, no X11 or Android linkage.
#include <atomic>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include "src/wsi/wsi_presenter.h"
#include "src/wsi/wsi_window.h"
#include "src/wsi/wsi_monitor.h"
#include "src/dxvk/dxvk_platform_exts.h"
#include "android_resolution.h"
struct ANativeWindow;
extern "C" {
int SDL_Vulkan_GetInstanceExtensions(void*,unsigned*,const char**);
int SDL_Vulkan_CreateSurface(void*,VkInstance,VkSurfaceKHR*);
void SDL_Vulkan_GetDrawableSize(void*,int*,int*);
const char* SDL_GetError();
const char* SDL_GetCurrentVideoDriver();
void* SDL_CreateWindow(const char*,int,int,int,int,uint32_t);
}
namespace {
std::atomic<void*> win{};
std::atomic<uint32_t> sw{1024},sh{768},rw{512},rh{384};
HMONITOR screen(){return (void*)1;}
bool headless(){
#ifdef LAB_TEST
return std::getenv("MW_TEST_HEADLESS")!=nullptr;
#else
return false;
#endif
}
}
extern "C" void* mw_window(const char* name,int x,int y,int w,int h,uint32_t flags){
    if(headless())return (void*)2;
    void* window=SDL_CreateWindow(name,x,y,w,h,(flags&~2u)|0x10000000u);
    fprintf(stderr,"[MW4] SDL2 Vulkan window %dx%d (%s) %s\n",w,h,SDL_GetCurrentVideoDriver(),window?"OK":SDL_GetError());
    return window;
}
extern "C" PFN_vkGetInstanceProcAddr dxvkAndroidGetInstanceProcAddr(){return vkGetInstanceProcAddr;}
extern "C" void dxvkAndroidSetRenderSize(uint32_t w,uint32_t h){if(w&&h){rw=w;rh=h;}fprintf(stderr,"[MW4] requested render %ux%u\n",rw.load(),rh.load());}
extern "C" HWND dxvkAndroidGetWindowHandle(){return win.load();}
extern "C" void dxvkAndroidSetWindow(ANativeWindow* p){
    if(p&&!headless()){int w=0,h=0;SDL_Vulkan_GetDrawableSize(p,&w,&h);if(w>0&&h>0){sw=w;sh=h;}}
    win=p;
}
namespace dxvk {
DxvkPlatformExts DxvkPlatformExts::s_instance;
std::string_view DxvkPlatformExts::getName(){return "Linux SDL2 (MW4)";}
DxvkNameSet DxvkPlatformExts::getInstanceExtensions(){
    DxvkNameSet names;names.add("VK_KHR_surface");
    if(headless())names.add("VK_EXT_headless_surface");
    else {
        unsigned n=0;const char* ext[32];
        if(!win || !SDL_Vulkan_GetInstanceExtensions(win,&n,nullptr)||n>32||!SDL_Vulkan_GetInstanceExtensions(win,&n,ext)){
            fprintf(stderr,"[MW4] SDL2 Vulkan extensions unavailable: %s\n",SDL_GetError());throw std::runtime_error("No Vulkan SDL2 extensions");}
        for(unsigned i=0;i<n;i++)names.add(ext[i]);
    }
    return names;
}
DxvkNameSet DxvkPlatformExts::getDeviceExtensions(uint32_t){return {};}
void DxvkPlatformExts::initInstanceExtensions(){}
void DxvkPlatformExts::initDeviceExtensions(const DxvkInstance*){}
}
namespace dxvk::wsi {
VkResult createSurface(HWND w,const Rc<vk::InstanceFn>& instance,VkSurfaceKHR* surface){
    if(!w||w!=win.load())return VK_ERROR_SURFACE_LOST_KHR;
    if(headless()){
        auto fn=(PFN_vkCreateHeadlessSurfaceEXT)vkGetInstanceProcAddr(instance->instance(),"vkCreateHeadlessSurfaceEXT");
        VkHeadlessSurfaceCreateInfoEXT ci{VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT};
        return fn ? fn(instance->instance(),&ci,nullptr,surface):VK_ERROR_EXTENSION_NOT_PRESENT;
    }
    if(!SDL_Vulkan_CreateSurface(w,instance->instance(),surface)){
        fprintf(stderr,"[MW4] surface creation failed: %s\n",SDL_GetError());return VK_ERROR_SURFACE_LOST_KHR;
    }
    fprintf(stderr,"[MW4] SDL Vulkan surface ready %ux%u\n",sw.load(),sh.load());return VK_SUCCESS;
}
HMONITOR getDefaultMonitor(){return screen();}
HMONITOR enumMonitors(uint32_t i){return i?nullptr:screen();}
bool getDisplayName(HMONITOR m,WCHAR (&name)[32]){if(m!=screen())return false;std::fill_n(name,32,0);std::copy_n(L"\\\\.\\DISPLAY1",12,name);return true;}
bool getDesktopCoordinates(HMONITOR m,RECT* rect){if(m!=screen()||!rect)return false;*rect={0,0,(LONG)sw.load(),(LONG)sh.load()};return true;}
bool getCurrentDisplayMode(HMONITOR m,WsiMode* mode){if(m!=screen())return false;*mode={sw,sh,{60,1},32,false};return true;}
bool getDesktopDisplayMode(HMONITOR m,WsiMode* mode){return getCurrentDisplayMode(m,mode);}
bool getDisplayMode(HMONITOR m,uint32_t i,WsiMode* mode){
    if(m!=screen()||i>=6)return false;
    auto sizes=androidRenderModes(sw,sh,rw,rh);
    *mode={sizes[i].width,sizes[i].height,{60,1},32,false};return true;
}
void getWindowSize(HWND w,uint32_t* x,uint32_t* y){bool ok=w&&win.load()==w;if(x)*x=ok?sw.load():0;if(y)*y=ok?sh.load():0;}
void resizeWindow(HWND,DxvkWindowState*,uint32_t,uint32_t){}
bool isWindow(HWND w){return w&&win.load()==w;}
HMONITOR getWindowMonitor(HWND w){return isWindow(w)?screen():nullptr;}
bool setWindowMode(HMONITOR m,HWND w,const WsiMode*,bool){return m==screen()&&isWindow(w);}
bool enterFullscreenMode(HMONITOR m,HWND w,DxvkWindowState*,bool){return m==screen()&&isWindow(w);}
bool leaveFullscreenMode(HWND w,DxvkWindowState*){return isWindow(w);}
bool restoreDisplayMode(HMONITOR m){return m==screen();}
}
