#pragma once
#include "Component.h"
#include "IDrawable.h"
#include "Color.h"
#include <cstddef>
#include <string>

namespace pacman {
	/// <summary>
	/// Composant d'affichage de texte (IDrawable uniquement) positionné via son entité parente.
	/// </summary>
	class TextComponent final : public homer::Component, public homer::IDrawable {
	public:
		TextComponent(
			homer::Entity* parent,
			const std::string& text,
			const std::string& fontPath,
			int fontSize,
			const homer::Color& color
		);
		virtual ~TextComponent() = default;

		void SetText(const std::string& text) { m_text = text; }
		void SetBackground(bool enabled, const homer::Color& bgColor = homer::Color(0, 0, 0, 180));
		/// <summary>Centre le texte horizontalement dans la largeur donnée au Start.</summary>
		void CenterHorizontally(float areaWidth) { m_areaWidth = areaWidth; }

		virtual void Start() override;
		virtual void Draw() override;

	private:
		std::string m_text;
		std::string m_fontPath;
		int m_fontSize = 22;
		homer::Color m_color = homer::Color::White;
		size_t m_fontId = 0;

		bool m_hasBackground = false;
		homer::Color m_bgColor = homer::Color(0, 0, 0, 180);
		float m_areaWidth = 0.0f;
	};
}
