#pragma once
#include "DXF.h"

using namespace std;
using namespace DirectX;

class DepthShader : public BaseShader
{
public:
    DepthShader(ID3D11Device* device, HWND hwnd);
    ~DepthShader();

	// Sets the shader parameters including matrices and height map texture
    void setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& world, const XMMATRIX& view, const XMMATRIX& projection, ID3D11ShaderResourceView* heightMap);

private:
    void initShader(const wchar_t* vs, const wchar_t* ps);

private:
    ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState; // For texture sampling
};