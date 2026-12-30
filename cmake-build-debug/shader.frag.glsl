#version 450

#extension GL_EXT_nonuniform_qualifier : require

layout(location = 0) out vec4 outColor;

layout(location = 0) in vec3 inColor;
layout(location = 1) in vec2 fragTexCoord;

layout(set = 0, binding = 3) uniform bindlessTexturesIndex{
    uint index;
}i;
layout(set = 1, binding = 1) uniform sampler2D texSampler[];

void main(){
    outColor = texture(texSampler[nonuniformEXT(i.index)], fragTexCoord ) * vec4(inColor,1.0f);
}