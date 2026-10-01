#pragma once
#include "IGfx.h"


struct SDL_Window;
struct SDL_Renderer;
namespace homer {
	class SDLGfx final : public IGfx {
	public:
		virtual ~SDLGfx() = default;
		virtual bool Init(const char* title, int w, int h) override;
		virtual void Shutdown() override;
		virtual void Clear() override;
		virtual void Present() override;
		virtual void SetColor(const Color& color) override;
		virtual void DrawRect(float x, float y, float w, float h, const Color& color) override;
		virtual void FillRect(float x, float y, float w, float h, const Color& color) override;
		virtual void DrawTexture(float x, float y, float w, float h, const char* filepath);
		virtual void DrawText(float x, float y, float w, float h, const char* texte);
	private:
		SDL_Window* m_window = nullptr;
		SDL_Renderer* m_renderer = nullptr;
	};
}