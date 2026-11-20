#pragma once
#include "Component.h"
#include "IDrawable.h"
#include "IUpdatable.h"
#include "IGfx.h"
#include <algorithm>
#include <map>
#include <string>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

namespace homer {
	/// <summary>
	/// Entité finale contenant ses transformations et ses composants séparés (Updatable / Drawable).
	/// </summary>
	class Entity final {
	public:
		explicit Entity(const std::string& name);
		~Entity();

		void Start();
		void Update(float dt);
		void Draw();
		void Destroy();

		const std::string& GetName() const { return m_name; }

		// --- Transformations directement portées par l'entité ---
		void SetPosition(float x, float y) { m_x = x; m_y = y; }
		void SetX(float x) { m_x = x; }
		void SetY(float y) { m_y = y; }
		float GetX() const { return m_x; }
		float GetY() const { return m_y; }

		void SetSize(float w, float h) { m_width = w; m_height = h; }
		void SetWidth(float w) { m_width = w; }
		void SetHeight(float h) { m_height = h; }
		float GetWidth() const { return m_width; }
		float GetHeight() const { return m_height; }

		void SetRotation(double angle) { m_rotation = angle; }
		double GetRotation() const { return m_rotation; }

		void SetFlip(bool horizontal, bool vertical) { m_flip.h = horizontal; m_flip.v = vertical; }
		const Flip& GetFlip() const { return m_flip; }

		RectF GetBounds() const { return { m_x, m_y, m_width, m_height }; }

		// --- Gestion des composants avec templates ---

		/// <summary>
		/// Instancie et ajoute un composant de type T à l'entité, puis le classe dans la bonne liste.
		/// </summary>
		template<typename T, typename... Args>
		T* AddComponent(Args&&... args) {
			static_assert(std::is_base_of<Component, T>::value, "T doit heriter de homer::Component");

			T* cmp = new T(this, std::forward<Args>(args)...);
			m_components.emplace_back(cmp);

			const std::type_info* type = &typeid(*cmp);
			m_componentsByType[type] = cmp;

			// Séparation dans la ou les bonnes listes selon les interfaces implémentées
			if (IUpdatable* updatable = dynamic_cast<IUpdatable*>(cmp)) {
				m_updatables.emplace_back(updatable);
			}
			if (IDrawable* drawable = dynamic_cast<IDrawable*>(cmp)) {
				m_drawables.emplace_back(drawable);
			}

			if (m_started) {
				cmp->Start();
			}
			return cmp;
		}

		/// <summary>
		/// Recherche un composant de type T sur l'entité.
		/// </summary>
		template<typename T>
		T* GetComponent() {
			const std::type_info* type = &typeid(T);
			auto it = m_componentsByType.find(type);
			if (it != m_componentsByType.end()) {
				return static_cast<T*>(it->second);
			}

			// Permet aussi de retrouver un composant dérivé via sa classe parente (ex: Sprite pour Animation)
			for (auto cmp : m_components) {
				if (T* casted = dynamic_cast<T*>(cmp)) {
					return casted;
				}
			}
			return nullptr;
		}

		/// <summary>
		/// Retire et détruit le composant de type T de toutes les listes de l'entité.
		/// </summary>
		template<typename T>
		void RemoveComponent() {
			T* target = GetComponent<T>();
			if (target == nullptr) {
				return;
			}

			Component* baseCmp = static_cast<Component*>(target);

			if (IUpdatable* updatable = dynamic_cast<IUpdatable*>(baseCmp)) {
				m_updatables.erase(
					std::remove(m_updatables.begin(), m_updatables.end(), updatable),
					m_updatables.end());
			}
			if (IDrawable* drawable = dynamic_cast<IDrawable*>(baseCmp)) {
				m_drawables.erase(
					std::remove(m_drawables.begin(), m_drawables.end(), drawable),
					m_drawables.end());
			}

			const std::type_info* type = &typeid(*baseCmp);
			auto mapIt = m_componentsByType.find(type);
			if (mapIt != m_componentsByType.end() && mapIt->second == baseCmp) {
				m_componentsByType.erase(mapIt);
			}

			m_components.erase(
				std::remove(m_components.begin(), m_components.end(), baseCmp),
				m_components.end());

			baseCmp->Destroy();
			delete baseCmp;
		}

	private:
		std::string m_name;

		float m_x = 0.0f;
		float m_y = 0.0f;
		float m_width = 0.0f;
		float m_height = 0.0f;
		double m_rotation = 0.0;
		Flip m_flip = { false, false };

		bool m_started = false;

		std::vector<Component*> m_components;
		std::vector<IUpdatable*> m_updatables;
		std::vector<IDrawable*> m_drawables;
		std::map<const std::type_info*, Component*> m_componentsByType;
	};
}
