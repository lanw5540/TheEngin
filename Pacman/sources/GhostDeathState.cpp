#include "GhostDeathState.h"
#include "Ghost.h"

namespace {
	const float RESPAWN_DELAY = 5.0f;
}

void pacman::GhostDeathState::OnEnter(Ghost* ghost) {
	if (ghost == nullptr) {
		return;
	}
	ghost->TeleportToSpawn();
	ghost->SetFrightened(false);
	ghost->RefreshSprite();
	ghost->StartRespawnTimer(RESPAWN_DELAY);
	ghost->PlayEatenSound();
	ghost->Log("Fantome : etat Mort");
}

void pacman::GhostDeathState::Execute(Ghost* ghost, float dt) {
	if (ghost == nullptr) {
		return;
	}

	ghost->TickRespawnTimer(dt);
	if (!ghost->IsRespawnFinished()) {
		return;
	}

	ghost->LeaveHouse();
	if (ghost->IsPlayerHunting()) {
		ghost->ChangeState("flee");
	} else {
		ghost->ChangeState("pursuit");
	}
}

void pacman::GhostDeathState::OnExit(Ghost* ghost) {
	(void)ghost;
}
