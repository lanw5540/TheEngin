#pragma once
#include <cstddef>
#include <string>

namespace homer {
	
	class IAudioFX {
	public:
		virtual ~IAudioFX() = default;
		/// <summary>
		/// Charge un fichier audio de musique et retourne un identifiant unique pour cette musique.
		/// </summary>
		/// <param name="filename"></param>
		/// <returns></returns>
		virtual size_t LoadMusic(const std::string& filename) = 0;
		/// <summary>
		/// Charge un fichier audio d'effet sonore et retourne un identifiant unique pour cet effet sonore.
		/// </summary>
		/// <param name="filename"></param>
		/// <returns></returns>
		virtual size_t LoadSound(const std::string& filename) = 0;
		/// <summary>
		/// Joue la musique spécifiée par l'identifiant donné. Si la musique est déjà en cours de lecture, elle sera arrêtée et la nouvelle musique sera jouée.
		/// </summary>
		/// <param name="id"></param>
		virtual void PlayMusic(size_t id) = 0;
		virtual void PlayMusic(size_t id, int loop) = 0;
		/// <summary>
		/// Joue l'effet sonore spécifié par l'identifiant donné. Si l'effet sonore est déjà en cours de lecture, il sera arrêté et le nouvel effet sonore sera joué.
		/// </summary>
		/// <param name="id"></param>
		virtual void PlaySFX(size_t id) = 0;
		virtual void PlaySFX(size_t id, int loop) = 0;
		virtual void PauseMusic() = 0;
		virtual void ResumeMusic() = 0;
		virtual void StopMusic() = 0;

		virtual void SetVolume(int volume) = 0;

		virtual void SetVolume(size_t soundId, int volume) = 0;
	protected:

		friend class Engine;
		virtual bool Init() = 0;
		virtual void Shutdown() = 0;
	};
}