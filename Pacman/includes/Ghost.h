#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include "GhostStateMachine.h"
#include <cstddef>
#include <string>

namespace homer {
	class Sprite;
	class Entity;
}

namespace pacman {
	/// <summary>
	/// Fantôme : se déplace dans le labyrinthe selon sa machine d'états
	/// (Pursuit = poursuit Pacman, Flee = le fuit et change de sprite).
	/// </summary>
	class Ghost final : public homer::Component, public homer::IUpdatable {
	public:
		Ghost(
			homer::Entity* parent,
			int colorIndex,
			float tileW,
			float tileH,
			float mapOffsetX,
			float mapOffsetY,
			int doorRow,
			int doorMinCol,
			int doorMaxCol,
			const std::string& playerName = "Player"
		);
		virtual ~Ghost() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;

		void ChangeState(const std::string& state);
		/// <summary>Vitesse de déplacement en pixels par seconde.</summary>
		void SetSpeed(float speed);
		/// <summary>Indique si le fantôme est en mode Flee (sprite bleu/blanc).</summary>
		void SetFrightened(bool frightened);
		/// <summary>Inverse la direction de déplacement du fantôme.</summary>
		void ReverseDirection();
		/// <summary>Met à jour le sprite du fantôme selon son état et son animation.</summary>
		void RefreshSprite();

		void UpdateMovement(float dt, bool flee);

		bool IsPlayerHunting() const;
		bool IsDead() const;
		void Log(const std::string& message);

		/// <summary>Téléporte le fantôme sur sa tuile de spawn et le fige.</summary>
		void TeleportToSpawn();
		/// <summary>Repart de la base vers la sortie, comme au démarrage.</summary>
		void LeaveHouse();
		/// <summary>Commence le timer de respawn après la mort du fantôme.</summary>
		void StartRespawnTimer(float duration);
		/// <summary>Met à jour le timer de respawn.</summary>
		void TickRespawnTimer(float dt);
		/// <summary>Indique si le fantôme est prêt à réapparaître après sa mort.</summary>
		bool IsRespawnFinished() const;
		void PlayEatenSound();

	private:
		void SetupSprite();
		/// Retourne le temps restant de l'état Hunting du Player, ou 0 si le Player n'existe pas ou n'est pas en Hunting.
		void EnsurePlayer();
		void TryHitPlayer();
		/// Retourne true si le Player est mort (dans l'état Death).
		bool IsPlayerDead() const;
		/// Retourne true si le fantôme peut occuper la tuile (col, row) sans collision avec le labyrinthe.
		void BeginMoveTo(int col, int row);
		/// Retourne true si la tuile (col, row) est une porte de la base des fantômes.
		bool CanOccupy(int col, int row) const;
		/// Retourne true si la tuile (col, row) est une porte de la base des fantômes.
		bool IsDoor(int col, int row) const;
		/// Choisit la prochaine direction de déplacement du fantôme selon l'état actuel (fuite ou poursuite).
		void PickNext(bool flee);
		/// Retourne le centre du Player (x, y) ou (0, 0) si le Player n'existe pas.
		void GetPlayerCenter(float& x, float& y) const;
		/// Retourne le temps restant de l'état Hunting du Player, ou 0 si le Player n'existe pas ou n'est pas en Hunting.
		float GetPlayerHuntingTimeLeft() const;
		void UpdateSprite(float dt);

		homer::Sprite* m_sprite = nullptr;
		GhostStateMachine m_machine;

		int m_colorIndex = 0;
		int m_spriteY = 64;
		float m_speed = 100.0f;

		float m_tileW = 20.0f;
		float m_tileH = 20.0f;
		float m_offsetX = 0.0f;
		float m_offsetY = 0.0f;
		int m_doorRow = -1;
		int m_doorMinCol = 0;
		int m_doorMaxCol = 0;
		bool m_insideHouse = false;

		int m_col = 0;
		int m_row = 0;
		int m_targetCol = 0;
		int m_targetRow = 0;
		float m_destX = 0.0f;
		float m_destY = 0.0f;
		int m_dirX = 0;
		int m_dirY = -1;
		bool m_moving = false;

		bool m_frightened = false;
		float m_animTime = 0.0f;
		int m_frame = 0;

		homer::Entity* m_player = nullptr;
		std::string m_playerName;

		float m_spawnX = 0.0f;
		float m_spawnY = 0.0f;
		int m_spawnCol = 0;
		int m_spawnRow = 0;
		float m_respawnTimer = 0.0f;
		size_t m_deathSound = 0;
	};
}
