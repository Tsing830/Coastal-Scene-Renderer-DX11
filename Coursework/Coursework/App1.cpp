// Lab1.cpp
// Lab 1 example, simple coloured triangle mesh
#include "App1.h"

App1::App1()
{

}

void App1::init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input *in, bool VSYNC, bool FULL_SCREEN)
{
	// Call super/parent init function (required!)
	BaseApplication::init(hinstance, hwnd, screenWidth, screenHeight, in, VSYNC, FULL_SCREEN);

	// Initalise scene variables.

	// Create the mesh object.
	m_Mesh = new PlaneMesh(renderer->getDevice(), renderer->getDeviceContext(), 100);
	// Create the shader object.
	m_WaterShader = new WaterShader(renderer->getDevice(), hwnd);
	// Initialise time
	m_totalTime = 0.0f;

	m_Light = new Light();
	m_Light->setAmbientColour(0.2f, 0.2f, 0.2f, 1.0f);
	m_Light->setDiffuseColour(1.0f, 1.0f, 1.0f, 1.0f);
	m_Light->setDirection(0.5f, -0.7f, 0.5f);

	// terrain
	m_TerrainMesh = new PlaneMesh(renderer->getDevice(), renderer->getDeviceContext(), 200);
	m_TerrainShader = new TerrainShader(renderer->getDevice(), hwnd);

	HRESULT hr = CreateWICTextureFromFile(renderer->getDevice(), renderer->getDeviceContext(), L"res/heightmap.png", NULL, &m_HeightMap);

	CreateWICTextureFromFile(renderer->getDevice(), renderer->getDeviceContext(), L"res/rock.png", NULL, &m_RockTexture);
	CreateWICTextureFromFile(renderer->getDevice(), renderer->getDeviceContext(), L"res/grass.png", NULL, &m_GrassTexture);
	CreateWICTextureFromFile(renderer->getDevice(), renderer->getDeviceContext(), L"res/sand.png", NULL, &m_SandTexture);

	// shadow map
	m_DepthShader = new DepthShader(renderer->getDevice(), hwnd);
	// Create the shadow map object.
	m_ShadowMap = new ShadowMap(renderer->getDevice(), 1024, 1024);

	// point light
	m_PointLight = new Light();
	m_PointLight->setDiffuseColour(1.0f, 0.0f, 0.0f, 1.0f); 
	m_PointLight->setPosition(50.0f, 10.0f, 50.0f);

	m_lightPos[0] = 50.0f; m_lightPos[1] = 10.0f; m_lightPos[2] = 50.0f;
	m_lightColor[0] = 1.0f; m_lightColor[1] = 0.0f; m_lightColor[2] = 0.0f;
	m_lightRange = 100.0f;
	m_isLightAnimating = true;

	//post-process
	m_RenderTexture = new RenderTexture(renderer->getDevice(), screenWidth, screenHeight, SCREEN_NEAR, SCREEN_DEPTH);
	// fullscreen ortho mesh
	m_OrthoMesh = new OrthoMesh(renderer->getDevice(), renderer->getDeviceContext(), screenWidth, screenHeight);
	// horizontal blur shader
	m_HorizontalBlurShader = new HorizontalBlurShader(renderer->getDevice(), hwnd);
	m_enablePostProcess = true;
	m_blurStrength = 0.5f;

	// water variables
	m_waterHeight = 2.5f;
	m_waterFreq = 0.1f;
	m_waterSpeed = 0.6f;

	// sun position
	m_sunPos[0] = 100.0f;
	m_sunPos[1] = 50.0f;
	m_sunPos[2] = 0.0f;

}


App1::~App1()
{
	if (m_Light) { delete m_Light; m_Light = 0; }
	if (m_WaterShader) { delete m_WaterShader; m_WaterShader = 0; }
	if (m_Mesh) { delete m_Mesh; m_Mesh = 0; }
	if (m_TerrainMesh) { delete m_TerrainMesh; m_TerrainMesh = 0; }
	if (m_TerrainShader) { delete m_TerrainShader; m_TerrainShader = 0; }
	if (m_HeightMap) { m_HeightMap->Release(); m_HeightMap = 0; } 
	if (m_RockTexture) m_RockTexture->Release();
	if (m_GrassTexture) m_GrassTexture->Release();
	if (m_SandTexture) m_SandTexture->Release();
	if (m_DepthShader) { delete m_DepthShader; m_DepthShader = 0; }
	if (m_ShadowMap) { delete m_ShadowMap; m_ShadowMap = 0; }
	if (m_PointLight) { delete m_PointLight; m_PointLight = 0; }
	if (m_RenderTexture) { delete m_RenderTexture; m_RenderTexture = 0; }
	if (m_OrthoMesh) { delete m_OrthoMesh; m_OrthoMesh = 0; }
	if (m_HorizontalBlurShader) { delete m_HorizontalBlurShader; m_HorizontalBlurShader = 0; }

	// Run base application deconstructor
	BaseApplication::~BaseApplication();
	
}


bool App1::frame()
{
	bool result;

	result = BaseApplication::frame();
	if (!result)
	{
		return false;
	}
	
	// Render the graphics.
	result = render();
	if (!result)
	{
		return false;
	}

	return true;
}

bool App1::render()
{
	camera->update();
	m_totalTime += timer->getTime();

	// Directional Light (Sun)
	//m_Light->setPosition(100.0f, 50.0f, 0.0f);
	//m_Light->setLookAt(0.0f, 0.0f, 0.0f);
	//m_Light->generateViewMatrix();
	//m_Light->generateOrthoMatrix(200.0f, 200.0f, 0.1f, 200.0f);
	m_Light->setPosition(m_sunPos[0], m_sunPos[1], m_sunPos[2]);
	m_Light->setLookAt(0.0f, 0.0f, 0.0f);
	m_Light->generateViewMatrix();
	m_Light->generateOrthoMatrix(200.0f, 200.0f, 0.1f, 200.0f);

	// --- Point Light Control (Modified) ---

	// 1. Update color from GUI
	m_PointLight->setDiffuseColour(m_lightColor[0], m_lightColor[1], m_lightColor[2], 1.0f);

	// 2. Position control: Animation vs Manual
	if (m_isLightAnimating)
	{
		// Animation Mode
		float radius = 15.0f; // Reduced radius (was 30.0f)
		float speed = 1.0f;

		// Rotate around (50, 50)
		float lightX = 50.0f + sin(m_totalTime * speed) * radius;
		float lightZ = 50.0f + cos(m_totalTime * speed) * radius;
		float lightY = 8.0f; // Lower height to be closer to water

		m_PointLight->setPosition(lightX, lightY, lightZ);

		// Update GUI variables so slider follows animation
		m_lightPos[0] = lightX;
		m_lightPos[1] = lightY;
		m_lightPos[2] = lightZ;
	}
	else
	{
		// Manual Mode: Use GUI slider values
		m_PointLight->setPosition(m_lightPos[0], m_lightPos[1], m_lightPos[2]);
	}


	XMMATRIX lightViewMatrix = m_Light->getViewMatrix();
	XMMATRIX lightProjectionMatrix = m_Light->getOrthoMatrix();
	XMMATRIX worldMatrix = renderer->getWorldMatrix();


	// first pass: depth map

	//bind shadow map as render target
	m_ShadowMap->BindDsvAndSetNullRenderTarget(renderer->getDeviceContext());
	//render scene to shadow map
	XMMATRIX scaleMatrix = XMMatrixScaling(0.5f, 0.5f, 0.5f);
	XMMATRIX translationMatrix = XMMatrixTranslation(0.0f, -5.0f, 0.0f);
	XMMATRIX terrainWorld = XMMatrixMultiply(scaleMatrix, translationMatrix);
	m_TerrainMesh->sendData(renderer->getDeviceContext());
	//set shader parameters
	m_DepthShader->setShaderParameters(renderer->getDeviceContext(), terrainWorld, lightViewMatrix, lightProjectionMatrix, m_HeightMap);
	m_DepthShader->render(renderer->getDeviceContext(), m_TerrainMesh->getIndexCount());


	//second pass: render scene

	// Check if post-processing is enabled
	if (m_enablePostProcess)
	{

		// Render to Texture (RTT)
		m_RenderTexture->setRenderTarget(renderer->getDeviceContext());
		m_RenderTexture->clearRenderTarget(renderer->getDeviceContext(), 0.39f, 0.58f, 0.92f, 1.0f);
	}
	else
	{
		// Render directly to Back Buffer (Screen)
		renderer->setBackBufferRenderTarget();
		renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f); //blue
	}

	// reset viewport (Crucial after shadow pass!)
	renderer->resetViewport();

	// get cemera matrices
	XMMATRIX viewMatrix = camera->getViewMatrix();
	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();

	// render water
	m_Mesh->sendData(renderer->getDeviceContext());
	// Pass m_lightRange from GUI
	m_WaterShader->setShaderParameters(renderer->getDeviceContext(), worldMatrix, viewMatrix, projectionMatrix,m_totalTime,m_Light, m_PointLight, m_lightRange,m_waterHeight, m_waterFreq, m_waterSpeed, m_ShadowMap->getDepthMapSRV(), lightViewMatrix, lightProjectionMatrix);
	m_WaterShader->render(renderer->getDeviceContext(), m_Mesh->getIndexCount());

	// render terrain
	m_TerrainMesh->sendData(renderer->getDeviceContext());
	m_TerrainShader->setShaderParameters(renderer->getDeviceContext(), terrainWorld, viewMatrix, projectionMatrix, m_HeightMap, m_RockTexture, m_GrassTexture, m_SandTexture);
	m_TerrainShader->render(renderer->getDeviceContext(), m_TerrainMesh->getIndexCount());


	// third pass: post-processing (if enabled)
	if (m_enablePostProcess)
	{
		// Switch back to screen buffer
		renderer->setBackBufferRenderTarget();
		renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f); // clear screen

		// Disable Z-Buffer for 2D rendering
		renderer->setZBuffer(false);

		XMMATRIX orthoMatrix = renderer->getOrthoMatrix();
		XMMATRIX orthoViewMatrix = camera->getOrthoViewMatrix();

		m_OrthoMesh->sendData(renderer->getDeviceContext());

		// Render with Horizontal Blur Shader
		// Pass the rendered texture and screen width
		float screenW = (float)1200; // Or renderer->getScreenWidth() if available
		m_HorizontalBlurShader->setShaderParameters(renderer->getDeviceContext(), worldMatrix, orthoViewMatrix, orthoMatrix, m_RenderTexture->getShaderResourceView(), screenW, m_blurStrength);
		m_HorizontalBlurShader->render(renderer->getDeviceContext(), m_OrthoMesh->getIndexCount());

		// Re-enable Z-Buffer
		renderer->setZBuffer(true);
	}

	gui();
	renderer->endScene();

	return true;
}
//bool App1::render()
//{
//	// Clear the scene. (default blue colour)
//	renderer->beginScene(0.39f, 0.58f, 0.92f, 1.0f);
//
//	// Generate the view matrix based on the camera's position.
//	camera->update();
//
//	// Get the world, view, projection, and ortho matrices from the camera and Direct3D objects.
//	XMMATRIX worldMatrix = renderer->getWorldMatrix();
//	XMMATRIX viewMatrix = camera->getViewMatrix();
//	XMMATRIX projectionMatrix = renderer->getProjectionMatrix();
//
//	m_totalTime += timer->getTime();
//
//	// Start rendering
//
//	//render waves
//	float time = timer->getTime();
//	m_Mesh->sendData(renderer->getDeviceContext());
//	m_WaterShader->setShaderParameters(renderer->getDeviceContext(), worldMatrix, viewMatrix, projectionMatrix, m_totalTime, m_Light);
//	m_WaterShader->render(renderer->getDeviceContext(), m_Mesh->getIndexCount());
//
//	//render terrain
//	XMMATRIX scaleMatrix = XMMatrixScaling(0.5f, 0.5f, 0.5f);
//	XMMATRIX translationMatrix = XMMatrixTranslation(0.0f, -5.0f, 0.0f);
//	XMMATRIX terrainWorld = XMMatrixMultiply(scaleMatrix, translationMatrix);
//
//	m_TerrainMesh->sendData(renderer->getDeviceContext());
//	m_TerrainShader->setShaderParameters(renderer->getDeviceContext(), terrainWorld, viewMatrix, projectionMatrix, m_HeightMap, m_RockTexture, m_GrassTexture, m_SandTexture);
//	m_TerrainShader->render(renderer->getDeviceContext(), m_TerrainMesh->getIndexCount());
//
//
//	// Render GUI
//	gui();
//
//	// Present the rendered scene to the screen.
//	renderer->endScene();
//
//	return true;
//}

void App1::gui()
{
	// Force turn off unnecessary shader stages.
	renderer->getDeviceContext()->GSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->HSSetShader(NULL, NULL, 0);
	renderer->getDeviceContext()->DSSetShader(NULL, NULL, 0);

	// Build UI
	ImGui::Text("FPS: %.2f", timer->getFPS());
	ImGui::Checkbox("Wireframe mode", &wireframeToggle);
	ImGui::Text("Time: %f", m_totalTime);
	// Sun Direction Control
	if (ImGui::CollapsingHeader("Sun Direction (Dynamic Shadow)"))
	{
		ImGui::SliderFloat3("Sun Position", m_sunPos, -200.0f, 200.0f);
	}

	// Water Control 
	if (ImGui::CollapsingHeader("Water Parameters"))
	{
		ImGui::SliderFloat("Wave Height", &m_waterHeight, 0.0f, 5.0f);
		ImGui::SliderFloat("Wave Freq", &m_waterFreq, 0.0f, 1.0f);
		ImGui::SliderFloat("Wave Speed", &m_waterSpeed, 0.0f, 5.0f);
	}
	// Point Light Control
	if (ImGui::CollapsingHeader("Point Light Controls"))
	{
		ImGui::Checkbox("Enable Animation", &m_isLightAnimating);

		if (!m_isLightAnimating)
		{
			ImGui::SliderFloat3("Position", m_lightPos, -100.0f, 100.0f);
		}

		ImGui::ColorEdit3("Color", m_lightColor);
		ImGui::SliderFloat("Range", &m_lightRange, 0.0f, 200.0f);
	}
	// Post-Processing Control
	if (ImGui::CollapsingHeader("Post Processing"))
	{
		ImGui::Checkbox("Enable Blur", &m_enablePostProcess);
		if (m_enablePostProcess)
		{
			ImGui::SliderFloat("Blur Strength", &m_blurStrength, 0.0f, 10.0f);
		}
	}


	// Render UI
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());


}

