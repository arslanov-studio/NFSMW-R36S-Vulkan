from pathlib import Path
def fix(name,old,new):
 p=Path('dx/src/'+name.split('_')[0]+'/'+name+'.cpp')
 s=p.read_text()
 assert s.count(old)==1,(name,old,s.count(old))
 p.write_text(s.replace(old,new))

# Compile a fragment shader variant using the actual pipeline sampler state.
# This keeps the normal DXVK pipeline key, slot mapping and blend settings.
p='dxso_module'
fix(p,'#include <memory>',r'''#include <memory>
#include <mutex>
#include <functional>
#include <unordered_map>
#include <cstdio>
#include <atomic>

namespace dxvk {
  thread_local const uint32_t* mwSamplerState = nullptr;
  using MwBuild = std::function<Rc<DxvkShader>(const uint32_t*)>;
  struct MwSources {
    std::mutex lock;
    std::unordered_map<DxvkShader*, MwBuild> entries;
  };
  static MwSources& mwSources() {
    static auto* table = new MwSources;
    return *table;
  }
  void mwForget(DxvkShader* shader) {
    auto& table=mwSources();
    std::lock_guard<std::mutex> guard(table.lock);
    table.entries.erase(shader);
  }
  Rc<DxvkShader> mwVariant(const Rc<DxvkShader>& shader,const uint32_t* state) {
    if(shader->stage()!=VK_SHADER_STAGE_FRAGMENT_BIT) return shader;
    MwBuild build;
    {
      auto& table=mwSources();
      std::lock_guard<std::mutex> guard(table.lock);
      auto it=table.entries.find(shader.ptr());
      if(it==table.entries.end())return shader;
      build=it->second;
    }
    struct Scope {
      const uint32_t* prev=mwSamplerState;
      ~Scope(){mwSamplerState=prev;}
    } scope;
    mwSamplerState=state;
    return build(state);
  }
}''')
fix(p,'    return compiler->compile();',r'''    auto shaders=compiler->compile();
    if (!mwSamplerState && m_usedSamplers &&
        m_header.info().type()==DxsoProgramType::PixelShader) {
      // Retain only the source words while their original shader is alive.
      auto first=m_code.iter().ptrAt(0)-1;
      auto src=std::make_shared<std::vector<uint32_t>>(first,first+analysis.bytecodeByteLength/4);
      auto& table=mwSources();
      std::lock_guard<std::mutex> guard(table.lock);
      for (size_t i=0;i<shaders.size();++i) if (shaders[i]!=nullptr) {
        table.entries[shaders[i].ptr()]=[src,moduleInfo,fileName,layout,i](const uint32_t* state){
          DxsoReader reader(reinterpret_cast<const char*>(src->data()));
          DxsoModule mod(reader);
          auto analysis=mod.analyze();
          auto result=mod.compile(moduleInfo,fileName,analysis,layout);
          static std::atomic<unsigned> count{0};
          if (++count<=12) std::fprintf(stderr,"[MW42] specialized PS mask=%x types=%x depth=%x proj=%x fetch4=%x\n",mod.usedSamplers(),state[1],state[10],state[6],state[9]);
          return result[i];
        };
      }
    }
    return shaders;''')
p='dxvk_shader'
fix(p,'  DxvkShader::~DxvkShader() {','  extern void mwForget(DxvkShader*);\n  DxvkShader::~DxvkShader() {\n    if (m_stage==VK_SHADER_STAGE_FRAGMENT_BIT) mwForget(this);')
p='dxso_compiler'
fix(p,'  extern bool g_d3d9ClipDistance;', '''  extern bool g_d3d9ClipDistance;
  extern thread_local const uint32_t* mwSamplerState;
  static DxsoSamplerType mwType(uint32_t i) {
    auto v=(mwSamplerState[D3D9SpecConstantId::SamplerType]>>(2*i))&3u;
    return v<SamplerTypeCount ? DxsoSamplerType(v) : SamplerTypeTexture2D;
  }
  static bool mwDepth(uint32_t i,DxsoSamplerType type) {
    return type!=SamplerTypeTexture3D && (mwSamplerState[D3D9SpecConstantId::SamplerDepthMode]&(1u<<i));
  }''')
fix(p,'    if (!implicit) {','''    if (mwSamplerState) {
      auto selected=implicit ? mwType(idx) : SamplerTypeFromTextureType(type);
      DclSampler(idx,binding,selected,mwDepth(idx,selected),implicit);
    } else if (!implicit) {''')
fix(p,'m_samplers[samplerIdx].color[SamplerTypeTexture2D].varId == 0','!(m_usedSamplers & (1u<<samplerIdx))')
fix(p,'      if (switchProjResult)\n        projDivider = GetProjectionValue();','''      if (switchProjResult) {
        if (!mwSamplerState || (mwSamplerState[D3D9SpecConstantId::ProjectionType]&(1u<<samplerIdx)))
          projDivider = GetProjectionValue();
        if (mwSamplerState) switchProjResult=false;
      }''')
fix(p,'if (m_programInfo.type() == DxsoProgramType::PixelShader && samplerType != SamplerTypeTexture3D) {','''if (m_programInfo.type() == DxsoProgramType::PixelShader && samplerType != SamplerTypeTexture3D
          && (!mwSamplerState || (mwSamplerState[D3D9SpecConstantId::Fetch4]&(1u<<samplerIdx)))) {''')
fix(p,'    auto SampleType = [&](DxsoSamplerType samplerType) {','''    if (mwSamplerState) {
      const bool implicit=m_programInfo.majorVersion()<2 || m_moduleInfo.options.forceSamplerTypeSpecConstants;
      auto type=implicit ? mwType(samplerIdx) : SamplerTypeFromTextureType(sampler.type);
      bool depth=mwDepth(samplerIdx,type);
      SampleImage(texcoordVar,depth ? sampler.depth[type] : sampler.color[type],depth,type,depth ? 0 : sampler.boundConst);
      return;
    }
    auto SampleType = [&](DxsoSamplerType samplerType) {''')
p='dxvk_graphics'
fix(p,'    return shader->createShaderModule(m_vkd, m_slotMapping, info);','''    extern Rc<DxvkShader> mwVariant(const Rc<DxvkShader>&,const uint32_t*);
    return mwVariant(shader,state.sc.specConstants)->createShaderModule(m_vkd, m_slotMapping, info);''')
fix(p,'    cbInfo.attachmentCount        = DxvkLimits::MaxNumRenderTargets;', '''    cbInfo.attachmentCount = DxvkLimits::MaxNumRenderTargets;
    while (cbInfo.attachmentCount && passFormat.color[cbInfo.attachmentCount-1].format==VK_FORMAT_UNDEFINED)
      --cbInfo.attachmentCount;''')
fix('dxvk_renderpass','    subpass.colorAttachmentCount      = colorRef.size();','''    subpass.colorAttachmentCount = colorRef.size();
    while (subpass.colorAttachmentCount && colorRef[subpass.colorAttachmentCount-1].attachment==VK_ATTACHMENT_UNUSED)
      --subpass.colorAttachmentCount;''')
fix(p,'attrs=%u\\n",id,info.stageCount,viInfo.vertexAttributeDescriptionCount','attrs=%u colors=%u specs=%u\\n",id,info.stageCount,viInfo.vertexAttributeDescriptionCount,cbInfo.attachmentCount,specInfo.mapEntryCount')
