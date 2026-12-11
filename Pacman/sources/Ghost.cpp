#include "Ghost.h"
#include "Player.h"
#include "BallController.h"
#include "Entity.h"
#include "Sprite.h"
#include "ICollision.h"
#include "ILogger.h"
#include "IAudioFX.h"
#include "WorldService.h"
#include <cmath>

namespace {
	const float GHOST_SIZE = 18.0f;
	const int SPRITE_ORIGIN_X = 456;
	const int SPRITE_ORIGIN_Y = 64;
	const int FRAME_SIZE = 16;
	const int FRIGHT_BLUE_X = 584;
	const int FRIGHT_WHITE_X = 616;
	const float ANIM_DELAY = 0.12f;
	const float FLASH_WINDOW = 2.0f;
	const float HIT_RADIUS_SCALE = 0.4f;
	const int GHOST_POINTS = 200;
}

pacman::Ghost::Ghost(
	homer::Entity* parent,
	int colorIndex,
	float tileW,
	float tileH,
	float mapOffsetX,
	float mapOffsetY,
	int doorRow,
	int doorMinCol,
	int doorMaxCol,
	const std::string& playerName
)
	: homer::Component(parent),
	m_colorIndex(colorIndex < 0 ? 0 : colorIndex),
	m_tileW(tileW > 0.0f ? tileW : 20.0f),
	m_tileH(tileH > 0.0f ? tileH : 20.0f),
	m_offsetX(mapOffsetX),
	m_offsetY(mapOffsetY),
	m_doorRow(doorRow),
	m_doorMinCol(doorMinCol),
	m_doorMaxCol(doorMaxCol),
	m_insideHouse(doorRow >= 0),
	m_playerName(playerName) {
	if (m_entity != nullptr) {
		m_entity->SetSize(GHOST_SIZE, GHOST_SIZE);
		SetupSprite();
	}
	m_machine.ChangeState(this, "pursuit");
}

void pacman::Ghost::SetupSprite() {
	m_sprite = m_entity->AddComponent<homer::Sprite>("assets/image/PacManAsset.png");
	m_spriteY = SPRITE_ORIGIN_Y + (m_colorIndex % 4) * FRAME_SIZE;
	RefreshSprite();
}

void pacman::Ghost::Start() {
	if (m_entity == nullptr) {
		return;
	}

	EnsurePlayer();
	m_spawnX = m_entity->GetX();
	m_spawnY = m_entity->GetY();
	const float cx = m_spawnX + m_entity->GetWidth() * 0.5f;
	const float cy = m_spawnY + m_entity->GetHeight() * 0.5f;
	m_spawnCol = static_cast<int>((cx - m_offsetX) / m_tileW);
	m_spawnRow = static_cast<int>((cy - m_offsetY) / m_tileH);
	m_deathSound = Audio().LoadSound("assets/audio/GhostDeathSound.mp3");

	LeaveHouse();
	RefreshSprite();
	Logger().Log("Fantome demarre");
}

void pacman::Ghost::Update(float dt) {
	if (m_entity == nullptr) {
		return;
	}
	EnsurePlayer();
	if (IsPlayerDead()) {
		return;
	}
	TryHitPlayer();
	if (IsPlayerDead()) {
		return;
	}
	m_machine.Update(this, dt);
}

void pacman::Ghost::TryHitPlayer() {
	if (m_player == nullptr || m_entity == nullptr || IsDead()) {
		return;
	}

	Player* player = m_player->GetComponent<Player>();
	if (player == nullptr || player->IsDead()) {
		return;
	}

	const float gx = m_entity->GetX() + m_entity->GetWidth() * 0.5f;
	const float gy = m_entity->GetY() + m_entity->GetHeight() * 0.5f;
	const float px = m_player->GetX() + m_player->GetWidth() * 0.5f;
	const float py = m_player->GetY() + m_player->GetHeight() * 0.5f;
	const float radius = m_entity->GetWidth() * HIT_RADIUS_SCALE;
	if (!Collision().CircleVsCircle(gx, gy, radius, px, py, radius)) {
		return;
	}

	if (player->IsHunting()) {
		homer::Entity* board = World().Find("Balls");
		if (board != nullptr) {
			BallController* balls = board->GetComponent<BallController>();
			if (balls != nullptr) {
				balls->AddScore(GHOST_POINTS);
			}
		}
		ChangeState("death");
	} else {
		player->Die();
	}
}

bool pacman::Ghost::IsPlayerDead() const {
	if (m_player == nullptr) {
		return false;
	}
	Player* player = m_player->GetComponent<Player>();
	return player != nullptr && player->IsDead();
}

void pacman::Ghost::TeleportToSpawn() {
	if (m_entity == nullptr) {
		return;
	}
	m_entity->SetPosition(m_spawnX, m_spawnY);
	m_col = m_spawnCol;
	m_row = m_spawnRow;
	m_targetCol = m_spawnCol;
	m_targetRow = m_spawnRow;
	m_destX = m_spawnX;
	m_destY = m_spawnY;
	m_dirX = 0;
	m_dirY = -1;
	m_moving = false;
	m_insideHouse = true;
}

void pacman::Ghost::LeaveHouse() {
	if (m_entity == nullptr) {
		return;
	}
	m_col = m_spawnCol;
	m_row = m_spawnRow;
	m_dirX = 0;
	m_dirY = -1;
	m_insideHouse = (m_doorRow >= 0);

	if (m_insideHouse && CanOccupy(m_col, m_row - 1)) {
		BeginMoveTo(m_col, m_row - 1);
		m_moving = true;
	} else {
		m_targetCol = m_col;
		m_targetRow = m_row;
		m_moving = true;
		PickNext(false);
	}
}

void pacman::Ghost::StartRespawnTimer(float duration) {
	m_respawnTimer = (duration > 0.0f) ? duration : 0.0f;
}

void pacman::Ghost::TickRespawnTimer(float dt) {
	m_respawnTimer -= dt;
	if (m_respawnTimer < 0.0f) {
		m_respawnTimer = 0.0f;
	}
}

bool pacman::Ghost::IsRespawnFinished() const {
	return m_respawnTimer <= 0.0f;
}

void pacman::Ghost::PlayEatenSound() {
	Audio().PlaySFX(m_deathSound, 0);
}

void pacman::Ghost::ChangeState(const std::string& state) {
	m_machine.ChangeState(this, state);
}

void pacman::Ghost::SetSpeed(float speed) {
	m_speed = (speed > 0.0f) ? speed : 0.0f;
}

void pacman::Ghost::SetFrightened(bool frightened) {
	m_frightened = frightened;
}

void pacman::Ghost::ReverseDirection() {
	if (!m_moving || m_insideHouse) {
		return;
	}
	if (m_col == m_targetCol && m_row == m_targetRow) {
		return;
	}

	const int goCol = m_col;
	const int goRow = m_row;
	if (!CanOccupy(goCol, goRow)) {
		return;
	}

	m_col = m_targetCol;
	m_row = m_targetRow;
	m_dirX = (goCol == m_col) ? 0 : (goCol > m_col ? 1 : -1);
	m_dirY = (goRow == m_row) ? 0 : (goRow > m_row ? 1 : -1);
	BeginMoveTo(goCol, goRow);
}

void pacman::Ghost::RefreshSprite() {
	UpdateSprite(0.0f);
}

bool pacman::Ghost::IsDead() const {
	return m_machine.IsState("death");
}

bool pacman::Ghost::IsPlayerHunting() const {
	if (m_player == nullptr) {
		return false;
	}
	Player* player = m_player->GetComponent<Player>();
	return player != nullptr && player->IsHunting();
}

void pacman::Ghost::UpdateMovement(float dt, bool flee) {
	if (m_entity == nullptr || !m_moving) {
		UpdateSprite(dt);
		return;
	}

	const float x = m_entity->GetX();
	const float y = m_entity->GetY();
	const float dx = m_destX - x;
	const float dy = m_destY - y;
	const float distSq = dx * dx + dy * dy;
	const float step = m_speed * dt;

	if (distSq <= step * step) {
		m_entity->SetPosition(m_destX, m_destY);
		m_col = m_targetCol;
		m_row = m_targetRow;
		if (m_doorRow >= 0 && m_row < m_doorRow) {
			m_insideHouse = false;
		}
		PickNext(flee);
	} else if (distSq > 0.0f) {
		const float dist = std::sqrt(distSq);
		m_entity->SetPosition(x + dx / dist * step, y + dy / dist * step);
	}

	UpdateSprite(dt);
}

void pacman::Ghost::Log(const std::string& message) {
	Logger().Log(message.c_str());
}

void pacman::Ghost::EnsurePlayer() {
	if (m_player == nullptr) {
		m_player = World().Find(m_playerName);
	}
}

void pacman::Ghost::BeginMoveTo(int col, int row) {
	m_targetCol = col;
	m_targetRow = row;
	const float w = m_entity->GetWidth();
	const float h = m_entity->GetHeight();
	m_destX = m_offsetX + static_cast<float>(col) * m_tileW + (m_tileW - w) * 0.5f;
	m_destY = m_offsetY + static_cast<float>(row) * m_tileH + (m_tileH - h) * 0.5f;
}

bool pacman::Ghost::IsDoor(int col, int row) const {
	return m_doorRow >= 0
		&& row == m_doorRow
		&& col >= m_doorMinCol
		&& col <= m_doorMaxCol;
}

bool pacman::Ghost::CanOccupy(int col, int row) const {
	if (m_entity == nullptr) {
		return false;
	}
	if (!m_insideHouse && IsDoor(col, row)) {
		return false;
	}

	const float w = m_entity->GetWidth();
	const float h = m_entity->GetHeight();
	const float x = m_offsetX + static_cast<float>(col) * m_tileW + (m_tileW - w) * 0.5f;
	const float y = m_offsetY + static_cast<float>(row) * m_tileH + (m_tileH - h) * 0.5f;
	return !Collision().IsCollidingWithMap(x, y, w, h);
}

void pacman::Ghost::PickNext(bool flee) {
	if (m_insideHouse && CanOccupy(m_col, m_row - 1)) {
		m_dirX = 0;
		m_dirY = -1;
		BeginMoveTo(m_col, m_row - 1);
		return;
	}

	const int options[4][2] = {
		{ 1, 0 },
		{ -1, 0 },
		{ 0, -1 },
		{ 0, 1 }
	};

	float targetX = 0.0f;
	float targetY = 0.0f;
	GetPlayerCenter(targetX, targetY);

	const int backX = -m_dirX;
	const int backY = -m_dirY;
	const bool hasDir = (m_dirX != 0 || m_dirY != 0);

	bool found = false;
	float bestScore = 0.0f;
	int bestX = 0;
	int bestY = 0;

	for (int i = 0; i < 4; ++i) {
		const int index = (i + (m_colorIndex % 4)) % 4;
		const int dx = options[index][0];
		const int dy = options[index][1];
		if (hasDir && dx == backX && dy == backY) {
			continue;
		}

		const int nextCol = m_col + dx;
		const int nextRow = m_row + dy;
		if (!CanOccupy(nextCol, nextRow)) {
			continue;
		}

		const float destCx = m_offsetX + static_cast<float>(nextCol) * m_tileW + m_tileW * 0.5f;
		const float destCy = m_offsetY + static_cast<float>(nextRow) * m_tileH + m_tileH * 0.5f;
		const float diffX = destCx - targetX;
		const float diffY = destCy - targetY;
		const float score = diffX * diffX + diffY * diffY;
		const bool straight = (dx == m_dirX && dy == m_dirY);

		bool better = false;
		if (!found) {
			better = true;
		} else if (std::fabs(score - bestScore) <= 1.0f) {
			better = straight;
		} else if (flee) {
			better = score > bestScore;
		} else {
			better = score < bestScore;
		}

		if (better) {
			found = true;
			bestScore = score;
			bestX = dx;
			bestY = dy;
		}
	}

	if (!found && hasDir && CanOccupy(m_col + backX, m_row + backY)) {
		bestX = backX;
		bestY = backY;
		found = true;
	}

	if (!found) {
		m_dirX = 0;
		m_dirY = 0;
		BeginMoveTo(m_col, m_row);
		return;
	}

	m_dirX = bestX;
	m_dirY = bestY;
	BeginMoveTo(m_col + bestX, m_row + bestY);
}

void pacman::Ghost::GetPlayerCenter(float& x, float& y) const {
	if (m_player != nullptr) {
		x = m_player->GetX() + m_player->GetWidth() * 0.5f;
		y = m_player->GetY() + m_player->GetHeight() * 0.5f;
		return;
	}
	x = m_entity->GetX();
	y = m_entity->GetY();
}

float pacman::Ghost::GetPlayerHuntingTimeLeft() const {
	if (m_player == nullptr) {
		return 0.0f;
	}
	Player* player = m_player->GetComponent<Player>();
	if (player == nullptr) {
		return 0.0f;
	}
	return player->GetHuntingTimeLeft();
}

void pacman::Ghost::UpdateSprite(float dt) {
	if (m_sprite == nullptr) {
		return;
	}

	if (dt > 0.0f) {
		m_animTime += dt;
		if (m_animTime >= ANIM_DELAY) {
			m_animTime = 0.0f;
			m_frame = 1 - m_frame;
		}
	}

	int srcX = SPRITE_ORIGIN_X;
	int srcY = m_spriteY;

	if (m_frightened) {
		srcY = SPRITE_ORIGIN_Y;
		bool white = false;
		const float left = GetPlayerHuntingTimeLeft();
		if (left > 0.0f && left < FLASH_WINDOW) {
			white = (static_cast<int>(left * 5.0f) % 2) == 0;
		}
		srcX = (white ? FRIGHT_WHITE_X : FRIGHT_BLUE_X) + m_frame * FRAME_SIZE;
	} else {
		int facing = 0;
		if (m_dirX < 0) {
			facing = 2;
		} else if (m_dirY < 0) {
			facing = 4;
		} else if (m_dirY > 0) {
			facing = 6;
		}
		srcX = SPRITE_ORIGIN_X + (facing + m_frame) * FRAME_SIZE;
	}

	m_sprite->SetSource(srcX, srcY, FRAME_SIZE, FRAME_SIZE);
}
