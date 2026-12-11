#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include "Color.h"
#include <cstddef>
#include <map>
#include <string>

namespace homer {
	class Animation;
}

namespace pacman {
	class IPlayerState;

	/// <summary>
	/// Composant Pacman : entrées, déplacement, animation et machine d'états (Normal / Hunting).
	/// </summary>
	class Player final : public homer::Component, public homer::IUpdatable {
	public:
		explicit Player(homer::Entity* parent, float size = 18.0f, float speed = 120.0f);
		virtual ~Player();

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;

		/// <summary>Change l'état courant (appelle OnExit puis OnEnter).</summary>
		void ChangeState(const std::string& state);

		/// <summary>Passe en Hunting (ou relance le timer s'il y est déjà).</summary>
		void StartHunting();

		/// <summary>Passe en Death : animation de mort, puis le niveau recommence.</summary>
		void Die();
		bool IsDead() const { return m_dead; }

		void PlayDeathAnimation();
		bool IsDeathAnimationFinished() const;
		void RestartLevel();

		void SetTint(const homer::Color& color);
		/// <summary>Retourne la couleur de Pacman selon son état (Normal = jaune, Hunting = bleu).</summary>
		void ResetHuntingTimer();
		/// <summary>Met à jour le timer de l'état Hunting.</summary>
		void TickHuntingTimer(float dt);
	
		bool IsHuntingFinished() const;
		bool IsHunting() const;
		float GetHuntingTimeLeft() const { return m_huntingTimer; }

		void Log(const std::string& message);

	private:
		void SetupAnimation();
		void ReadInput();
		bool UpdateMovement(float dt);
		void UpdateAnimation(bool moved);

		bool TryMove(float dirX, float dirY, float step);
		bool TryAlignForTurn(float dirX, float dirY, float step);

		homer::Animation* m_animation = nullptr;
		float m_speed = 120.0f;

		float m_dirX = 0.0f;
		float m_dirY = 0.0f;
		float m_wantedX = 0.0f;
		float m_wantedY = 0.0f;

		size_t m_musicId = 0;

		IPlayerState* m_currentState = nullptr;
		std::map<std::string, IPlayerState*> m_states;

		float m_huntingDuration = 6.0f;
		float m_huntingTimer = 0.0f;

		bool m_dead = false;
		bool m_deathPlaying = false;
		bool m_restarting = false;
	};
}
