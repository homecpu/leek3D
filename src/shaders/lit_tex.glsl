--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexcoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 norm;

out vec3 fragPos;
out vec3 fragNorm;
out vec2 texcoord;

void main()
{
  texcoord = aTexcoord;
  fragPos = model * vec4(aPos, 1.0f);
  fragNorm = norm * aNorm;
  gl_Position = projection * view * model * vec4(aPos, 1.0f);
}

--FRAGMENT--
#version 460

struct Material
{        
  sampler2D diffuse1;
  sampler2D specular1;
};

struct Light
{
  vec3 position;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant = 1.0f;
  float linear = 0.09f;
  float quadratic 0.032f;
};

uniform Material material;
uniform Light light;
uniform vec3 camPos;

in vec2 texcoord;
in vec3 fragPos;
out vec4 fragColor;

void main()
{
  vec3 base = vec3(texture(material.diffuse1, texcoord));
  vec3 specMap = vec3(texture(material.specular1, texcoord));
  
  // AMBIENT.
  vec3 ambient = light.ambient;

  // ATTENUATION.
  float distance = length(light.position - fragPos);
  float attenuation = 1 / (constant + (light.linear * distance) + (light.quadratic * distance * distance));

  // DIFFUSE.
  vec3 n = normalize(fragNorm);
  vec3 lightDir = normalize(light.position - fragPos);
  float diff = max(0.0f, dot(n, lightDir));
  diff *= attenuation;
  vec3 diffuse = diff * base * light.diffuse;

  // SPECULAR.
  vec3 viewDir = normalize(camPos - fragPos);
  vec3 r = reflect(-lightDir, n);
  float spec = pow(max(0.0f, dot(viewDir, r)), 64);
  spec *= attenuation;
  vec3 specular = spec * specMap * light.specular;

  vec3 color = ambient + diffuse + specular;
  fragColor = vec4(color, 1.0f);
}
