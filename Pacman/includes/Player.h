#pragma once
#include "Component.h"
#include "IUpdatable.h"
#include <cstddef>

namespace homer {
	class Animation;
}

namespace pacman {
	class Player final : public homer::Component, public homer::IUpdatable {
	public:
	
		explicit Player(homer::Entity* parent, float size = 18.0f, float speed = 120.0f);
		virtual ~Player() = default;

		virtual void Start() override;
		virtual void Update(float dt) override;
		virtual void Destroy() override;

	private:
		void SetupAnimation();
		void ReadInput();
		bool UpdateMovement(float dt);
		void UpdateAnimation(bool moved);

		
		bool TryMove(float dirX, float dirY, float step);
		
		bool TryAlignForTurn(float dirX, float dirY, float step);

		

		homer::Animation* m_animation = nullptr;
		float m_speed = 120.0f;

		float m_dirX = 0.0f;     
		float m_dirY = 0.0f;
		float m_wantedX = 0.0f;   
		float m_wantedY = 0.0f;

		size_t m_musicId = 0;
	};
}
