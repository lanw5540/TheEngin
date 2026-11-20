#pragma once
#include "IGfx.h"
#include "IInput.h"
#include "ILogger.h"
#include "IAudioFX.h"
#include "WorldService.h"
#include "ICollision.h"

namespace homer {

	/// <summary>
	/// Classe principale du moteur de jeu (Singleton) exposant les services.
	/// </summary>
	class Engine final {
	public:
		/// <summary>Retourne l'instance unique de l'engin.</summary>
		static Engine* Get() {
			static Engine eng;
			return &eng;
		}

		bool Init(const char* title, int w, int h);
		void Start();
		void Exit();

		IGfx& Gfx() { return *m_gfx; }
		const IInput& Input() const { return *m_input; }
		ILogger& Logger() { return *m_logger; }
		IAudioFX& Audio() { return *m_audio; }
		WorldService& World() { return *m_world; }
		ICollision& Collision() { return *m_collision; }

	private:
		Engine() = default;
		~Engine() = default;

		Engine(const Engine&) = delete;
		Engine& operator=(const Engine&) = delete;

		void ProcessInput();
		void Update(float dt);
		void Render();
		void ShutDown();
		/// <summary>
		/// Réduit la vitesse du programme afin de respecter le nombre d'images par seconde cible.
		/// </summary>
		void NappingTime(float ms);

	private:
		float m_fps = 60.0f;
		float msPerFrame = 0.0f;
		float elapsed = 0.0f;
		bool m_isRunning = false;
		bool m_isInit = false;

		IGfx* m_gfx = nullptr;
		IInput* m_input = nullptr;
		ILogger* m_logger = nullptr;
		IAudioFX* m_audio = nullptr;
		WorldService* m_world = nullptr;
		ICollision* m_collision = nullptr;
	};
}
