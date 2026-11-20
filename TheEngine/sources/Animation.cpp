#include "Animation.h"

homer::Animation::Animation(Entity* parent)
	: Sprite(parent) {
}

homer::Animation::Animation(Entity* parent, const std::string& filename)
	: Sprite(parent, filename) {
}

void homer::Animation::InitAnimation(int frameInRows, int frameWidth, int frameHeight) {
	m_frameInRows = (frameInRows > 0) ? frameInRows : 1;
	m_frameWidth = frameWidth;
	m_frameHeight = frameHeight;
}

void homer::Animation::SetOffset(int offsetX, int offsetY) {
	m_offsetX = offsetX;
	m_offsetY = offsetY;
}

void homer::Animation::AddClip(const std::string& name, int start, int count, float delay) {
	Clip clip;
	clip.start = start;
	clip.count = (count > 0) ? count : 1;
	clip.delay = (delay > 0.0f) ? delay : 0.1f;
	m_clips[name] = clip;
}

void homer::Animation::Play(const std::string& name, bool loop) {
	auto it = m_clips.find(name);
	if (it == m_clips.end()) {
		return;
	}

	// Ne réinitialise pas le clip s'il est déjà en train de jouer
	if (m_isPlaying && m_currentClipName == name) {
		m_loop = loop;
		return;
	}

	m_currentClipName = name;
	m_loop = loop;
	m_currentFrameIndex = 0;
	m_elapsed = 0.0f;
	m_isPlaying = true;
	UpdateSourceRect();
}

void homer::Animation::Stop() {
	m_isPlaying = false;
	m_elapsed = 0.0f;
}

void homer::Animation::Update(float dt) {
	if (!m_isPlaying) {
		return;
	}

	auto it = m_clips.find(m_currentClipName);
	if (it == m_clips.end()) {
		return;
	}

	const Clip& clip = it->second;
	m_elapsed += dt;
	while (m_elapsed >= clip.delay) {
		m_elapsed -= clip.delay;
		++m_currentFrameIndex;

		if (m_currentFrameIndex >= clip.count) {
			if (m_loop) {
				m_currentFrameIndex = 0;
			} else {
				m_currentFrameIndex = clip.count - 1;
				m_isPlaying = false;
				break;
			}
		}
		UpdateSourceRect();
	}
}

void homer::Animation::UpdateSourceRect() {
	auto it = m_clips.find(m_currentClipName);
	if (it == m_clips.end()) {
		return;
	}

	const int frameId = it->second.start + m_currentFrameIndex;
	const int row = frameId / m_frameInRows;
	const int col = frameId % m_frameInRows;

	m_src.x = m_offsetX + col * m_frameWidth;
	m_src.y = m_offsetY + row * m_frameHeight;
	m_src.w = m_frameWidth;
	m_src.h = m_frameHeight;
}
