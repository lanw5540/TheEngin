#pragma once
#include "Component.h"
#include "Observer.h"
#include "IGfx.h"


namespace pacman {
	
	class Ball final : public homer::Component {
	public:
	
		Ball(homer::Entity* parent, const homer::RectI& source, float size, int points);
		virtual ~Ball() = default;

	
		Ball* Clone(homer::Entity* target) const;


		void Collect();

		bool IsCollected() const { return m_collected; }
		int GetPoints() const { return m_points; }

		
		homer::Subject<Ball*> OnCollected;

	private:
		homer::RectI m_source;
		float m_size = 0.0f;
		int m_points = 0;
		bool m_collected = false;

		size_t m_soundId = 0;
	};
}
