#include "Collider.h"
#include "ICollision.h"

homer::Collider::Collider(Entity* parent, const std::string& group)
	: Component(parent),
	m_group(group) {
}

void homer::Collider::Start() {
	Collision().Register(m_group, m_entity);
}

void homer::Collider::Destroy() {
	Collision().Unregister(m_group, m_entity);
}
