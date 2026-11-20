#pragma once

namespace homer {
	/// <summary>
	/// Interface implémentée par les composants nécessitant un rendu graphique à l'écran.
	/// </summary>
	class IDrawable {
	public:
		virtual ~IDrawable() = default;
		virtual void Draw() = 0;
	};
}
