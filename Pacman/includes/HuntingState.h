#pragma once
#include "IPlayerState.h"

namespace pacman {
	/// <summary>
	/// État Hunting : Pacman devient bleu temporairement après avoir mangé une SpecialBall.
	/// Revient automatiquement à Normal quand le timer expire.
	/// </summary>
	class HuntingState final : public IPlayerState {
	public:
		virtual void OnEnter(Player* player) override;
		virtual void Execute(Player* player, float dt) override;
		virtual void OnExit(Player* player) override;
	};
}
