#include "DeathState.h"
#include "Player.h"

void pacman::DeathState::OnEnter(Player* player) {
	if (player == nullptr) {
		return;
	}
	player->PlayDeathAnimation();
	player->Log("Pacman : etat Death");
}

void pacman::DeathState::Execute(Player* player, float dt) {
	(void)dt;
	if (player == nullptr) {
		return;
	}
	if (player->IsDeathAnimationFinished()) {
		player->RestartLevel();
	}
}

void pacman::DeathState::OnExit(Player* player) {
	(void)player;
}
