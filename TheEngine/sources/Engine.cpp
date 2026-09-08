#include "SDL.h"
#include "time.h"
#include "Engine.h"

bool homer::Engine::Init(const char* title, int w, int h) {
	
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		SDL_Log(SDL_GetError());
		return false;
	}
	int x = SDL_WINDOWPOS_CENTERED;
	int y = SDL_WINDOWPOS_CENTERED;
	uint32_t flag = SDL_WINDOW_TOOLTIP;

	_window = SDL_CreateWindow(title, x, y, w, h, flag);
	if (!_window) {
		SDL_Log(SDL_GetError());
		return false;
	}

	_renderer = SDL_CreateRenderer(_window,-1,SDL_RENDERER_ACCELERATED);

	if (!_renderer) {
		SDL_Log(SDL_GetError());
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
		ProcessInput();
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
	SDL_Event _event;
	while (SDL_PollEvent(&_event)) {
		switch (_event.type) {
		case SDL_QUIT:
			Exit();
			break;
		}
	}
}

void homer::Engine::Update(float dt) {

}

void homer::Engine::Render() {
	SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
	SDL_RenderClear(_renderer);
	SDL_Rect get_rekt = { 0 };
		get_rekt.x = 42;
		get_rekt.y = 420;
		get_rekt.w = 100;
		get_rekt.h = 100;
		
		SDL_SetRenderDrawColor(_renderer, 255, 0, 0, 255);

		SDL_RenderDrawRect(_renderer, &get_rekt);
		SDL_RenderPresent(_renderer);
}

void homer::Engine::ShutDown() {
	SDL_DestroyRenderer(_renderer);
	SDL_DestroyWindow(_window);
	SDL_Quit();
}

void homer::Engine::Exit(){
	m_IsRunning = false;
}

void homer::Engine::Sleep(Uint32 ms) {
	SDL_Delay(ms);
}

