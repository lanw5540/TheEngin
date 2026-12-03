#include "Tilemap.h"
#include "ILogger.h"
#include "Entity.h"
#include <fstream>
#include <sstream>

homer::Tilemap::Tilemap(Entity* parent)
	: Component(parent) {
}

void homer::Tilemap::LoadTileset(const std::string& image, int tileW, int tileH, int col, int count) {
	m_tileset.clear();
	m_tileWidth = tileW;
	m_tileHeight = tileH;
	m_tilesetTexture = Gfx().LoadTexture(image);

	if (m_tilesetTexture == 0 || col <= 0 || count <= 0) {
		return;
	}

	m_tileset.reserve(static_cast<size_t>(count));
	for (int i = 0; i < count; ++i) {
		const int tileY = i / col;
		const int tileX = i - tileY * col;
		const RectI tile = {
			tileX * tileW,
			tileY * tileH,
			tileW,
			tileH
		};
		m_tileset.push_back(tile);
	}
}

void homer::Tilemap::AddLayer(const std::string& layerName, const TLayer& layer) {
	if (m_tilemap.count(layerName) == 0) {
		m_tilemap.emplace(layerName, layer);
		m_layerOrder.push_back(layerName);
		m_layerVisibility[layerName] = true;

		if (m_mapHeight == 0 && !layer.empty()) {
			m_mapHeight = static_cast<int>(layer.size());
			m_mapWidth = static_cast<int>(layer[0].size());
		}
	}
}

bool homer::Tilemap::LoadFromTMX(const std::string& tmxFile) {
	std::ifstream file(tmxFile);
	if (!file.is_open()) {
		Logger().Error("Impossible d'ouvrir le fichier TMX");
		return false;
	}

	std::stringstream buffer;
	buffer << file.rdbuf();
	const std::string content = buffer.str();

	size_t searchPos = 0;
	bool loadedAnyLayer = false;

	while (true) {
		const size_t layerPos = content.find("<layer", searchPos);
		if (layerPos == std::string::npos) {
			break;
		}

		const size_t layerTagEnd = content.find('>', layerPos);
		if (layerTagEnd == std::string::npos) {
			break;
		}

		const std::string layerTag = content.substr(layerPos, layerTagEnd - layerPos + 1);
		const std::string layerName = ExtractAttribute(layerTag, "name");

		const size_t dataStartTag = content.find("<data", layerTagEnd);
		const size_t dataOpenEnd = (dataStartTag != std::string::npos) ? content.find('>', dataStartTag) : std::string::npos;
		const size_t dataClose = (dataOpenEnd != std::string::npos) ? content.find("</data>", dataOpenEnd) : std::string::npos;

		if (dataOpenEnd == std::string::npos || dataClose == std::string::npos) {
			break;
		}

		const std::string csvData = content.substr(dataOpenEnd + 1, dataClose - dataOpenEnd - 1);
		const TLayer parsedLayer = ParseCsvLayer(csvData);
		if (!layerName.empty() && !parsedLayer.empty()) {
			AddLayer(layerName, parsedLayer);
			loadedAnyLayer = true;
		}

		searchPos = dataClose + 7;
	}

	return loadedAnyLayer;
}

void homer::Tilemap::SetLayerVisible(const std::string& layerName, bool visible) {
	if (m_layerVisibility.count(layerName) > 0) {
		m_layerVisibility[layerName] = visible;
	}
}

void homer::Tilemap::Draw() {
	if (m_tilesetTexture == 0 || m_tileset.empty()) {
		return;
	}

	for (const std::string& layerName : m_layerOrder) {
		auto visIt = m_layerVisibility.find(layerName);
		if (visIt != m_layerVisibility.end() && !visIt->second) {
			continue;
		}

		auto layerIt = m_tilemap.find(layerName);
		if (layerIt != m_tilemap.end()) {
			DrawLayer(layerIt->second);
		}
	}
}

bool homer::Tilemap::HasLayer(const std::string& layerName) const {
	return m_tilemap.count(layerName) > 0;
}

const homer::TLayer* homer::Tilemap::GetLayer(const std::string& layerName) const {
	auto it = m_tilemap.find(layerName);
	if (it != m_tilemap.end()) {
		return &it->second;
	}
	return nullptr;
}

void homer::Tilemap::DrawLayer(const TLayer& layer) const {
	for (size_t y = 0; y < layer.size(); ++y) {
		for (size_t x = 0; x < layer[y].size(); ++x) {
			
			const int tileIndex = layer[y][x] - 1;
			if (tileIndex >= 0 && static_cast<size_t>(tileIndex) < m_tileset.size()) {
				DrawTile(tileIndex, static_cast<int>(x), static_cast<int>(y));
			}
		}
	}
}

float homer::Tilemap::GetOffsetX() const {
	return (m_entity != nullptr) ? m_entity->GetX() : 0.0f;
}

float homer::Tilemap::GetOffsetY() const {
	return (m_entity != nullptr) ? m_entity->GetY() : 0.0f;
}

void homer::Tilemap::DrawTile(int tileIndex, int gridX, int gridY) const {
	const RectI& src = m_tileset[static_cast<size_t>(tileIndex)];
	const int tileW = GetTileWidth();
	const int tileH = GetTileHeight();
	const RectF dst = {
		GetOffsetX() + static_cast<float>(gridX * tileW),
		GetOffsetY() + static_cast<float>(gridY * tileH),
		static_cast<float>(tileW),
		static_cast<float>(tileH)
	};
	Gfx().DrawTexture(m_tilesetTexture, src, dst, 0.0, Flip(), Color::White);
}

std::string homer::Tilemap::ExtractAttribute(const std::string& tag, const std::string& attrName) {
	const std::string key = attrName + "=\"";
	const size_t start = tag.find(key);
	if (start == std::string::npos) {
		return "";
	}
	const size_t valueStart = start + key.size();
	const size_t valueEnd = tag.find('"', valueStart);
	if (valueEnd == std::string::npos) {
		return "";
	}
	return tag.substr(valueStart, valueEnd - valueStart);
}

homer::TLayer homer::Tilemap::ParseCsvLayer(const std::string& csvData) {
	TLayer layer;
	std::istringstream stream(csvData);
	std::string line;

	while (std::getline(stream, line)) {
		std::vector<int> row;
		std::istringstream lineStream(line);
		std::string cell;

		while (std::getline(lineStream, cell, ',')) {
			
			const size_t first = cell.find_first_not_of(" \t\r\n");
			if (first == std::string::npos) {
				continue;
			}
			const size_t last = cell.find_last_not_of(" \t\r\n");
			const std::string trimmed = cell.substr(first, last - first + 1);
			if (!trimmed.empty()) {
				row.push_back(std::stoi(trimmed));
			}
		}

		if (!row.empty()) {
			layer.push_back(row);
		}
	}

	return layer;
}
