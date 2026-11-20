#pragma once
#include "Component.h"
#include "IUpdatable.h"

namespace pacman {
	/// <summary>
	/// Composant qui déplace un projectile et détruit son entité lorsqu'il quitte l'écran.
	/// </summary>
	class BulletComponent final : public homer::Component, public homer::IUpdatable {
	public:
		BulletComponent(homer::Entity* parent, float dirX, float dirY, float speed = 450.0f);
		virtual ~BulletComponent() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;

	private:
		float m_dirX = 1.0f;
		float m_dirY = 0.0f;
		float m_speed = 450.0f;
	};
}
