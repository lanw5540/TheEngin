#pragma once
#include "IGfx.h"
#include "IInput.h"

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
	private:
		Engine() = default;
		void ProcessInput();
		void Update(float dt);
		void Render();
		void ShutDown();
		void Exit();
		void Sleep(float ms);
	private:
		float m_Fps = 60;
		float msPerFrame;
		float elapsed;
		bool m_IsRunning = false;
		bool m_IsInit = false;
		
		IGfx* m_gfx;
		IInput* m_inputProcess;
	};
}