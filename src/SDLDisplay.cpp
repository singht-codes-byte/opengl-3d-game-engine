#include "SDLDisplay.h"
#include <iostream>
#include <GL/glew.h>
#include <assert.h>

static void GLAPIENTRY DebugCallback(GLenum source, GLenum type, GLuint id, GLenum severity,
	GLsizei length, const GLchar* message, const void* userParam)
{
	std::cout << message << std::endl;
}

SDLDisplay::SDLDisplay(int width, int height, std::string title) : m_bKeyEvent(false), m_bMouseMoved(false), m_bMousePressed(false), m_bMouseClicked(false)
{
	SDL_Init(SDL_INIT_EVERYTHING);

	SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
	SDL_GL_SetAttribute(SDL_GL_BUFFER_SIZE, 32);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 16);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 4);	//Multisample antialiasing takes FPS and mem toll 
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_DEBUG_FLAG);	//enable debugging

	m_win = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_OPENGL);
	m_context = SDL_GL_CreateContext(m_win);

	GLenum status = glewInit();
	if (status != GLEW_OK)
	{
		std::cerr << "glewInit failed" << std::endl;
	}

	m_bClosed = false;

	//Needed for 3D rendering, to bring right surface on top based on depth
	//The right mechanism is to have mesh in right order (like using BST), but GL_DEPTH_TEST will do at lil performance cost
	glEnable(GL_DEPTH_TEST);

	//We do need to enable blending for text to work
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	//antialiasing
	glEnable(GL_MULTISAMPLE); //Multisample antialiasing takes FPS and mem toll

	////cull face to disable rendering of back faces
	glEnable(GL_CULL_FACE);

	//enable debugging
	glEnable(GL_DEBUG_OUTPUT);
	glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS);
	glDebugMessageCallback(DebugCallback, nullptr);
	glDebugMessageControl(GL_DONT_CARE,
		GL_DONT_CARE,
		GL_DONT_CARE,
		0,
		nullptr,
		true);
}

SDLDisplay::~SDLDisplay()
{
	SDL_GL_DeleteContext(m_context);
	SDL_DestroyWindow(m_win);
	SDL_Quit();
	//std::cout << "Distructor";
}

void SDLDisplay::Update()
{
	SDL_GL_SwapWindow(m_win);

	//reset events except m_bMousePressed because we want to latch it for mouse move
	m_bKeyEvent = false;
	m_bMouseMoved = false;
	m_bMouseClicked = false;

	SDL_Event e;
	while (SDL_PollEvent(&e))
	{
		if (e.type == SDL_QUIT)
		{
			m_bClosed = true;
		}
		if (e.type == SDL_KEYDOWN)
		{
			m_lastkey = e.key.keysym.sym;
			m_bKeyEvent = true;
		}
		if (e.type == SDL_MOUSEBUTTONDOWN)
		{
			m_bMousePressed = true;
			m_bMouseClicked = true;
			m_mouseButton = e.button;
		}
		if (e.type == SDL_MOUSEBUTTONUP)
		{
			m_bMousePressed = false;
			m_bMouseClicked = true;
			m_mouseButton = e.button;
		}
		if (m_bMousePressed && e.type == SDL_MOUSEMOTION)	//mouse move
		{
			m_bMouseMoved = true;
			m_mouseMotion = e.motion;
		}
	}
}

void SDLDisplay::HandleKeyInput(IKeyHandler* pHandler)
{
	if (IsKeyEvent())
	{
		switch (m_lastkey)
		{
		case SDLK_LEFT:
			pHandler->OnLeftKey();
			break;
		case SDLK_RIGHT:
			pHandler->OnRightKey();
			break;
		case SDLK_UP:
			pHandler->OnUpKey();
			break;
		case SDLK_DOWN:
			pHandler->OnDownKey();
			break;
		default:
			pHandler->OnKeyPress(m_lastkey);
			break;
		}
	}
}

void SDLDisplay::HandleMouseInput(IMouseHandler* pHandler)
{
	if (IsMouseMoved())
		pHandler->OnMouseMove(m_mouseMotion.x, m_mouseMotion.y);
	if (IsMouseClicked())
		pHandler->OnMouseClick(m_bMousePressed, m_mouseButton.x, m_mouseButton.y);
}

bool SDLDisplay::IsKeyEvent()
{
	return m_bKeyEvent;
}

bool SDLDisplay::IsMouseMoved()
{
	return m_bMouseMoved;
}

bool SDLDisplay::IsMouseClicked()
{
	return m_bMouseClicked;
}

bool SDLDisplay::IsClosed()
{
	return m_bClosed;
}

void SDLDisplay::Clear(float r, float g, float b, float a)
{
	int winheight, winwidth;
	SDL_GetWindowSize(m_win, &winwidth, &winheight);
	glViewport(0, 0, winwidth, winheight);
	glClearColor(r, g, b, a);
	//glClear(GL_COLOR_BUFFER_BIT);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}
