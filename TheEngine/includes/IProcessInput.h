#pragma once

class IProcessInput {
public:
	virtual int Init() = 0;
	virtual void Shutdown() = 0;
};
