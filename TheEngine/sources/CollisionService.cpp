#include "CollisionService.h"
#include "Entity.h"
#include "Tilemap.h"
#include <algorithm>
#include <cmath>

void homer::CollisionService::Register(const std::string& group, Entity* entity) {
	if (entity == nullptr || group.empty()) {
		return;
	}
	std::vector<Entity*>& list = m_groups[group];
	if (std::find(list.begin(), list.end(), entity) == list.end()) {
		list.emplace_back(entity);
	}
}

void homer::CollisionService::Unregister(const std::string& group, Entity* entity) {
	auto it = m_groups.find(group);
	if (it == m_groups.end()) {
		return;
	}
	std::vector<Entity*>& list = it->second;
	list.erase(std::remove(list.begin(), list.end(), entity), list.end());
}

void homer::CollisionService::UnregisterAll(Entity* entity) {
	for (auto& pair : m_groups) {
		std::vector<Entity*>& list = pair.second;
		list.erase(std::remove(list.begin(), list.end(), entity), list.end());
	}
}

void homer::CollisionService::SetTilemap(Tilemap* tilemap, const std::string& collisionLayer) {
	m_tilemap = tilemap;
	m_collisionLayer = collisionLayer;
}

void homer::CollisionService::Clear() {
	m_groups.clear();
	m_tilemap = nullptr;
	m_collisionLayer.clear();
}

bool homer::CollisionService::IsColliding(
	const std::string& group,
	float x, float y, float w, float h,
	Entity* ignore,
	Entity** outOther
) const {
	if (outOther != nullptr) {
		*outOther = nullptr;
	}

	auto it = m_groups.find(group);
	if (it == m_groups.end()) {
		return false;
	}

	for (Entity* other : it->second) {
		if (other == nullptr || other == ignore) {
			continue;
		}
		if (RectVsRect(x, y, w, h, other->GetX(), other->GetY(), other->GetWidth(), other->GetHeight())) {
			if (outOther != nullptr) {
				*outOther = other;
			}
			return true;
		}
	}
	return false;
}

bool homer::CollisionService::IsCollidingWithMap(float x, float y, float w, float h) const {
	if (m_tilemap == nullptr || m_collisionLayer.empty()) {
		return false;
	}

	// Convertit en coordonnées locales à la carte (la carte peut être décalée à l'écran)
	x -= m_tilemap->GetOffsetX();
	y -= m_tilemap->GetOffsetY();

	const TLayer* layer = m_tilemap->GetLayer(m_collisionLayer);
	if (layer == nullptr || layer->empty()) {
		return false;
	}

	const int tileW = m_tilemap->GetTileWidth();
	const int tileH = m_tilemap->GetTileHeight();
	const int mapW = m_tilemap->GetMapWidth();
	const int mapH = m_tilemap->GetMapHeight();
	if (tileW <= 0 || tileH <= 0 || mapW <= 0 || mapH <= 0) {
		return false;
	}

	// Empêche de sortir des bornes de la carte
	if (x < 0.0f || y < 0.0f
		|| (x + w) > static_cast<float>(mapW * tileW)
		|| (y + h) > static_cast<float>(mapH * tileH)) {
		return true;
	}

	// Optimisation : ne teste que les tuiles chevauchées par le rectangle de l'entité
	const int tLeftTile = Clamp(static_cast<int>(x / static_cast<float>(tileW)), 0, mapW - 1);
	const int tRightTile = Clamp(static_cast<int>((x + w - 0.01f) / static_cast<float>(tileW)), 0, mapW - 1);
	const int tTopTile = Clamp(static_cast<int>(y / static_cast<float>(tileH)), 0, mapH - 1);
	const int tBottomTile = Clamp(static_cast<int>((y + h - 0.01f) / static_cast<float>(tileH)), 0, mapH - 1);

	for (int ty = tTopTile; ty <= tBottomTile; ++ty) {
		for (int tx = tLeftTile; tx <= tRightTile; ++tx) {
			// Toute tuile non nulle dans le calque de collision représente un obstacle
			if ((*layer)[static_cast<size_t>(ty)][static_cast<size_t>(tx)] != 0) {
				return true;
			}
		}
	}

	return false;
}

bool homer::CollisionService::PointVsCircle(float px, float py, float cx, float cy, float cr) const {
	return Distance(px, py, cx, cy) <= cr;
}

bool homer::CollisionService::CircleVsCircle(float c1x, float c1y, float c1r, float c2x, float c2y, float c2r) const {
	return Distance(c1x, c1y, c2x, c2y) <= (c1r + c2r);
}

bool homer::CollisionService::PointVsRect(float px, float py, float rx, float ry, float rw, float rh) const {
	return (px >= rx) && (py >= ry) && (px <= rx + rw) && (py <= ry + rh);
}

bool homer::CollisionService::RectVsRect(
	float r1x, float r1y, float r1w, float r1h,
	float r2x, float r2y, float r2w, float r2h
) const {
	return (r1x <= r2x + r2w)
		&& (r1x + r1w >= r2x)
		&& (r1y <= r2y + r2h)
		&& (r1y + r1h >= r2y);
}

bool homer::CollisionService::RectVsCircle(float rx, float ry, float rw, float rh, float cx, float cy, float cr) const {
	float tx = cx;
	float ty = cy;

	// Choisit le point du rectangle le plus proche du centre du cercle
	if (tx < rx) { tx = rx; }
	if (tx > rx + rw) { tx = rx + rw; }
	if (ty < ry) { ty = ry; }
	if (ty > ry + rh) { ty = ry + rh; }

	return PointVsCircle(tx, ty, cx, cy, cr);
}

bool homer::CollisionService::PointVsLine(float px, float py, float x1, float y1, float x2, float y2) const {
	const float lineLen = Distance(x1, y1, x2, y2);
	const float d1 = Distance(px, py, x1, y1);
	const float d2 = Distance(px, py, x2, y2);
	const float buffer = 0.1f;

	return (d1 + d2 >= lineLen - buffer) && (d1 + d2 <= lineLen + buffer);
}

bool homer::CollisionService::LineVsCircle(float x1, float y1, float x2, float y2, float cx, float cy, float cr) const {
	// 1. Vérifie les extrémités du segment
	if (PointVsCircle(x1, y1, cx, cy, cr) || PointVsCircle(x2, y2, cx, cy, cr)) {
		return true;
	}

	// 2. Projection du centre du cercle sur le segment
	const float len = Distance(x1, y1, x2, y2);
	if (len <= 0.0001f) {
		return false;
	}
	const float dot = (((cx - x1) * (x2 - x1)) + ((cy - y1) * (y2 - y1))) / (len * len);
	const float closestX = x1 + (dot * (x2 - x1));
	const float closestY = y1 + (dot * (y2 - y1));

	// 3. Vérifie que le point projeté appartient au segment
	if (!PointVsLine(closestX, closestY, x1, y1, x2, y2)) {
		return false;
	}

	// 4. Compare la distance au rayon du cercle
	return Distance(closestX, closestY, cx, cy) <= cr;
}

bool homer::CollisionService::LineVsLine(
	float x1, float y1, float x2, float y2,
	float x3, float y3, float x4, float y4
) const {
	const float a1 = x2 - x1;
	const float a2 = x4 - x3;
	const float b1 = y2 - y1;
	const float b2 = y4 - y3;
	const float c1 = x1 - x3;
	const float c2 = y1 - y3;

	const float denom = a1 * b2 - a2 * b1;
	if (std::fabs(denom) < 0.0001f) {
		return false;
	}

	const float ua = (a2 * c2 - b2 * c1) / denom;
	const float ub = (a1 * c2 - b1 * c1) / denom;

	return (ua >= 0.0f && ua <= 1.0f && ub >= 0.0f && ub <= 1.0f);
}

bool homer::CollisionService::LineVsRect(float x1, float y1, float x2, float y2, float rx, float ry, float rw, float rh) const {
	const bool left = LineVsLine(x1, y1, x2, y2, rx, ry, rx, ry + rh);
	const bool right = LineVsLine(x1, y1, x2, y2, rx + rw, ry, rx + rw, ry + rh);
	const bool top = LineVsLine(x1, y1, x2, y2, rx, ry, rx + rw, ry);
	const bool bottom = LineVsLine(x1, y1, x2, y2, rx, ry + rh, rx + rw, ry + rh);
	return left || right || top || bottom;
}

int homer::CollisionService::Clamp(int value, int minVal, int maxVal) {
	if (value < minVal) { return minVal; }
	if (value > maxVal) { return maxVal; }
	return value;
}

float homer::CollisionService::Distance(float x1, float y1, float x2, float y2) {
	const float dx = x2 - x1;
	const float dy = y2 - y1;
	return std::sqrt(dx * dx + dy * dy);
}
