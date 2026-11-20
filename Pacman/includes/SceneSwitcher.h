#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include "IInput.h"
#include <string>

namespace pacman {
	/// <summary>
	/// Composant qui déclenche un changement de scène lorsqu'une touche donnée est pressée.
	/// </summary>
	class SceneSwitcher final : public homer::Component, public homer::IUpdatable {
	public:
		SceneSwitcher(homer::Entity* parent, const std::string& targetScene, homer::EKey key, homer::EKey altKey = homer::EKey::EKEY_TAB);
		virtual ~SceneSwitcher() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;

	private:
		std::string m_targetScene;
		homer::EKey m_key;
		homer::EKey m_altKey;
		bool m_wasKeyDown = true;
	};
}
