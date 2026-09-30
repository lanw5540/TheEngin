#pragma once


namespace homer {
	class Color;
	class IGfx {
	public:

		virtual ~IGfx() = default;
		virtual bool Init(const char* title, int w, int h) = 0;
		virtual void Shutdown() = 0;
		virtual void Clear() = 0;
		virtual void Present() = 0;
		virtual void SetColor(const Color& color) = 0;
		virtual void DrawRect(float x, float y, float w, float h, const Color& color) = 0;
		virtual void FillRect(float x, float y, float w, float h, const Color& color) = 0;
	};
}