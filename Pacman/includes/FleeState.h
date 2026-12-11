#pragma once
#include "BaseGhostState.h"

namespace pacman {
	/// <summary>
	/// État Flee : après une SpecialBall, le fantôme fuit Pacman
	/// et affiche le sprite bleu (puis blanc en fin de timer).
	/// </summary>
	class FleeState final : public IGhostState {
	public:
		virtual void OnEnter(Ghost* ghost) override;
		virtual void Execute(Ghost* ghost, float dt) override;
		virtual void OnExit(Ghost* ghost) override;
	};
}
