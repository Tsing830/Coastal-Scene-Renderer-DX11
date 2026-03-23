cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};
Texture2D heightMap : register(t0);
SamplerState sampleType : register(s0);

struct InputType
{
    float4 position : POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
};

struct OutputType
{
    float4 position : SV_POSITION;
    float4 depthPosition : TEXCOORD0; // depth position
};

OutputType main(InputType input)
{
    OutputType output;
    float4 pos = input.position;

    // read height from height map
    float h = heightMap.SampleLevel(sampleType, input.tex, 0).r;
    pos.y += h * 40.0f; //same as Terrain_vs.hlsl

    // matrix calculations
    output.position = mul(pos, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);

    // store depth position
    output.depthPosition = output.position;

    return output;
}