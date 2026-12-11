#include "Player.h"
#include "Animation.h"
#include "Entity.h"
#include "IInput.h"
#include "IAudioFX.h"
#include "ILogger.h"
#include "ICollision.h"
#include "WorldService.h"
#include "NormalState.h"
#include "HuntingState.h"
#include "DeathState.h"

namespace {
	const float TURN_TOLERANCE = 6.0f;
}

pacman::Player::Player(homer::Entity* parent, float size, float speed)
	: homer::Component(parent),
	m_speed(speed) {
	if (m_entity != nullptr) {
		m_entity->SetSize(size, size);
		SetupAnimation();
	}

	m_states.emplace("normal", new NormalState());
	m_states.emplace("hunting", new HuntingState());
	m_states.emplace("death", new DeathState());
	ChangeState("normal");
}

pacman::Player::~Player() {
	for (auto& pair : m_states) {
		delete pair.second;
	}
	m_states.clear();
	m_currentState = nullptr;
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

	if (!m_dead) {
		ReadInput();
		const bool moved = UpdateMovement(dt);
		UpdateAnimation(moved);
	}

	if (m_currentState != nullptr) {
		m_currentState->Execute(this, dt);
	}
}

void pacman::Player::Destroy() {
}

void pacman::Player::ChangeState(const std::string& state) {
	auto it = m_states.find(state);
	if (it == m_states.end() || m_currentState == it->second) {
		return;
	}

	if (m_currentState != nullptr) {
		m_currentState->OnExit(this);
	}
	m_currentState = it->second;
	m_currentState->OnEnter(this);
}

void pacman::Player::Die() {
	if (m_dead) {
		return;
	}
	ChangeState("death");
}

void pacman::Player::PlayDeathAnimation() {
	if (m_animation == nullptr) {
		return;
	}

	m_dead = true;
	m_deathPlaying = true;
	m_animation->SetColor(homer::Color::White);
	m_animation->SetOffset(488, 0);
	m_animation->InitAnimation(12, 16, 16);
	m_animation->AddClip("death", 0, 12, 0.1f);
	m_animation->Play("death", false);
	Audio().StopMusic();
}

bool pacman::Player::IsDeathAnimationFinished() const {
	return m_deathPlaying && m_animation != nullptr && !m_animation->IsPlaying();
}

void pacman::Player::RestartLevel() {
	if (m_restarting) {
		return;
	}
	m_restarting = true;
	World().Load("Game");
}

void pacman::Player::StartHunting() {
	if (IsHunting()) {
		ResetHuntingTimer();
		
		Logger().Log("Pacman : Hunting relance");
		return;
	}
	ChangeState("hunting");
}

void pacman::Player::SetTint(const homer::Color& color) {
	if (m_animation != nullptr) {
		m_animation->SetColor(color);
	}
}

void pacman::Player::ResetHuntingTimer() {
	m_huntingTimer = m_huntingDuration;
}

void pacman::Player::TickHuntingTimer(float dt) {
	m_huntingTimer -= dt;
	if (m_huntingTimer < 0.0f) {
		m_huntingTimer = 0.0f;
	}
}

bool pacman::Player::IsHuntingFinished() const {
	return m_huntingTimer <= 0.0f;
}

bool pacman::Player::IsHunting() const {
	auto it = m_states.find("hunting");
	return it != m_states.end() && m_currentState == it->second;
}

void pacman::Player::Log(const std::string& message) {
	Logger().Log(message.c_str());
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
