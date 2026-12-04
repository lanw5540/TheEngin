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

	class BallController final : public homer::Component, public homer::IUpdatable, public homer::Observer<Ball*> {
	public:
		explicit BallController(homer::Entity* parent, const std::string& playerName = "Player");
		virtual ~BallController() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;

	
		Ball* AddPrototype(const std::string& name, const homer::RectI& source, float size, int points);

		Ball* Spawn(const std::string& prototypeName, float x, float y);


		int SpawnFromLayer(const homer::Tilemap& tilemap, const std::string& layerName, const std::string& prototypeName);

		int GetRemainingCount() const { return static_cast<int>(m_balls.size()); }
		int GetTotalCount() const { return m_totalCount; }
		int GetScore() const { return m_score; }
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
		float m_collectRadius = 6.0f;

		size_t m_musicId = 0;
	};
}
