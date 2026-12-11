#include "ScoreLabel.h"
#include "BallController.h"
#include "TextComponent.h"
#include "Entity.h"
#include "WorldService.h"
#include <string>

pacman::ScoreLabel::ScoreLabel(homer::Entity* parent, const std::string& ballsName)
	: homer::Component(parent),
	m_ballsName(ballsName) {
}

void pacman::ScoreLabel::Start() {
	if (m_entity != nullptr) {
		m_text = m_entity->GetComponent<TextComponent>();
	}
	Refresh();
}

void pacman::ScoreLabel::Update(float dt) {
	(void)dt;
	Refresh();
}

void pacman::ScoreLabel::Refresh() {
	if (m_text == nullptr && m_entity != nullptr) {
		m_text = m_entity->GetComponent<TextComponent>();
	}
	if (m_balls == nullptr) {
		homer::Entity* ballsEntity = World().Find(m_ballsName);
		if (ballsEntity != nullptr) {
			m_balls = ballsEntity->GetComponent<BallController>();
		}
	}

	const int score = (m_balls != nullptr) ? m_balls->GetScore() : 0;
	if (score == m_shown || m_text == nullptr) {
		return;
	}
	m_shown = score;
	m_text->SetText(std::to_string(score));
}
