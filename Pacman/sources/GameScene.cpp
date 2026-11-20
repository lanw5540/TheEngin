#include "GameScene.h"
#include "Entity.h"
#include "Tilemap.h"
#include "Animation.h"
#include "Atlas.h"
#include "Sprite.h"
#include "Collider.h"
#include "ICollision.h"
#include "Controller.h"
#include "AtlasCycler.h"
#include "SceneSwitcher.h"
#include "TextComponent.h"
#include "Color.h"

void pacman::GameScene::Load() {
	//Tile
	homer::Entity* mapEntity = Instantiate("LevelMap");
	homer::Tilemap* tilemap = mapEntity->AddComponent<homer::Tilemap>();
	tilemap->LoadTileset("assets/image/kenney_map-pack/Tilesheet/mapPack_tilesheet.png", 32, 32, 34, 816);
	tilemap->LoadFromTMX("assets/Tile/Level.tmx");
	Collision().SetTilemap(tilemap, "Wall");

	//player
	homer::Entity* player = Instantiate("Player");
	player->SetPosition(386.0f, 290.0f);
	player->SetSize(28.0f, 28.0f);
	
	homer::Animation* anim = player->AddComponent<homer::Animation>("assets/image/PacManAsset.png");
	anim->SetOffset(456, 0);
	anim->InitAnimation(3, 16, 16);
	anim->AddClip("right", 0, 3, 0.08f);
	anim->AddClip("left", 3, 3, 0.08f);
	anim->AddClip("up", 6, 3, 0.08f);
	anim->AddClip("down", 9, 3, 0.08f);

	player->AddComponent<Controller>(200.0f);

	//Atlas
	homer::Entity* bonus = Instantiate("BonusFruit");
	bonus->SetPosition(576.0f, 288.0f);
	bonus->SetSize(32.0f, 32.0f);

	homer::Atlas* atlas = bonus->AddComponent<homer::Atlas>("assets/image/PacManAsset.png");
	atlas->AddFrame("cherry", 504, 48, 16, 16);
	atlas->AddFrame("strawberry", 520, 48, 16, 16);
	atlas->AddFrame("orange", 536, 48, 16, 16);
	atlas->AddFrame("apple", 552, 48, 16, 16);
	atlas->SetFrame("cherry");

	AtlasCycler* cycler = bonus->AddComponent<AtlasCycler>(1.2f);
	cycler->AddFrameName("cherry");
	cycler->AddFrameName("strawberry");
	cycler->AddFrameName("orange");
	cycler->AddFrameName("apple");

	bonus->AddComponent<homer::Collider>("Bonus");

	//Sprite
	homer::Entity* ghost = Instantiate("Ghost");
	ghost->SetPosition(256.0f, 288.0f);
	ghost->SetSize(32.0f, 32.0f);
	homer::Sprite* ghostSprite = ghost->AddComponent<homer::Sprite>("assets/image/PacManAsset.png");
	ghostSprite->SetSource(456, 64, 16, 16);
	ghost->AddComponent<homer::Collider>("Enemy");

	ghost->AddComponent<AtlasCycler>(1.0f);
	ghost->RemoveComponent<AtlasCycler>();

	//HUD
	homer::Entity* hud1 = Instantiate("HudLine1");
	hud1->SetPosition(12.0f, 8.0f);
	TextComponent* txt1 = hud1->AddComponent<TextComponent>("Fleches = bouger, ESPACE = tirer, TAB = Menu","assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf",16,homer::Color::White);
	hud1->AddComponent<SceneSwitcher>("Menu", homer::EKey::EKEY_TAB, homer::EKey::EKEY_TAB);
}
