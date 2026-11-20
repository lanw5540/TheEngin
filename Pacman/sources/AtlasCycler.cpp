#include "AtlasCycler.h"
#include "Atlas.h"
#include "Entity.h"

pacman::AtlasCycler::AtlasCycler(homer::Entity* parent, float interval)
	: homer::Component(parent),
	m_interval(interval) {
}

void pacman::AtlasCycler::AddFrameName(const std::string& name) {
	m_frameNames.emplace_back(name);
}

void pacman::AtlasCycler::Start() {
	if (m_entity != nullptr) {
		m_atlas = m_entity->GetComponent<homer::Atlas>();
		if (m_atlas != nullptr && !m_frameNames.empty()) {
			m_atlas->SetFrame(m_frameNames[0]);
		}
	}
}

void pacman::AtlasCycler::Update(float dt) {
	if (m_atlas == nullptr || m_frameNames.empty()) {
		return;
	}

	m_elapsed += dt;
	if (m_elapsed >= m_interval) {
		m_elapsed -= m_interval;
		m_currentIndex = (m_currentIndex + 1) % m_frameNames.size();
		m_atlas->SetFrame(m_frameNames[m_currentIndex]);
	}
}
