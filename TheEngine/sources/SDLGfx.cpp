#include "SDLGfx.h"
#include "SDL.h"
#include "Color.h"
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "Engine.h"
#include <cmath>

bool homer::SDLGfx::Init(const char* title, int w, int h) {
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {

		SDL_Log("%s", SDL_GetError());
		return false;
	}

	const int x = SDL_WINDOWPOS_CENTERED;
	const int y = SDL_WINDOWPOS_CENTERED;
	const Uint32 flag = SDL_WINDOW_RESIZABLE;

	m_window = SDL_CreateWindow(title, x, y, w, h, flag);
	if (m_window == nullptr) {
		SDL_Log("%s", SDL_GetError());
		return false;
	}

	m_renderer = SDL_CreateRenderer(m_window, -1, SDL_RENDERER_ACCELERATED);
	if (m_renderer == nullptr) {
		SDL_Log("%s", SDL_GetError());
		return false;
	}

	if (TTF_Init() != 0) {
		Engine::Get()->Logger().Error(TTF_GetError());
		return false;
	}

	return true;
}

void homer::SDLGfx::Shutdown() {
	for (auto& pair : m_textureCache) {
		if (pair.second != nullptr) {
			SDL_DestroyTexture(pair.second);
		}
	}
	m_textureCache.clear();

	for (auto& pair : m_fontCache) {
		if (pair.second != nullptr) {
			TTF_CloseFont(pair.second);
		}
	}
	m_fontCache.clear();

	if (m_renderer != nullptr) {
		SDL_DestroyRenderer(m_renderer);
		m_renderer = nullptr;
	}
	if (m_window != nullptr) {
		SDL_DestroyWindow(m_window);
		m_window = nullptr;
	}
	TTF_Quit();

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

	const SDL_Rect rect = {
		static_cast<int>(x),
		static_cast<int>(y),
		static_cast<int>(w),
		static_cast<int>(h)
	};
	SDL_RenderDrawRect(m_renderer, &rect);
}

void homer::SDLGfx::FillRect(float x, float y, float w, float h, const Color& color){
	SetColor(color);
	const SDL_Rect rect = {
		static_cast<int>(x),
		static_cast<int>(y),
		static_cast<int>(w),
		static_cast<int>(h)
	};
	SDL_RenderFillRect(m_renderer, &rect);
}

void homer::SDLGfx::DrawLine(float x1, float y1, float x2, float y2, const Color& color){
	SetColor(color);
	SDL_RenderDrawLine(m_renderer, static_cast<int>(x1), static_cast<int>(y1), static_cast<int>(x2), static_cast<int>(y2));
}

void homer::SDLGfx::DrawPoint(float x, float y, const Color& color) {
	SetColor(color);
	SDL_RenderDrawPoint(m_renderer, static_cast<int>(x), static_cast<int>(y));
}

void homer::SDLGfx::DrawCircle(float x, float y, float r, const Color& color) {
	double angle = 0.0;
	while (angle < 6.3) {
		const float tx = static_cast<float>(x + r * std::cos(angle));
		const float ty = static_cast<float>(y + r * std::sin(angle));
		DrawPoint(tx, ty, color);
		angle += 0.01;
	}
}

size_t homer::SDLGfx::LoadTexture(const std::string& filename){

	const size_t textureId = std::hash<std::string>()(filename);

	if (m_textureCache.count(textureId) > 0) {
		return textureId;
	}
	SDL_Texture* texture = IMG_LoadTexture(m_renderer, filename.c_str());
	if (texture == nullptr) {
		Engine::Get()->Logger().Error(IMG_GetError());
		return 0;
	}
	
	SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
	m_textureCache[textureId] = texture;
	return textureId;
}

void homer::SDLGfx::DrawTexture(size_t id, const RectI& src, const RectF& dst, double angle, const Flip& flip, const Color& color){
	if (m_textureCache.count(id) == 0) {
		return;
	}
	SDL_Texture* texture = m_textureCache[id];
	
	SDL_SetTextureColorMod(texture, color.red, color.green, color.blue);
	SDL_SetTextureAlphaMod(texture, color.alpha);
	
	int flipFlags = SDL_FLIP_NONE;
	if (flip.h) { flipFlags |= SDL_FLIP_HORIZONTAL; }
	if (flip.v) { flipFlags |= SDL_FLIP_VERTICAL; }
	const SDL_Rect Fsrc = { src.x, src.y, src.w, src.h };
	const SDL_Rect Fdst = {
		static_cast<int>(dst.x),
		static_cast<int>(dst.y),
		static_cast<int>(dst.w),
		static_cast<int>(dst.h)
	};
	
	SDL_RenderCopyEx(m_renderer, texture, &Fsrc, &Fdst, angle, nullptr,
		static_cast<SDL_RendererFlip>(flipFlags));
}

void homer::SDLGfx::DrawTexture(size_t id, const RectF& dst, const Color& color){
	int w = 0;
	int h = 0;
	GetTextureSize(id, &w, &h);
	const RectI src = { 0, 0, w, h };
	DrawTexture(id, src, dst, 0.0, Flip(), color);
}

void homer::SDLGfx::DrawTexture(size_t id, const Color& color){
	int winW = 0;
	int winH = 0;
	SDL_GetRendererOutputSize(m_renderer, &winW, &winH);
	const RectF dst = {
		0.0f, 0.0f,
		static_cast<float>(winW),
		static_cast<float>(winH)
	};
	DrawTexture(id, dst, color);
}

void homer::SDLGfx::GetTextureSize(size_t id, int* w, int* h){
	if (m_textureCache.count(id) > 0) {
		SDL_QueryTexture(m_textureCache[id], nullptr, nullptr, w, h);
		return;
	}
	if (w != nullptr) { *w = 0; }
	if (h != nullptr) { *h = 0; }
}

size_t homer::SDLGfx::LoadFont(const std::string& filename, int fontSize){
	const size_t fontId = std::hash<std::string>()(filename + std::to_string(fontSize));
	
	if (m_fontCache.count(fontId) > 0) {
		return fontId;
	}
	TTF_Font* font = TTF_OpenFont(filename.c_str(), fontSize);
	if (font == nullptr) {
		Engine::Get()->Logger().Error(TTF_GetError());
		return 0;
	}
	m_fontCache[fontId] = font;
	return fontId;
	
}

void homer::SDLGfx::DrawString(const std::string& text, size_t fontId, float x, float y, const Color& color){
	if (m_fontCache.count(fontId) == 0) {
		return;
	}
	TTF_Font* font = m_fontCache[fontId];
	const SDL_Color setColor = { color.red, color.green, color.blue, color.alpha };
	
	SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), setColor);
	if (surface == nullptr) {
		return;
	}
	SDL_Texture* texture = SDL_CreateTextureFromSurface(m_renderer, surface);
	if (texture != nullptr) {
		const SDL_Rect dst = {
			static_cast<int>(x),
			static_cast<int>(y),
			surface->w,
			surface->h
		};
		SDL_RenderCopy(m_renderer, texture, nullptr, &dst);
		SDL_DestroyTexture(texture);
	}
	SDL_FreeSurface(surface);
}

void homer::SDLGfx::GetTextSize(const std::string& text, size_t fontId, int* w, int* h){

	if (m_fontCache.count(fontId) > 0) {
		TTF_SizeText(m_fontCache[fontId], text.c_str(), w, h);
		return;
	}
	if (w != nullptr) { *w = 0; }//si la font nexiste pas evite leak
	if (h != nullptr) { *h = 0; }
}




