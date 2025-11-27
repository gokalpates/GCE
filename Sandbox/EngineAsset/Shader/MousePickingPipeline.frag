#version 460 core

layout(push_constant) uniform MousePickingPushConstant
{
    mat4 Model;
    uint Identifier;
    uint PickingUniformBufferIndex;
    uint PickingResultStorageBufferIndex;
} PushConstant;

layout (set = 0, binding = 0) buffer BindlessPickingResultBuffer
{
    uint SelectedIdentifier;
} BindlessStorageBuffers[];


void main()
{
atomicExchange(BindlessStorageBuffers[PushConstant.PickingResultStorageBufferIndex].SelectedIdentifier, 31);
}