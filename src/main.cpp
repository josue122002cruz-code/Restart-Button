#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>

using namespace geode::prelude;

class $modify(RestartPlayLayer, PlayLayer) {
	struct Fields {
		CCMenuItemSpriteExtra* m_restartBtn = nullptr;
	};

	bool init(GJGameLevel* level, bool useReplay, bool dontCreateObjects) {
		if (!PlayLayer::init(level, useReplay, dontCreateObjects)) return false;

		auto winSize = CCDirector::get()->getWinSize();

		auto spr = CCSprite::createWithSpriteFrameName("GJ_replayBtn_001.png");
		spr->setScale(0.5f);
		spr->setOpacity(static_cast<GLubyte>(
			Mod::get()->getSettingValue<double>("opacity") * 255
		));

		auto btn = CCMenuItemSpriteExtra::create(
			spr, this, menu_selector(RestartPlayLayer::onRestartBtn)
		);
		m_fields->m_restartBtn = btn;

		auto menu = CCMenu::create();
		menu->setID("restart-button-menu"_spr);
		menu->setPosition({ winSize.width - 30.f, winSize.height - 30.f });
		menu->addChild(btn);
		this->addChild(menu, 100);

		return true;
	}

	void onRestartBtn(CCObject*) {
		if (m_hasCompletedLevel) return;
		this->resetLevel();
	}
};
