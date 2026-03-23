// Application.h
#ifndef _APP1_H
#define _APP1_H

// Includes
#include "DXF.h"
#include "WaterShader.h"
#include "TerrainShader.h"
#include "DepthShader.h"
#include "HorizontalBlurShader.h"

class App1 : public BaseApplication
{
public:

	App1();
	~App1();
	void init(HINSTANCE hinstance, HWND hwnd, int screenWidth, int screenHeight, Input* in, bool VSYNC, bool FULL_SCREEN);

	bool frame();

protected:
	bool render();
	void gui();

private:
	float m_totalTime;
	float m_lightPos[3];    
	float m_lightColor[3];  
	float m_lightRange;     
	bool m_isLightAnimating;
	bool m_enablePostProcess;
	float m_blurStrength;
	float m_waterHeight;
	float m_waterFreq;
	float m_waterSpeed;
	float m_sunPos[3];

	PlaneMesh* m_Mesh;
	WaterShader* m_WaterShader;

	Light* m_Light;
	Light* m_PointLight;

	PlaneMesh* m_TerrainMesh;
	TerrainShader* m_TerrainShader;
	ID3D11ShaderResourceView* m_HeightMap;

	ID3D11ShaderResourceView* m_RockTexture;
	ID3D11ShaderResourceView* m_GrassTexture;
	ID3D11ShaderResourceView* m_SandTexture;

	ShadowMap* m_ShadowMap;   
	DepthShader* m_DepthShader; 

	RenderTexture* m_RenderTexture;
	OrthoMesh* m_OrthoMesh;
	HorizontalBlurShader* m_HorizontalBlurShader;
};

#endif