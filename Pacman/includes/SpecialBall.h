#pragma once
#include "Ball.h"

namespace pacman {
	/// <summary>
	/// Pastille spéciale (power pellet). Même prototype que Ball, mais déclenche l'état Hunting
	/// chez Pacman lorsqu'elle est ramassée.
	/// </summary>
	class SpecialBall final : public Ball {
	public:
		SpecialBall(homer::Entity* parent, const homer::RectI& source, float size, int points);
		virtual ~SpecialBall() = default;

		virtual Ball* Clone(homer::Entity* target) const override;
		virtual bool IsSpecial() const override { return true; }
	};
}
