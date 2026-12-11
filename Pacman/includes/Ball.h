#pragma once
#include "Component.h"
#include "Observer.h"
#include "IGfx.h"
#include <cstddef>

namespace pacman {
	/// <summary>
	/// Balle (pastille) que Pacman doit ramasser.
	/// Patron Prototype : Clone() crée une copie indépendante (sprite compris) sur une autre entité.
	/// Patron Observer : OnCollected notifie les écouteurs lorsqu'elle est ramassée.
	/// </summary>
	class Ball : public homer::Component {
	public:
		Ball(homer::Entity* parent, const homer::RectI& source, float size, int points);
		virtual ~Ball() = default;

		/// <summary>Crée une copie identique de cette balle sur l'entité donnée.</summary>
		virtual Ball* Clone(homer::Entity* target) const;

		/// <summary>Marque la balle comme ramassée et notifie les observateurs.</summary>
		virtual void Collect();

		virtual bool IsSpecial() const { return false; }

		bool IsCollected() const { return m_collected; }
		int GetPoints() const { return m_points; }

		homer::Subject<Ball*> OnCollected;

	protected:
		homer::RectI m_source;
		float m_size = 0.0f;
		int m_points = 0;
		bool m_collected = false;
		size_t m_soundId = 0;
	};
}
