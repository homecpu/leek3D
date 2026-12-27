--VERTEX--
#version 460

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNorm;
layout (location = 2) in vec2 aTexcoord;

layout (std140, binding = 0) uniform CamMatrices
{
  mat4 view;
  mat4 projection;
  mat3 lightSpace;
};

uniform mat4 model;
uniform mat3 norm;
// uniform mat4 view;
// uniform mat4 projection;
// uniform mat4 lightSpace;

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
  sampler2D shadow;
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

layout (std140, binding = 1) uniform Actors
{
  vec3 camPos;
  DirectionalLight dLight;
};

uniform Material material;
// uniform DirectionalLight dLight;
// uniform PointLight pLight;
// uniform vec3 camPos;

in vec2 texcoord;
in vec3 fragPos;
in vec3 fragNorm;
in vec4 fragPosLS;
out vec4 fragColor;

void DirLighting(DirectionalLight dirLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular);
void PointLighting(PointLight pLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular);
float Shadow(vec4 fragPos, vec3 n, vec3 lightDir);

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
  specular = specular * specMap.r;

  // SHADOW.
  vec3 lightDir = normalize(-dLight.direction);
  float shadow = Shadow(fragPosLS, n, lightDir);

  vec3 color = (ambient + (1 - shadow)) * (diffuse + specular);
  color = clamp(color, vec3(0.0f), vec3(1.0f));
  fragColor = vec4(color, 1.0f);
  // fragColor = vec4(shadow);
}

void DirLighting(DirectionalLight dirLight, vec3 n, vec3 viewDir, inout vec3 ambient, inout vec3 diffuse, inout vec3 specular)
{
  vec3 lightDir = normalize(-dirLight.direction);
  // AMBIENT.
  ambient += dirLight.ambient;

  // DIFFUSE.
  float diff = max(0.0f, dot(n, lightDir));
  diffuse += diff * dirLight.diffuse;

  // SPECULAR.
  vec3 r = reflect(-lightDir, n);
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

float Shadow(vec4 fragPos, vec3 n, vec3 lightDir)
{
  // Perspective division since value was not passed via gl_Position.
  vec3 projCoords = fragPos.xyz / fragPos.w;
  projCoords = (projCoords * 0.5f) + 0.5f; // range [0, 1];

  // float closestDepth = texture(shadowMap, projCoords.xy).r;
  float closestDepth = texture(material.shadow, projCoords.xy).r;
  float currentDepth = projCoords.z;
  float bias = max(0.005f, 0.05f * (1.0f - dot(n, lightDir)));

  if(currentDepth - bias > closestDepth)
    return 1.0f;
  else
    return 0.0f;
}
