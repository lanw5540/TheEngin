#pragma once
#include "Component.h"
#include "IDrawable.h"
#include "IGfx.h"
#include "Color.h"
#include <cstddef>
#include <map>
#include <string>
#include <vector>

namespace homer {
	typedef std::vector<RectI> TTileset;
	typedef std::vector<std::vector<int>> TLayer;
	typedef std::map<std::string, TLayer> TTilemap;

	/// <summary>
	/// Composant d'affichage d'une carte à tuiles multi-calques compatible avec le format Tiled (CSV).
	/// </summary>
	class Tilemap final : public Component, public IDrawable {
	public:
		explicit Tilemap(Entity* parent);
		virtual ~Tilemap() = default;

		/// <summary>Charge l'image du tileset et découpe les rectangles sources de chaque tuile.</summary>
		void LoadTileset(const std::string& image, int tileW, int tileH, int col, int count);

		/// <summary>Ajoute un calque de tuiles nommé à la carte.</summary>
		void AddLayer(const std::string& layerName, const TLayer& layer);

		/// <summary>Charge tous les calques CSV d'un fichier Tiled (.tmx).</summary>
		bool LoadFromTMX(const std::string& tmxFile);

		/// <summary>Active ou désactive l'affichage d'un calque précis.</summary>
		void SetLayerVisible(const std::string& layerName, bool visible);

		virtual void Draw() override;

		// Accesseurs utiles pour la détection de collisions sur un calque
		bool HasLayer(const std::string& layerName) const;
		const TLayer* GetLayer(const std::string& layerName) const;

		/// <summary>Définit le facteur d'agrandissement des tuiles à l'affichage (et pour les collisions).</summary>
		void SetScale(float scale) { m_scale = (scale > 0.0f) ? scale : 1.0f; }

		/// <summary>Taille d'une tuile à l'écran (en pixels, après agrandissement).</summary>
		int GetTileWidth() const { return static_cast<int>(m_tileWidth * m_scale); }
		int GetTileHeight() const { return static_cast<int>(m_tileHeight * m_scale); }

		/// <summary>Position de la carte à l'écran (position de l'entité qui la possède).</summary>
		float GetOffsetX() const;
		float GetOffsetY() const;
		int GetMapWidth() const { return m_mapWidth; }
		int GetMapHeight() const { return m_mapHeight; }

	private:
		void DrawLayer(const TLayer& layer) const;
		void DrawTile(int tileIndex, int gridX, int gridY) const;
		static std::string ExtractAttribute(const std::string& tag, const std::string& attrName);
		static TLayer ParseCsvLayer(const std::string& csvData);

		size_t m_tilesetTexture = 0;
		TTileset m_tileset;
		TTilemap m_tilemap;
		std::vector<std::string> m_layerOrder;
		std::map<std::string, bool> m_layerVisibility;

		int m_tileWidth = 32;
		int m_tileHeight = 32;
		float m_scale = 1.0f;
		int m_mapWidth = 0;
		int m_mapHeight = 0;
	};
}
