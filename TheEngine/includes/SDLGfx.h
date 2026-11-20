#pragma once
#include "IGfx.h"
#include <unordered_map>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;
struct TTF_Font;
namespace homer {
	class SDLGfx final : public IGfx {
	public:
		virtual ~SDLGfx() = default;
		virtual bool Init(const char* title, int w, int h) override;
		virtual void Shutdown() override;
		virtual void SetColor(const Color& color) override;
		virtual void Clear() override;
		virtual void Present() override;
		virtual void DrawRect(float x, float y, float w, float h, const Color& color) override;
		virtual void FillRect(float x, float y, float w, float h, const Color& color) override;
		virtual void DrawLine(float x1, float y1, float x2, float y2, const Color& color) override;
		virtual void DrawPoint(float x, float y, const Color& color) override;
		virtual void DrawCircle(float x, float y, float r, const Color& color) override;
		virtual size_t LoadTexture(const std::string& filename) override;
		virtual void DrawTexture(size_t id, const RectI& src, const RectF& dst, double angle, const Flip& flip, const Color& color) override;
		virtual void DrawTexture(size_t id, const RectF& dst, const Color& color) override;
		virtual void DrawTexture(size_t id, const Color& color) override;
		virtual void GetTextureSize(size_t id, int* w, int* h) override;
		virtual size_t LoadFont(const std::string& filename, int fontSize) override;
		virtual void DrawString(const std::string& text, size_t fontId, float x, float y, const Color& color) override;
		virtual void GetTextSize(const std::string& text, size_t fontId, int* w, int* h) override;
	private:
		SDL_Window* m_window = nullptr;
		SDL_Renderer* m_renderer = nullptr;
	
		std::unordered_map<size_t, SDL_Texture*> m_textureCache;
		std::unordered_map<size_t, TTF_Font*> m_fontCache;
	};
}