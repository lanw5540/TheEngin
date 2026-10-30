#pragma once
#include "WorldService.h"
#include "IScene.h"
#include <map>


class World :public WorldService {
public:
	virtual void Update(float dt) override;
	virtual void Draw() override;
private:

	virtual void Add(Entity* entity) override;
	virtual void Remove(Entity* entity) override;

	virtual Entity* Find(const std::string& name) override;

	virtual void Load(const std::string& scene) override;
	virtual void Unload() override;

	std::vector<Entity*> m_EntityInWorld;

	std::map<std::string, Entity*> m_EntityMap;

	IScene* m_currentScene = nullptr;

	std::map<std::string, IScene*> m_scenes;
};