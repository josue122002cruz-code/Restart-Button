#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <algorithm>
#include <functional>

using namespace geode::prelude;

static char const* frameFor(std::string const& id) {
	if (id == "replay") return "GJ_replayBtn_001.png";
	if (id == "update") return "GJ_updateBtn_001.png";
	if (id == "undo") return "GJ_undoBtn_001.png";
	if (id == "play") return "GJ_playBtn2_001.png";
	return nullptr;
}

static CCSprite* makeIcon(std::string const& id) {
	auto cache = CCSpriteFrameCache::get();
	CCSpriteFrame* frame = nullptr;
	if (auto name = frameFor(id)) frame = cache->spriteFrameByName(name);
	if (!frame) frame = cache->spriteFrameByName("GJ_replayBtn_001.png");
	return CCSprite::createWithSpriteFrame(frame);
}

static ccColor3B colorFor(std::string const& id) {
	if (id == "rojo") return ccc3(255, 80, 80);
	if (id == "verde") return ccc3(80, 255, 80);
	if (id == "azul") return ccc3(80, 140, 255);
	if (id == "amarillo") return ccc3(255, 240, 80);
	if (id == "naranja") return ccc3(255, 160, 50);
	if (id == "rosa") return ccc3(255, 130, 200);
	if (id == "morado") return ccc3(180, 100, 255);
	if (id == "cian") return ccc3(80, 240, 240);
	return ccc3(255, 255, 255);
}

class ButtonLayer : public CCLayer {
public:
	std::function<bool()> m_canShow;
	std::function<bool()> m_isPractice;
	std::function<void()> m_onTap;

	CCSprite* m_spr = nullptr;
	bool m_active = false;
	bool m_wasShowing = false;
	float m_opacity = 0.6f;
	float m_scale = 1.f;
	float m_timer = 0.f;
	float m_held = 0.f;
	bool m_touched = false;
	bool m_dragging = false;
	CCPoint m_grab;

	static ButtonLayer* create(
		std::function<bool()> canShow,
		std::function<bool()> isPractice,
		std::function<void()> onTap
	) {
		auto ret = new ButtonLayer();
		ret->m_canShow = std::move(canShow);
		ret->m_isPractice = std::move(isPractice);
		ret->m_onTap = std::move(onTap);
		if (ret->setup()) {
			ret->autorelease();
			return ret;
		}
		CC_SAFE_DELETE(ret);
		return nullptr;
	}

	template <class T>
	static T cfg(char const* name) {
		return Mod::get()->getSettingValue<T>(std::string("restart-") + name);
	}

	bool setup() {
		if (!CCLayer::init()) return false;

		auto ws = CCDirector::get()->getWinSize();
		float px = static_cast<float>(cfg<double>("pos-x"));
		float py = static_cast<float>(cfg<double>("pos-y"));
		m_opacity = static_cast<float>(Mod::get()->getSettingValue<double>("opacity"));

		m_spr = makeIcon(cfg<std::string>("icon"));
		float h = static_cast<float>(cfg<double>("size"));
		m_scale = h / m_spr->getContentSize().height;
		m_spr->setScale(m_scale);
		m_spr->setColor(colorFor(cfg<std::string>("color")));
		m_spr->setPosition(ccp(ws.width * px / 100.f, ws.height * py / 100.f));
		m_spr->setOpacity(static_cast<GLubyte>(m_opacity * 255.f));
		this->addChild(m_spr);

		this->setTouchMode(kCCTouchesOneByOne);
		this->setTouchPriority(-500);
		this->setTouchEnabled(true);
		this->scheduleUpdate();
		return true;
	}

	bool hits(CCPoint const& p) {
		auto box = m_spr->boundingBox();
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
		bool dragEnabled = !mod->getSettingValue<bool>("lock-position");

		bool ctx = m_canShow();
		if (ctx && !m_wasShowing) m_timer = 0.f;
		m_wasShowing = ctx;

		if (m_touched && !m_dragging && dragEnabled) {
			m_held += dt;
			if (m_held >= 0.4f) {
				m_dragging = true;
				m_spr->setScale(m_scale * 1.2f);
			}
		}

		bool show = cfg<bool>("enabled") && ctx;
		if (show && cfg<bool>("practice-only") && !m_isPractice()) show = false;
		m_active = show;
		m_spr->setVisible(show);

		float target = baseOpacity;
		if (!m_dragging && cfg<bool>("hide") && m_timer > delay) target = 0.f;
		m_opacity += (target - m_opacity) * std::min(1.f, dt * 10.f);
		m_spr->setOpacity(static_cast<GLubyte>(std::max(0.f, std::min(1.f, m_opacity)) * 255.f));
	}

	bool ccTouchBegan(CCTouch* touch, CCEvent*) override {
		if (!m_active) return false;
		if (CCScene::get()->getChildByType<PauseLayer>(0)) return false;
		auto pos = this->convertTouchToNodeSpace(touch);
		if (!hits(pos)) return false;

		m_touched = true;
		m_held = 0.f;
		m_dragging = false;
		auto sp = m_spr->getPosition();
		m_grab = ccp(sp.x - pos.x, sp.y - pos.y);
		return true;
	}

	void ccTouchMoved(CCTouch* touch, CCEvent*) override {
		if (!m_touched || !m_dragging) return;
		auto pos = this->convertTouchToNodeSpace(touch);
		auto ws = CCDirector::get()->getWinSize();
		float x = std::max(0.f, std::min(ws.width, pos.x + m_grab.x));
		float y = std::max(0.f, std::min(ws.height, pos.y + m_grab.y));
		m_spr->setPosition(ccp(x, y));
	}

	void ccTouchEnded(CCTouch* touch, CCEvent*) override {
		if (!m_touched) return;
		m_touched = false;

		if (m_dragging) {
			m_dragging = false;
			m_spr->setScale(m_scale);
			auto ws = CCDirector::get()->getWinSize();
			auto p = m_spr->getPosition();
			double px = std::max(0.0, std::min(100.0, static_cast<double>(p.x / ws.width * 100.f)));
			double py = std::max(0.0, std::min(100.0, static_cast<double>(p.y / ws.height * 100.f)));
			Mod::get()->setSettingValue<double>("restart-pos-x", px);
			Mod::get()->setSettingValue<double>("restart-pos-y", py);
			return;
		}

		auto pos = this->convertTouchToNodeSpace(touch);
		if (hits(pos) && m_canShow()) {
			m_timer = 0.f;
			m_onTap();
		}
	}

	void ccTouchCancelled(CCTouch*, CCEvent*) override {
		if (m_touched) m_spr->setScale(m_scale);
		m_touched = false;
		m_dragging = false;
	}
};

class $modify(RestartPlayLayer, PlayLayer) {
	struct Fields {
		ButtonLayer* m_buttons = nullptr;
	};

	bool init(GJGameLevel* level, bool dontCreateObjects) {
		if (!PlayLayer::init(level, dontCreateObjects)) return false;

		PlayLayer* pl = this;
		auto layer = ButtonLayer::create(
			[pl]() { return !pl->m_hasCompletedLevel; },
			[pl]() { return pl->m_isPracticeMode; },
			[pl]() { pl->resetLevel(); }
		);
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

class $modify(RestartEditorUI, EditorUI) {
	void startAgain() {
		this->onPlaytest(nullptr);
	}

	void restartPlaytest() {
		this->onStopPlaytest(nullptr);
		this->runAction(CCSequence::create(
			CCDelayTime::create(0.15f),
			CCCallFunc::create(this, callfunc_selector(RestartEditorUI::startAgain)),
			nullptr
		));
	}

	bool init(LevelEditorLayer* editorLayer) {
		if (!EditorUI::init(editorLayer)) return false;

		auto self = this;
		auto layer = ButtonLayer::create(
			[editorLayer]() {
				return Mod::get()->getSettingValue<bool>("editor-enabled")
					&& editorLayer->m_playbackMode == PlaybackMode::Playing;
			},
			[]() { return true; },
			[self]() { self->restartPlaytest(); }
		);
		if (layer) {
			layer->setID("restart-button-editor-layer"_spr);
			editorLayer->addChild(layer, 1000);
		}
		return true;
	}
};
