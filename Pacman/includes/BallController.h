#pragma once
#include <cstddef>
#include "Component.h"
#include "IUpdatable.h"
#include "IGfx.h"
#include "Observer.h"
#include <map>
#include <string>
#include <vector>

namespace homer {
	class Tilemap;
}

namespace pacman {
	class Ball;

	/// <summary>
	/// Spawner + liste des balles. Observe chaque balle ramassée.
	/// Si c'est une SpecialBall, déclenche l'état Hunting du Player.
	/// </summary>
	class BallController final : public homer::Component, public homer::IUpdatable, public homer::Observer<Ball*> {
	public:
		// Contructeur avec le nom de l'entité du Player à observer pour la collecte des balles.
		explicit BallController(homer::Entity* parent, const std::string& playerName = "Player");
		virtual ~BallController() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;
		// Spawns a ball from a prototype at the given position. Returns nullptr if the prototype does not exist.
		Ball* AddPrototype(const std::string& name, const homer::RectI& source, float size, int points);
		// Spawns a special ball from a prototype at the given position. Returns nullptr if the prototype does not exist.
		Ball* AddSpecialPrototype(const std::string& name, const homer::RectI& source, float size, int points);

		Ball* Spawn(const std::string& prototypeName, float x, float y);

		
		int SpawnFromLayer(
			const homer::Tilemap& tilemap,
			const std::string& layerName,
			const std::string& prototypeName,
			const std::string& excludeLayerName = ""
		);
		// Returns the number of remaining balls to collect.
		int GetRemainingCount() const { return static_cast<int>(m_balls.size()); }
		int GetTotalCount() const { return m_totalCount; }
		int GetScore() const { return m_score; }
		void AddScore(int points);
		bool AreAllCollected() const { return m_totalCount > 0 && m_balls.empty(); }

		virtual void OnNotify(Ball* const& ball) override;

		homer::Subject<int> OnRemainingChanged;

	private:
		homer::Entity* m_player = nullptr;
		std::string m_playerName;

		std::map<std::string, Ball*> m_prototypes;
		std::vector<homer::Entity*> m_prototypeEntities;
		std::vector<Ball*> m_balls;

		int m_totalCount = 0;
		int m_score = 0;
		int m_nextId = 0;
		float m_collectRadius = 8.0f;

		size_t m_musicId = 0;
	};
}
