--VERTEX--
#version 460
layout (location = 0) in vec3 aPos;

uniform mat4 view;
uniform mat4 projection;

out vec3 texcoords;

void main()
{
  texcoords = aPos;
  gl_Position = projection * view * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

uniform samplerCube skybox;

in vec3 texcoords;
out vec4 fragColor;

void main()
{
  fragColor = texture(skybox, texcoords);
}
