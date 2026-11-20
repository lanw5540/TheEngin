#include "World.h"
#include "Entity.h"
#include "BaseScene.h"
#include "Engine.h"
#include <algorithm>

homer::World::~World() {
	Shutdown();
}

void homer::World::Update(float dt) {
	
	ProcessPendingAdds();

	m_isUpdating = true;
	for (auto entity : m_entityInWorld) {
		entity->Update(dt);
	}
	m_isUpdating = false;

	
	ProcessPendingRemoves();
	ProcessPendingAdds();

	
	if (m_hasPendingScene) {
		const std::string nextScene = m_pendingScene;
		m_hasPendingScene = false;
		m_pendingScene.clear();
		LoadImmediate(nextScene);
	}
}

void homer::World::Draw() {
	for (auto entity : m_entityInWorld) {
		entity->Draw();
	}
}

homer::Entity* homer::World::Create(const std::string& name) {
	Entity* entity = new Entity(name);
	Add(entity);
	return entity;
}

void homer::World::Add(Entity* entity) {
	if (entity == nullptr) {
		return;
	}
	m_toAdd.emplace_back(entity);
}

void homer::World::Remove(Entity* entity) {
	if (entity == nullptr) {
		return;
	}
	
	Engine::Get()->Collision().UnregisterAll(entity);

	if (std::find(m_toRemove.begin(), m_toRemove.end(), entity) == m_toRemove.end()) {
		m_toRemove.emplace_back(entity);
	}
}

homer::Entity* homer::World::Find(const std::string& name) {
	if (m_entityMap.count(name) > 0) {
		return m_entityMap[name];
	}

	
	for (auto entity : m_toAdd) {
		if (entity->GetName() == name) {
			return entity;
		}
	}
	return nullptr;
}

void homer::World::Register(const std::string& name, BaseScene* scene) {
	if (scene == nullptr) {
		return;
	}
	if (m_scenes.count(name) == 0) {
		m_scenes[name] = scene;
	} else {
		
		delete scene;
	}
}

void homer::World::Load(const std::string& scene) {
	if (m_scenes.count(scene) == 0) {
		return;
	}

	if (m_isUpdating) {
		m_pendingScene = scene;
		m_hasPendingScene = true;
	} else {
		LoadImmediate(scene);
	}
}

void homer::World::Unload() {
	
	for (auto entity : m_entityInWorld) {
		entity->Destroy();
		delete entity;
	}
	m_entityInWorld.clear();
	m_entityMap.clear();

	
	for (auto entity : m_toAdd) {
		entity->Destroy();
		delete entity;
	}
	m_toAdd.clear();
	m_toRemove.clear();


	Engine::Get()->Collision().Clear();
}

void homer::World::Shutdown() {
	Unload();

	for (auto& pair : m_scenes) {
		delete pair.second;
	}
	m_scenes.clear();
	m_currentScene = nullptr;
	m_hasPendingScene = false;
	m_pendingScene.clear();
}

void homer::World::ProcessPendingAdds() {
	while (!m_toAdd.empty()) {
		std::vector<Entity*> adding;
		adding.swap(m_toAdd);

		for (auto entity : adding) {
			m_entityInWorld.emplace_back(entity);
			m_entityMap[entity->GetName()] = entity;
			entity->Start();
		}
	}
}

void homer::World::ProcessPendingRemoves() {
	while (!m_toRemove.empty()) {
		std::vector<Entity*> removing;
		removing.swap(m_toRemove);

		for (auto entity : removing) {
			bool found = false;

			
			for (auto it = m_entityInWorld.begin(); it != m_entityInWorld.end(); ) {
				if (*it == entity) {
					it = m_entityInWorld.erase(it);
					found = true;
					break;
				} else {
					++it;
				}
			}

			
			if (!found) {
				for (auto it = m_toAdd.begin(); it != m_toAdd.end(); ) {
					if (*it == entity) {
						it = m_toAdd.erase(it);
						found = true;
						break;
					} else {
						++it;
					}
				}
			}

			if (found) {
				const std::string& name = entity->GetName();
				auto mapIt = m_entityMap.find(name);
				if (mapIt != m_entityMap.end() && mapIt->second == entity) {
					m_entityMap.erase(mapIt);
				}

				entity->Destroy();
				delete entity;
			}
		}
	}
}

void homer::World::LoadImmediate(const std::string& scene) {
	if (m_scenes.count(scene) == 0) {
		return;
	}

	Unload();
	m_currentScene = m_scenes[scene];
	m_currentScene->Load();
	ProcessPendingAdds();
}
