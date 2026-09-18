#pragma once
#include "IInput.h"	

class SDLInput : public IInput {
public:
	virtual int Init() override;
	virtual ~SDLInput();
	virtual void InputProcess();
private:
};