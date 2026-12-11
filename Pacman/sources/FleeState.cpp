#include "FleeState.h"
#include "Ghost.h"

namespace {
	const float FLEE_SPEED = 60.0f;
}

void pacman::FleeState::OnEnter(Ghost* ghost) {
	if (ghost == nullptr) {
		return;
	}
	ghost->SetSpeed(FLEE_SPEED);
	ghost->SetFrightened(true);
	ghost->ReverseDirection();
	ghost->RefreshSprite();
	ghost->Log("Fantome : etat Fuite");
}

void pacman::FleeState::Execute(Ghost* ghost, float dt) {
	if (ghost == nullptr) {
		return;
	}

	if (!ghost->IsPlayerHunting()) {
		ghost->ChangeState("pursuit");
		ghost->UpdateMovement(dt, false);
		return;
	}

	ghost->UpdateMovement(dt, true);
}

void pacman::FleeState::OnExit(Ghost* ghost) {
	(void)ghost;
}
