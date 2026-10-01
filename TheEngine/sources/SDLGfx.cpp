#include "SDLGfx.h"
#include "SDL.h"
#include "Color.h"
bool homer::SDLGfx::Init(const char* title, int w, int h) {
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {

		SDL_Log("%s", SDL_GetError());
		return false;
	}

	const int _x = SDL_WINDOWPOS_CENTERED;
	const int _y = SDL_WINDOWPOS_CENTERED;
	const Uint32 _flag = SDL_WINDOW_RESIZABLE;

	m_window = SDL_CreateWindow(title, _x, _y, w, h, _flag);
	if (m_window == nullptr) {
		SDL_Log("%s", SDL_GetError());
		return false;
	}

	m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);
	if (m_renderer == nullptr) {
		SDL_Log("%s", SDL_GetError());
		return false;
	}

	return true;
}

void homer::SDLGfx::Shutdown() {

	if (m_renderer != nullptr) {
		SDL_DestroyRenderer(m_renderer);
		m_renderer = nullptr;
	}
	if (m_window != nullptr) {
		SDL_DestroyWindow(m_window);
		m_window = nullptr;
	}
	SDL_Quit();
}

void homer::SDLGfx::Clear() {
	SDL_RenderClear(m_renderer);
}

void homer::SDLGfx::Present() {
	SDL_RenderPresent(m_renderer);
}

void homer::SDLGfx::SetColor(const Color& color){

	SDL_SetRenderDrawColor(m_renderer, color.red, color.green, color.blue, color.alpha);
}



void homer::SDLGfx::DrawRect(float x, float y, float w, float h, const Color& color){
	SetColor(color);

	const SDL_Rect _rect = {
		static_cast<int>(x),
		static_cast<int>(y),
		static_cast<int>(w),
		static_cast<int>(h)
	};
	SDL_RenderDrawRect(m_renderer, &_rect);
}

void homer::SDLGfx::FillRect(float x, float y, float w, float h, const Color& color){
	SetColor(color);
	const SDL_Rect _rect = {
		static_cast<int>(x),
		static_cast<int>(y),
		static_cast<int>(w),
		static_cast<int>(h)
	};
	SDL_RenderFillRect(m_renderer, &_rect);
}

void homer::SDLGfx::DrawTexture(float x, float y, float w, float h, const char* filepath){

}

void homer::SDLGfx::DrawText(float x, float y, float w, float h, const char* texte){

}
