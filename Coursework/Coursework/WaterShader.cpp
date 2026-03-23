#include "WaterShader.h"
WaterShader::WaterShader(ID3D11Device* device, HWND hwnd) : BaseShader(device, hwnd)
{
	initShader(L"Water_vs.cso", L"Water_ps.cso");
}

WaterShader::~WaterShader()
{
	// release the matrix buffer
	if (matrixBuffer) matrixBuffer->Release();
	if (timeBuffer) timeBuffer->Release();
	if (lightBuffer) lightBuffer->Release();
	if (pointLightBuffer) pointLightBuffer->Release();
	if (sampleStateShadow) sampleStateShadow->Release();
	BaseShader::~BaseShader();
}

void WaterShader::initShader(const wchar_t* vsFilename, const wchar_t* psFilename)
{
	loadVertexShader(vsFilename);
	loadPixelShader(psFilename);

	// Setup the description of the dynamic matrix constant buffer that is in the vertex shader.
	D3D11_BUFFER_DESC matrixBufferDesc;
	matrixBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	matrixBufferDesc.ByteWidth = sizeof(MatrixBufferType);
	matrixBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	matrixBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	matrixBufferDesc.MiscFlags = 0;
	matrixBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&matrixBufferDesc, NULL, &matrixBuffer);

	// Setup the description of the dynamic time constant buffer that is in the vertex shader.
	D3D11_BUFFER_DESC timeBufferDesc;
	timeBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	timeBufferDesc.ByteWidth = sizeof(TimeBufferType);
	timeBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	timeBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	timeBufferDesc.MiscFlags = 0;
	timeBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&timeBufferDesc, NULL, &timeBuffer);

	// Setup the description of the dynamic light constant buffer that is in the pixel shader.
	D3D11_BUFFER_DESC lightBufferDesc;
	lightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	lightBufferDesc.ByteWidth = sizeof(LightBufferType);
	lightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	lightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	lightBufferDesc.MiscFlags = 0;
	lightBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&lightBufferDesc, NULL, &lightBuffer);

	// Create a texture sampler state for shadow map sampling in the pixel shader.
	D3D11_SAMPLER_DESC shadowSamplerDesc;
	shadowSamplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT; // Use point filtering for shadow map
	shadowSamplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;  // Clamp addressing mode
	shadowSamplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	shadowSamplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	shadowSamplerDesc.MipLODBias = 0.0f;
	shadowSamplerDesc.MaxAnisotropy = 1;
	shadowSamplerDesc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
	shadowSamplerDesc.BorderColor[0] = 0;
	shadowSamplerDesc.BorderColor[1] = 0;
	shadowSamplerDesc.BorderColor[2] = 0;
	shadowSamplerDesc.BorderColor[3] = 0;
	shadowSamplerDesc.MinLOD = 0;
	shadowSamplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	renderer->CreateSamplerState(&shadowSamplerDesc, &sampleStateShadow);

	// Setup the description of the dynamic point light constant buffer that is in the pixel shader.
	D3D11_BUFFER_DESC pointLightBufferDesc;
	pointLightBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	pointLightBufferDesc.ByteWidth = sizeof(PointLightBufferType);
	pointLightBufferDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	pointLightBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	pointLightBufferDesc.MiscFlags = 0;
	pointLightBufferDesc.StructureByteStride = 0;
	renderer->CreateBuffer(&pointLightBufferDesc, NULL, &pointLightBuffer);
}

void WaterShader::setShaderParameters(ID3D11DeviceContext* deviceContext, const XMMATRIX& worldMatrix, const XMMATRIX& viewMatrix, const XMMATRIX& projectionMatrix, float time, Light* light, Light* pointLight, float pointRange, float waveHeight, float waveFreq, float waveSpeed, ID3D11ShaderResourceView* shadowMap, const XMMATRIX& lightView, const XMMATRIX& lightProjection)
{
	D3D11_MAPPED_SUBRESOURCE mappedResource;
	MatrixBufferType* dataPtr;

	// Transpose the matrices to prepare them for the shader.
	XMMATRIX tworld = XMMatrixTranspose(worldMatrix);
	XMMATRIX tview = XMMatrixTranspose(viewMatrix);
	XMMATRIX tproj = XMMatrixTranspose(projectionMatrix);
	XMMATRIX tLightView = XMMatrixTranspose(lightView);
	XMMATRIX tLightProj = XMMatrixTranspose(lightProjection);

	// Lock the matrix buffer so it can be written to.
	deviceContext->Map(matrixBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	dataPtr = (MatrixBufferType*)mappedResource.pData;
	dataPtr->world = tworld;
	dataPtr->view = tview;
	dataPtr->projection = tproj;
	dataPtr->lightView = tLightView;
	dataPtr->lightProjection = tLightProj;
	deviceContext->Unmap(matrixBuffer, 0);
	// Set the position of the matrix buffer in the vertex shader.
	deviceContext->VSSetConstantBuffers(0, 1, &matrixBuffer);

	// send time to shader
	TimeBufferType* timePtr;
	deviceContext->Map(timeBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	timePtr = (TimeBufferType*)mappedResource.pData;
	timePtr->time = time;
	timePtr->waveHeight = waveHeight; 
	timePtr->waveFreq = waveFreq;     
	timePtr->waveSpeed = waveSpeed;   
	deviceContext->Unmap(timeBuffer, 0);
	//send to vertex shader slot 1
	deviceContext->VSSetConstantBuffers(1, 1, &timeBuffer);


	// Send light data to pixel shader
	LightBufferType* lightPtr;

	deviceContext->Map(lightBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	lightPtr = (LightBufferType*)mappedResource.pData;
	lightPtr->ambient = light->getAmbientColour();
	lightPtr->diffuse = light->getDiffuseColour();
	lightPtr->direction = light->getDirection();
	lightPtr->padding = 0.0f;
	deviceContext->Unmap(lightBuffer, 0);
	// Set the position of the light buffer in the pixel shader.
	deviceContext->PSSetConstantBuffers(0, 1, &lightBuffer);

	// Set shader texture and sampler for shadow map
	deviceContext->PSSetShaderResources(1, 1, &shadowMap);
	deviceContext->PSSetSamplers(1, 1, &sampleStateShadow);

	// Point Light Buffer
	// Removed "D3D11_MAPPED_SUBRESOURCE mappedResource;" here to fix redefinition error
	PointLightBufferType* pointPtr;

	deviceContext->Map(pointLightBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
	pointPtr = (PointLightBufferType*)mappedResource.pData;

	// get colour
	pointPtr->diffuse = pointLight->getDiffuseColour();

	// get position
	XMFLOAT3 pos = pointLight->getPosition();
	pointPtr->position = XMFLOAT4(pos.x, pos.y, pos.z, 1.0f);

	// set range and padding
	pointPtr->range = pointRange;
	pointPtr->padding = XMFLOAT3(0.0f, 0.0f, 0.0f);

	deviceContext->Unmap(pointLightBuffer, 0);

	// send to pixel shader slot 2
	deviceContext->PSSetConstantBuffers(2, 1, &pointLightBuffer);
}