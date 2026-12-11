#pragma once
#include "BaseGhostState.h"

namespace pacman {
	/// <summary>
	/// État GhostDeath : le fantôme est téléporté à son spawn et attend avant de repartir.
	/// Pas d'animation de mort.
	/// </summary>
	class GhostDeathState final : public IGhostState {
	public:
		virtual void OnEnter(Ghost* ghost) override;
		virtual void Execute(Ghost* ghost, float dt) override;
		virtual void OnExit(Ghost* ghost) override;
	};
}
