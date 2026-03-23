#pragma once
#include "DXF.h"

using namespace std;
using namespace DirectX;

class TerrainShader : public BaseShader
{
public:
    TerrainShader(ID3D11Device* device, HWND hwnd);
    ~TerrainShader();

	// Sets the shader parameters including matrices and texture
    void setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& world, const XMMATRIX& view, const XMMATRIX& projection,
        ID3D11ShaderResourceView* heightMap,
        ID3D11ShaderResourceView* rock,
        ID3D11ShaderResourceView* grass,
        ID3D11ShaderResourceView* sand);

private:
    void initShader(const wchar_t* vs, const wchar_t* ps);

private:
    ID3D11Buffer* matrixBuffer;
	ID3D11SamplerState* sampleState;// For texture sampling
};

