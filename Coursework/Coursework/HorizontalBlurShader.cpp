#include "HorizontalBlurShader.h"

HorizontalBlurShader::HorizontalBlurShader(ID3D11Device* device, HWND hwnd) : BaseShader(device, hwnd)
{
    initShader(L"HorizontalBlur_vs.cso", L"HorizontalBlur_ps.cso");
}

HorizontalBlurShader::~HorizontalBlurShader()
{
    if (sampleState) sampleState->Release();
    if (matrixBuffer) matrixBuffer->Release();
    if (screenSizeBuffer) screenSizeBuffer->Release();
    BaseShader::~BaseShader();
}

void HorizontalBlurShader::initShader(const wchar_t* vsFilename, const wchar_t* psFilename)
{
    loadVertexShader(vsFilename);
    loadPixelShader(psFilename);

    // Matrix Buffer
    D3D11_BUFFER_DESC matrixBufferDesc;
    matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
    matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    matrixBufferDesc.MiscFlags = 0;
    matrixBufferDesc.StructureByteStride = 0;
    renderer->CreateBuffer(&matrixBufferDesc, NULL, &matrixBuffer);

    // Sampler
    D3D11_SAMPLER_DESC samplerDesc;
    samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    samplerDesc.MipLODBias = 0.0f;
    samplerDesc.MaxAnisotropy = 1;
    samplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    samplerDesc.BorderColor[0] = 0;
    samplerDesc.BorderColor[1] = 0;
    samplerDesc.BorderColor[2] = 0;
    samplerDesc.BorderColor[3] = 0;
    samplerDesc.MinLOD = 0;
    samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
    renderer->CreateSamplerState(&samplerDesc, &sampleState);

    // Screen Size Buffer
    D3D11_BUFFER_DESC screenBufferDesc;
    screenBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
    screenBufferDesc.ByteWidth = sizeof(ScreenSizeBufferType);
    screenBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    screenBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    screenBufferDesc.MiscFlags = 0;
    screenBufferDesc.StructureByteStride = 0;
    renderer->CreateBuffer(&screenBufferDesc, NULL, &screenSizeBuffer);
}

void HorizontalBlurShader::setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& world, const XMMATRIX& view, const XMMATRIX& projection, ID3D11ShaderResourceView* texture, float width, float strength)
{
    D3D11_MAPPED_SUBRESOURCE mappedResource;

    // send matrices to shader
    MatrixBufferType* dataPtr;
    XMMATRIX tworld = XMMatrixTranspose(world);
    XMMATRIX tview = XMMatrixTranspose(view);
    XMMATRIX tproj = XMMatrixTranspose(projection);

    deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    dataPtr = (MatrixBufferType*)mappedResource.pData;
    dataPtr->world = tworld;
    dataPtr->view = tview;
    dataPtr->projection = tproj;
    deviceContext->Unmap(matrixBuffer, 0);
    deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);

	// send screen width to shader
    ScreenSizeBufferType* widthPtr;
    deviceContext->Map(screenSizeBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    widthPtr = (ScreenSizeBufferType*)mappedResource.pData;
    widthPtr->screenWidth = width;
    widthPtr->blurStrength = strength;
    widthPtr->padding = XMFLOAT2(0.0f, 0.0f);

    deviceContext->Unmap(screenSizeBuffer, 0);
    deviceContext->PSSetConstantBuffers(0, 1, &screenSizeBuffer); // PS Slot 0

	// sent texture and sampler to pixel shader
    deviceContext->PSSetShaderResources(0, 1, &texture);
    deviceContext->PSSetSamplers(0, 1, &sampleState);
}