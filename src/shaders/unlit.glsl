--VERTEX--
#version 460
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexcoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
  gl_Position = projection * view * model * vec4(aPos, 1.0f);
  // gl_Position = vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

out vec4 fragColor;

void main()
{
  fragColor = vec4(0.64f, 0.35f, 0.56f, 1.0f);
}
