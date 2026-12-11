#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include <string>

namespace pacman {
	class BallController;
	class TextComponent;

	/// <summary>
	/// Affiche le score tenu par BallController dans le TextComponent de la même entité.
	/// </summary>
	class ScoreLabel final : public homer::Component, public homer::IUpdatable {
	public:
		explicit ScoreLabel(homer::Entity* parent, const std::string& ballsName = "Balls");
		virtual ~ScoreLabel() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;

	private:
		void Refresh();

		std::string m_ballsName;
		BallController* m_balls = nullptr;
		TextComponent* m_text = nullptr;
		int m_shown = -1;
	};
}
