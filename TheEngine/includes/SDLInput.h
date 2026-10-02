#pragma once
#include "IInput.h"	

namespace homer {

	class SDLInput final : public IInput {
	public:
		virtual ~SDLInput() = default;
		virtual bool IsKeyDown(EKey key) const override;
		virtual bool IsButtonDown(EMouseButton button) const override;
		virtual void GetMousePosition(int* x, int* y) const override;
	protected:
		virtual void Update() override;
		virtual bool IsQuitRequested() const override { return m_quitRequested; }
	private:
		const unsigned char* m_keyStates = nullptr;
		int m_mouseX = 0;
		int m_mouseY = 0;
		bool m_mouseStates[3]{ false, false, false };
		bool m_quitRequested = false;
	};
}