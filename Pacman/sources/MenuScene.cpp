#include "MenuScene.h"
#include "Entity.h"
#include "Tilemap.h"
#include "Sprite.h"
#include "SceneSwitcher.h"
#include "TextComponent.h"
#include "Color.h"

namespace {
	const float WINDOW_WIDTH = 800.0f;
	const char* FONT = "assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf";

	
	const int LOGO_SRC_X = 246;
	const int LOGO_SRC_Y = 300;
	const int LOGO_SRC_W = 884;
	const int LOGO_SRC_H = 180;
	const float LOGO_W = 640.0f;
	const float LOGO_H = LOGO_W * (static_cast<float>(LOGO_SRC_H) / static_cast<float>(LOGO_SRC_W));
}

void pacman::MenuScene::Load() {
	homer::Entity* menuMap = Instantiate("MenuMap");
	homer::Tilemap* tilemap = menuMap->AddComponent<homer::Tilemap>();
	tilemap->LoadTileset("assets/image/kenney_map-pack/Tilesheet/mapPack_tilesheet.png", 32, 32, 34, 816);
	tilemap->LoadFromTMX("assets/Tile/MainMenu.tmx");
	tilemap->SetLayerVisible("Title", false);

	const float logoX = (WINDOW_WIDTH - LOGO_W) * 0.5f;
	const float logoY = 150.0f;
	homer::Entity* title = Instantiate("Title");
	title->SetPosition(logoX, logoY);
	title->SetSize(LOGO_W, LOGO_H);
	homer::Sprite* logo = title->AddComponent<homer::Sprite>("assets/image/Title.png");
	logo->SetSource(LOGO_SRC_X, LOGO_SRC_Y, LOGO_SRC_W, LOGO_SRC_H);

	homer::Entity* hint = Instantiate("MenuHint");
	hint->SetPosition(0.0f, logoY + LOGO_H + 28.0f);
	TextComponent* hintTxt = hint->AddComponent<TextComponent>("Press tab to play",FONT,28,homer::Color::White);
	hintTxt->CenterHorizontally(WINDOW_WIDTH);
	hint->AddComponent<SceneSwitcher>("Game", homer::EKey::EKEY_RETURN, homer::EKey::EKEY_TAB);
}
