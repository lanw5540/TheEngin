#pragma once
#include <string>

namespace homer {
	class Entity;
	class Tilemap;

	/// <summary>
	/// Interface de service responsable de la détection de collisions entre entités, formes géométriques et tilemap.
	/// </summary>
	class ICollision {
	public:
		virtual ~ICollision() = default;

			
		virtual void Register(const std::string& group, Entity* entity) = 0;
		virtual void Unregister(const std::string& group, Entity* entity) = 0;
		virtual void UnregisterAll(Entity* entity) = 0;
		virtual void SetTilemap(Tilemap* tilemap, const std::string& collisionLayer) = 0;
		virtual void Clear() = 0;

		
		virtual bool IsColliding(
			const std::string& group,
			float x, float y, float w, float h,
			Entity* ignore = nullptr,
			Entity** outOther = nullptr
		) const = 0;

		virtual bool IsCollidingWithMap(float x, float y, float w, float h) const = 0;

		//calcul de collision entre formes géométriques
		virtual bool PointVsCircle(float px, float py, float cx, float cy, float cr) const = 0;
		virtual bool CircleVsCircle(float c1x, float c1y, float c1r, float c2x, float c2y, float c2r) const = 0;
		virtual bool PointVsRect(float px, float py, float rx, float ry, float rw, float rh) const = 0;
		virtual bool RectVsRect(float r1x, float r1y, float r1w, float r1h, float r2x, float r2y, float r2w, float r2h) const = 0;
		virtual bool RectVsCircle(float rx, float ry, float rw, float rh, float cx, float cy, float cr) const = 0;
		virtual bool PointVsLine(float px, float py, float x1, float y1, float x2, float y2) const = 0;
		virtual bool LineVsCircle(float x1, float y1, float x2, float y2, float cx, float cy, float cr) const = 0;
		virtual bool LineVsLine(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) const = 0;
		virtual bool LineVsRect(float x1, float y1, float x2, float y2, float rx, float ry, float rw, float rh) const = 0;
	};
}
