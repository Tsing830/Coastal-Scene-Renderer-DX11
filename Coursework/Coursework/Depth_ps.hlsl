struct InputType
{
    float4 position : SV_POSITION;
    float4 depthPosition : TEXCOORD0;
};

float4 main(InputType input) : SV_TARGET
{
    float depthValue;

    // Calculate depth value z/w
    depthValue = input.depthPosition.z / input.depthPosition.w;

    // Map depth from [-1,1] to [0,1]
    return float4(depthValue, depthValue, depthValue, 1.0f);
}