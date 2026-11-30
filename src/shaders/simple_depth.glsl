--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 lightSpace;

void main()
{
  gl_Position = lightSpace * model * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

void main()
{
  // Buffers disabled. No need for fragment shader.
}
