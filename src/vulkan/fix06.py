from pathlib import Path
def edit(f,old,new):
 p=Path('dx/src/dxvk/'+f+'.cpp')
 s=p.read_text()
 assert s.count(old)==1,(f,old)
 p.write_text(s.replace(old,new))
edit('dxvk_state_cache','      if (!file) {\n        file = std::ofstream','      if (!file.is_open()) {\n        file = std::ofstream')
edit('dxvk_graphics','#include "dxvk_graphics.h"','#include "dxvk_graphics.h"\n#include "mw06_stats.h"')
edit('dxvk_graphics','    if (!this->findInstance(state, renderPass))\n      this->createInstance(state, renderPass);','''    if (!this->findInstance(state, renderPass)) {
      mw06::Warming scope;
      this->createInstance(state, renderPass);
    }''')
edit('dxvk_graphics','    VkPipeline newPipelineHandle = this->createPipeline(state, renderPass);','''    mw06::Build timer;
    VkPipeline newPipelineHandle = this->createPipeline(state, renderPass);
    timer.finish(newPipelineHandle!=VK_NULL_HANDLE);''')
edit('dxvk_graphics','          VK_NULL_HANDLE, 1, &info, nullptr, &pipeline);','          m_pipeMgr->m_cache->handle(), 1, &info, nullptr, &pipeline);')
edit('dxvk_pipecache','    std::string cacheFile() {','''    constexpr size_t maxFileBytes = 16u*1024u*1024u;
    std::string cacheFile() {''')
edit('dxvk_pipecache','        data.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());','''        if(file) {
          file.seekg(0,std::ios::end);
          const auto bytes=file.tellg();
          if (bytes>=32 && bytes<=std::streamoff(maxFileBytes)) {
            file.seekg(0);
            data.resize(size_t(bytes));
            if(!file.read(data.data(),std::streamsize(bytes))) data.clear();
          }
        }''')
edit('dxvk_pipecache','return header[0] >= 32 &&','return header[0] >= 32 && header[0] <= data.size() &&')
edit('dxvk_pipecache','     || size <= m_savedSize)','     || size <= m_savedSize || size > maxFileBytes)')
