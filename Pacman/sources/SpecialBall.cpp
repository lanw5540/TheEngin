#include "SpecialBall.h"
#include "Entity.h"
#include "IAudioFX.h"

pacman::SpecialBall::SpecialBall(homer::Entity* parent, const homer::RectI& source, float size, int points)
	: Ball(parent, source, size, points) {
	
	m_soundId = Audio().LoadSound("assets/audio/PowerUp.mp3");
}

pacman::Ball* pacman::SpecialBall::Clone(homer::Entity* target) const {
	if (target == nullptr) {
		return nullptr;
	}
	return target->AddComponent<SpecialBall>(m_source, m_size, m_points);
}
