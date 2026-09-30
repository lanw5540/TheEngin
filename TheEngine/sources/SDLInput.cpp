#include "SDLInput.h"
#include "SDL.h"

void homer::SDLInput::Update() {
	SDL_Event _event;
	while (SDL_PollEvent(&_event)) {
		switch (_event.type) {
		case SDL_QUIT:
			
			m_QuitRequested = true;
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP: {
			const int _index = _event.button.button - 1;
			if (_index >= 0 && _index < 3) {
				m_MouseStates[_index] = (_event.type == SDL_MOUSEBUTTONDOWN);
			}
			break;
		}
		case SDL_MOUSEMOTION:
			m_MouseX = _event.motion.x;
			m_MouseY = _event.motion.y;
			break;
		default:
			break;
		}
	}
	
	m_KeyStates = SDL_GetKeyboardState(nullptr);
}
bool homer::SDLInput::IsKeyDown(EKey key) const {
	if (m_KeyStates == nullptr) {
		return false;
	}
	
	return m_KeyStates[static_cast<int>(key)] == 1;
}
bool homer::SDLInput::IsButtonDown(EMouseButton button) const {
	const int _index = static_cast<int>(button) - 1;
	if (_index < 0 || _index >= 3) {
		return false;
	}
	return m_MouseStates[_index];
}
void homer::SDLInput::GetMousePosition(int* x, int* y) const {
	if (x != nullptr) { *x = m_MouseX; }
	if (y != nullptr) { *y = m_MouseY; }
}