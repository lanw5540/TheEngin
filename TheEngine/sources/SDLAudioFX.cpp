#include "SDLAudioFX.h"
#include "Engine.h"
#include "SDL.h"
#include "SDL_mixer.h"
#include <functional>
#include <string>

bool homer::SDLAudioFX::Init() {

	if (SDL_InitSubSystem(SDL_INIT_AUDIO) != 0) {
		Engine::Get()->Logger().Error(SDL_GetError());
		return false;
	}

	if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) != 0) {
		Engine::Get()->Logger().Error(Mix_GetError());
		return false;
	}
	return true;
}
void homer::SDLAudioFX::Shutdown() {

	Mix_HaltMusic();
	Mix_HaltChannel(-1);

	for (auto& pair : m_musicCache) {
		Mix_FreeMusic(pair.second);
	}
	m_musicCache.clear();
	for (auto& pair : m_soundCache) {
		Mix_FreeChunk(pair.second);
	}
	m_soundCache.clear();
	Mix_CloseAudio();
	SDL_QuitSubSystem(SDL_INIT_AUDIO);
}
size_t homer::SDLAudioFX::LoadMusic(const std::string& filename) {
	const size_t id = std::hash<std::string>()(filename);

	if (m_musicCache.count(id) > 0) {
		return id;
	}
	Mix_Music* music = Mix_LoadMUS(filename.c_str());
	if (music == nullptr) {
		Engine::Get()->Logger().Error(Mix_GetError());
		return 0;
	}
	m_musicCache[id] = music;
	return id;
}
size_t homer::SDLAudioFX::LoadSound(const std::string& filename) {
	const size_t id = std::hash<std::string>()(filename);
	if (m_soundCache.count(id) > 0) {
		return id;
	}
	Mix_Chunk* sound = Mix_LoadWAV(filename.c_str());
	if (sound == nullptr) {
		Engine::Get()->Logger().Error(Mix_GetError());
		return 0;
	}
	m_soundCache[id] = sound;
	return id;
}
void homer::SDLAudioFX::PlayMusic(size_t id) {

	PlayMusic(id, -1);
}
void homer::SDLAudioFX::PlayMusic(size_t id, int loop) {
	if (m_musicCache.count(id) == 0) {
		return;
	}
	Mix_PlayMusic(m_musicCache[id], loop);
}
void homer::SDLAudioFX::PlaySFX(size_t id) {

	PlaySFX(id, 0);
}
void homer::SDLAudioFX::PlaySFX(size_t id, int loop) {
	if (m_soundCache.count(id) == 0) {
		return;
	}

	Mix_PlayChannel(-1, m_soundCache[id], loop);
}
void homer::SDLAudioFX::PauseMusic() {
	Mix_PauseMusic();
}
void homer::SDLAudioFX::ResumeMusic() {
	Mix_ResumeMusic();
}
void homer::SDLAudioFX::StopMusic() {
	Mix_HaltMusic();
}
void homer::SDLAudioFX::SetVolume(int volume) {

	Mix_VolumeMusic(volume);
}
void homer::SDLAudioFX::SetVolume(size_t soundId, int volume) {
	if (m_soundCache.count(soundId) == 0) {
		return;
	}
	Mix_VolumeChunk(m_soundCache[soundId], volume);
}