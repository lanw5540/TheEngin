#include "Ball.h"
#include "Entity.h"
#include "Sprite.h"
#include "IAudioFX.h"

pacman::Ball::Ball(homer::Entity* parent, const homer::RectI& source, float size, int points)
	: homer::Component(parent),
	m_source(source),
	m_size(size),
	m_points(points),
	m_soundId(0){
	if (m_entity != nullptr) {
		m_entity->SetSize(m_size, m_size);

		homer::Sprite* sprite = m_entity->AddComponent<homer::Sprite>("assets/image/PacManAsset.png");
		sprite->SetSource(m_source);

		m_soundId = Audio().LoadSound("assets/audio/CoinPickup.mp3");
		
	}
}

pacman::Ball* pacman::Ball::Clone(homer::Entity* target) const {
	if (target == nullptr) {
		return nullptr;
	}
	return target->AddComponent<Ball>(m_source, m_size, m_points);
}

void pacman::Ball::Collect() {
	if (m_collected) {
		return;
	}
	
	m_collected = true;
	OnCollected.Invoke(this);
	Audio().PlaySFX(m_soundId, 0);
}
