// Water_ps.hlsl

Texture2D shadowMap : register(t1); 
SamplerState shadowSampler : register(s1); 

cbuffer LightBuffer : register(b0)
{
    float4 ambientColor;
    float4 diffuseColor;
    float3 lightDirection;
    float padding; // Padding to ensure 16-byte alignment
}

cbuffer PointLightBuffer : register(b2)
{
    float4 pointDiffuseColor; 
    float4 pointPosition; 
    float pointRange; 
    float3 pointPadding; 
}

struct InputType
{
    float4 position : SV_POSITION;
    float2 tex : TEXCOORD0;
    float3 normal : NORMAL;
    float4 lightViewPos : TEXCOORD1;
    float3 worldPos : TEXCOORD3;
};

float4 main(InputType input) : SV_TARGET
{
    float4 textureColor;
    float3 lightDir;
    float lightIntensity;
    float4 color;
    float shadowValue = 1.0f;

    float4 baseColor = float4(0.0f, 0.5f, 0.8f, 1.0f);

    // caculate shadow map
    lightDir = -lightDirection;
    lightIntensity = saturate(dot(input.normal, lightDir));

    // calculate shadow factor

    // projected texture coordinates
    float2 projectTexCoord;
    projectTexCoord.x = input.lightViewPos.x / input.lightViewPos.w / 2.0f + 0.5f;
    projectTexCoord.y = -input.lightViewPos.y / input.lightViewPos.w / 2.0f + 0.5f;

    // check if within shadow map bounds
    if ((saturate(projectTexCoord.x) == projectTexCoord.x) && (saturate(projectTexCoord.y) == projectTexCoord.y))
    {
        // read depth from shadow map
        float depthValue = shadowMap.Sample(shadowSampler, projectTexCoord).r;
        
        // get depth from light's perspective
        float lightDepthValue = input.lightViewPos.z / input.lightViewPos.w;
        
        // bias to reduce shadow acne
        lightDepthValue = lightDepthValue - 0.001f;

        // compare depths
        if (lightDepthValue > depthValue)
        {
            shadowValue = 0.5f; // in shadow
        }
    }

    // mix sun lighting
    // ambient + (diffuse * intensity * shadow)
    color = saturate(ambientColor + (diffuseColor * lightIntensity * shadowValue));
    
    // calculate point light
    float4 pointColor = float4(0.0f, 0.0f, 0.0f, 0.0f);
    
    // calculate vector from pixel to point light
    float3 pointLightDir = pointPosition.xyz - input.worldPos;
    
    // calculate distance
    float distance = length(pointLightDir);
    
    // check if within range
    if (distance < pointRange)
    {
        // normalize the vector
        pointLightDir = normalize(pointLightDir);

        // calculate point light intensity
        float pointIntensity = saturate(dot(input.normal, pointLightDir));
        
        // calculate attenuation
        float attenuation = 1.0f - (distance / pointRange);
        
        // combine point light color
        pointColor = pointDiffuseColor * pointIntensity * attenuation;
    }

    // add point light to sun light
    color = saturate(color + pointColor);

    // Apply base color to the final color
    color = color * baseColor;

    return color;
}