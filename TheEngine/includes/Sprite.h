#pragma once
#include "Component.h"
#include "IDrawable.h"
#include "IGfx.h"
#include "Color.h"
#include <cstddef>
#include <string>

namespace homer {
	/// <summary>
	/// Composant d'affichage d'une texture à partir des transformations de son entité parente.
	/// </summary>
	class Sprite : public Component, public IDrawable {
	public:
		explicit Sprite(Entity* parent);
		Sprite(Entity* parent, const std::string& filename);
		virtual ~Sprite() = default;

		/// <summary>Charge une texture via le service graphique et initialise le rectangle source.</summary>
		void Load(const std::string& filename);

		void SetSource(int x, int y, int w, int h);
		void SetSource(const RectI& src);
		void SetColor(const Color& color);

		virtual void Draw() override;

	protected:
		size_t m_textureId = 0;
		RectI m_src = { 0, 0, 0, 0 };
		Color m_color = Color::White;
	};
}
