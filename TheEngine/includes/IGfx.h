#pragma once

class IGfx {
public:
	virtual int Init(const char* title, int w, int h) = 0;
	virtual void Shutdown() = 0;
};