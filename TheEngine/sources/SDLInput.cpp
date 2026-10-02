#include "SDLInput.h"
#include "SDL.h"

void homer::SDLInput::Update() {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
		case SDL_QUIT:
			
			m_quitRequested = true;
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP: {
			const int index = event.button.button - 1;
			if (index >= 0 && index < 3) {
				m_mouseStates[index] = (event.type == SDL_MOUSEBUTTONDOWN);
			}
			break;
		}
		case SDL_MOUSEMOTION:
			m_mouseX = event.motion.x;
			m_mouseY = event.motion.y;
			break;
		default:
			break;
		}
	}
	
	m_keyStates = SDL_GetKeyboardState(nullptr);
}
bool homer::SDLInput::IsKeyDown(EKey key) const {
	if (m_keyStates == nullptr) {
		return false;
	}
	
	return m_keyStates[static_cast<int>(key)] == 1;
}
bool homer::SDLInput::IsButtonDown(EMouseButton button) const {
	const int index = static_cast<int>(button) - 1;
	if (index < 0 || index >= 3) {
		return false;
	}
	return m_mouseStates[index];
}
void homer::SDLInput::GetMousePosition(int* x, int* y) const {
	if (x != nullptr) { *x = m_mouseX; }
	if (y != nullptr) { *y = m_mouseY; }
}