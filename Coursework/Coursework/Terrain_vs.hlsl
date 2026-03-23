// Terrain_vs.hlsl
cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
};

// Texture sampler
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
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float height : TEXCOORD1;
};

OutputType main(InputType input)
{
    OutputType output;
    float4 pos = input.position;

    //read height from height map
    // Assuming height is stored in the red channel
    float h = heightMap.SampleLevel(sampleType, input.tex, 0).r;

    // Scale height appropriately
    pos.y += h * 40.0f;

    // Matrix calculations
    output.position = mul(pos, worldMatrix);
    output.position = mul(output.position, viewMatrix);
    output.position = mul(output.position, projectionMatrix);

    output.tex = input.tex;
    
    // Normals (will be fixed later)
    output.normal = mul(input.normal, (float3x3) worldMatrix);
    output.normal = normalize(output.normal);
    
    output.height = h;

    return output;
}