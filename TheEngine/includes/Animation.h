#pragma once
#include "Sprite.h"
#include "IUpdatable.h"
#include <map>
#include <string>

namespace homer {
	/// <summary>
	/// Composant d'animation basé sur une feuille de sprites (à la fois Drawable et Updatable).
	/// </summary>
	class Animation final : public Sprite, public IUpdatable {
	public:
		struct Clip {
			int start = 0;
			int count = 1;
			float delay = 0.1f;
		};

		explicit Animation(Entity* parent);
		Animation(Entity* parent, const std::string& filename);
		virtual ~Animation() = default;

		/// <summary>Définit la grille de découpage de la spritesheet.</summary>
		void InitAnimation(int frameInRows, int frameWidth, int frameHeight);
		/// <summary>Définit un décalage optionnel en pixels dans la spritesheet.</summary>
		void SetOffset(int offsetX, int offsetY);
		/// <summary>Ajoute une séquence d'animation nommée.</summary>
		void AddClip(const std::string& name, int start, int count, float delay);
		/// <summary>Lance la lecture du clip spécifié.</summary>
		void Play(const std::string& name, bool loop);
		/// <summary>Arrête l'animation en cours.</summary>
		void Stop();
		/// <summary>Vrai tant qu'un clip est en lecture (faux à la fin d'un clip non bouclé).</summary>
		bool IsPlaying() const { return m_isPlaying; }

		virtual void Update(float dt) override;

	private:
		void UpdateSourceRect();

		int m_frameInRows = 1;
		int m_frameWidth = 0;
		int m_frameHeight = 0;
		int m_offsetX = 0;
		int m_offsetY = 0;

		std::map<std::string, Clip> m_clips;
		std::string m_currentClipName;
		int m_currentFrameIndex = 0;
		float m_elapsed = 0.0f;
		bool m_isPlaying = false;
		bool m_loop = true;
	};
}
