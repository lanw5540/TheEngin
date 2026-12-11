#pragma once

namespace pacman {
	class Player;

	/// <summary>
	/// Interface d'un état de Pacman (patron State).
	/// OnEnter / Execute / OnExit, comme dans les notes du cours.
	/// </summary>
	class IPlayerState {
	public:
		virtual ~IPlayerState() = default;
		virtual void OnEnter(Player* player) = 0;
		virtual void Execute(Player* player, float dt) = 0;
		virtual void OnExit(Player* player) = 0;
	};
}
