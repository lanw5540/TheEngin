#include "NormalState.h"
#include "Player.h"
#include "Color.h"

void pacman::NormalState::OnEnter(Player* player) {
	if (player == nullptr) {
		return;
	}
	player->SetTint(homer::Color::White);
	player->Log("Pacman : etat Normal");
}

void pacman::NormalState::Execute(Player* player, float dt) {
	(void)player;
	(void)dt;
}

void pacman::NormalState::OnExit(Player* player) {
	(void)player;
}
