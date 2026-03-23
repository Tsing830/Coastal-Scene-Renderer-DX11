// Terrain_ps.hlsl

Texture2D rockTexture : register(t0); // rock texture
Texture2D grassTexture : register(t1); // grass texture
Texture2D sandTexture : register(t2); // sand texture
SamplerState sampleType : register(s0);

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float height : TEXCOORD1;
};

float4 main(InputType input) : SV_TARGET
{
    //Tiling the textures
    float2 tileUV = input.tex * 8.0f;
    
    // Sample the textures
    float4 rock = rockTexture.Sample(sampleType, tileUV);
    float4 grass = grassTexture.Sample(sampleType, tileUV);
    float4 sand = sandTexture.Sample(sampleType, tileUV);

    float4 finalColor;

    // Blend based on height
    if (input.height < 0.2f)
    {
        
        finalColor = sand;
    }
    
    else if (input.height < 0.3f)
    {
        
        float blend = (input.height - 0.2f) * 10.0f;
        finalColor = lerp(sand, rock, blend);
    }

    else if (input.height < 0.55f)
    {
        finalColor = rock;
    }

    else if (input.height < 0.65f)
    {
        float blend = (input.height - 0.55f) * 10.0f;
        finalColor = lerp(rock, grass, blend);
    }

    else
    {
        finalColor = grass;
    }

    return finalColor;
}