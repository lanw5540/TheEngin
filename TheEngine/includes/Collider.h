#pragma once
#include "Component.h"
#include <string>

namespace homer {
	/// <summary>
	/// Composant enregistrant automatiquement son entité dans un groupe du service de collisions.
	/// </summary>
	class Collider final : public Component {
	public:
		Collider(Entity* parent, const std::string& group);
		virtual ~Collider() = default;

		virtual void Start() override;
		virtual void Destroy() override;

		const std::string& GetGroup() const { return m_group; }

	private:
		std::string m_group;
	};
}
