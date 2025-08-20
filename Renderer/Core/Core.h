#pragma once

#include <Window.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>

template<typename T>
void SafeRelease(T*& t)
{
	if (t)
	{
		t->Release();
		t = nullptr;
	}
}

template<typename T>
void SafeDelete(T*& t)
{
	if (t)
	{
		delete t;
		t = nullptr;
	}
}

template<typename T>
void SafeDeleteArray(T*& t)
{
	if (t)
	{
		delete[] t;
		t = nullptr;
	}
}