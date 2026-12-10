--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 projection;
uniform vec3 offset;
uniform vec4 color;

out vec2 texCoords
out vec4 particleColor;

void main()
{
  float scale = 10.0f;
  texCoords = aTexCoord;
  particleColor = color;
  gl_Position = projection * vec4((aPos * scale) + offset, 1.0f);
}

--FRAGMENT--
#version 460

in vec2 texCoords;
in vec4 particleColor;

uniform sampler2D sprite;

out vec4 fragColor;

void main()
{
  fragColor = texture(sprite, texCoords) * particleColor;
}
