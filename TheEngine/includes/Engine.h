#pragma once
#include "IGfx.h"
#include "IInput.h"
#include "ILogger.h"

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
		const ILogger& Logger() { return *m_logger; }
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
		void NappingTime(float ms);

		void MoveRect(float dt);
	private:
		float m_Fps = 60;
		float msPerFrame;
		float elapsed = 0;
		bool m_IsRunning = false;
		bool m_IsInit = false;
		
		IGfx* m_gfx = nullptr;
		IInput* m_input = nullptr;
		ILogger* m_logger = nullptr;

		float m_rectX = 350.0f;
		float m_rectY = 250.0f;
		float m_rectSize = 100.0f;
		float m_rectSpeed = 200.0f;
	};
}