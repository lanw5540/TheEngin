#pragma once
#include "BaseScene.h"

namespace pacman {
	/// <summary>
	/// Scène de jeu principale affichant la carte Tiled Level.tmx et les entités du jeu.
	/// </summary>
	class GameScene final : public homer::BaseScene {
	public:
		virtual void Load() override;
	};
}
