--VERTEX--
#version 460
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 texcoord;

void main()
{
  texcoord = aTexCoord;
  gl_Position = projection * view * model * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

uniform sampler2D diffuse;

in vec2 texcoord;
out vec4 fragColor;

void main()
{
  fragColor = texture(diffuse, texcoord);
}
