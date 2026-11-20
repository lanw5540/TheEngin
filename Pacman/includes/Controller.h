#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include <cstddef>

namespace homer {
	class Animation;
}

namespace pacman {
	/// <summary>
	/// Composant contrôleur (côté jeu) qui déplace le joueur, pilote son Animation selon la direction
	/// et permet de tirer des projectiles avec la barre d'espacement.
	/// </summary>
	class Controller final : public homer::Component, public homer::IUpdatable {
	public:
		explicit Controller(homer::Entity* parent, float speed = 220.0f);
		virtual ~Controller() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;

	private:
		void FireProjectile();

		homer::Animation* m_animation = nullptr;
		float m_speed = 220.0f;
		float m_dirX = 1.0f;
		float m_dirY = 0.0f;

		size_t m_musicId = 0;
		size_t m_sfxId = 0;
		bool m_wasSpaceDown = true;
		int m_bulletCounter = 0;
	};
}
