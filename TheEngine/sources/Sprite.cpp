#include "Sprite.h"
#include "Entity.h"

homer::Sprite::Sprite(Entity* parent)
	: Component(parent) {
}

homer::Sprite::Sprite(Entity* parent, const std::string& filename)
	: Component(parent) {
	Load(filename);
}

void homer::Sprite::Load(const std::string& filename) {
	IGfx& gfx = Gfx();
	m_textureId = gfx.LoadTexture(filename);
	if (m_textureId != 0) {
		int texW = 0;
		int texH = 0;
		gfx.GetTextureSize(m_textureId, &texW, &texH);
		m_src = { 0, 0, texW, texH };
	}
}

void homer::Sprite::SetSource(int x, int y, int w, int h) {
	m_src = { x, y, w, h };
}

void homer::Sprite::SetSource(const RectI& src) {
	m_src = src;
}

void homer::Sprite::SetColor(const Color& color) {
	m_color = color;
}

void homer::Sprite::Draw() {
	if (m_textureId == 0 || m_entity == nullptr) {
		return;
	}

	RectF dst = m_entity->GetBounds();
	if (dst.w <= 0.0f) {
		dst.w = static_cast<float>(m_src.w);
	}
	if (dst.h <= 0.0f) {
		dst.h = static_cast<float>(m_src.h);
	}

	Gfx().DrawTexture(
		m_textureId,
		m_src,
		dst,
		m_entity->GetRotation(),
		m_entity->GetFlip(),
		m_color
	);
}
