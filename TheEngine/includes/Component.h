#pragma once
#include <string>

namespace homer {
	class Entity;
	class IGfx;
	class IInput;
	class IAudioFX;
	class ILogger;
	class WorldService;
	class ICollision;

	/// <summary>
	/// Classe de base de tous les composants (patron Subclass Sandbox).
	/// Expose des méthodes protégées simplifiant l'accès aux services de l'engin.
	/// </summary>
	class Component {
	public:
		Component() = default;
		explicit Component(Entity* parent);
		virtual ~Component() = default;

		virtual void Start() {}
		virtual void Destroy() {}

		Entity* GetEntity() const { return m_entity; }

	protected:
		
		IGfx& Gfx() const;
		const IInput& Input() const;
		IAudioFX& Audio() const;
		ILogger& Logger() const;
		WorldService& World() const;
		ICollision& Collision() const;
		Entity* Instantiate(const std::string& name) const;
		void DestroyEntity(Entity* entity) const;

		Entity* m_entity = nullptr;
	};
}
