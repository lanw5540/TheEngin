#pragma once
#include "Sprite.h"
#include <map>
#include <string>

namespace homer {
	/// <summary>
	/// Composant dérivé de Sprite permettant d'enregistrer et sélectionner des frames nommées.
	/// </summary>
	class Atlas : public Sprite {
	public:
		explicit Atlas(Entity* parent);
		Atlas(Entity* parent, const std::string& filename);
		virtual ~Atlas() = default;

		/// <summary>Enregistre un rectangle source dans l'atlas sous un nom donné.</summary>
		void AddFrame(const std::string& name, int x, int y, int w, int h);
		/// <summary>Active la frame nommée comme source courante.</summary>
		void SetFrame(const std::string& name);

	private:
		std::map<std::string, RectI> m_frames;
	};
}
