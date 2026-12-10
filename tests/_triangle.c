#include "../fe-api/render/fe-render-api.h"
#include <stdio.h>
#include <stdlib.h>

const uint32_t WINDOW_WIDTH = 800;
const uint32_t WINDOW_HEIGHT = 600;

int main()
{
  FeRenderDesc render_desc = {
    .out_fd = stdout,
    .path = "./libfer-backend_debugblank",
  };

  FeWindowDesc window_desc = {
    .viewport = &(FeViewport){WINDOW_WIDTH,WINDOW_HEIGHT},
    .title = "test triangle"
  };

  FeRender render = fe_create_render(&render_desc);
  FeWindow window = fe_create_window(&window_desc);
  fe_render_attach_window(render, window);

	float vertices[] = {
		0.0f, 0.5f,
	 -0.5f,-0.5f,
	  0.5f,-0.5f,
	};

	FeBufferDesc buf_desc = {
		.size  = sizeof(vertices),
		.data  = vertices,
		.usage = FE_VERTEX_BUFFER,
	};
	FeBuffer vbuf = fe_create_buffer(render, &buf_desc);

  FeShaderModuleDesc shader_desc = {
    .code = "<spirv_binary_data>",
    .type = FE_SHADER_CODE_TYPE_SPIRV
  };
  FeShaderModule shader = fe_create_shader_module(render, &shader_desc);

	FePipelineDesc pipeline_desc = {
		.vs = {
      .module = shader,
      .entry = "vertMain"
    },
		.fs = {
      .module = shader,
      .entry = "fragMain"
    }
	};
	FePipeline pipeline = fe_create_pipeline(render, &pipeline_desc);

	while (!fe_window_isclosed(window)) { /* TODO: make window module */
    fe_window_poll_events(window);
		FeCmdEncoder enc = fe_enc_begin(render);
    FeRenderPassColorAttachment clear = {
      .load_op = FER_LOADOP_CLEAR,
			.clear_color = {0.1f, 0.1f, 0.2f, 1.0f},
    };

		FeRenderPassDesc pass = {
      .color_attachments = &clear,
      .color_attachment_count = 1
		};

    FeRenderEncoder render_enc = fe_cmd_begin_render_pass(enc, &pass);

		//fe_pass(cmd, &pass) {
    fe_render_set_viewport(render_enc, &(FeViewport){WINDOW_WIDTH,WINDOW_HEIGHT});
    fe_render_set_scissor(render_enc, &(FeRect2D){0,0,WINDOW_WIDTH,WINDOW_HEIGHT});

    FeDrawDesc draw_desc = {
      .pipeline = pipeline,
      .vertex_buffers = &(FeBufferBinding){vbuf,0},
      .vertex_buffer_count = 1,
      .vertex_count = 3
    };

    fe_render_draw(render_enc, &draw_desc);
    fe_render_end(render_enc);
    fe_enc_end(enc);
    fe_enc_submit(enc);
    fe_surface_present(render);
		//}

		//fe_cmd_end(cmd);
		//fe_submit(render, cmd);
	}

  fe_destroy_pipeline(render, pipeline);
  fe_destroy_shader_module(render, shader);
  fe_destroy_buffer(render, vbuf);
  fe_render_detach_window(render);
  fe_destroy_window(window);
	fe_destroy_render(render);
	return 0;
}

