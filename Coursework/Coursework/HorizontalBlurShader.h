#pragma once
#include "DXF.h"

using namespace std;
using namespace DirectX;

class HorizontalBlurShader : public BaseShader
{
public:
    HorizontalBlurShader(ID3D11Device* device, HWND hwnd);
    ~HorizontalBlurShader();

	// Sets the shader parameters including screen width for blur calculation
    void setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& world, const XMMATRIX& view, const XMMATRIX& projection, ID3D11ShaderResourceView* texture, float width, float strength);

private:
    void initShader(const wchar_t* vs, const wchar_t* ps);

private:
    ID3D11Buffer* matrixBuffer;
    ID3D11SamplerState* sampleState;

	// pass in screen width
    ID3D11Buffer* screenSizeBuffer;

    struct ScreenSizeBufferType
    {
        float screenWidth;
        float blurStrength;
        XMFLOAT2 padding;
    };
};