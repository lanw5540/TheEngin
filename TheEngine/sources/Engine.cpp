#include "Engine.h"
#include "SDLGfx.h"
#include "SDLInput.h"
#include "Color.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "SDLAudioFX.h"
#include "World.h"
#include "CollisionService.h"
#include <ctime>
#include <Windows.h>

bool homer::Engine::Init(const char* title, int w, int h) {
	if (m_isInit) {
		return true;
	}

#ifdef _DEBUG
	m_logger = new ConsoleLogger();
#else
	m_logger = new FileLogger("Engine.log");
#endif
	m_logger->Init();

	m_gfx = new SDLGfx();
	m_input = new SDLInput();
	m_audio = new SDLAudioFX();
	m_collision = new CollisionService();
	m_world = new homer::World();

	if (!m_gfx->Init(title, w, h)) {
		m_logger->Error("GFX Non initialise");
		ShutDown();
		return false;
	}

	if (!m_audio->Init()) {
		m_logger->Error("Audio Non initialise");
		ShutDown();
		return false;
	}

	m_logger->Log("Init reussi");
	m_isInit = true;
	return m_isInit;
}

void homer::Engine::Start() {
	if (!m_isInit) {
		if (!Init("EnginDePoitrine", 800, 600)) {
			return;
		}
	}

	m_isRunning = true;
	clock_t _end = clock();

	msPerFrame = 1000.0f / m_fps;

	while (m_isRunning) {
		clock_t _start = clock();
		const float dt = static_cast<float>(_start - _end) * 0.001f;
		ProcessInput();
		Update(dt);
		Render();

		elapsed = static_cast<float>(clock() - _start);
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

#ifdef _DEBUG
	if (m_input->IsKeyDown(EKey::EKEY_ESCAPE)) {
		Exit();
	}
#endif
}

void homer::Engine::Update(float dt) {
	if (m_world != nullptr) {
		m_world->Update(dt);
	}
}

void homer::Engine::Render() {
	m_gfx->SetColor(Color::Black);
	m_gfx->Clear();

	if (m_world != nullptr) {
		m_world->Draw();
	}

	m_gfx->Present();
}

void homer::Engine::ShutDown() {
	// Libère le monde en premier pendant que les autres services sont encore valides
	if (m_world != nullptr) {
		m_world->Shutdown();
		delete m_world;
		m_world = nullptr;
	}
	if (m_collision != nullptr) {
		m_collision->Clear();
		delete m_collision;
		m_collision = nullptr;
	}
	if (m_audio != nullptr) {
		m_audio->Shutdown();
		delete m_audio;
		m_audio = nullptr;
	}
	if (m_input != nullptr) {
		delete m_input;
		m_input = nullptr;
	}
	if (m_gfx != nullptr) {
		m_gfx->Shutdown();
		delete m_gfx;
		m_gfx = nullptr;
	}
	if (m_logger != nullptr) {
		m_logger->Log("MoteurFermer");
		m_logger->Shutdown();
		delete m_logger;
		m_logger = nullptr;
	}
	m_isInit = false;
}

void homer::Engine::Exit() {
	m_isRunning = false;
}

void homer::Engine::NappingTime(float ms) {
	if (ms <= 0.0f) {
		return;
	}
	::Sleep(static_cast<DWORD>(ms));
}
