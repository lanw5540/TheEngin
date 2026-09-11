#pragma once
#include "IProcessInput.h"	

class SDLProcessInput : public IProcessInput {
public:
	virtual int Init() override;
	virtual ~SDLProcessInput();
	virtual void ProcessInput();
};