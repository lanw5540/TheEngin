#include "GhostStateMachine.h"
#include "Ghost.h"
#include "PursuitState.h"
#include "FleeState.h"
#include "GhostDeathState.h"

pacman::GhostStateMachine::GhostStateMachine() {
	m_states.emplace("pursuit", new PursuitState());
	m_states.emplace("flee", new FleeState());
	m_states.emplace("death", new GhostDeathState());
}

pacman::GhostStateMachine::~GhostStateMachine() {
	for (auto& pair : m_states) {
		delete pair.second;
	}
	m_states.clear();
	m_current = nullptr;
}

void pacman::GhostStateMachine::ChangeState(Ghost* ghost, const std::string& state) {
	auto it = m_states.find(state);
	if (it == m_states.end() || ghost == nullptr) {
		return;
	}
	if (m_current == it->second) {
		return;
	}

	if (m_current != nullptr) {
		m_current->OnExit(ghost);
	}
	m_current = it->second;
	m_currentName = state;
	m_current->OnEnter(ghost);
}

void pacman::GhostStateMachine::Update(Ghost* ghost, float dt) {
	if (m_current != nullptr && ghost != nullptr) {
		m_current->Execute(ghost, dt);
	}
}

bool pacman::GhostStateMachine::IsState(const std::string& state) const {
	return m_currentName == state;
}
