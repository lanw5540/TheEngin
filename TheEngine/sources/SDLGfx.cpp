#include "SDLGfx.h"
#include "SDL.h"
int SDLGfx::Init(const char* title, int w, int h){


	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		SDL_Log(SDL_GetError());
		return false;
	}
	int x = SDL_WINDOWPOS_CENTERED;
	int y = SDL_WINDOWPOS_CENTERED;
	uint32_t flag = SDL_WINDOW_TOOLTIP;

	m_window = SDL_CreateWindow(title, x, y, w, h, flag);
	if (!m_window) {
		SDL_Log(SDL_GetError());
		return 0;
	}

	m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);

	if (!m_renderer) {
		SDL_Log(SDL_GetError());
		return 0;
	}



	
	return 1;
}

void SDLGfx::Shutdown(){
	SDL_DestroyRenderer(m_renderer);
	SDL_DestroyWindow(m_window);
	SDL_Quit();
}

void SDLGfx::SetColor(const Color& color){

}

void SDLGfx::Clear(){

}

void SDLGfx::Present(){

}

void SDLGfx::DrawRect(float x, float y, float w, float h, const Color& color){

}
