#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../fe-api/render/fe-render-api.h"

int main() {
  FeRenderDesc render_desc = {
    .path = "./libfer-backend_debugblank",
    .out_fd = stdout
  };

  FeRender render = fe_create_render(&render_desc);
  FeRenderAPI ferapi = fe_renderapi_version();

  char *shader_code = R"GLSL(#version 330 core
layout(location=0) in vec3 aPos;
void main()
{
  gl_Position = vec4(aPos, 1.0);
}
)GLSL";

  FeShaderModuleDesc shader_desc = {
    .code = shader_code,
    .code_size = strlen(shader_code),
    .type = FE_SHADER_CODE_TYPE_GLSL
  };
  FeShaderModule shader = fe_create_shader_module(render, &shader_desc);

  fe_destroy_shader_module(render, shader);
  fe_destroy_render(render);
  return 0;
}
