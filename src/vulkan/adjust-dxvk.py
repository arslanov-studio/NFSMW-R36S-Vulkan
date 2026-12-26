from pathlib import Path
def fix(path,old,new):
 p=Path(path)
 s=p.read_text()
 assert s.count(old)==1,(path,old)
 p.write_text(s.replace(old,new))
for feat in ('depthBiasClamp','occlusionQueryPrecise'):
 fix('dx/src/d3d9/d3d9_device.cpp','enabled.core.features.'+feat+' = VK_TRUE;',f'enabled.core.features.{feat} = supported.core.features.{feat};')
fix('dx/src/d3d9/d3d9_query.cpp','VK_QUERY_CONTROL_PRECISE_BIT, 0);','dxvkDevice->features().core.features.occlusionQueryPrecise ? VK_QUERY_CONTROL_PRECISE_BIT : 0, 0);')
fix('dx/src/dxvk/dxvk_memory.cpp','VkDeviceSize chunkSize = 128 << 20;', 'VkDeviceSize chunkSize = 16 << 20; // MW4 on a 1GB unified memory device')
fix('dx/src/vulkan/vulkan_presenter.cpp','#include "vulkan_presenter.h"','#include "vulkan_presenter.h"\n#include <atomic>\n#include <cstdio>\n#include <cstdlib>')
fix('dx/src/vulkan/vulkan_presenter.cpp','swapInfo.preTransform           = VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR;', 'swapInfo.preTransform = (caps.supportedTransforms & VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR) ? VK_SURFACE_TRANSFORM_IDENTITY_BIT_KHR : caps.currentTransform;')
fix('dx/src/vulkan/vulkan_presenter.cpp','swapInfo.compositeAlpha         = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;', 'swapInfo.compositeAlpha = VkCompositeAlphaFlagBitsKHR(caps.supportedCompositeAlpha & -caps.supportedCompositeAlpha);')
fix('dx/src/vulkan/vulkan_presenter.cpp','    // Try to acquire next image already, in order to hide','''    static std::atomic<unsigned> success{0};
    unsigned n = ++success;
    if(n==1 || n==3 || (n%240)==0)std::fprintf(stderr,"[MW4] %s vkQueuePresentKHR ok=%u status=%d\\n",std::getenv("MW4_PROBE")?"probe":"game",n,int(status));
    // Try to acquire next image already, in order to hide''')
