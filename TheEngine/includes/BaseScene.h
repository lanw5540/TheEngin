#pragma once
#include <string>

namespace homer {
	class Entity;
	class ILogger;
	class IAudioFX;
	class ICollision;

	/// <summary>
	/// Classe abstraite de base pour les scènes (patron Subclass Sandbox).
	/// Fournit des méthodes protégées pour instancier des entités et accéder aux services courants.
	/// </summary>
	class BaseScene {
	public:
		virtual ~BaseScene() = default;

		/// <summary>
		/// Instancie et configure les entités propres à la scène.
		/// </summary>
		virtual void Load() = 0;

	protected:
		Entity* Instantiate(const std::string& name) const;
		void LoadScene(const std::string& name) const;
		ILogger& Logger() const;
		IAudioFX& Audio() const;
		ICollision& Collision() const;
	};
}
