#version 460 core

layout(push_constant) uniform MousePickingPushConstant
{
    mat4 Model;
    uint Identifier;
    uint PickingUniformBufferIndex;
} PushConstant;

layout (location = 0) out uint identifier;

void main()
{
    identifier = PushConstant.Identifier;
}