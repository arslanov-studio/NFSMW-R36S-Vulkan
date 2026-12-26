from pathlib import Path
def fix(path,old,new):
 p=Path(path);s=p.read_text()
 assert s.count(old)==1,(path,old)
 p.write_text(s.replace(old,new))
p='dx/src/d3d9/d3d9_swapchain.cpp'
fix(p,'#include "d3d9_swapchain.h"','#include "d3d9_swapchain.h"\n#include <cstdio>\n#include <atomic>')
fix(p,'    m_hud = hud::Hud::createHud(m_device);','    // MW 0.4.1 uses the log for FPS and does not allocate a HUD pipeline.\n    m_hud = nullptr;')
fix(p,'    SyncFrameLatency();','''    // MW 0.4.1: keep the initial uploads and the first few presents in order.
    static std::atomic<unsigned> startupCount{0};
    if (startupCount.load(std::memory_order_relaxed)<6) {
      const unsigned frame=++startupCount;
      std::fprintf(stderr,"[MW41] submit wait frame=%u\\n",frame);
      SynchronizePresent();
      m_device->waitForIdle();
      std::fprintf(stderr,"[MW41] submit done frame=%u\\n",frame);
    }
    SyncFrameLatency();''')
p='dx/src/dxvk/dxvk_graphics.cpp'
fix(p,'#include "dxvk_graphics.h"','#include "dxvk_graphics.h"\n#include <cstdio>\n#include <atomic>')
fix(p,'''    if (m_vkd->vkCreateGraphicsPipelines(m_vkd->device(),
          m_pipeMgr->m_cache->handle(), 1, &info, nullptr, &pipeline) != VK_SUCCESS) {''','''    // Supply complete viewport/scissor arrays even for dynamic state.
    std::array<VkViewport,DxvkLimits::MaxNumViewports> view{};
    std::array<VkRect2D,DxvkLimits::MaxNumViewports> rect{};
    for (size_t j=0;j<view.size();j++){
      view[j]={0.f,0.f,1.f,1.f,0.f,1.f};
      rect[j]={{0,0},{1,1}};
    }
    vpInfo.pViewports=view.data();vpInfo.pScissors=rect.data();
    static std::atomic<unsigned> pipelineId{0};
    unsigned id=++pipelineId;
    if (id<=12) std::fprintf(stderr,"[MW41] pipeline begin id=%u stages=%u attrs=%u\\n",id,info.stageCount,viInfo.vertexAttributeDescriptionCount);
    VkResult rc=m_vkd->vkCreateGraphicsPipelines(m_vkd->device(),
          VK_NULL_HANDLE, 1, &info, nullptr, &pipeline);
    if(id<=12||rc!=VK_SUCCESS)std::fprintf(stderr,"[MW41] pipeline end id=%u result=%d\\n",id,int(rc));
    if (rc != VK_SUCCESS) {''')
p='dx/src/d3d9/d3d9_device.cpp'
for feature in ['shaderClipDistance','shaderCullDistance']:
 fix(p,'enabled.core.features.'+feature+' = supported.core.features.'+feature+';', 'enabled.core.features.'+feature+' = VK_FALSE; // MW 0.4.1 Mali compatibility')
fix(p,'g_d3d9ClipDistance = supported.core.features.shaderClipDistance;', 'g_d3d9ClipDistance = false;')
p='dx/src/vulkan/vulkan_presenter.cpp'
fix(p,'if(n==1 || n==3 || (n%240)==0)','if(n<=6 || n==120 || (n%240)==0)')
