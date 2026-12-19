#include "IconRefresh.hpp"
#include "IconKitPopup.hpp"
#include <Geode/modify/PauseLayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>

using namespace geode::prelude;

namespace {
    constexpr auto ROPE_FRAME = "garageRope_001.png";
    constexpr auto FALLBACK_FRAME = "GJ_garageBtn_001.png";

    // Invisible node living in the pause menu. Its onEnter runs again when
    // the icon kit scene is popped and the level scene comes back, which is
    // the moment the new icons are applied to the player.
    class ReturnWatcher : public CCNode {
    public:
        bool m_waiting = false;

        static ReturnWatcher* create() {
            auto ret = new ReturnWatcher();
            if (ret->init()) {
                ret->autorelease();
                return ret;
            }
            delete ret;
            return nullptr;
        }

        void onEnter() override {
            CCNode::onEnter();
            if (!m_waiting) return;
            m_waiting = false;
            ikip::refreshAllPlayers();
        }
    };

    bool isRopeNode(CCNode* node) {
        if (isSpriteFrameName(node, ROPE_FRAME)) return true;
        if (auto item = typeinfo_cast<CCMenuItemSprite*>(node)) {
            if (auto img = item->getNormalImage()) {
                return isSpriteFrameName(img, ROPE_FRAME);
            }
        }
        return false;
    }

    // The icon kit's own rope leads to the shops, which change the music and
    // replace scenes; that does not belong inside a paused level.
    void hideShopRope(CCNode* node) {
        for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
            if (isRopeNode(child)) {
                child->setVisible(false);
                if (auto item = typeinfo_cast<CCMenuItem*>(child)) {
                    item->setEnabled(false);
                }
                continue;
            }
            hideShopRope(child);
        }
    }
}

class $modify(IKIPGarageLayer, GJGarageLayer) {
    bool init() {
        if (!GJGarageLayer::init()) return false;
        if (ikip::g_openingFromPause) {
            hideShopRope(this);
        }
        return true;
    }
};

class $modify(IKIPPauseLayer, PauseLayer) {
    struct Fields {
        ReturnWatcher* m_watcher = nullptr;
        CCMenuItemSpriteExtra* m_ropeBtn = nullptr;
        CCPoint m_ropeRestPos;
        bool m_pulling = false;
    };

    void customSetup() {
        PauseLayer::customSetup();

        auto fields = m_fields.self();
        auto winSize = CCDirector::get()->getWinSize();

        fields->m_watcher = ReturnWatcher::create();
        fields->m_watcher->setID("return-watcher"_spr);
        this->addChild(fields->m_watcher);

        bool isRope = true;
        auto sprite = CCSprite::createWithSpriteFrameName(ROPE_FRAME);
        if (!sprite) {
            isRope = false;
            sprite = CCSprite::createWithSpriteFrameName(FALLBACK_FRAME);
            if (!sprite) return;
            sprite->setScale(0.6f);
        }

        auto btn = CCMenuItemSpriteExtra::create(
            sprite, this, menu_selector(IKIPPauseLayer::onIconRope)
        );
        btn->setID("icon-rope"_spr);
        if (isRope) {
            // A rope is pulled, not squished.
            btn->m_scaleMultiplier = 1.0f;
        }

        auto menu = CCMenu::create();
        menu->setID("icon-rope-menu"_spr);
        menu->setPosition({0.f, 0.f});
        menu->setContentSize(winSize);
        menu->addChild(btn);
        this->addChild(menu, 10);

        auto size = btn->getContentSize();
        CCPoint restPos;
        if (isRope) {
            // Hang from the top edge of the screen, like in the icon kit.
            restPos = ccp(winSize.width - 32.f, winSize.height - size.height / 2.f + 4.f);
        }
        else {
            restPos = ccp(winSize.width - 32.f, winSize.height - size.height / 2.f - 8.f);
        }
        fields->m_ropeRestPos = restPos;
        fields->m_ropeBtn = btn;

        // Drop the rope in from above.
        btn->setPosition(restPos + ccp(0.f, size.height));
        btn->runAction(CCEaseBounceOut::create(CCMoveTo::create(0.6f, restPos)));
    }

    void onIconRope(CCObject*) {
        auto fields = m_fields.self();
        if (fields->m_pulling || !fields->m_ropeBtn) return;
        fields->m_pulling = true;

        auto btn = fields->m_ropeBtn;
        btn->stopAllActions();
        btn->setPosition(fields->m_ropeRestPos);
        btn->runAction(CCSequence::create(
            CCEaseOut::create(CCMoveBy::create(0.12f, ccp(0.f, -18.f)), 2.f),
            CCCallFunc::create(this, callfunc_selector(IKIPPauseLayer::openMenu)),
            CCEaseBounceOut::create(CCMoveTo::create(0.4f, fields->m_ropeRestPos)),
            CCCallFunc::create(this, callfunc_selector(IKIPPauseLayer::ropeDone)),
            nullptr
        ));
    }

    void ropeDone() {
        m_fields->m_pulling = false;
    }

    void openMenu() {
        if (!Mod::get()->getSettingValue<bool>("use-custom-menu")) {
            this->openIconKit();
            return;
        }
        auto self = this;
        if (auto popup = IconKitPopup::create([self] { self->openIconKit(); })) {
            popup->show();
        }
    }

    void openIconKit() {
        auto fields = m_fields.self();
        if (fields->m_watcher) fields->m_watcher->m_waiting = true;

        ikip::g_openingFromPause = true;
        auto scene = GJGarageLayer::scene();
        ikip::g_openingFromPause = false;

        CCDirector::get()->pushScene(CCTransitionFade::create(0.5f, scene));
    }
};
