#include "Engine.h"
#include <d3dcompiler.h>
#include <iostream>

#include "Core.h"
#include "Math/Vector3.h"

// 윈도우 메시지 처리 콜백.
LRESULT CALLBACK MessageProcedure(
	HWND window,
	UINT message,
	WPARAM wparam,
	LPARAM lparam)
{
	// 일부 처리.
	switch (message)
	{
		// 창 삭제 메시지.
	case WM_DESTROY:
		// 프로그램 종료 이벤트 발행.
		PostQuitMessage(0);
		return 0;

	case WM_QUIT:
		DestroyWindow(window);
		return 0;

		// 키다운.
	case WM_KEYDOWN:
		if (wparam == VK_ESCAPE)
		{
			// 종료 메시지 박스 띄우기.
			if (MessageBoxA(nullptr, "Quit?", "Quit Program", MB_YESNO) == IDYES)
			{
				// Yes 버튼 누르면 창 제거.
				DestroyWindow(window);
				return 0;
			}
		}

		return 0;

		// 키업.
	}

	// 기본 처리.
	return DefWindowProc(window, message, wparam, lparam);
}

Engine::Engine(const wchar_t* windowName, unsigned int width, unsigned int height)
	: window(new Window(windowName, width, height, MessageProcedure))
{
	// DX 리소스 생성.
	// 장치?(그래픽 카드) 생성.
	// 장치 3개 한번에 생성.
	// 장치 2개 생성하고 스왑체인 다음에 생성.

	unsigned int flag = 0;
#if _DEBUG
	flag |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	D3D_FEATURE_LEVEL levels[] =
	{
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0,
	};

	DXGI_SWAP_CHAIN_DESC swapChainDesc = {};
	swapChainDesc.BufferCount = 1;
	swapChainDesc.BufferDesc.Width = window->width;
	swapChainDesc.BufferDesc.Height = window->height;
	swapChainDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.Windowed = true;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.OutputWindow = window->handle;
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	// Swap Chain.
	// Back Buffer(화면 뒤에 있는 그림) <-> FrontBuffer(모니터에 보이는 그림).

	HRESULT result = D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		flag,
		levels,
		_countof(levels),
		D3D11_SDK_VERSION,
		&swapChainDesc,
		&swapChain,
		&device,
		nullptr,
		&context
	);

	// 실패 확인.
	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to create device and swapchain", "Error", MB_OK);
		return;
	}

	// 백버퍼 가져와.
	ID3D11Texture2D* backbuffer = nullptr;
	//result = swapChain->GetBuffer(
	//	0, 
	//	__uuidof(ID3D11Texture2D), 
	//	reinterpret_cast<void**>(&backbuffer)
	//);
	result = swapChain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));

	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to get back buffer", "Error", MB_OK);
		return;
	}

	result = device->CreateRenderTargetView(
		backbuffer,
		nullptr,
		&renderTargetView
	);

	backbuffer->Release();
	backbuffer = nullptr;

	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to create render target view", "Error", MB_OK);
		return;
	}

	// (입력) 정점 배열.
	// 위치/색상.
	Vector3 vertices[] = {
		Vector3(0.0f, 0.5f, 0.5f), Vector3(1.0f, 0.0f, 0.0f),
		Vector3(0.5f, -0.5f, 0.5f), Vector3(0.0f, 1.0f, 0.0f),
		Vector3(-0.5f, -0.5f, 0.5f), Vector3(0.0f, 0.0f, 1.0f),
	};

	// 정점 버퍼.
	D3D11_BUFFER_DESC vertexBufferDesc = {  };
	vertexBufferDesc.ByteWidth = Vector3::Stride() * 2 * 3;
	vertexBufferDesc.Usage = D3D11_USAGE_DEFAULT;
	vertexBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	// 정점 배열 데이터.
	D3D11_SUBRESOURCE_DATA vertexData = {};
	vertexData.pSysMem = vertices;

	// 정점 버퍼 생성.
	result = device->CreateBuffer(
		&vertexBufferDesc,
		&vertexData,
		&vertexBuffer
	);

	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to create vertex buffer", "Error", MB_OK);
		return;
	}

	result = D3DCompileFromFile(
		L"HLSLShaders/DefaultVS.hlsl",
		nullptr,
		nullptr,
		"main",
		"vs_5_0",
		0,
		0,
		&vertexShaderBuffer,
		nullptr
	);

	result = device->CreateVertexShader(
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		nullptr,
		&vertexShader
	);

	// 입력의 구조를 알려줌.
	D3D11_INPUT_ELEMENT_DESC inputDesc[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};

	// 입력 레이아웃 생성.
	result = device->CreateInputLayout(
		inputDesc,
		_countof(inputDesc),
		vertexShaderBuffer->GetBufferPointer(),
		vertexShaderBuffer->GetBufferSize(),
		&inputlayout
	);

	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to create input layout", "Error", MB_OK);
		return;
	}

	// 픽셀 셰이더 생성.
	// 컴파일 -> 셰이더 객체 생성.
	result = D3DCompileFromFile(
		L"HLSLShaders/DefaultPS.hlsl",
		nullptr,
		nullptr,
		"main",
		"ps_5_0",
		0,
		0,
		&pixelShaderBuffer,
		nullptr
	);

	if (FAILED(result))
	{
		__debugbreak();
		MessageBoxA(nullptr, "Failed to compile pixel shader", "Error", MB_OK);
		return;
	}

	result = device->CreatePixelShader(
		pixelShaderBuffer->GetBufferPointer(),
		pixelShaderBuffer->GetBufferSize(),
		nullptr,
		&pixelShader
	);

	// 뷰포트 생성.
	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX = 0.0f;
	viewport.TopLeftY = 0.0f;
	viewport.Width = (float)width;
	viewport.Height = (float)height;
	viewport.MinDepth = 0.0f;
	viewport.MaxDepth = 1.0f;

	// 뷰포트 설정.
	context->RSSetViewports(1, &viewport);
}

Engine::~Engine()
{
	// 창 삭제.
	SafeDelete(window);

	// 리소스.
	SafeRelease(device);
	SafeRelease(context);
	SafeRelease(swapChain);
	SafeRelease(renderTargetView);
	SafeRelease(inputlayout);
	SafeRelease(vertexShader);
	SafeRelease(vertexShaderBuffer);
	SafeRelease(pixelShader);
	SafeRelease(pixelShaderBuffer);
	SafeRelease(vertexBuffer);
}

void Engine::Run()
{
	LARGE_INTEGER frequency = {};
	QueryPerformanceFrequency(&frequency);

	LARGE_INTEGER currentTime = {};
	QueryPerformanceCounter(&currentTime);
	LARGE_INTEGER previousTime = currentTime;

	float targetFrameTime = 120.0f; // 120 FPS 목표.
	float oneFrameTime = 1.0f / targetFrameTime; // 한 프레임 시간 (초 단위).

	// 유지.
	// 메시지 확인 (게임 루프).
	MSG message = {};
	while (message.message != WM_QUIT)
	{
		// 메시지 확인 (창 메시지 확인 로직).
		if (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
		{
			// 변환.
			TranslateMessage(&message);

			// 보내기.
			DispatchMessage(&message);
		}
		else
		{
			QueryPerformanceCounter(&currentTime);

			// Delta Time 계산.
			float deltaTime =
				static_cast<float>(currentTime.QuadPart - previousTime.QuadPart)
				/ static_cast<float>(frequency.QuadPart);

			if (deltaTime >= oneFrameTime)
			{
				// FPS 타이틀 바에 표시.
				char buffer[256] = {};
				sprintf_s(buffer, 256, "Wanted Renderer | FPS: %d", static_cast<int>(ceil(1.0f / deltaTime)));
				SetWindowTextA(window->handle, buffer);

				// 렌더링.
				Render();

				// 이전 시간 업데이트.
				previousTime = currentTime;
			}
		}
	}
}

void Engine::Render()
{
	BeginDraw();
	Draw();
	EndDraw();
}

void Engine::BeginDraw()
{
	// 1. 지우기 (한 색으로 덮어쓰기).
	static float backgroundColor[] = { 0.8f, 0.6f, 0.8f, 1.0f };
	context->ClearRenderTargetView(
		renderTargetView,
		backgroundColor
	);

	// 렌더 타겟 설정 (도화지 설정).
	context->OMSetRenderTargets(1, &renderTargetView, nullptr);
}

void Engine::Draw()
{
	// 2. 그리기.
	// 입력 (정점 배열(버퍼), 인덱스 배열(버퍼), 입력 레이아웃).
	static unsigned int stride = Vector3::Stride() * 2;
	static unsigned int offset = 0;
	context->IASetVertexBuffers(
		0, 1, &vertexBuffer, &stride, &offset
	);

	// 정점 구조 넘겨주기.
	context->IASetInputLayout(inputlayout);

	// 삼각형으로 그리기.
	context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// 셰이더 설정.
	context->VSSetShader(vertexShader, nullptr, 0);
	context->PSSetShader(pixelShader, nullptr, 0);

	// 그리기.
	context->Draw(3, 0);
}

void Engine::EndDraw()
{
	// 3. 버퍼 교환.
	swapChain->Present(0, 0);
}