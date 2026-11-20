#pragma once

namespace homer {
	/// <summary>
	/// Interface implémentée par les composants nécessitant une mise à jour à chaque frame.
	/// </summary>
	class IUpdatable {
	public:
		virtual ~IUpdatable() = default;
		virtual void Update(float dt) = 0;
	};
}
