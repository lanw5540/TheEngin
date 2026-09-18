#pragma once

class IShape {
public:
	virtual ~IShape() = default;

	virtual void Draw() = 0;
	virtual void SetPosition(float x, float y) = 0;

};