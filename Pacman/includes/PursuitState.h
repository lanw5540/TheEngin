#pragma once
#include "BaseGhostState.h"

namespace pacman {
	/// <summary>
	/// État Pursuit : le fantôme se déplace vers Pacman.
	/// Passe en Flee dès que Pacman est en chasse (SpecialBall).
	/// </summary>
	class PursuitState final : public IGhostState {
	public:
		virtual void OnEnter(Ghost* ghost) override;
		virtual void Execute(Ghost* ghost, float dt) override;
		virtual void OnExit(Ghost* ghost) override;
	};
}
