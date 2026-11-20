#pragma once
#include "WorldService.h"
#include <map>
#include <string>
#include <vector>

namespace homer {
	/// <summary>
	/// Implémentation concrète du service World gérant le cycle de vie des entités et des scènes.
	/// </summary>
	class World final : public WorldService {
	public:
		World() = default;
		virtual ~World();

		virtual Entity* Create(const std::string& name) override;
		virtual void Add(Entity* entity) override;
		virtual void Remove(Entity* entity) override;
		virtual Entity* Find(const std::string& name) override;

		virtual void Register(const std::string& name, BaseScene* scene) override;
		virtual void Load(const std::string& scene) override;
		virtual void Unload() override;

	protected:
		virtual void Update(float dt) override;
		virtual void Draw() override;
		virtual void Shutdown() override;

	private:
		void ProcessPendingAdds();
		void ProcessPendingRemoves();
		void LoadImmediate(const std::string& scene);

		std::vector<Entity*> m_entityInWorld;
		std::map<std::string, Entity*> m_entityMap;

		std::vector<Entity*> m_toAdd;
		std::vector<Entity*> m_toRemove;

		BaseScene* m_currentScene = nullptr;
		std::map<std::string, BaseScene*> m_scenes;

		bool m_isUpdating = false;
		bool m_hasPendingScene = false;
		std::string m_pendingScene;
	};
}
