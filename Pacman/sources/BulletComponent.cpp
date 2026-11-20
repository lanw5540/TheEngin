#include "BulletComponent.h"
#include "Entity.h"
#include "ILogger.h"
#include "ICollision.h"

pacman::BulletComponent::BulletComponent(homer::Entity* parent, float dirX, float dirY, float speed)
	: homer::Component(parent),
	m_dirX(dirX),
	m_dirY(dirY),
	m_speed(speed) {
}

void pacman::BulletComponent::Start() {
	Logger().Log("Projectile cree");
}

void pacman::BulletComponent::Update(float dt) {
	if (m_entity == nullptr) {
		return;
	}

	const float x = m_entity->GetX() + m_dirX * m_speed * dt;
	const float y = m_entity->GetY() + m_dirY * m_speed * dt;
	m_entity->SetPosition(x, y);

	
	homer::Entity* enemyHit = nullptr;
	if (Collision().IsColliding("Enemy", x, y, m_entity->GetWidth(), m_entity->GetHeight(), m_entity, &enemyHit)) {
		if (enemyHit != nullptr) {
			Logger().Log("Collision Projectile et Ennemi");
			DestroyEntity(enemyHit);
		}
		DestroyEntity(m_entity);
		return;
	}

	
	if (Collision().IsCollidingWithMap(x, y, m_entity->GetWidth(), m_entity->GetHeight())) {
		DestroyEntity(m_entity);
		return;
	}

	
	if (x + m_entity->GetWidth() < 0.0f || x > 800.0f || y + m_entity->GetHeight() < 0.0f || y > 608.0f) {
		DestroyEntity(m_entity);
	}
}

void pacman::BulletComponent::Destroy() {
	Logger().Log("Projectile detruit");
}
