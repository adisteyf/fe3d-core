#ifndef __FE_RENDER_RHI
#define __FE_RENDER_RHI
#include <stdint.h>
#include <stdlib.h>
#include "fe-render-api.h"
#define FE_GET_RENDER_IMPL(r) ((FeRenderImpl *)(r))

typedef struct {
  FeRenderObjectType type;
  union {
    struct {
      uint32_t size;
      FeBufferUsage usage;

      struct {
        void *data;
      } native;
    } buffer;

    struct {
      void *code;
      uint32_t code_size;
      FeShaderCodeType type;
    } shader_module;

    struct {
      FeShaderModule vertex_shader;
      char vertex_entry[32];
      FeShaderModule fragment_shader;
      char fragment_entry[32];
    } pipeline;
  };
} FeRenderObject;

typedef struct {
  /* FeContext */
  void *logfd;

  /* API */
  FeObjectsInfo *info;
  FeBackend backend;
  FeCmdBuffer *cmds;
  ulong framebuffer_count;
  ulong frame;
} FeRenderImpl;

#endif // __FE_RENDER_RHI
