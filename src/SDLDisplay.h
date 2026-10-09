
#pragma once
#include <string>
#include <SDL.h>
#include "IUserInterface.h"
//#undef main //another way is to define full main int main(int argc, char** argv)

class SDLDisplay
{
public:
	SDLDisplay(int width, int height, std::string title);
	virtual ~SDLDisplay();
	void Update();
	bool IsClosed();
	void Clear(float r, float g, float b, float a);
	void HandleKeyInput(IKeyHandler* pHandler);
	void HandleMouseInput(IMouseHandler* pHandler);
	bool IsKeyEvent();
	bool IsMouseMoved();
	bool IsMouseClicked();
private:
	bool m_bClosed;
	SDL_Window* m_win;
	SDL_GLContext m_context;

	//key event
	bool m_bKeyEvent;
	SDL_Keycode m_lastkey;

	//mouse event
	bool m_bMouseMoved;
	bool m_bMousePressed;
	bool m_bMouseClicked;
	SDL_MouseMotionEvent m_mouseMotion;
	SDL_MouseButtonEvent m_mouseButton;
};