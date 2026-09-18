#pragma once
#include "IGfx.h"
#include "IInput.h"

namespace homer {

	class Engine final{
	public: 
		bool Init(const char* title, int w, int h);
		void Start();
	private:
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