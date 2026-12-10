#ifndef __FE_RENDER_API
#define __FE_RENDER_API

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "../../dl-loader/dl-loader.h"
#include "../engine.h"

#define FE_INVALID_BUFFER 0x00
#define FE_INVALID_SHADER_MODULE 0x00
#define FE_INVALID_INDEX (unsigned long)-1
#define FE_STALE_BUFFER 0x03
#define FE_DEAD_BUFFER 0x04
#define FE_OK 0x00

/*typedef struct FeContext {
	void *logfd;
} FeContext;*/

typedef uint64_t FeBuffer;
typedef uint64_t FeCmdEncoder;
typedef uint64_t FePipeline;
typedef uint64_t FeRenderEncoder;

#define FER_API_MAJOR 0
#define FER_API_MINOR 1
#define FER_API_PATCH 0

typedef struct {
	void *out_fd;
  char path[256];
} FeRenderDesc;

typedef struct {
  char desc[100];
  char api_name[15];
  FeVersion version;
} FeRenderAPI;


//int fe_render_api(char *path, void *outfd);
FeRenderAPI (*fe_renderapi_version)(void);

typedef uint64_t FeWindow;

/*
 * @brief creates context
 * @return context
 * @see fe_shutdown
 */

typedef uint64_t FeRender;
FeRender fe_create_render(FeRenderDesc *desc);
void *fe_get_render_logfd(FeRender render);

/**
 * @brief destroys context
 * @see fe_init
 */
void       fe_destroy_render(FeRender);

typedef enum {
  FE_VERTEX_BUFFER,
  FE_STORAGE_BUFFER,
} FeBufferUsage;

typedef enum {
  FE_TYPE_BUFFER,
  FE_TYPE_SHADER_MODULE
} FeRenderObjectType;

typedef struct {
	size_t size;
	const void *data;
	FeBufferUsage usage;
} FeBufferDesc;

/* create tier */
FeBuffer fe_create_buffer(FeRender, const FeBufferDesc *);
void fe_destroy_buffer(FeRender, FeBuffer);

typedef enum {
  FE_SHADER_CODE_TYPE_GLSL,
  FE_SHADER_CODE_TYPE_SPIRV,
} FeShaderCodeType;
typedef uint64_t FeShaderModule;

typedef struct {
  FeShaderModule module;
  char entry[32];
} FeShaderStageDesc;

typedef struct {
	void *code;
  uint32_t code_size;
  FeShaderCodeType type;
} FeShaderModuleDesc;
FeShaderModule fe_create_shader_module(FeRender, const FeShaderModuleDesc *);
void fe_destroy_shader_module(FeRender, FeShaderModule);

typedef struct {
	FeShaderStageDesc vs,fs;
} FePipelineDesc;

FePipeline fe_create_pipeline(FeRender, const FePipelineDesc *);
void fe_destroy_pipeline(FeRender, FePipeline);

typedef enum {
	FE_CMD_BEGIN_PASS,
	FE_CMD_END_PASS,
	FE_CMD_BIND_PIPELINE,

  FE_CMD_CREATE_PIPELINE,
  FE_CMD_DESTROY_PIPELINE,
  FE_CMD_CREATE_SHADER_MODULE,
  FE_CMD_DESTROY_SHADER_MODULE,
  FE_CMD_CREATE_BUFFER,
  FE_CMD_DESTROY_BUFFER,

	FE_CMD_BIND_VERTEX_BUFFER,
	FE_CMD_DRAW,

} FeCmdType;

typedef struct {
	float clear_color[4];
} FePassDesc;

typedef struct {
	FeCmdType type;
	union {
    struct {
      FeBuffer h;
      FeBufferDesc desc;
    } create_buffer;

    struct {
      FeBuffer h;
    } destroy_buffer;

    struct {
      FeShaderModule h;
      FeShaderModuleDesc desc;
    } create_shader_module;

    struct {
      FeShaderModule h;
    } destroy_shader_module;

    struct {
      FePipeline h;
      FePipelineDesc desc;
    } create_pipeline;

    struct {
      FePipeline h;
    } destroy_pipeline;

    struct {
      FeBuffer h;
    } bind_vertex_buffer;

    struct {
      uint32_t vertex_count;
    } draw;
	};
} FeCmd;

/* TODO: move it to Impl */
typedef struct {
	FeCmd *data;
  FeRender render;
	uint32_t count;
	uint32_t capacity;
} FeCmdBuffer;

typedef enum {
  FER_LOADOP_CLEAR
} FeRenderPassColorAttachmentLoadOp;

typedef struct {
  FeRenderPassColorAttachmentLoadOp load_op;
  float clear_color[4];
} FeRenderPassColorAttachment;

typedef struct {
  FeRenderPassColorAttachment *color_attachments;
  uint64_t color_attachment_count;
} FeRenderPassDesc;

typedef struct {
  uint64_t width,height;
} FeViewport;

typedef struct {
  uint64_t x,y,width,height;
} FeRect2D;

/* TODO: create window module */
typedef struct {
  FeViewport viewport;
  char title[80];
} FeWindowDesc;

FeWindow fe_create_window(FeWindowDesc *desc);
void fe_destroy_window(FeWindow window);
void fe_render_attach_window(FeRender render, FeWindow window);
void fe_render_detach_window(FeRender render);
void fe_window_poll_events(FeWindow window);

typedef struct {
  FeBuffer buffer;
  uint64_t offset;
} FeBufferBinding;

typedef struct {
  FePipeline pipeline;
  FeBufferBinding *vertex_buffers;
  uint64_t vertex_buffer_count,vertex_count;
} FeDrawDesc;

FeCmdEncoder fe_enc_begin(FeRender);
FeCmdBuffer *fe_cmd_begin(FeRender);
void fe_enc_submit(FeCmdEncoder);
void fe_render_set_viewport(FeRenderEncoder, FeViewport*);
void fe_render_set_scissor(FeRenderEncoder, FeRect2D*);
void fe_render_draw(FeRenderEncoder, FeDrawDesc*);
void fe_render_end(FeRenderEncoder);
void fe_surface_present(FeRender);

/* window tier TODO: make window module */
/**
 * @brief is window closed
 * @return 1 if window was closed and 0 if it wasn't
 */
int fe_window_isclosed(FeWindow);

FeRenderEncoder fe_cmd_begin_render_pass(FeCmdEncoder, FeRenderPassDesc*);
void         fe_enc_end(FeCmdEncoder);

/**
 * @brief sumbits @ref FeCmdBuffer to backend
 * submits command buffer to backend
 */
void         (*fe_submit)(FeRender, FeCmdBuffer *);
void         (*fe_execute)(FeRender, FeCmd *);

/* DSL */
#define fe_pass(cmd, desc) \
	for (int _fe_pass__i = (fe_begin_pass(cmd, desc), 0); !_fe_pass__i; fe_end_pass(cmd), _fe_pass__i++)

#endif // __FE_RENDER_API
