#pragma once
#include "IPlayerState.h"

namespace pacman {
	/// <summary>
	/// État Death : Pacman joue son animation de mort, puis le niveau recommence.
	/// </summary>
	class DeathState final : public IPlayerState {
	public:
		virtual void OnEnter(Player* player) override;
		virtual void Execute(Player* player, float dt) override;
		virtual void OnExit(Player* player) override;
	};
}
