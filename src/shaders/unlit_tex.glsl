--VERTEX--
#version 460
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexcoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec2 texcoord;

void main()
{
  texcoord = aTexcoord;
  gl_Position = projection * view * model * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

struct Material{
  sampler2D diffuse1;
  sampler2D specular1;
};

uniform Material material;

in vec2 texcoord;
out vec4 fragColor;

void main()
{
  fragColor = texture(material.diffuse1, texcoord);
}
