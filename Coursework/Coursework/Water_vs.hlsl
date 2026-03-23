cbuffer MatrixBuffer : register(b0)
{
    matrix worldMatrix;
    matrix viewMatrix;
    matrix projectionMatrix;
    matrix lightViewMatrix;
    matrix lightProjectionMatrix;
};

cbuffer Timebuffer : register(b1)
{
    float time;
    float waveHeight;
    float waveFreq;
    float waveSpeed;
};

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
    float4 lightViewPos : TEXCOORD1;
    float3 worldPos : TEXCOORD3;
};

OutputType main(InputType input)
{
    OutputType output;
	
	// copy original position
    float4 pos = input.position;
	
	// setting wave parameters
	// Wave 1: Uses parameters passed from C++ (Timebuffer)
	// Variables: waveHeight, waveFreq, waveSpeed
	
	// Wave 2: Small detail (Derived from main wave to sync with UI)
    float height2 = waveHeight * 0.5f;
    float freq2 = waveFreq * 2.0f;
    float speed2 = waveSpeed * 1.3f;
	
	// apply wave effect
	// Main wave on X axis
    pos.y = sin(pos.x * waveFreq + time * waveSpeed) * waveHeight;
	// Second wave on Z axis for complexity
    pos.y += sin(pos.z * freq2 + time * speed2) * height2;
	
    input.position = pos;
	
	// calculate normal
	// We need to calculate the slope for both X and Z to make lighting correct
	
	// Slope for the big wave (X axis)
    float slopeX = cos(pos.x * waveFreq + time * waveSpeed) * waveFreq * waveHeight;
	
	// Slope for the small wave (Z axis)
    float slopeZ = cos(pos.z * freq2 + time * speed2) * freq2 * height2;
	
	// combine slopes to form the new normal vector
	// formula: (-df/dx, 1, -df/dz)
    float3 newNormal = float3(-slopeX, 1.0f, -slopeZ);
	
	// normalize the normal
    input.normal = normalize(newNormal);
	
	// calculate world position
    float4 worldPos = mul(input.position, worldMatrix);
	// pass world position to pixel shader
    output.worldPos = worldPos.xyz;
	
	// calculate cemaera space position
    output.position = mul(worldPos, viewMatrix);
    output.position = mul(output.position, projectionMatrix);
	// calculate light space position
    output.lightViewPos = mul(worldPos, lightViewMatrix);
    output.lightViewPos = mul(output.lightViewPos, lightProjectionMatrix);

	
    output.tex = input.tex;
    output.normal = mul(input.normal, (float3x3) worldMatrix);
    output.normal = normalize(output.normal);
	
    return output;
	
}