#include "Entity.h"

homer::Entity::Entity(const std::string& name)
	: m_name(name) {
}

homer::Entity::~Entity() {
	Destroy();
}

void homer::Entity::Start() {
	if (m_started) {
		return;
	}
	m_started = true;
	for (auto cmp : m_components) {
		cmp->Start();
	}
}

void homer::Entity::Update(float dt) {
	// Itère uniquement sur les composants IUpdatable
	for (size_t i = 0; i < m_updatables.size(); ++i) {
		m_updatables[i]->Update(dt);
	}
}

void homer::Entity::Draw() {
	// Itère uniquement sur les composants IDrawable
	for (size_t i = 0; i < m_drawables.size(); ++i) {
		m_drawables[i]->Draw();
	}
}

void homer::Entity::Destroy() {
	if (m_components.empty()) {
		return;
	}

	for (auto cmp : m_components) {
		cmp->Destroy();
		delete cmp;
	}
	m_components.clear();
	m_updatables.clear();
	m_drawables.clear();
	m_componentsByType.clear();
	m_started = false;
}
