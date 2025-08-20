#pragma once

#include <d3d11.h>
#include <dxgi.h>

#include "Window.h"

class Engine
{
public:
	Engine(
		const wchar_t* windowName,
		unsigned int width,
		unsigned int height,
		WNDPROC messageProcedure
	);

	~Engine();

	void Run();

private:
	void Render();

private:
	void BeginDraw();
	void Draw();
	void EndDraw();

private:
	Window* window = nullptr;

	// 리소스.
	ID3D11Device* device = nullptr;				// 리소스 생성.
	ID3D11DeviceContext* context = nullptr;		// 바인딩/드로우.
	IDXGISwapChain* swapChain = nullptr;		// 버퍼교환.
	ID3D11RenderTargetView* renderTargetView = nullptr;	// 프레임.

	// 정점이 어떻게 생겼는지?
	// 포인터 정보 전달.
	ID3D11InputLayout* inputlayout = nullptr;

	// 정점 셰이더 객체.
	ID3D11VertexShader* vertexShader = nullptr;

	// 정점 셰이더 컴파일 후 정보 (c++의 obj와 같음).
	ID3DBlob* vertexShaderBuffer = nullptr;

	ID3D11PixelShader* pixelShader = nullptr;
	ID3DBlob* pixelShaderBuffer = nullptr;

	ID3D11Buffer* vertexBuffer = nullptr;
};