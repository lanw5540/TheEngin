#pragma once
#include "BaseGhostState.h"
#include <map>
#include <string>

namespace pacman {
	class Ghost;

	/// <summary>
	/// Machine à états d'un fantôme. Possède les états Pursuit et Flee.
	/// </summary>
	class GhostStateMachine {
	public:
		GhostStateMachine();
		~GhostStateMachine();

		GhostStateMachine(const GhostStateMachine&) = delete;
		GhostStateMachine& operator=(const GhostStateMachine&) = delete;

		/// <summary>Change l'état courant (OnExit puis OnEnter).</summary>
		void ChangeState(Ghost* ghost, const std::string& state);
		void Update(Ghost* ghost, float dt);

		bool IsState(const std::string& state) const;

	private:
		IGhostState* m_current = nullptr;
		std::string m_currentName;
		std::map<std::string, IGhostState*> m_states;
	};
}
