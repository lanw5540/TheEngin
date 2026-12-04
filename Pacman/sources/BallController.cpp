#include "BallController.h"
#include "Ball.h"
#include "Entity.h"
#include "Tilemap.h"
#include "ICollision.h"
#include "ILogger.h"
#include "WorldService.h"
#include <algorithm>
#include "IAudioFX.h"

pacman::BallController::BallController(homer::Entity* parent, const std::string& playerName)
	: homer::Component(parent),
	m_playerName(playerName) {
}

void pacman::BallController::Start() {
	m_player = World().Find(m_playerName);
	m_musicId = Audio().LoadMusic("assets/audio/LevelFinish.mp3");
}

void pacman::BallController::Update(float dt) {
	(void)dt;

	if (m_player == nullptr) {
		m_player = World().Find(m_playerName);
		if (m_player == nullptr) {
			return;
		}
	}

	// Centre de Pacman
	const float px = m_player->GetX() + m_player->GetWidth() * 0.5f;
	const float py = m_player->GetY() + m_player->GetHeight() * 0.5f;

	// Repère les balles touchées
	std::vector<Ball*> touched;
	for (Ball* ball : m_balls) {
		homer::Entity* e = ball->GetEntity();
		const float cx = e->GetX() + e->GetWidth() * 0.5f;
		const float cy = e->GetY() + e->GetHeight() * 0.5f;
		if (Collision().PointVsCircle(px, py, cx, cy, m_collectRadius)) {
			touched.push_back(ball);
		}
	}

	//Ramasse
	for (Ball* ball : touched) {
		ball->Collect();
	}
}

void pacman::BallController::Destroy() {
	m_balls.clear();

	
	for (homer::Entity* entity : m_prototypeEntities) {
		delete entity;
	}
	m_prototypeEntities.clear();
	m_prototypes.clear();
}

pacman::Ball* pacman::BallController::AddPrototype(const std::string& name, const homer::RectI& source, float size, int points) {
	
	homer::Entity* entity = new homer::Entity("Prototype_" + name);
	m_prototypeEntities.push_back(entity);

	Ball* prototype = entity->AddComponent<Ball>(source, size, points);
	m_prototypes[name] = prototype;
	return prototype;
}

pacman::Ball* pacman::BallController::Spawn(const std::string& prototypeName, float x, float y) {
	auto it = m_prototypes.find(prototypeName);
	if (it == m_prototypes.end()) {
		return nullptr;
	}

	homer::Entity* entity = Instantiate("Ball_" + std::to_string(m_nextId++));
	entity->SetPosition(x, y);

	Ball* ball = it->second->Clone(entity);
	ball->OnCollected.AddListener(this);
	m_balls.push_back(ball);
	++m_totalCount;
	return ball;
}

int pacman::BallController::SpawnFromLayer(const homer::Tilemap& tilemap, const std::string& layerName, const std::string& prototypeName) {
	const homer::TLayer* layer = tilemap.GetLayer(layerName);
	auto protoIt = m_prototypes.find(prototypeName);
	if (layer == nullptr || protoIt == m_prototypes.end()) {
		return 0;
	}

	const float tileW = static_cast<float>(tilemap.GetTileWidth());
	const float tileH = static_cast<float>(tilemap.GetTileHeight());
	const homer::Entity* protoEntity = protoIt->second->GetEntity();

	int created = 0;
	for (size_t y = 0; y < layer->size(); ++y) {
		for (size_t x = 0; x < (*layer)[y].size(); ++x) {
			if ((*layer)[y][x] == 0) {
				continue;
			}

			// Centre la balle dans la tuile
			const float posX = tilemap.GetOffsetX() + static_cast<float>(x) * tileW + (tileW - protoEntity->GetWidth()) * 0.5f;
			const float posY = tilemap.GetOffsetY() + static_cast<float>(y) * tileH + (tileH - protoEntity->GetHeight()) * 0.5f;
			if (Spawn(prototypeName, posX, posY) != nullptr) {
				++created;
			}
		}
	}
	return created;
}

void pacman::BallController::OnNotify(Ball* const& ball) {
	auto it = std::find(m_balls.begin(), m_balls.end(), ball);
	if (it == m_balls.end()) {
		return;
	}
	m_balls.erase(it);
	m_score += ball->GetPoints();

	// La balle disparaît du monde
	DestroyEntity(ball->GetEntity());

	const int remaining = GetRemainingCount();
	OnRemainingChanged.Invoke(remaining);

	if (remaining == 0) {
		Logger().Log("Toutes les balles sont ramassees");
		Audio().PlayMusic(m_musicId);
	}
}
