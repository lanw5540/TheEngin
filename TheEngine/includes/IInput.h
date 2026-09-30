#pragma once

namespace homer {

	enum class EKey {
		EKEY_RIGHT = 79,
		EKEY_LEFT = 80,
		EKEY_DOWN = 81,
		EKEY_UP = 82,
		EKEY_RETURN = 40,
		EKEY_ESCAPE = 41,
		EKEY_BACKSPACE = 42,
		EKEY_TAB = 43,
		EKEY_SPACE = 44
	};

	enum class EMouseButton {
		MBUTTON_LEFT = 1,
		MBUTTON_MIDDLE = 2,
		MBUTTON_RIGHT = 3
	};

	class IInput {
	public:
		virtual ~IInput() = default;
		virtual bool IsKeyDown(EKey key) const = 0;
		virtual bool IsButtonDown(EMouseButton button) const = 0;
		virtual void GetMousePosition(int* x, int* y) const = 0;
	protected:

		friend class Engine;
		virtual void Update() = 0;
		virtual bool IsQuitRequested() const = 0;
	};
}