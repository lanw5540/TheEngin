#include "Controller.h"
#include "BulletComponent.h"
#include "Animation.h"
#include "Sprite.h"
#include "Entity.h"
#include "IInput.h"
#include "IAudioFX.h"
#include "ILogger.h"
#include "ICollision.h"
#include <string>

pacman::Controller::Controller(homer::Entity* parent, float speed)
	: homer::Component(parent),
	m_speed(speed) {
}

void pacman::Controller::Start() {
	
	if (m_entity != nullptr) {
		m_animation = m_entity->GetComponent<homer::Animation>();
		if (m_animation != nullptr) {
			m_animation->Play("right", true);
		}
	}

	m_musicId = Audio().LoadMusic("assets/audio/BackgroundMusic.mp3");
	m_sfxId = Audio().LoadSound("assets/audio/SwordSlash.mp3");
	Audio().SetVolume(50);
	Audio().PlayMusic(m_musicId);

	m_wasSpaceDown = Input().IsKeyDown(homer::EKey::EKEY_SPACE);
	Logger().Log("Controller demarre");
}

void pacman::Controller::Update(float dt) {
	if (m_entity == nullptr) {
		return;
	}

	const homer::IInput& input = Input();

	float moveX = 0.0f;
	float moveY = 0.0f;
	std::string clipName;

	if (input.IsKeyDown(homer::EKey::EKEY_LEFT)) {
		moveX -= 1.0f;
		m_dirX = -1.0f;
		m_dirY = 0.0f;
		clipName = "left";
	}
	if (input.IsKeyDown(homer::EKey::EKEY_RIGHT)) {
		moveX += 1.0f;
		m_dirX = 1.0f;
		m_dirY = 0.0f;
		clipName = "right";
	}
	if (input.IsKeyDown(homer::EKey::EKEY_UP)) {
		moveY -= 1.0f;
		m_dirX = 0.0f;
		m_dirY = -1.0f;
		clipName = "up";
	}
	if (input.IsKeyDown(homer::EKey::EKEY_DOWN)) {
		moveY += 1.0f;
		m_dirX = 0.0f;
		m_dirY = 1.0f;
		clipName = "down";
	}

	if (moveX != 0.0f || moveY != 0.0f) {
		const float w = m_entity->GetWidth();
		const float h = m_entity->GetHeight();

		if (moveX != 0.0f) {
			const float oldX = m_entity->GetX();
			const float nextX = oldX + moveX * m_speed * dt;
			if (!Collision().IsCollidingWithMap(nextX, m_entity->GetY(), w, h)) {
				m_entity->SetX(nextX);
			}
		}

		if (moveY != 0.0f) {
			const float oldY = m_entity->GetY();
			const float nextY = oldY + moveY * m_speed * dt;
			if (!Collision().IsCollidingWithMap(m_entity->GetX(), nextY, w, h)) {
				m_entity->SetY(nextY);
			}
		}

		if (m_animation != nullptr && !clipName.empty()) {
			m_animation->Play(clipName, true);
		}
	} else if (m_animation != nullptr) {
		m_animation->Stop();
	}

	//collision
	homer::Entity* bonusHit = nullptr;
	if (Collision().IsColliding("Bonus", m_entity->GetX(), m_entity->GetY(), m_entity->GetWidth(), m_entity->GetHeight(), m_entity, &bonusHit)) {
		if (bonusHit != nullptr) {
			Audio().PlaySFX(m_sfxId);
			Logger().Log("Collision Joueur et Bonus");
			DestroyEntity(bonusHit);
		}
	}

	//tirer
	const bool isSpaceDown = input.IsKeyDown(homer::EKey::EKEY_SPACE);
	if (isSpaceDown && !m_wasSpaceDown) {
		FireProjectile();
	}
	m_wasSpaceDown = isSpaceDown;
}

void pacman::Controller::Destroy() {
	Audio().StopMusic();
}

void pacman::Controller::FireProjectile() {
	Audio().PlaySFX(m_sfxId);

	++m_bulletCounter;
	const std::string bulletName = "Bullet_" + std::to_string(m_bulletCounter);
	homer::Entity* bullet = Instantiate(bulletName);

	const float bulletSize = 14.0f;
	const float spawnX = m_entity->GetX() + (m_entity->GetWidth() - bulletSize) * 0.5f;
	const float spawnY = m_entity->GetY() + (m_entity->GetHeight() - bulletSize) * 0.5f;
	bullet->SetPosition(spawnX, spawnY);
	bullet->SetSize(bulletSize, bulletSize);

	homer::Sprite* sprite = bullet->AddComponent<homer::Sprite>("assets/image/PacManAsset.png");
	sprite->SetSource(488, 0, 16, 16);

	bullet->AddComponent<BulletComponent>(m_dirX, m_dirY, 450.0f);
}
