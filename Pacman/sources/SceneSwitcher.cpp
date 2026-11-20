#include "SceneSwitcher.h"
#include "WorldService.h"

pacman::SceneSwitcher::SceneSwitcher(homer::Entity* parent, const std::string& targetScene, homer::EKey key, homer::EKey altKey)
	: homer::Component(parent),
	m_targetScene(targetScene),
	m_key(key),
	m_altKey(altKey) {
}

void pacman::SceneSwitcher::Start() {
	const homer::IInput& input = Input();
	m_wasKeyDown = input.IsKeyDown(m_key) || input.IsKeyDown(m_altKey);
}

void pacman::SceneSwitcher::Update(float dt) {
	(void)dt;
	const homer::IInput& input = Input();
	const bool isKeyDown = input.IsKeyDown(m_key) || input.IsKeyDown(m_altKey);

	if (isKeyDown && !m_wasKeyDown) {
		World().Load(m_targetScene);
	}
	m_wasKeyDown = isKeyDown;
}
