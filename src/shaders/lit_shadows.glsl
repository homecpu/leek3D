--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexcoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 norm;

uniform mat4 lightSpace;

out vec3 fragPos;
out vec4 fragPosLS;
out vec3 fragNorm;
out vec2 texcoord;

void main()
{
  texcoord = aTexcoord;
  fragPos = vec3(model * vec4(aPos, 1.0f));
  fragPosLS = lightSpace * vec4(fragPos, 1.0f);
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

struct DirectionalLight
{
  vec3 direction;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
};

struct PointLight
{
  vec3 position;
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float constant;
  float linear;
  float quadratic;
};

uniform Material material;
uniform DirectionalLight dLight;
// uniform PointLight pLight;
uniform vec3 camPos;

in vec2 texcoord;
in vec3 fragPos;
in vec3 fragNorm;
in vec4 fragPosLS;
out vec4 fragColor;

void DirLighting(DirectionalLight dirLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular);
void PointLighting(PointLight pLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular);

void main()
{
  vec3 base = vec3(texture(material.diffuse1, texcoord));
  vec3 specMap = vec3(texture(material.specular1, texcoord));
  
  vec3 viewDir = normalize(camPos - fragPos);
  vec3 n = normalize(fragNorm);
  vec3 ambient = vec3(0.0f);
  vec3 diffuse = vec3(0.0f);
  vec3 specular = vec3(0.0f);

  DirLighting(dLight, n, viewDir, ambient, diffuse, specular);
  // PointLighting(pLight, n, viewDir, ambient, diffuse, specular);

  ambient = clamp(ambient, vec3(0.0f), vec3(1.0f));
  diffuse = clamp(diffuse, vec3(0.0f), vec3(1.0f));
  specular = clamp(specular, vec3(0.0f), vec3(1.0f));

  ambient = ambient * base;
  diffuse = diffuse * base;
  specular = specular * specMap;

  vec3 color = ambient + diffuse + specular;
  fragColor = vec4(color, 1.0f);
}

void DirLighting(DirectionalLight dirLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular)
{
  // AMBIENT.
  ambient += dirLight.ambient;

  // DIFFUSE.
  float diff = max(0.0f, dot(n, -dirLight.direction));
  diffuse += diff * dirLight.diffuse;

  // SPECULAR.
  vec3 r = reflect(dirLight.direction, n);
  float spec = pow(max(0.0f, dot(viewDir, r)), 64);
  specular += spec * dirLight.specular;
}

void PointLighting(PointLight pLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular)
{
  // AMBIENT.
  ambient += pLight.ambient;

  // ATTENUATION.
  float d = length(pLight.position - fragPos);
  float attenuation = 1 / (pLight.constant + (pLight.linear * d) + (pLight.quadratic * d * d));

  // DIFFUSE.
  vec3 lightDir = normalize(pLight.position - fragPos);
  float diff = max(0.0f, dot(n, lightDir));
  diffuse += diff * attenuation * pLight.diffuse;

  // SPECULAR.
  vec3 r = reflect(-lightDir, n);
  float spec = pow(max(0.0f, dot(viewDir, r)), 64);
  specular += spec * attenuation * pLight.specular;
}

float Shadow(vec4 fragPos)
{
  
}
