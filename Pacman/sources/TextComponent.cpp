#include "TextComponent.h"
#include "Entity.h"
#include "IGfx.h"

pacman::TextComponent::TextComponent(
	homer::Entity* parent,
	const std::string& text,
	const std::string& fontPath,
	int fontSize,
	const homer::Color& color
)
	: homer::Component(parent),
	m_text(text),
	m_fontPath(fontPath),
	m_fontSize(fontSize),
	m_color(color) {
}

void pacman::TextComponent::SetBackground(bool enabled, const homer::Color& bgColor) {
	m_hasBackground = enabled;
	m_bgColor = bgColor;
}

void pacman::TextComponent::Start() {
	m_fontId = Gfx().LoadFont(m_fontPath, m_fontSize);
	if (m_areaWidth > 0.0f && m_entity != nullptr && m_fontId != 0) {
		int width = 0;
		int height = 0;
		Gfx().GetTextSize(m_text, m_fontId, &width, &height);
		m_entity->SetX((m_areaWidth - static_cast<float>(width)) * 0.5f);
	}
}

void pacman::TextComponent::Draw() {
	if (m_entity == nullptr || m_fontId == 0) {
		return;
	}

	homer::IGfx& gfx = Gfx();
	const float x = m_entity->GetX();
	const float y = m_entity->GetY();

	if (m_hasBackground) {
		int w = 0;
		int h = 0;
		gfx.GetTextSize(m_text, m_fontId, &w, &h);
		gfx.FillRect(x - 8.0f, y - 4.0f, static_cast<float>(w) + 16.0f, static_cast<float>(h) + 8.0f, m_bgColor);
	}

	gfx.DrawString(m_text, m_fontId, x, y, m_color);
}
