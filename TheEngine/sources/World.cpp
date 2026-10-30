#include "World.h"
#include "Entity.h"
void World::Update(float dt){
	for (auto entity : m_EntityInWorld) {
		entity->Update(dt);
	}
}

void World::Draw(){
	for (auto entity : m_EntityInWorld) {
		entity->Draw();
	}
}

void World::Add(Entity* entity){
	m_EntityInWorld.emplace_back(entity);
	m_EntityMap.emplace(entity->GetName(), entity);
}

void World::Remove(Entity* entity){
	m_EntityInWorld.erase(std::remove(m_EntityInWorld.begin(), m_EntityInWorld.end(), entity), m_EntityInWorld.end());
}

Entity* World::Find(const std::string& name){

	for (auto entity : m_EntityInWorld) {
		if (entity->GetName() == name) {
			return entity;
		}
	}
	return nullptr;
}

void World::Load(const std::string& scene){
	if (m_scenes.count(scene) > 0) {
		Unload();
		m_currentScene = m_scenes[scene];
		m_currentScene->Load();
	}
}

void World::Unload(){
	if (m_currentScene != nullptr) {
		for (auto entity : m_EntityInWorld) {
			entity->Destroy();
			delete entity;
		}
		m_EntityInWorld.clear();
		m_EntityMap.clear();
	}
}
