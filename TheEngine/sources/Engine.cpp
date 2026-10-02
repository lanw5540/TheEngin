#include "time.h"
#include "SDLGfx.h"
#include "Engine.h"
#include "SDLInput.h"
#include "Color.h"
#include "ConsoleLogger.h"
#include "FileLogger.h"
#include "SDLAudioFX.h"
#include <Windows.h>

bool homer::Engine::Init(const char* title, int w, int h) {
#ifdef _DEBUG
	m_logger = new ConsoleLogger();
#else
	m_logger = new FileLogger("Engine.log");
#endif
	m_logger->Init();
	m_gfx = new SDLGfx();
	
	m_input = new SDLInput();
	m_audio = new SDLAudioFX();
	m_audio->Init();

	if (!m_gfx->Init(title, w, h)) {
		m_logger->Error("GFX Non initialiser");
		ShutDown();
		return false;
	}
	m_logger->Log("Init reussi");
	m_pacmanId = m_gfx->LoadTexture("assets/image/PacManAsset.png");

	m_fontId = m_gfx->LoadFont("assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf", 24);

	m_musicId = m_audio->LoadMusic("assets/audio/BackgroundMusic.mp3");
	m_sfxId = m_audio->LoadSound("assets/audio/SwordSlash.mp3");
	m_audio->SetVolume(50);  
	m_audio->PlayMusic(m_musicId);
	m_isInit = true;
	return m_isInit;
}

void homer::Engine::Start() {
	
	if (!m_isInit) {
		if (!Init("EngineDePoitrine", 800, 600)) {
			return;
		}
	}

	m_isRunning = true;
	clock_t _end = clock();

	msPerFrame = 1000 / m_fps;

	while (m_isRunning) {
		clock_t _start = clock();
		float dt = ((_start - _end) * 0.001f);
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
	if (m_input->IsKeyDown(EKey::EKEY_SPACE)) {
		m_audio->PlaySFX(m_sfxId);
		m_logger->Log("Son jouer");
	}
#endif
}




void homer::Engine::Update(float dt) {
	MoveRect(dt);
}

void homer::Engine::Render() {
	m_gfx->SetColor(Color::Black);
	m_gfx->Clear();
	m_gfx->FillRect(m_rectX, m_rectY, m_rectSize, m_rectSize, Color::Red);

	const RectI src = { 531, 14, 34, 30 };
	const RectF dst = { m_rectX, m_rectY, 68.0f, 60.0f };
	m_gfx->DrawTexture(m_pacmanId, src, dst, 0.0, Flip(), Color::White);

	m_gfx->DrawString("bienLeBonjoursJS", m_fontId, 10.0f, 10.0f, Color::White);
	m_gfx->DrawString("ESPACE pour tester le SFX et ESC pour quitter", m_fontId, 10.0f, 40.0f, Color::Red);
	m_gfx->Present();
	
}

void homer::Engine::ShutDown() {
	if (m_gfx != nullptr) {
		m_gfx->Shutdown();
		delete m_gfx;
		m_gfx = nullptr;
	}
	if (m_input != nullptr) {
		delete m_input;
		m_input = nullptr;
	}
	if (m_audio != nullptr) {
		m_audio->Shutdown();
		delete m_audio;
		m_audio = nullptr;
	}
	if (m_logger != nullptr) {
		m_logger->Log("MoteurFermer");
		m_logger->Shutdown();
		delete m_logger;
		m_logger = nullptr;
	}
}

void homer::Engine::Exit(){
	m_isRunning = false;
}

void homer::Engine::NappingTime(float ms) {
	if (ms <= 0.0f) {
		return;
	}
	::Sleep(static_cast<DWORD>(ms));
}

void homer::Engine::MoveRect(float dt){
	const float distance = m_rectSpeed * dt;
	if (m_input->IsKeyDown(EKey::EKEY_LEFT)) { m_rectX -= distance; }
	if (m_input->IsKeyDown(EKey::EKEY_RIGHT)) { m_rectX += distance; }
	if (m_input->IsKeyDown(EKey::EKEY_UP)) { m_rectY -= distance; }
	if (m_input->IsKeyDown(EKey::EKEY_DOWN)) { m_rectY += distance; }
}

