#include "Player.h"
#include "Animation.h"
#include "Entity.h"
#include "IInput.h"
#include "IAudioFX.h"
#include "ILogger.h"
#include "ICollision.h"

namespace {
	
	const float TURN_TOLERANCE = 6.0f;
}

pacman::Player::Player(homer::Entity* parent, float size, float speed)
	: homer::Component(parent),
	m_speed(speed) {
	if(m_entity != nullptr) {
		m_entity->SetSize(size, size);
		SetupAnimation();
	}
}

void pacman::Player::SetupAnimation() {
	m_animation = m_entity->AddComponent<homer::Animation>("assets/image/PacManAsset.png");
	m_animation->SetOffset(456, 0);
	m_animation->InitAnimation(3, 16, 16);
	m_animation->AddClip("right", 0, 3, 0.08f);
	m_animation->AddClip("left", 3, 3, 0.08f);
	m_animation->AddClip("up", 6, 3, 0.08f);
	m_animation->AddClip("down", 9, 3, 0.08f);
}

void pacman::Player::Start() {
	if (m_animation != nullptr) {
		m_animation->Play("right", true);
		m_animation->Stop();
	}

	m_musicId = Audio().LoadMusic("assets/audio/MusicBackground.mp3");
	Audio().SetVolume(30);
	Audio().PlayMusic(m_musicId);

	Logger().Log("Player demarre");
}

void pacman::Player::Update(float dt) {
	if (m_entity == nullptr) {
		return;
	}

	ReadInput();
	const bool moved = UpdateMovement(dt);
	UpdateAnimation(moved);
}

void pacman::Player::Destroy() {
	//Audio().StopMusic();
}

void pacman::Player::ReadInput() {
	const homer::IInput& input = Input();

	
	if (input.IsKeyDown(homer::EKey::EKEY_LEFT)) {
		m_wantedX = -1.0f;
		m_wantedY = 0.0f;
	}
	if (input.IsKeyDown(homer::EKey::EKEY_RIGHT)) {
		m_wantedX = 1.0f;
		m_wantedY = 0.0f;
	}
	if (input.IsKeyDown(homer::EKey::EKEY_UP)) {
		m_wantedX = 0.0f;
		m_wantedY = -1.0f;
	}
	if (input.IsKeyDown(homer::EKey::EKEY_DOWN)) {
		m_wantedX = 0.0f;
		m_wantedY = 1.0f;
	}
}

bool pacman::Player::UpdateMovement(float dt) {
	if (m_wantedX == 0.0f && m_wantedY == 0.0f) {
		return false;
	}

	const float step = m_speed * dt;
	bool moved = false;

	
	if (m_wantedX != m_dirX || m_wantedY != m_dirY) {
		if (TryMove(m_wantedX, m_wantedY, step)) {
			m_dirX = m_wantedX;
			m_dirY = m_wantedY;
			moved = true;
		} else if (TryAlignForTurn(m_wantedX, m_wantedY, step)) {
			
			moved = true;
		}
	}

	
	if (!moved && (m_dirX != 0.0f || m_dirY != 0.0f)) {
		moved = TryMove(m_dirX, m_dirY, step);
	}

	return moved;
}

void pacman::Player::UpdateAnimation(bool moved) {
	if (m_animation == nullptr) {
		return;
	}
	if (!moved) {
		m_animation->Stop();
		return;
	}

	
	const bool hasDir = (m_dirX != 0.0f || m_dirY != 0.0f);
	const float dirX = hasDir ? m_dirX : m_wantedX;
	const float dirY = hasDir ? m_dirY : m_wantedY;

	if (dirX < 0.0f) {
		m_animation->Play("left", true);
	} else if (dirX > 0.0f) {
		m_animation->Play("right", true);
	} else if (dirY < 0.0f) {
		m_animation->Play("up", true);
	} else if (dirY > 0.0f) {
		m_animation->Play("down", true);
	}
}

bool pacman::Player::TryMove(float dirX, float dirY, float step) {
	const float w = m_entity->GetWidth();
	const float h = m_entity->GetHeight();
	const float x = m_entity->GetX();
	const float y = m_entity->GetY();

	
	for (float s = step; s > 0.05f; s *= 0.5f) {
		const float nextX = x + dirX * s;
		const float nextY = y + dirY * s;
		if (!Collision().IsCollidingWithMap(nextX, nextY, w, h)) {
			m_entity->SetPosition(nextX, nextY);
			return true;
		}
	}
	return false;
}

bool pacman::Player::TryAlignForTurn(float dirX, float dirY, float step) {
	const float w = m_entity->GetWidth();
	const float h = m_entity->GetHeight();
	const float x = m_entity->GetX();
	const float y = m_entity->GetY();

	
	const float perpX = (dirX != 0.0f) ? 0.0f : 1.0f;
	const float perpY = (dirY != 0.0f) ? 0.0f : 1.0f;

	for (float offset = 1.0f; offset <= TURN_TOLERANCE; offset += 1.0f) {
		for (float sign = -1.0f; sign <= 1.0f; sign += 2.0f) {
			const float testX = x + perpX * sign * offset + dirX * step;
			const float testY = y + perpY * sign * offset + dirY * step;
			if (!Collision().IsCollidingWithMap(testX, testY, w, h)) {
				const float shift = (offset < step) ? offset : step;
				const float newX = x + perpX * sign * shift;
				const float newY = y + perpY * sign * shift;
				if (!Collision().IsCollidingWithMap(newX, newY, w, h)) {
					m_entity->SetPosition(newX, newY);
					return true;
				}
			}
		}
	}
	return false;
}
