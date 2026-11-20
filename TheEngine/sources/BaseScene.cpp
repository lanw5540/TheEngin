#include "BaseScene.h"
#include "Engine.h"

homer::Entity* homer::BaseScene::Instantiate(const std::string& name) const {
	return Engine::Get()->World().Create(name);
}

void homer::BaseScene::LoadScene(const std::string& name) const {
	Engine::Get()->World().Load(name);
}

homer::ILogger& homer::BaseScene::Logger() const {
	return Engine::Get()->Logger();
}

homer::IAudioFX& homer::BaseScene::Audio() const {
	return Engine::Get()->Audio();
}

homer::ICollision& homer::BaseScene::Collision() const {
	return Engine::Get()->Collision();
}
