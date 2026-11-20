#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include <string>
#include <vector>

namespace homer {
	class Atlas;
}

namespace pacman {
	/// <summary>
	/// Composant de démonstration qui alterne automatiquement les frames d'un composant Atlas.
	/// </summary>
	class AtlasCycler final : public homer::Component, public homer::IUpdatable {
	public:
		explicit AtlasCycler(homer::Entity* parent, float interval = 1.5f);
		virtual ~AtlasCycler() = default;

		void AddFrameName(const std::string& name);

		virtual void Start() override;
		virtual void Update(float dt) override;

	private:
		homer::Atlas* m_atlas = nullptr;
		std::vector<std::string> m_frameNames;
		size_t m_currentIndex = 0;
		float m_interval = 1.5f;
		float m_elapsed = 0.0f;
	};
}
