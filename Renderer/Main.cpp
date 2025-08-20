#include <Windows.h>
#include "Core/Engine.h"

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

// 창을 생성하고(부탁, Windows), 그 안에다가 그림 그리기.
int main()
//int WINAPI WinMain(
//	_In_ HINSTANCE hInstance,
//	_In_opt_ HINSTANCE hPrevInstance,
//	_In_ LPSTR lpCmdLine,
//	_In_ int nShowCmd)
{
	// 크기.
	int width = 1280;
	int height = 800;

	// 엔진 객체 생성.
	Engine engine(L"Wanted Demo Renderer", width, height, MessageProcedure);
	engine.Run();
}