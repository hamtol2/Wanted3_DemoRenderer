#include <Windows.h>
#include "Core/Engine.h"

// 창을 생성하고(부탁, Windows), 그 안에다가 그림 그리기.
int main()
//int WINAPI WinMain(
//	_In_ HINSTANCE hInstance,
//	_In_opt_ HINSTANCE hPrevInstance,
//	_In_ LPSTR lpCmdLine,
//	_In_ int nShowCmd)
{
	// 크기.
	const int width = 1280;
	const int height = 800;

	// 엔진 객체 생성.
	Engine engine(L"Wanted Demo Renderer", width, height);
	engine.Run();
}