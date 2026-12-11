#include "GameScene.h"
#include "Entity.h"
#include "Tilemap.h"
#include "Player.h"
#include "Ghost.h"
#include "BallController.h"
#include "SceneSwitcher.h"
#include "TextComponent.h"
#include "ScoreLabel.h"
#include "Color.h"
#include "ICollision.h"
#include <string>

namespace {
	const float MAZE_SCALE = 2.5f;
	const int   TILE_SIZE = 20;
	const int   MAZE_COLS = 28;
	const int   MAZE_ROWS = 31;
	const int   WINDOW_WIDTH = 800;
	const float MAZE_OFFSET_X = static_cast<float>((WINDOW_WIDTH - MAZE_COLS * TILE_SIZE) / 2);
	const float MAZE_OFFSET_Y = 0.0f;

	const float PLAYER_SIZE = 18.0f;
	const float GHOST_SIZE = 18.0f;
	const char* FONT = "assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf";
}

void pacman::GameScene::Load() {
	//retour au menu
	homer::Entity* backmenu = Instantiate("Menu");
	backmenu->AddComponent<SceneSwitcher>("Menu", homer::EKey::EKEY_RETURN, homer::EKey::EKEY_TAB);
	// Labyrinthe
	homer::Entity* mapEntity = Instantiate("LevelMap");
	mapEntity->SetPosition(MAZE_OFFSET_X, MAZE_OFFSET_Y);
	homer::Tilemap* tilemap = mapEntity->AddComponent<homer::Tilemap>();
	tilemap->LoadTileset("assets/image/PacManAsset.png", 8, 8, 85, 2635);
	tilemap->SetScale(MAZE_SCALE);
	tilemap->LoadFromTMX("assets/Tile/Maze.tmx");
	Collision().SetTilemap(tilemap, "Wall");
	
	tilemap->SetLayerVisible("BallLocation", false);
	tilemap->SetLayerVisible("SpecialBallLocation", false);
	tilemap->SetLayerVisible("GhostSpawnPoint", false);

	homer::Entity* ballsEntity = Instantiate("Balls");
	BallController* balls = ballsEntity->AddComponent<BallController>("Player");
	balls->AddPrototype("Ball", homer::RectI{ 16, 8, 8, 8 }, static_cast<float>(TILE_SIZE), 10);
	// SpecialBall
	balls->AddSpecialPrototype("SpecialBall", homer::RectI{ 8, 24, 8, 8 }, static_cast<float>(TILE_SIZE), 50);
	balls->SpawnFromLayer(*tilemap, "BallLocation", "Ball", "SpecialBallLocation");
	balls->SpawnFromLayer(*tilemap, "SpecialBallLocation", "SpecialBall");


	//Pacman
	homer::Entity* player = Instantiate("Player");
	player->SetPosition(
		MAZE_OFFSET_X + 14.0f * TILE_SIZE - PLAYER_SIZE * 0.5f,
		MAZE_OFFSET_Y + 23.0f * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) * 0.5f
	);
	player->AddComponent<Player>(PLAYER_SIZE, 120.0f);

	// Porte de la base
	int doorRow = -1;
	int doorMinCol = 0;
	int doorMaxCol = 0;
	if (const homer::TLayer* door = tilemap->GetLayer("GhostBaseDoor")) {
		for (size_t row = 0; row < door->size(); ++row) {
			for (size_t col = 0; col < (*door)[row].size(); ++col) {
				if ((*door)[row][col] == 0) {
					continue;
				}
				const int tileCol = static_cast<int>(col);
				const int tileRow = static_cast<int>(row);
				if (doorRow < 0) {
					doorRow = tileRow;
					doorMinCol = tileCol;
					doorMaxCol = tileCol;
				} else if (tileRow == doorRow) {
					if (tileCol < doorMinCol) {
						doorMinCol = tileCol;
					}
					if (tileCol > doorMaxCol) {
						doorMaxCol = tileCol;
					}
				}
			}
		}
	}

	// Ghost
	if (const homer::TLayer* spawns = tilemap->GetLayer("GhostSpawnPoint")) {
		const float tileW = static_cast<float>(tilemap->GetTileWidth());
		const float tileH = static_cast<float>(tilemap->GetTileHeight());
		int colorIndex = 0;
		for (size_t row = 0; row < spawns->size(); ++row) {
			for (size_t col = 0; col < (*spawns)[row].size(); ++col) {
				if ((*spawns)[row][col] == 0) {
					continue;
				}
				homer::Entity* ghost = Instantiate("Ghost" + std::to_string(colorIndex));
				const float x = tilemap->GetOffsetX() + static_cast<float>(col) * tileW + (tileW - GHOST_SIZE) * 0.5f;
				const float y = tilemap->GetOffsetY() + static_cast<float>(row) * tileH + (tileH - GHOST_SIZE) * 0.5f;
				ghost->SetPosition(x, y);
				ghost->AddComponent<Ghost>(
					colorIndex,
					tileW,
					tileH,
					tilemap->GetOffsetX(),
					tilemap->GetOffsetY(),
					doorRow,
					doorMinCol,
					doorMaxCol
				);
				++colorIndex;
			}
		}
	}
	const float scoreX = MAZE_OFFSET_X + MAZE_COLS * TILE_SIZE + 12.0f;
	homer::Entity* scoreTitle = Instantiate("ScoreTitle");
	scoreTitle->SetPosition(scoreX, 24.0f);
	scoreTitle->AddComponent<TextComponent>("SCORE", FONT, 16, homer::Color::White);

	homer::Entity* scoreValue = Instantiate("ScoreValue");
	scoreValue->SetPosition(scoreX, 48.0f);
	scoreValue->AddComponent<TextComponent>("0", FONT, 22, homer::Color(255, 220, 0));
	scoreValue->AddComponent<ScoreLabel>("Balls");
}
