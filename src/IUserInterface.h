#pragma once
#include <SDL.h>

class IKeyHandler
{
public:
	virtual void OnLeftKey() = 0;
	virtual void OnRightKey() = 0;
	virtual void OnUpKey() = 0;
	virtual void OnDownKey() = 0;
	virtual void OnKeyPress(SDL_Keycode) = 0;
};

class IMouseHandler
{
public:
	virtual void OnMouseMove(int x, int y) = 0;
	virtual void OnMouseClick(bool bPressed, int x, int y) = 0;
};