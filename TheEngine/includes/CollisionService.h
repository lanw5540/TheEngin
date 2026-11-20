#pragma once
#include "ICollision.h"
#include <map>
#include <string>
#include <vector>

namespace homer {
	/// <summary>
	/// Implémentation concrète du service de collisions (entités par groupes + calque de Tilemap).
	/// </summary>
	class CollisionService final : public ICollision {
	public:
		CollisionService() = default;
		virtual ~CollisionService() = default;

		virtual void Register(const std::string& group, Entity* entity) override;
		virtual void Unregister(const std::string& group, Entity* entity) override;
		virtual void UnregisterAll(Entity* entity) override;
		virtual void SetTilemap(Tilemap* tilemap, const std::string& collisionLayer) override;
		virtual void Clear() override;

		virtual bool IsColliding(
			const std::string& group,
			float x, float y, float w, float h,
			Entity* ignore = nullptr,
			Entity** outOther = nullptr
		) const override;

		virtual bool IsCollidingWithMap(float x, float y, float w, float h) const override;

		virtual bool PointVsCircle(float px, float py, float cx, float cy, float cr) const override;
		virtual bool CircleVsCircle(float c1x, float c1y, float c1r, float c2x, float c2y, float c2r) const override;
		virtual bool PointVsRect(float px, float py, float rx, float ry, float rw, float rh) const override;
		virtual bool RectVsRect(float r1x, float r1y, float r1w, float r1h, float r2x, float r2y, float r2w, float r2h) const override;
		virtual bool RectVsCircle(float rx, float ry, float rw, float rh, float cx, float cy, float cr) const override;
		virtual bool PointVsLine(float px, float py, float x1, float y1, float x2, float y2) const override;
		virtual bool LineVsCircle(float x1, float y1, float x2, float y2, float cx, float cy, float cr) const override;
		virtual bool LineVsLine(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) const override;
		virtual bool LineVsRect(float x1, float y1, float x2, float y2, float rx, float ry, float rw, float rh) const override;

	private:
		static int Clamp(int value, int minVal, int maxVal);
		static float Distance(float x1, float y1, float x2, float y2);

		std::map<std::string, std::vector<Entity*>> m_groups;
		Tilemap* m_tilemap = nullptr;
		std::string m_collisionLayer;
	};
}
