--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
  gl_Position = projection * view * model * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

out vec4 color;

void main()
{
  // Buffers disabled. No need for fragment shader.
  color = vec4(1.0f);
}
