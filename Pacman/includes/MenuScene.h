#pragma once
#include "BaseScene.h"

namespace pacman {
	/// <summary>
	/// Scène du menu principal affichant la carte Tiled MainMenu.tmx.
	/// </summary>
	class MenuScene final : public homer::BaseScene {
	public:
		virtual void Load() override;
	};
}
