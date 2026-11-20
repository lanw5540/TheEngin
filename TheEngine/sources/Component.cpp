#include "Component.h"
#include "Engine.h"

homer::Component::Component(Entity* parent)
	: m_entity(parent) {
}

homer::IGfx& homer::Component::Gfx() const {
	return Engine::Get()->Gfx();
}

const homer::IInput& homer::Component::Input() const {
	return Engine::Get()->Input();
}

homer::IAudioFX& homer::Component::Audio() const {
	return Engine::Get()->Audio();
}

homer::ILogger& homer::Component::Logger() const {
	return Engine::Get()->Logger();
}

homer::WorldService& homer::Component::World() const {
	return Engine::Get()->World();
}

homer::ICollision& homer::Component::Collision() const {
	return Engine::Get()->Collision();
}

homer::Entity* homer::Component::Instantiate(const std::string& name) const {
	return Engine::Get()->World().Create(name);
}

void homer::Component::DestroyEntity(Entity* entity) const {
	Engine::Get()->World().Remove(entity);
}
