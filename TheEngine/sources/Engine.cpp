#include "SDL.h" // a enlever
#include "time.h"
#include "SDLGfx.h"
#include "Engine.h"
#include "SDLInput.h"

bool homer::Engine::Init(const char* title, int w, int h) {

	m_gfx = new SDLGfx();
	m_inputProcess = new SDLInput();
	if (!m_gfx->Init(title, w, h)) {
		return false;
	}


	m_IsInit = true;
	return m_IsInit;
}

void homer::Engine::Start() {
	if (!m_IsInit) {
		if (!Init("UnknowTitle", 800, 600)) {
			return;
		}
	}

	m_IsRunning = true;
	clock_t _end = clock();

	msPerFrame = 1000 / m_Fps;

	while (m_IsRunning) {
		clock_t _start = clock();
		float dt = ((_start - _end) * 0.001f);
		//ProcessInput();
		Update(dt);
		Render();
		
		
		elapsed = clock() - _start;
		if (elapsed < msPerFrame) {
			Sleep(msPerFrame - elapsed);
		}
		_end = _start;
	}
	ShutDown();
}

void homer::Engine::ProcessInput() {
	/*SDL_Event _event;
	while (SDL_PollEvent(&_event)) {
		switch (_event.type) {
		case SDL_QUIT:
			Exit();
			break;
		}
	}*/
}



void homer::Engine::Update(float dt) {

}

void homer::Engine::Render() {
	
	/*SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
	SDL_RenderClear(_renderer);
	SDL_Rect get_rekt = { 0 };
		get_rekt.x = 42;
		get_rekt.y = 420;
		get_rekt.w = 100;
		get_rekt.h = 100;
		
		SDL_SetRenderDrawColor(_renderer, 255, 0, 0, 255);

		SDL_RenderDrawRect(_renderer, &get_rekt);
		SDL_RenderPresent(_renderer);*/
}

void homer::Engine::ShutDown() {
	m_gfx->Shutdown();
	delete m_gfx;
	m_gfx = nullptr;
}

void homer::Engine::Exit(){
	m_IsRunning = false;
}

void homer::Engine::Sleep(float ms) {
	SDL_Delay(ms);
}

