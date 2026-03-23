// HorizontalBlur_ps.hlsl

Texture2D shaderTexture : register(t0);
SamplerState SampleType : register(s0);

cbuffer ScreenSizeBuffer : register(b0)
{
    float screenWidth;
    float blurStrength;
    float2 padding;
};

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float weight[5]; // Gaussian weights
    float4 color;

    // Initialize Gaussian weights
    weight[0] = 0.4062; 
    weight[1] = 0.2442; 
    weight[2] = 0.0545; 

    // center pixel color * weight
    color = shaderTexture.Sample(SampleType, input.tex) * weight[0];

    // calculate texel size
    //float texelSize = 1.0f / screenWidth;
    float texelSize = (1.0f / screenWidth) * blurStrength;

    // sample and accumulate colors from neighboring pixels
    for (int i = 1; i < 3; i++)
    {
        // sample left pixels
        color += shaderTexture.Sample(SampleType, input.tex + float2(texelSize * -i, 0.0f)) * weight[i];
        
        // sample right pixels
        color += shaderTexture.Sample(SampleType, input.tex + float2(texelSize * i, 0.0f)) * weight[i];
    }

    
    color.a = 1.0f;

    return color;
}