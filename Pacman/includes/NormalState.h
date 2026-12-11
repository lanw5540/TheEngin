#pragma once
#include "IPlayerState.h"

namespace pacman {
	/// <summary>État normal de Pacman (couleur d'origine, pas de chasse).</summary>
	class NormalState final : public IPlayerState {
	public:
		virtual void OnEnter(Player* player) override;
		virtual void Execute(Player* player, float dt) override;
		virtual void OnExit(Player* player) override;
	};
}
