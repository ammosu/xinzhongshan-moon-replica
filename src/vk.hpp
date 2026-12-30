#pragma once
// Vulkan 光追核心：只用 compute＋ray query；影片版與走路版共用
#include <vulkan/vulkan.h>
#define CK(op) do{VkResult r_=(op);if(r_!=VK_SUCCESS){cerr<<#op<<" returned "<<r_<<endl;exit(1);}}while(0)
#define EXT(name) auto name=(PFN_vk##name)vkGetDeviceProcAddr(dev,"vk" #name)
struct Push{V4 eye,right,up,back,velx,vely;int w,h,y0,frame,sample0,spp,pass,flags;V4 sun{{1,0,1},0};};   // sun：太陽強度倍率、光源加寬、天空光倍率（NVIDIA 上限 256 位元組）
static_assert(sizeof(Push)==144);
struct Buffer{VkBuffer b{};VkDeviceMemory mem{};VkDeviceAddress addr{};size_t size{};void* ptr{};};
struct InstRow{u32 tri,seed,pad0,pad1;};
struct GPU{
 VkInstance ins{};VkDevice dev{};VkPhysicalDevice ph{};VkQueue queue{};uint32_t family=0;
 VkCommandPool pool{};VkCommandBuffer cmd{};
 VkDescriptorPool dp{};VkDescriptorSetLayout dsl{};VkDescriptorSet ds{};VkPipelineLayout layout{};
 VkPipeline pipes[3]{};bool live=false;double peakMS=0;size_t allocated=0,highwater=0;
 vector<Buffer> buffers;vector<VkAccelerationStructureKHR> blas;VkAccelerationStructureKHR top{};
 Buffer pos,attr,mat,tex,sky,inst,ctl,pixels,tmp,tmp2,tmp3,result,hist,cam2,gmap;
 // 會動的實例（滑板）：insts 最後 ndyn 個；每格重建頂層加速結構
 int ndyn=0;
#ifdef ROUTE
 // 滑板手：頂點由 skin.comp 每格更新、底層加速結構每格重建；motion 逐畫素記會動的東西上一格在哪
 struct SkinV{V p;u32 n,j,w,c,f;};vector<int> skinParts;vector<SkinV> skinV;Buffer skinB,bones,prevP,motion,dynB,skinScratch;u32 skinBase=0;size_t skinSc=0;VkPipeline skinPipe{};vector<u32> dynMask;
#endif
 Buffer ibuf,topScratch;u32 ninst=0;vector<VkAccelerationStructureInstanceKHR> dynI;
 GPU(){
  VkApplicationInfo info{VK_STRUCTURE_TYPE_APPLICATION_INFO};info.apiVersion=VK_API_VERSION_1_2;
  VkInstanceCreateInfo ic{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};ic.pApplicationInfo=&info;CK(vkCreateInstance(&ic,nullptr,&ins));
  uint32_t n=0;CK(vkEnumeratePhysicalDevices(ins,&n,nullptr));vector<VkPhysicalDevice> devs(n);CK(vkEnumeratePhysicalDevices(ins,&n,devs.data()));
  for(auto d:devs){VkPhysicalDeviceProperties p;vkGetPhysicalDeviceProperties(d,&p);if(p.deviceType==VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU){ph=d;cerr<<"GPU: "<<p.deviceName<<endl;break;}}
  if(!ph)throw runtime_error("需要支援 ray query 的獨立顯示卡");
  vkGetPhysicalDeviceQueueFamilyProperties(ph,&n,nullptr);vector<VkQueueFamilyProperties> qs(n);vkGetPhysicalDeviceQueueFamilyProperties(ph,&n,qs.data());
  for(;family<n;family++)if(qs[family].queueFlags&VK_QUEUE_COMPUTE_BIT)break;
  float priority=.35f;VkDeviceQueueCreateInfo qi{VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO};qi.queueFamilyIndex=family;qi.queueCount=1;qi.pQueuePriorities=&priority;
  VkPhysicalDeviceBufferDeviceAddressFeatures ba{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_BUFFER_DEVICE_ADDRESS_FEATURES};ba.bufferDeviceAddress=1;
  VkPhysicalDeviceAccelerationStructureFeaturesKHR as{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_FEATURES_KHR,&ba};as.accelerationStructure=1;
  VkPhysicalDeviceRayQueryFeaturesKHR rq{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_RAY_QUERY_FEATURES_KHR,&as};rq.rayQuery=1;
  const char* names[]={VK_KHR_ACCELERATION_STRUCTURE_EXTENSION_NAME,VK_KHR_DEFERRED_HOST_OPERATIONS_EXTENSION_NAME,VK_KHR_RAY_QUERY_EXTENSION_NAME};
  VkDeviceCreateInfo dc{VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,&rq};dc.queueCreateInfoCount=1;dc.pQueueCreateInfos=&qi;dc.enabledExtensionCount=3;dc.ppEnabledExtensionNames=names;
  CK(vkCreateDevice(ph,&dc,nullptr,&dev));vkGetDeviceQueue(dev,family,0,&queue);
  VkCommandPoolCreateInfo ci{VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO};ci.queueFamilyIndex=family;ci.flags=VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;CK(vkCreateCommandPool(dev,&ci,nullptr,&pool));
  VkCommandBufferAllocateInfo ai{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};ai.commandPool=pool;ai.commandBufferCount=1;CK(vkAllocateCommandBuffers(dev,&ai,&cmd));
 }
 void begin(){
  CK(vkResetCommandBuffer(cmd,0));VkCommandBufferBeginInfo bi{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};bi.flags=VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;CK(vkBeginCommandBuffer(cmd,&bi));
  VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER};mb.srcAccessMask=VK_ACCESS_MEMORY_WRITE_BIT;mb.dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT;
  vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,1,&mb,0,nullptr,0,nullptr);
 }
 void submit(){
  auto start=chrono::steady_clock::now();CK(vkEndCommandBuffer(cmd));VkSubmitInfo si{VK_STRUCTURE_TYPE_SUBMIT_INFO};si.commandBufferCount=1;si.pCommandBuffers=&cmd;
  CK(vkQueueSubmit(queue,1,&si,VK_NULL_HANDLE));CK(vkQueueWaitIdle(queue));peakMS=max(peakMS,chrono::duration<double,milli>(chrono::steady_clock::now()-start).count());
 }
 void release(Buffer b){allocated-=b.size;if(b.ptr)vkUnmapMemory(dev,b.mem);vkDestroyBuffer(dev,b.b,nullptr);vkFreeMemory(dev,b.mem,nullptr);}
 Buffer raw(size_t sz,uint32_t extra,bool host,bool cached){
  Buffer b{};VkBufferCreateInfo bc{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};bc.size=max(size_t(16),sz);
  bc.usage=VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|extra;
  CK(vkCreateBuffer(dev,&bc,nullptr,&b.b));VkMemoryRequirements req;vkGetBufferMemoryRequirements(dev,b.b,&req);VkPhysicalDeviceMemoryProperties prop;vkGetPhysicalDeviceMemoryProperties(ph,&prop);
  VkMemoryAllocateFlagsInfo fi{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_FLAGS_INFO};fi.flags=VK_MEMORY_ALLOCATE_DEVICE_ADDRESS_BIT;
  VkMemoryAllocateInfo ai{VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO,&fi};ai.allocationSize=req.size;b.size=req.size;allocated+=req.size;highwater=max(allocated,highwater);
  uint32_t fl=host?VK_MEMORY_PROPERTY_HOST_COHERENT_BIT|VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT:VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;if(cached)fl|=VK_MEMORY_PROPERTY_HOST_CACHED_BIT;
  for(u32 j=0;j<prop.memoryTypeCount;j++)if(((req.memoryTypeBits>>j)&1)&&((prop.memoryTypes[j].propertyFlags&fl)==fl)){ai.memoryTypeIndex=j;break;}
  CK(vkAllocateMemory(dev,&ai,nullptr,&b.mem));CK(vkBindBufferMemory(dev,b.b,b.mem,0));VkBufferDeviceAddressInfo di{VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO};di.buffer=b.b;b.addr=vkGetBufferDeviceAddress(dev,&di);
  if(host)CK(vkMapMemory(dev,b.mem,0,b.size,0,&b.ptr));return b;
 }
 Buffer buf(size_t sz,uint32_t extra=0,bool host=false,bool cached=false){Buffer b=raw(sz,extra,host,cached);buffers.push_back(b);return b;}
 // 分塊上傳，暫存緩衝固定 64 MB
 Buffer stage{};
 void put(Buffer& b,size_t at,const void* data,size_t sz){
  if(!stage.b)stage=raw(64<<20,0,true,false);const char* p=(const char*)data;
  while(sz){size_t n=min(sz,size_t(64<<20));memcpy(stage.ptr,p,n);begin();VkBufferCopy r{0,at,n};vkCmdCopyBuffer(cmd,stage.b,b.b,1,&r);submit();p+=n;at+=n;sz-=n;}
 }
 template<class T>Buffer upload(const vector<T>& v,uint32_t extra=0){Buffer b=buf(v.size()*sizeof(T),extra);put(b,0,v.data(),v.size()*sizeof(T));return b;}
 VkAccelerationStructureKHR makeAS(VkAccelerationStructureBuildGeometryInfoKHR& bi,u32 cnt){
  EXT(CreateAccelerationStructureKHR);EXT(GetAccelerationStructureBuildSizesKHR);EXT(CmdBuildAccelerationStructuresKHR);
  VkAccelerationStructureBuildSizesInfoKHR sizes{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};GetAccelerationStructureBuildSizesKHR(dev,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&bi,&cnt,&sizes);
  VkAccelerationStructureCreateInfoKHR ci{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR};ci.buffer=buf(sizes.accelerationStructureSize,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR).b;ci.size=sizes.accelerationStructureSize;ci.type=bi.type;
  VkAccelerationStructureKHR as;CK(CreateAccelerationStructureKHR(dev,&ci,nullptr,&as));
  Buffer sc=raw(sizes.buildScratchSize+256,0,false,false);bi.dstAccelerationStructure=as;bi.scratchData.deviceAddress=(sc.addr+255)&~uint64_t(255);
  VkAccelerationStructureBuildRangeInfoKHR rg{cnt,0,0,0};const auto* pr=&rg;begin();CmdBuildAccelerationStructuresKHR(cmd,1,&bi,&pr);submit();release(sc);return as;
 }
 void init(int w,int h){
  // 幾何：各件首尾相接
  size_t nt=0;vector<u32> first;for(auto&p:parts){first.push_back(nt);nt+=p.pos.size();}
  pos=buf(nt*36,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR);attr=buf(nt*sizeof(Attr));
  for(size_t i=0;i<parts.size();i++){put(pos,first[i]*size_t(36),parts[i].pos.data(),parts[i].pos.size()*36);put(attr,first[i]*sizeof(Attr),parts[i].at.data(),parts[i].at.size()*sizeof(Attr));}
  mat=upload(mats);tex=upload(atlas);sky=upload(skymap);gmap=upload(groundMap);
  for(size_t i=0;i<parts.size();i++){
   if(parts[i].pos.empty()){blas.push_back(nullptr);continue;}
   VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR};g.flags=VK_GEOMETRY_OPAQUE_BIT_KHR;g.geometryType=VK_GEOMETRY_TYPE_TRIANGLES_KHR;auto& t=g.geometry.triangles;t.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;
   t.vertexFormat=VK_FORMAT_R32G32B32_SFLOAT;t.vertexStride=12;t.maxVertex=parts[i].pos.size()*3-1;t.vertexData.deviceAddress=pos.addr+VkDeviceAddress(first[i])*36;t.indexType=VK_INDEX_TYPE_NONE_KHR;
   VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};bi.type=VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;bi.geometryCount=1;bi.pGeometries=&g;bi.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
#ifdef ROUTE
   for(int s:skinParts)if(s==int(i)){bi.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;EXT(GetAccelerationStructureBuildSizesKHR);u32 c=parts[i].pos.size();VkAccelerationStructureBuildSizesInfoKHR z{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};GetAccelerationStructureBuildSizesKHR(dev,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&bi,&c,&z);if(s==skinParts[0])skinBase=first[i]*3;skinSc=max(skinSc,size_t(z.buildScratchSize)+512);}
#endif
   blas.push_back(makeAS(bi,parts[i].pos.size()));
  }
  vector<Inst> all;for(size_t i=0;i<parts.size();i++)if((i==0||parts[i].glass||parts[i].decal)&&blas[i])all.push_back({F{},int(i),0});for(auto&q:insts)if(blas[q.part])all.push_back(q);
  vector<VkAccelerationStructureInstanceKHR> vi;vector<InstRow> rows;EXT(GetAccelerationStructureDeviceAddressKHR);size_t eff=0;
  for(auto&q:all){VkAccelerationStructureInstanceKHR o{};const F&m=q.f;V o3=m.o;for(int r=0;r<3;r++){V x=m.x,y=m.y,z=m.z;o.transform.matrix[r][0]=x[r];o.transform.matrix[r][1]=y[r];o.transform.matrix[r][2]=z[r];o.transform.matrix[r][3]=o3[r];}
   o.instanceCustomIndex=rows.size();o.mask=parts[q.part].glass?2:parts[q.part].leaf?4:parts[q.part].decal?8:1;o.flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR;
   VkAccelerationStructureDeviceAddressInfoKHR di{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR};di.accelerationStructure=blas[q.part];o.accelerationStructureReference=GetAccelerationStructureDeviceAddressKHR(dev,&di);vi.push_back(o);rows.push_back({first[q.part],q.seed,0,0});
#ifdef ROUTE
   if(int d=int(&q-all.data())-(int(all.size())-ndyn);d>=0)rows.back().pad0=d+1;for(int s:skinParts)if(s==q.part)rows.back().pad1=first[q.part]*3-skinBase+1;
#endif
eff+=parts[q.part].pos.size();}
  inst=upload(rows);Buffer ib=buf(vi.size()*sizeof(vi[0]),VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR);put(ib,0,vi.data(),vi.size()*sizeof(vi[0]));
  {VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR};g.flags=VK_GEOMETRY_OPAQUE_BIT_KHR;g.geometryType=VK_GEOMETRY_TYPE_INSTANCES_KHR;auto& v=g.geometry.instances;v.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;v.data.deviceAddress=ib.addr;
   VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};bi.type=VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;bi.geometryCount=1;bi.pGeometries=&g;bi.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;top=makeAS(bi,vi.size());
   if(ndyn){ibuf=ib;ninst=vi.size();dynI.assign(vi.end()-ndyn,vi.end());EXT(GetAccelerationStructureBuildSizesKHR);VkAccelerationStructureBuildSizesInfoKHR sz{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};GetAccelerationStructureBuildSizesKHR(dev,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&bi,&ninst,&sz);topScratch=buf(sz.buildScratchSize+256);}}
  cerr<<nt/1000<<"k 三角形（展開 "<<eff/1000<<"k）、"<<vi.size()<<" 個實例、"<<mats.size()<<" 種材質\n";
  size_t N=size_t(w)*h;pixels=buf(N*64);tmp=buf(N*16);tmp2=buf(N*16);tmp3=buf(N*16);result=buf(N*4,0,true,true);hist=buf(live?N*128:16);cam2=buf(256,0,true);ctl=buf(1024,0,true);
#ifdef ROUTE
  skinB=skinV.empty()?buf(16):upload(skinV);bones=buf(80*16,0,true);prevP=buf(max<size_t>(16,skinV.size()*12));motion=buf(live?N*16:16);dynB=buf((32+3*max(1,ndyn))*16,0,true);memset(dynB.ptr,0,(32+3*max(1,ndyn))*16);if(skinSc)skinScratch=buf(skinSc*skinParts.size());dynMask.assign(ndyn,0);for(int i=0;i<ndyn;i++)dynMask[i]=dynI[i].mask;
  Buffer a[]={pos,attr,mat,tex,sky,inst,pixels,tmp,tmp2,tmp3,result,hist,cam2,ctl,gmap,skinB,bones,prevP,motion,dynB};
#else
  Buffer a[]={pos,attr,mat,tex,sky,inst,pixels,tmp,tmp2,tmp3,result,hist,cam2,ctl,gmap};
#endif
  constexpr int NB=1+sizeof(a)/sizeof(a[0]);
  VkDescriptorSetLayoutBinding binds[NB]{};for(int i=0;i<NB;i++)binds[i]={(u32)i,i?VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,nullptr};
  VkDescriptorSetLayoutCreateInfo di{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};di.bindingCount=NB;di.pBindings=binds;CK(vkCreateDescriptorSetLayout(dev,&di,nullptr,&dsl));
  VkDescriptorPoolSize ps[]={{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,NB-1},{VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1}};
  VkDescriptorPoolCreateInfo pi{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};pi.maxSets=1;pi.poolSizeCount=2;pi.pPoolSizes=ps;CK(vkCreateDescriptorPool(dev,&pi,nullptr,&dp));
  VkDescriptorSetAllocateInfo ai{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};ai.descriptorPool=dp;ai.descriptorSetCount=1;ai.pSetLayouts=&dsl;CK(vkAllocateDescriptorSets(dev,&ai,&ds));
  VkWriteDescriptorSetAccelerationStructureKHR ac{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR};ac.accelerationStructureCount=1;ac.pAccelerationStructures=&top;
  VkDescriptorBufferInfo bis[NB]{};VkWriteDescriptorSet wr[NB]{};
  for(int i=0;i<NB;i++){if(i)bis[i]={a[i-1].b,0,VK_WHOLE_SIZE};wr[i]={VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,i?nullptr:&ac,ds,(u32)i,0,1,binds[i].descriptorType,nullptr,&bis[i],nullptr};}
  vkUpdateDescriptorSets(dev,NB,wr,0,nullptr);
  VkPushConstantRange range{VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(Push)};VkPipelineLayoutCreateInfo lc{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};lc.setLayoutCount=1;lc.pSetLayouts=&dsl;lc.pushConstantRangeCount=1;lc.pPushConstantRanges=&range;CK(vkCreatePipelineLayout(dev,&lc,nullptr,&layout));
  const char* sp[]={"trace.spv","finish.spv","live.spv"};
  for(int i=0;i<(live?3:2);i++){
   ifstream f(filesystem::path(SHADER_DIR)/sp[i],ios::binary|ios::ate);if(!f)throw runtime_error("找不到 shader");vector<u32> words(f.tellg()/4);f.seekg(0);f.read((char*)words.data(),words.size()*4);
   VkShaderModuleCreateInfo sm{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};sm.pCode=words.data();sm.codeSize=words.size()*4;VkShaderModule module;CK(vkCreateShaderModule(dev,&sm,nullptr,&module));
   VkComputePipelineCreateInfo pc{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};pc.layout=layout;pc.stage={VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_COMPUTE_BIT,module,"main",nullptr};
   CK(vkCreateComputePipelines(dev,VK_NULL_HANDLE,1,&pc,nullptr,&pipes[i]));vkDestroyShaderModule(dev,module,nullptr);
  }
#ifdef ROUTE
  {ifstream f(filesystem::path(SHADER_DIR)/"skin.spv",ios::binary|ios::ate);if(!f)throw runtime_error("找不到 skin shader");vector<u32> words(f.tellg()/4);f.seekg(0);f.read((char*)words.data(),words.size()*4);VkShaderModuleCreateInfo sm{VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO};sm.pCode=words.data();sm.codeSize=words.size()*4;VkShaderModule module;CK(vkCreateShaderModule(dev,&sm,nullptr,&module));VkComputePipelineCreateInfo pc{VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};pc.layout=layout;pc.stage={VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,nullptr,0,VK_SHADER_STAGE_COMPUTE_BIT,module,"main",nullptr};CK(vkCreateComputePipelines(dev,VK_NULL_HANDLE,1,&pc,nullptr,&skinPipe));vkDestroyShaderModule(dev,module,nullptr);}
#endif
  if(stage.b){release(stage);stage={};}
 }
#ifdef ROUTE
 void barAll(){VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER};mb.srcAccessMask=VK_ACCESS_MEMORY_WRITE_BIT;mb.dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT;vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,1,&mb,0,nullptr,0,nullptr);}
 // 蒙皮並重建角色的底層加速結構（錄進目前的指令緩衝；骨架先寫進 bones）
 void skin(){if(skinV.empty())return;Push pc{};pc.w=skinBase;pc.h=skinV.size();barAll();vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,skinPipe);vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,layout,0,1,&ds,0,nullptr);vkCmdPushConstants(cmd,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(pc),&pc);vkCmdDispatch(cmd,(skinV.size()+63)/64,1,1);barAll();
  EXT(CmdBuildAccelerationStructuresKHR);u32 at0=skinBase;for(size_t k=0;k<skinParts.size();k++){int i=skinParts[k];u32 n=parts_n[k];VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR};g.flags=VK_GEOMETRY_OPAQUE_BIT_KHR;g.geometryType=VK_GEOMETRY_TYPE_TRIANGLES_KHR;auto& t=g.geometry.triangles;t.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR;t.vertexFormat=VK_FORMAT_R32G32B32_SFLOAT;t.vertexStride=12;t.maxVertex=n*3-1;t.vertexData.deviceAddress=pos.addr+VkDeviceAddress(at0)*12;t.indexType=VK_INDEX_TYPE_NONE_KHR;
   VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};bi.type=VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR;bi.geometryCount=1;bi.pGeometries=&g;bi.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR;bi.dstAccelerationStructure=blas[i];bi.scratchData.deviceAddress=(skinScratch.addr+k*skinSc+255)&~uint64_t(255);VkAccelerationStructureBuildRangeInfoKHR rg{n,0,0,0};const auto* pr=&rg;CmdBuildAccelerationStructuresKHR(cmd,1,&bi,&pr);at0+=n*3;}barAll();}
 vector<u32> parts_n;   // 各蒙皮件的三角形數
#endif
 void moveInst(const F*f){ // 錄進目前的指令緩衝：改最後 ndyn 個實例的位置，重建頂層
  for(int i=0;i<ndyn;i++){V m[4]={f[i].x,f[i].y,f[i].z,f[i].o};for(int r=0;r<3;r++)for(int c=0;c<4;c++)dynI[i].transform.matrix[r][c]=m[c][r];
#ifdef ROUTE
   dynI[i].mask=dynMask[i];
#endif
  }
  auto bar=[&]{VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER};mb.srcAccessMask=VK_ACCESS_MEMORY_WRITE_BIT;mb.dstAccessMask=VK_ACCESS_MEMORY_READ_BIT|VK_ACCESS_MEMORY_WRITE_BIT;vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,VK_PIPELINE_STAGE_ALL_COMMANDS_BIT,0,1,&mb,0,nullptr,0,nullptr);};
  size_t e=sizeof(dynI[0]);vkCmdUpdateBuffer(cmd,ibuf.b,(ninst-ndyn)*e,ndyn*e,dynI.data());bar();
  VkAccelerationStructureGeometryKHR g{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR};g.flags=VK_GEOMETRY_OPAQUE_BIT_KHR;g.geometryType=VK_GEOMETRY_TYPE_INSTANCES_KHR;auto& v=g.geometry.instances;v.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR;v.data.deviceAddress=ibuf.addr;
  VkAccelerationStructureBuildGeometryInfoKHR bi{VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR};bi.type=VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR;bi.geometryCount=1;bi.pGeometries=&g;bi.flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;bi.dstAccelerationStructure=top;bi.scratchData.deviceAddress=(topScratch.addr+255)&~uint64_t(255);
  EXT(CmdBuildAccelerationStructuresKHR);VkAccelerationStructureBuildRangeInfoKHR rg{ninst,0,0,0};const auto* pr=&rg;CmdBuildAccelerationStructuresKHR(cmd,1,&bi,&pr);bar();}
 void record(int i,Push pc,int rows){
  VkMemoryBarrier mb{VK_STRUCTURE_TYPE_MEMORY_BARRIER};mb.srcAccessMask=VK_ACCESS_SHADER_WRITE_BIT;mb.dstAccessMask=VK_ACCESS_SHADER_READ_BIT|VK_ACCESS_SHADER_WRITE_BIT;vkCmdPipelineBarrier(cmd,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,0,1,&mb,0,nullptr,0,nullptr);
  vkCmdBindPipeline(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,pipes[i]);vkCmdBindDescriptorSets(cmd,VK_PIPELINE_BIND_POINT_COMPUTE,layout,0,1,&ds,0,nullptr);vkCmdPushConstants(cmd,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(pc),&pc);vkCmdDispatch(cmd,(pc.w+7)/8,(rows+7)/8,1);
 }
 void dispatch(int i,Push pc,int rows){begin();record(i,pc,rows);submit();}
 ~GPU(){
  cerr<<"顯存 "<<highwater/1048576<<" MiB、單次提交最長 "<<peakMS<<" ms\n";if(!layout)return;EXT(DestroyAccelerationStructureKHR);
#ifdef ROUTE
  if(skinPipe)vkDestroyPipeline(dev,skinPipe,nullptr);
#endif
  for(auto p:pipes)if(p)vkDestroyPipeline(dev,p,nullptr);vkDestroyPipelineLayout(dev,layout,nullptr);vkDestroyDescriptorPool(dev,dp,nullptr);vkDestroyDescriptorSetLayout(dev,dsl,nullptr);
  DestroyAccelerationStructureKHR(dev,top,nullptr);for(auto b:blas)if(b)DestroyAccelerationStructureKHR(dev,b,nullptr);for(auto b:buffers)release(b);
  vkDestroyCommandPool(dev,pool,nullptr);vkDestroyDevice(dev,nullptr);vkDestroyInstance(ins,nullptr);
 }
};
