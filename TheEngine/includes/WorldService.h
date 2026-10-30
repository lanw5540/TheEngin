#pragma once
#include <vector>
#include <string>
class Entity;

class WorldService {
public:
	virtual void Update(float dt) = 0;
	virtual void Draw() = 0;
private:

	virtual void Add(Entity* entity) = 0;
	virtual void Remove(Entity* entity)= 0;
	
	virtual Entity* Find(const std::string& name) = 0;

	virtual void Load(const std::string& scene) = 0;
	virtual void Unload() = 0;
	std::vector<Entity*> m_EntityInWorld;
};