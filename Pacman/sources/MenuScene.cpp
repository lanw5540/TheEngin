#include "MenuScene.h"
#include "Entity.h"
#include "Tilemap.h"
#include "SceneSwitcher.h"
#include "TextComponent.h"
#include "Color.h"

void pacman::MenuScene::Load() {

	homer::Entity* menuMap = Instantiate("MenuMap");
	homer::Tilemap* tilemap = menuMap->AddComponent<homer::Tilemap>();
	tilemap->LoadTileset("assets/image/kenney_map-pack/Tilesheet/mapPack_tilesheet.png", 32, 32, 34, 816);
	tilemap->LoadFromTMX("assets/Tile/MainMenu.tmx");

	homer::Entity* hint = Instantiate("MenuHint");
	hint->SetPosition(155.0f, 520.0f);
	TextComponent* hintTxt = hint->AddComponent<TextComponent>("TAB: changer de scene","assets/fonts/Clarity_City/static/ClarityCity-Regular.ttf",24,homer::Color::Black);
	
	hint->AddComponent<SceneSwitcher>("Game", homer::EKey::EKEY_RETURN, homer::EKey::EKEY_TAB);
}
