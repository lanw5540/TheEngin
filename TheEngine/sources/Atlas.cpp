#include "Atlas.h"

homer::Atlas::Atlas(Entity* parent)
	: Sprite(parent) {
}

homer::Atlas::Atlas(Entity* parent, const std::string& filename)
	: Sprite(parent, filename) {
}

void homer::Atlas::AddFrame(const std::string& name, int x, int y, int w, int h) {
	m_frames[name] = { x, y, w, h };
}

void homer::Atlas::SetFrame(const std::string& name) {
	auto it = m_frames.find(name);
	if (it != m_frames.end()) {
		m_src = it->second;
	}
}
