#include "GameScene.h"
#include "Entity.h"
#include "Tilemap.h"
#include "Player.h"
#include "BallController.h"
#include "SceneSwitcher.h"
#include "TextComponent.h"
#include "Color.h"
#include "ICollision.h"

namespace {
	const float MAZE_SCALE = 2.5f;
	const int   TILE_SIZE = 20;
	const int   MAZE_COLS = 28;
	const int   MAZE_ROWS = 31;
	const int   WINDOW_WIDTH = 800;
	const float MAZE_OFFSET_X = static_cast<float>((WINDOW_WIDTH - MAZE_COLS * TILE_SIZE) / 2);
	const float MAZE_OFFSET_Y = 0.0f;

	const float PLAYER_SIZE = 18.0f;
}

void pacman::GameScene::Load() {
	// Labyrinthe
	homer::Entity* mapEntity = Instantiate("LevelMap");
	mapEntity->SetPosition(MAZE_OFFSET_X, MAZE_OFFSET_Y);
	homer::Tilemap* tilemap = mapEntity->AddComponent<homer::Tilemap>();
	tilemap->LoadTileset("assets/image/PacManAsset.png", 8, 8, 85, 2635);
	tilemap->SetScale(MAZE_SCALE);
	tilemap->LoadFromTMX("assets/Tile/Maze.tmx");
	Collision().SetTilemap(tilemap, "Wall");
	
	tilemap->SetLayerVisible("BallLocation", false);

	
	homer::Entity* ballsEntity = Instantiate("Balls");
	BallController* balls = ballsEntity->AddComponent<BallController>("Player");
	balls->AddPrototype("Ball", homer::RectI{ 16, 8, 8, 8 }, static_cast<float>(TILE_SIZE), 10);
	balls->SpawnFromLayer(*tilemap, "BallLocation", "Ball");
	

	//Pacman
	homer::Entity* player = Instantiate("Player");
	player->SetPosition(
		MAZE_OFFSET_X + 14.0f * TILE_SIZE - PLAYER_SIZE * 0.5f,
		MAZE_OFFSET_Y + 23.0f * TILE_SIZE + (TILE_SIZE - PLAYER_SIZE) * 0.5f
	);
	player->AddComponent<Player>(PLAYER_SIZE, 120.0f);

	// HUD
	homer::Entity* hud1 = Instantiate("HudLine1");
	hud1->SetPosition(4.0f, 4.0f);
	hud1->AddComponent<TextComponent>("Fleches = bouger, TAB = Menu", "assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf", 14, homer::Color::White);
	hud1->AddComponent<SceneSwitcher>("Menu", homer::EKey::EKEY_TAB, homer::EKey::EKEY_TAB);
}
