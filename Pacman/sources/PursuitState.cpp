#include "PursuitState.h"
#include "Ghost.h"

namespace {
	const float PURSUIT_SPEED = 105.0f;
}

void pacman::PursuitState::OnEnter(Ghost* ghost) {
	if (ghost == nullptr) {
		return;
	}
	ghost->SetSpeed(PURSUIT_SPEED);
	ghost->SetFrightened(false);
	ghost->ReverseDirection();
	ghost->RefreshSprite();
	ghost->Log("Fantome : etat Pursuit");
}

void pacman::PursuitState::Execute(Ghost* ghost, float dt) {
	if (ghost == nullptr) {
		return;
	}

	if (ghost->IsPlayerHunting()) {
		ghost->ChangeState("flee");
		ghost->UpdateMovement(dt, true);
		return;
	}

	ghost->UpdateMovement(dt, false);
}

void pacman::PursuitState::OnExit(Ghost* ghost) {
	(void)ghost;
}
