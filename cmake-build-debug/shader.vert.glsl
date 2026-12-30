#version 450

layout(location = 0) in vec3 inPosition;
layout(location = 1) in vec3 inColor;
layout(location = 2) in vec2 inTexCoord;
layout(location = 3) in vec3 inNormal;

layout(location = 0) out vec3 outColor;
layout(location = 1) out vec2 fragTexCoord;

layout(set = 0, binding = 0) uniform MVP{
    mat4 model;
    mat4 view;
    mat4 projection;
}mvp;

layout(set = 0, binding = 1) uniform Shading{
    bool enable;
    vec4 ambientLightColor;
    vec3 lightPosition;
    vec4 lightColor;
}shading;

void main() {

    mat4 transform = mvp.projection * mvp.view * mvp.model;
    gl_Position = transform * vec4(inPosition, 1.0);

    if(shading.enable == true){
        vec3 directionalLightDirection = (vec4(shading.lightPosition, 1.0f) - (vec4(inPosition, 1.0f) * mvp.model)).xyz;

        float attenuation = 1.0f / dot(directionalLightDirection, directionalLightDirection);
        vec3 lightColor = shading.lightColor.xyz * shading.lightColor.w * attenuation;
        vec3 ambientLight = shading.ambientLightColor.xyz * shading.ambientLightColor.w;
        vec3 diffuseLight = lightColor * max(dot(normalize(inNormal * mat3(mvp.model)), normalize(directionalLightDirection)), 0.0f);

        outColor = inColor * (diffuseLight + ambientLight);
    }
    else{
        outColor = inColor;
    }
    fragTexCoord = inTexCoord;
}