#pragma once
#include "DXF.h"

using namespace std;
using namespace DirectX;


class WaterShader : public BaseShader
{
public:
	// Constructor and Destructor
	WaterShader(ID3D11Device* device, HWND hwnd);
	~WaterShader();

	// Set shader parameters
	void setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& world, const XMMATRIX& view, const XMMATRIX& projection, float time, Light* light, Light* pointLight, float pointRange, float waveHeight, float waveFreq, float waveSpeed, ID3D11ShaderResourceView* shadowMap, const XMMATRIX& lightView, const XMMATRIX& lightProjection);

private:
	// Initialize the shader
	void initShader(const wchar_t* vs, const wchar_t* ps);
	ID3D11Buffer* matrixBuffer;
	ID3D11Buffer* timeBuffer;
	ID3D11Buffer* lightBuffer;
	ID3D11Buffer* pointLightBuffer;
	ID3D11SamplerState* sampleStateShadow;

	struct TimeBufferType
	{
		float time;
		float waveHeight; 
		float waveFreq;   
		float waveSpeed;  
	};

	struct LightBufferType
	{
		XMFLOAT4 ambient;
		XMFLOAT4 diffuse;
		XMFLOAT3 direction;
		float padding; // Padding to ensure 16-byte alignment

	};
	struct MatrixBufferType
	{
		XMMATRIX world;
		XMMATRIX view;
		XMMATRIX projection;
		XMMATRIX lightView;
		XMMATRIX lightProjection;
	};
	struct PointLightBufferType
	{
		XMFLOAT4 diffuse;
		XMFLOAT4 position;
		float range;
		XMFLOAT3 padding;
	};
};

