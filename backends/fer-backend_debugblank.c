//#include "../fe-api/render/rhi.c"
#include "../fe-api/render/rhi.h"
#include <sys/types.h>


FeRenderAPI fe_renderapi_version_debugblank(void)
{
  FeRenderAPI ferapi = { 0 };
  strcpy(ferapi.api_name, "DebugBlank");
  strcpy(ferapi.desc, "DebugBlank v0.0.0 test description");
  ferapi.version = FE_MAKE_VERSION(0, 1, 0);

  return ferapi;
}

static inline void
fe_cmd_create_buffer(FeRenderImpl *nctx, FeCmd *c)
{
  FeBuffer h = c->create_buffer.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;
  const FeBufferDesc *desc = &c->create_buffer.desc;
  obj->buffer.native.data = malloc(desc->size);

  memcpy(obj->buffer.native.data, desc->data, desc->size);

  __FEDL_LOG(nctx->logfd, "create buffer handle=%zu size=%zu usage=%u\n", c->create_buffer.h, c->create_buffer.desc.size,
      c->create_buffer.desc.usage)
}

static inline void
fe_cmd_destroy_buffer(FeRenderImpl *nctx, FeCmd *c)
{
  FeBuffer h = c->create_buffer.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;
  free(obj->buffer.native.data);

  __FEDL_LOG(nctx->logfd, "destroy buffer handle=%zu\n", c->destroy_buffer.h)
}

static inline void
fe_cmd_create_shader_module(FeRenderImpl *nctx, FeCmd *c)
{
  FeShaderModule h = c->create_shader_module.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;
  const FeShaderModuleDesc *desc = &c->create_shader_module.desc;

  char _type[99];
  char *__type=_type;
  switch (desc->type) {
    case FE_SHADER_CODE_TYPE_SPIRV:
      __type="FE_SHADER_CODE_TYPE_SPIRV";break;
    case FE_SHADER_CODE_TYPE_GLSL:
      __type="FE_SHADER_CODE_TYPE_GLSL";break;
    default:
      __type="???";
  }

  __FEDL_LOG(nctx->logfd, "create shader module handle=%zu code_size=%d type=%s code_p=%p\ncode=%s\n",
      c->create_shader_module.h,
      desc->code_size,
      __type,
      (void*)desc->code,
      (char*)desc->code)
}

static inline void
fe_cmd_destroy_shader_module(FeRenderImpl *nctx, FeCmd *c)
{
  FeShaderModule h = c->destroy_shader_module.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;

  char _type[99];
  char *__type=_type;
  switch (obj->shader_module.type) {
    case FE_SHADER_CODE_TYPE_SPIRV:
      __type="FE_SHADER_CODE_TYPE_SPIRV";break;
    case FE_SHADER_CODE_TYPE_GLSL:
      __type="FE_SHADER_CODE_TYPE_GLSL";break;
    default:
      __type="???";
  }

  __FEDL_LOG(nctx->logfd, "destroy shader module handle=%zu code_size=%d type=%s code_p=%p\n",//code=%s\n",
      c->destroy_shader_module.h,
      obj->shader_module.code_size,
      __type,
      (void*)obj->shader_module.code)
      //(char*)obj->shader_module.code)
}

static inline void
fe_cmd_create_pipeline(FeRenderImpl *nctx, FeCmd *c)
{
  FePipeline h = c->create_pipeline.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;
  const FePipelineDesc *desc = &c->create_pipeline.desc;

  __FEDL_LOG(nctx->logfd, "create pipeline handle=%zu vs_entry=%s fs_entry=%s vs_module=%zu fs_module=%zu\n",
      c->create_pipeline.h,
      obj->pipeline.vertex_entry,
      obj->pipeline.fragment_entry,
      obj->pipeline.vertex_shader,
      obj->pipeline.fragment_shader
  )
}

static inline void
fe_cmd_destroy_pipeline(FeRenderImpl *nctx, FeCmd *c)
{
  FeShaderModule h = c->destroy_pipeline.h;
  uint32_t ind = fe_object_index(h);

  NullObject *b = &nctx->info->objects[ind];
  FeRenderObject *obj = b->object;

  __FEDL_LOG(nctx->logfd, "destroy pipeline handle=%zu vs_entry=%s fs_entry=%s vs_module=%zu fs_module=%zu\n",//code=%s\n",
      c->destroy_pipeline.h,
      obj->pipeline.vertex_entry,
      obj->pipeline.fragment_entry,
      obj->pipeline.vertex_shader,
      obj->pipeline.fragment_shader
  )
}

void fe_execute_debugblank(FeRender ctx, FeCmd *c)
{
  FeRenderImpl *nctx = FE_GET_RENDER_IMPL(ctx);

  switch (c->type) {
case FE_CMD_CREATE_BUFFER:
{
  fe_cmd_create_buffer(nctx, c);
  break;
}

case FE_CMD_BIND_VERTEX_BUFFER:
{
  __FEDL_LOG(nctx->logfd, "bind buffer handle=%zu\n", c->bind_vertex_buffer.h)
  break;
}

case FE_CMD_DESTROY_BUFFER:
{
  fe_cmd_destroy_buffer(nctx, c);
  break;
}

case FE_CMD_CREATE_SHADER_MODULE:
{
  fe_cmd_create_shader_module(nctx, c);
  break;
}

case FE_CMD_DESTROY_SHADER_MODULE:
{
  fe_cmd_destroy_shader_module(nctx, c);
  break;
}

case FE_CMD_CREATE_PIPELINE:
{
  fe_cmd_create_pipeline(nctx, c);
  break;
}

case FE_CMD_DESTROY_PIPELINE:
{
  fe_cmd_destroy_pipeline(nctx, c);
  break;
}
  }
}

void fe_submit_debugblank(FeRender ctx, FeCmdBuffer *cmd)
{
  for (uint32_t i=0; i<cmd->count; ++i) {
    FeCmd *c = &cmd->data[i];
    fe_execute_debugblank(ctx, c);
  }
}
