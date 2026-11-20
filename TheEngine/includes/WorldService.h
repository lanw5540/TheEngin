#pragma once
#include <string>

namespace homer {
	class Entity;
	class BaseScene;

	/// <summary>
	/// Interface de service responsable de gérer les entités et les scènes du monde.
	/// </summary>
	class WorldService {
	public:
		virtual ~WorldService() = default;

		/// <summary>Crée une nouvelle entité, l'ajoute au monde et retourne son pointeur.</summary>
		virtual Entity* Create(const std::string& name) = 0;
		/// <summary>Ajoute une entité dans le monde.</summary>
		virtual void Add(Entity* entity) = 0;
		/// <summary>Planifie la suppression et la destruction d'une entité.</summary>
		virtual void Remove(Entity* entity) = 0;
		/// <summary>Recherche une entité par son nom.</summary>
		virtual Entity* Find(const std::string& name) = 0;

		/// <summary>Enregistre une scène sous un nom unique (le monde en prend possession).</summary>
		virtual void Register(const std::string& name, BaseScene* scene) = 0;
		/// <summary>Charge une scène enregistrée par son nom.</summary>
		virtual void Load(const std::string& scene) = 0;
		/// <summary>Décharge toutes les entités de la scène courante.</summary>
		virtual void Unload() = 0;

	protected:
		friend class Engine;
		virtual void Update(float dt) = 0;
		virtual void Draw() = 0;
		virtual void Shutdown() = 0;
	};
}
