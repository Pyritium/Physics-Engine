#pragma once
#include "Windows/Window.h"



class AppWindow : public Window
{
	// Inherited via Window
	virtual void Create() override;
	virtual void Update() override;
	virtual void Destroying() override;
};