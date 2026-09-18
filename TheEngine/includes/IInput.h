#pragma once

class IInput {
public:
	virtual ~IInput() = default;

	virtual void Update() = 0;
	virtual bool IsKeyDown(int key) = 0;
	virtual bool IsButtonDown(int button) = 0;
	virtual void GetMousePosition(int* x, int*) = 0;
	

};
