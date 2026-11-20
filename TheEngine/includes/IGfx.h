#pragma once
#include <cstddef>
#include <string>

namespace homer {
	class Color;

	struct Flip {
		bool h = false;
		bool v = false;
	};

	struct RectI {
		int x = 0;
		int y = 0;
		int w = 0;
		int h = 0;
	};

	struct RectF {
		float x = 0.0f;
		float y = 0.0f;
		float w = 0.0f;
		float h = 0.0f;
	};
	class IGfx {
	public:
		virtual ~IGfx() = default;
		virtual bool Init(const char* title, int w, int h) = 0;
		virtual void Shutdown() = 0;
		virtual void SetColor(const Color& color) = 0;
		virtual void Clear() = 0;
		virtual void Present() = 0;
		virtual void DrawRect(float x, float y, float w, float h, const Color& color) = 0;
		virtual void FillRect(float x, float y, float w, float h, const Color& color) = 0;
		virtual void DrawLine(float x1, float y1, float x2, float y2, const Color& color) = 0;
		virtual void DrawPoint(float x, float y, const Color& color) = 0;
		virtual void DrawCircle(float x, float y, float r, const Color& color) = 0;
		virtual size_t LoadTexture(const std::string& filename) = 0;
		/// <summary>
		/// Dessine une texture à l'écran en utilisant l'identifiant de texture spécifié, la source et la destination des rectangles, l'angle de rotation, le retournement et la couleur.
		/// </summary>
		/// <param name="id"></param>
		/// <param name="src"></param>
		/// <param name="dst"></param>
		/// <param name="angle"></param>
		/// <param name="flip"></param>
		/// <param name="color"></param>
		virtual void DrawTexture(size_t id, const RectI& src, const RectF& dst, double angle, const Flip& flip, const Color& color) = 0;
		virtual void DrawTexture(size_t id, const RectF& dst, const Color& color) = 0;
		virtual void DrawTexture(size_t id, const Color& color) = 0;
		virtual void GetTextureSize(size_t id, int* w, int* h) = 0;
		/// <summary>
		/// Charge une police de caractères à partir d'un fichier et d'une taille spécifiée, et retourne un identifiant unique pour cette police.
		/// </summary>
		/// <param name="filename"></param>
		/// <param name="fontSize"></param>
		/// <returns></returns>
		virtual size_t LoadFont(const std::string& filename, int fontSize) = 0;
		/// <summary>
		/// Dessine une chaîne de caractères à l'écran en utilisant la police spécifiée, à la position (x, y) et avec la couleur donnée.
		/// </summary>
		/// <param name="text"></param>
		/// <param name="fontId"></param>
		/// <param name="x"></param>
		/// <param name="y"></param>
		/// <param name="color"></param>
		virtual void DrawString(const std::string& text, size_t fontId, float x, float y, const Color& color) = 0;
		/// <summary>
		/// Retourne la largeur et la hauteur d'une chaîne de caractères lorsqu'elle est rendue avec la police spécifiée. Les valeurs sont renvoyées via les pointeurs w et h.
		/// </summary>
		/// <param name="text"></param>
		/// <param name="fontId"></param>
		/// <param name="w"></param>
		/// <param name="h"></param>
		virtual void GetTextSize(const std::string& text, size_t fontId, int* w, int* h) = 0;
	};
}