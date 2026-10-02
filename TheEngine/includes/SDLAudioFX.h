#pragma once
#include "IAudioFX.h"
#include <unordered_map>

	struct Mix_Music;
	struct Mix_Chunk;

namespace homer {
	class SDLAudioFX final : public IAudioFX {
	public:
		virtual ~SDLAudioFX() = default;
		virtual size_t LoadMusic(const std::string& filename) override;
		virtual size_t LoadSound(const std::string& filename) override;
		virtual void PlayMusic(size_t id) override;
		virtual void PlayMusic(size_t id, int loop) override;
		virtual void PlaySFX(size_t id) override;
		virtual void PlaySFX(size_t id, int loop) override;
		virtual void PauseMusic() override;
		virtual void ResumeMusic() override;
		virtual void StopMusic() override;
		virtual void SetVolume(int volume) override;
		virtual void SetVolume(size_t soundId, int volume) override;
	protected:
		virtual bool Init() override;
		virtual void Shutdown() override;
	private:

		std::unordered_map<size_t, Mix_Music*> m_musicCache;
		std::unordered_map<size_t, Mix_Chunk*> m_soundCache;
	};
}