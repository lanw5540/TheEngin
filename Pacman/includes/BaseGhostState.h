#pragma once

namespace pacman {
	class Ghost;

	/// <summary>
	/// Interface d'un état de fantôme (patron State).
	/// OnEnter / Execute / OnExit, comme IPlayerState.
	/// </summary>
	class IGhostState {
	public:
		virtual ~IGhostState() = default;
		virtual void OnEnter(Ghost* ghost) = 0;
		virtual void Execute(Ghost* ghost, float dt) = 0;
		virtual void OnExit(Ghost* ghost) = 0;
	};
}
