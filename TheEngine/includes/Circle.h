#pragma once
#include "IShape.h"

class Circle :public IShape {
public:
	Circle(float centerX, float centerY, float radius);
	virtual ~Circle() = default;

	virtual void Draw() override;

	virtual void SetPosition(float x, float y) override;

private:
	float m_centerX = 0.0f;
	float m_centerY = 0.0f;
	float m_radius = 0.0f;

};