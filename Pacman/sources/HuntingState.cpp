#include "HuntingState.h"
#include "Player.h"
#include "Color.h"

void pacman::HuntingState::OnEnter(Player* player) {
	if (player == nullptr) {
		return;
	}
	player->ResetHuntingTimer();
	player->SetTint(homer::Color::White);
	player->Log("Pacman : etat Hunting");
}

void pacman::HuntingState::Execute(Player* player, float dt) {
	if (player == nullptr) {
		return;
	}

	player->TickHuntingTimer(dt);
	if (player->IsHuntingFinished()) {
		player->ChangeState("normal");
	}
}

void pacman::HuntingState::OnExit(Player* player) {
	(void)player;
}
