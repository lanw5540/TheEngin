#pragma once
#include "IGfx.h"

struct SDL_Window;
struct SDL_Renderer;
struct Color;

class SDLGfx final : public IGfx {
public:
	virtual int Init(const char* title, int w, int h) override;
	virtual void Shutdown() override;
	virtual ~SDLGfx() = default;
	virtual void SetColor(const Color& color);
	virtual void Clear();
	virtual void Present();
	virtual void DrawRect(float x, float y, float w, float h, const Color& color);
private:
	SDL_Renderer* m_renderer;
	SDL_Window* m_window;
	Color* m_color;
};