#pragma once
#include <Windows.h>

#ifdef ENGINE_DLL_EXPORTS
#define ENGINE_DLL_API __declspec(dllexport)
#else
#define ENGINE_DLL_API __declspec(dllimport)
#endif

class ENGINE_DLL_API Window
{
public:
	Window();

	bool init();
	bool broadcast();
	bool release();

	bool IsRunning();

	//Events
	virtual void Create();
	virtual void Update();
	virtual void Destroying();

	~Window();
private:
	bool Running;
	HWND m_hwnd;
};