#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <algorithm>

using namespace geode::prelude;

static char const* frameFor(std::string const& id) {
	if (id == "replay") return "GJ_replayBtn_001.png";
	if (id == "update") return "GJ_updateBtn_001.png";
	if (id == "undo") return "GJ_undoBtn_001.png";
	if (id == "play") return "GJ_playBtn2_001.png";
	if (id == "close") return "GJ_closeBtn_001.png";
	if (id == "back") return "GJ_arrow_01_001.png";
	if (id == "stop") return "GJ_stopEditorBtn_001.png";
	return nullptr;
}

static CCSprite* makeIcon(std::string const& id, char const* fallback) {
	auto cache = CCSpriteFrameCache::get();
	CCSpriteFrame* frame = nullptr;
	if (auto name = frameFor(id)) frame = cache->spriteFrameByName(name);
	if (!frame) frame = cache->spriteFrameByName(fallback);
	return CCSprite::createWithSpriteFrame(frame);
}

class ButtonLayer : public CCLayer {
public:
	struct Btn {
		std::string key;
		CCSprite* spr = nullptr;
		bool active = false;
		float opacity = 0.6f;
		float scale = 1.f;
	};

	PlayLayer* m_pl = nullptr;
	Btn m_btns[2];
	float m_timer = 0.f;
	float m_held = 0.f;
	int m_touched = -1;
	bool m_dragging = false;
	CCPoint m_grab;

	static ButtonLayer* create(PlayLayer* pl) {
		auto ret = new ButtonLayer();
		if (ret && ret->setup(pl)) {
			ret->autorelease();
			return ret;
		}
		CC_SAFE_DELETE(ret);
		return nullptr;
	}

	template <class T>
	static T cfg(Btn const& b, char const* name) {
		return Mod::get()->getSettingValue<T>(b.key + "-" + name);
	}

	CCPoint posFromCfg(Btn const& b) {
		auto ws = CCDirector::get()->getWinSize();
		float px = static_cast<float>(cfg<double>(b, "pos-x"));
		float py = static_cast<float>(cfg<double>(b, "pos-y"));
		return ccp(ws.width * px / 100.f, ws.height * py / 100.f);
	}

	bool setup(PlayLayer* pl) {
		if (!CCLayer::init()) return false;
		m_pl = pl;
		m_btns[0].key = "restart";
		m_btns[1].key = "exit";

		float baseOpacity = static_cast<float>(Mod::get()->getSettingValue<double>("opacity"));
		for (auto& b : m_btns) {
			bool isExit = b.key == "exit";
			b.spr = makeIcon(
				cfg<std::string>(b, "icon"),
				isExit ? "GJ_closeBtn_001.png" : "GJ_replayBtn_001.png"
			);
			float h = static_cast<float>(cfg<double>(b, "size"));
			b.scale = h / b.spr->getContentSize().height;
			b.spr->setScale(b.scale);
			b.spr->setPosition(posFromCfg(b));
			b.opacity = baseOpacity;
			b.spr->setOpacity(static_cast<GLubyte>(baseOpacity * 255.f));
			this->addChild(b.spr);
		}

		this->setTouchMode(kCCTouchesOneByOne);
		this->setTouchPriority(-500);
		this->setTouchEnabled(true);
		this->scheduleUpdate();
		return true;
	}

	bool hits(Btn const& b, CCPoint const& p) {
		auto box = b.spr->boundingBox();
		CCRect hit(
			box.origin.x - 12.f, box.origin.y - 12.f,
			box.size.width + 24.f, box.size.height + 24.f
		);
		return hit.containsPoint(p);
	}

	void onReset() {
		m_timer = 0.f;
	}

	void update(float dt) override {
		m_timer += dt;
		auto mod = Mod::get();
		float baseOpacity = static_cast<float>(mod->getSettingValue<double>("opacity"));
		float delay = static_cast<float>(mod->getSettingValue<double>("hide-delay"));
		bool dragEnabled = mod->getSettingValue<bool>("drag-enabled");

		if (m_touched >= 0 && !m_dragging && dragEnabled) {
			m_held += dt;
			if (m_held >= 0.4f) {
				m_dragging = true;
				m_btns[m_touched].spr->setScale(m_btns[m_touched].scale * 1.2f);
			}
		}

		for (int i = 0; i < 2; i++) {
			auto& b = m_btns[i];
			bool show = cfg<bool>(b, "enabled") && !m_pl->m_hasCompletedLevel;
			if (show && cfg<bool>(b, "practice-only") && !m_pl->m_isPracticeMode) show = false;
			b.active = show;
			b.spr->setVisible(show);

			float target = baseOpacity;
			bool beingDragged = m_dragging && m_touched == i;
			if (!beingDragged && cfg<bool>(b, "hide") && m_timer > delay) target = 0.f;
			b.opacity += (target - b.opacity) * std::min(1.f, dt * 10.f);
			b.spr->setOpacity(static_cast<GLubyte>(std::max(0.f, std::min(1.f, b.opacity)) * 255.f));
		}
	}

	bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
		if (CCScene::get()->getChildByType<PauseLayer>(0)) return false;
		auto pos = this->convertTouchToNodeSpace(touch);
		for (int i = 0; i < 2; i++) {
			auto& b = m_btns[i];
			if (!b.active) continue;
			if (hits(b, pos)) {
				m_touched = i;
				m_held = 0.f;
				m_dragging = false;
				auto sp = b.spr->getPosition();
				m_grab = ccp(sp.x - pos.x, sp.y - pos.y);
				return true;
			}
		}
		return false;
	}

	void ccTouchMoved(CCTouch* touch, CCEvent*) override {
		if (m_touched < 0 || !m_dragging) return;
		auto pos = this->convertTouchToNodeSpace(touch);
		auto ws = CCDirector::get()->getWinSize();
		float x = std::max(0.f, std::min(ws.width, pos.x + m_grab.x));
		float y = std::max(0.f, std::min(ws.height, pos.y + m_grab.y));
		m_btns[m_touched].spr->setPosition(ccp(x, y));
	}

	void ccTouchEnded(CCTouch* touch, CCEvent*) override {
		if (m_touched < 0) return;
		int i = m_touched;
		m_touched = -1;
		auto& b = m_btns[i];

		if (m_dragging) {
			m_dragging = false;
			b.spr->setScale(b.scale);
			auto ws = CCDirector::get()->getWinSize();
			auto p = b.spr->getPosition();
			double px = std::max(0.0, std::min(100.0, static_cast<double>(p.x / ws.width * 100.f)));
			double py = std::max(0.0, std::min(100.0, static_cast<double>(p.y / ws.height * 100.f)));
			Mod::get()->setSettingValue<double>(b.key + "-pos-x", px);
			Mod::get()->setSettingValue<double>(b.key + "-pos-y", py);
			return;
		}

		auto pos = this->convertTouchToNodeSpace(touch);
		if (hits(b, pos)) this->trigger(i);
	}

	void ccTouchCancelled(CCTouch*, CCEvent*) override {
		if (m_touched >= 0) {
			m_btns[m_touched].spr->setScale(m_btns[m_touched].scale);
		}
		m_touched = -1;
		m_dragging = false;
	}

	void trigger(int i) {
		if (i == 0) {
			if (m_pl->m_hasCompletedLevel) return;
			m_pl->resetLevel();
		} else {
			Ref<PlayLayer> pl = m_pl;
			createQuickPopup(
				"Salir del nivel",
				"Quieres salir del nivel?",
				"No", "Si",
				[pl](FLAlertLayer*, bool btn2) {
					if (btn2) pl->onQuit();
				}
			);
		}
	}
};

class $modify(RestartPlayLayer, PlayLayer) {
	struct Fields {
		ButtonLayer* m_buttons = nullptr;
	};

	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;

		auto layer = ButtonLayer::create(this);
		if (layer) {
			layer->setID("restart-button-layer"_spr);
			this->addChild(layer, 100);
			m_fields->m_buttons = layer;
		}
		return true;
	}

	void resetLevel() {
		PlayLayer::resetLevel();
		if (m_fields->m_buttons) m_fields->m_buttons->onReset();
	}
};
