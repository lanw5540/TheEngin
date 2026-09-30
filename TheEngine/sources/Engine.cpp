#include "time.h"
#include "SDLGfx.h"
#include "Engine.h"
#include "SDLInput.h"
#include "Color.h"
#include <Windows.h>

bool homer::Engine::Init(const char* title, int w, int h) {
	
	m_gfx = new SDLGfx();
	
	m_input = new SDLInput();
	if (!m_gfx->Init(title, w, h)) {
		return false;
	}


	m_IsInit = true;
	return m_IsInit;
}

void homer::Engine::Start() {
	
	if (!m_IsInit) {
		if (!Init("UnknowTitle", 800, 600)) {
			return;
		}
	}

	m_IsRunning = true;
	clock_t _end = clock();

	msPerFrame = 1000 / m_Fps;

	while (m_IsRunning) {
		clock_t _start = clock();
		float dt = ((_start - _end) * 0.001f);
		ProcessInput();
		Update(dt);
		Render();
		
		
		elapsed = clock() - _start;
		if (elapsed < msPerFrame) {
			NappingTime(msPerFrame - elapsed);
		}
		_end = _start;
	}
	ShutDown();
}

void homer::Engine::ProcessInput() {
	m_input->Update();

	if (m_input->IsQuitRequested()) {
		Exit();
	}

	if (m_input->IsKeyDown(EKey::EKEY_ESCAPE)) {
		Exit();
	}

}




void homer::Engine::Update(float dt) {
	MoveRect(dt);
}

void homer::Engine::Render() {
	m_gfx->SetColor(Color::Black);
	m_gfx->Clear();
	m_gfx->FillRect(m_rectX, m_rectY, m_rectSize, m_rectSize, Color::Red);

	m_gfx->Present();
	
}

void homer::Engine::ShutDown() {
	m_gfx->Shutdown();
	delete m_gfx;
	m_gfx = nullptr;

}

void homer::Engine::Exit(){
	m_IsRunning = false;
}

void homer::Engine::NappingTime(float ms) {
	if (ms <= 0.0f) {
		return;
	}
	::Sleep(static_cast<DWORD>(ms));
}

void homer::Engine::MoveRect(float dt){
	const float _distance = m_rectSpeed * dt;
	if (m_input->IsKeyDown(EKey::EKEY_LEFT)) { m_rectX -= _distance; }
	if (m_input->IsKeyDown(EKey::EKEY_RIGHT)) { m_rectX += _distance; }
	if (m_input->IsKeyDown(EKey::EKEY_UP)) { m_rectY -= _distance; }
	if (m_input->IsKeyDown(EKey::EKEY_DOWN)) { m_rectY += _distance; }
}

