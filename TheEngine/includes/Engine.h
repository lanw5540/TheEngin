#pragma once
#include "IGfx.h"
#include "IInput.h"
#include "ILogger.h"
#include "IAudioFX.h"
#include "IScene.h"
#include <vector>
#include "World.h"

namespace homer {

	class Engine final{
	public: 
		//engin sigleton
		static Engine* Get() {
			static Engine* eng = nullptr;
			if (eng == nullptr) {
				eng = new Engine();
			}
			return eng;
		}

		bool Init(const char* title, int w, int h);
		void Start();
		const IGfx* Gfx() { return m_gfx; };// service on expose linterface jamais genre exemple SDLGfx
		const IInput& Input() { return *m_input; }
		ILogger& Logger() { return *m_logger; }
	private:
		Engine() = default;
		~Engine() = default;

		Engine(const Engine&) = delete;
		Engine& operator=(const Engine&) = delete;

		void ProcessInput();
		void Update(float dt);
		void Render();
		void ShutDown();
		void Exit();
		/// <summary>
		/// Reduit la vitesse du programme
		/// </summary>
		/// <param name="ms"></param>
		void NappingTime(float ms);

		void MoveRect(float dt);
	private:
		float m_fps = 60;
		float msPerFrame = 0.0f;
		float elapsed = 0.0f;
		bool m_isRunning = false;
		bool m_isInit = false;
		
		IGfx* m_gfx = nullptr;
		IInput* m_input = nullptr;
		ILogger* m_logger = nullptr;
		IAudioFX* m_audio = nullptr;
		size_t m_fontId = 0;

		std::vector<World*> m_worlds;
		
		

		size_t m_musicId = 0;
		size_t m_sfxId = 0;
		size_t m_pacmanId = 0;
		bool m_wasSpaceDown = false;

		float m_rectX = 350.0f;
		float m_rectY = 250.0f;
		float m_rectSize = 100.0f;
		float m_rectSpeed = 200.0f;
	};
}