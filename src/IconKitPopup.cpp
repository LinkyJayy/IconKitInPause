#include "IconKitPopup.hpp"
#include "IconRefresh.hpp"

using namespace geode::prelude;

namespace {
    constexpr int COLOR_COUNT = 107;
    constexpr int ICON_COLS = 7;
    constexpr int ICON_ROWS = 4;
    constexpr int COLOR_COLS = 12;
    constexpr int COLOR_ROWS = 4;

    struct TabDef {
        IconType icon;
        UnlockType unlock;
        char const* name;
    };

    TabDef const TABS[] = {
        { IconType::Cube,        UnlockType::Cube,    "Cube" },
        { IconType::Ship,        UnlockType::Ship,    "Ship" },
        { IconType::Ball,        UnlockType::Ball,    "Ball" },
        { IconType::Ufo,         UnlockType::Bird,    "UFO" },
        { IconType::Wave,        UnlockType::Dart,    "Wave" },
        { IconType::Robot,       UnlockType::Robot,   "Robot" },
        { IconType::Spider,      UnlockType::Spider,  "Spider" },
        { IconType::Swing,       UnlockType::Swing,   "Swing" },
        { IconType::Jetpack,     UnlockType::Jetpack, "Jetpack" },
        { IconType::Special,     UnlockType::Streak,  "Trail" },
        { IconType::DeathEffect, UnlockType::Death,   "Death Effect" },
        { IconType::Cube,        UnlockType::Col1,    "Colors" },
    };

    TabDef const& tabDef(IconKitPopup::Tab tab) {
        return TABS[static_cast<int>(tab)];
    }

    int getSelected(IconKitPopup::Tab tab) {
        auto gm = GameManager::get();
        using T = IconKitPopup::Tab;
        switch (tab) {
            case T::Cube: return gm->getPlayerFrame();
            case T::Ship: return gm->getPlayerShip();
            case T::Ball: return gm->getPlayerBall();
            case T::Ufo: return gm->getPlayerBird();
            case T::Wave: return gm->getPlayerDart();
            case T::Robot: return gm->getPlayerRobot();
            case T::Spider: return gm->getPlayerSpider();
            case T::Swing: return gm->getPlayerSwing();
            case T::Jetpack: return gm->getPlayerJetpack();
            case T::Trail: return gm->getPlayerStreak();
            case T::Death: return gm->getPlayerDeathEffect();
            default: return gm->getPlayerFrame();
        }
    }

    void setSelected(IconKitPopup::Tab tab, int id) {
        auto gm = GameManager::get();
        using T = IconKitPopup::Tab;
        switch (tab) {
            case T::Cube: gm->setPlayerFrame(id); break;
            case T::Ship: gm->setPlayerShip(id); break;
            case T::Ball: gm->setPlayerBall(id); break;
            case T::Ufo: gm->setPlayerBird(id); break;
            case T::Wave: gm->setPlayerDart(id); break;
            case T::Robot: gm->setPlayerRobot(id); break;
            case T::Spider: gm->setPlayerSpider(id); break;
            case T::Swing: gm->setPlayerSwing(id); break;
            case T::Jetpack: gm->setPlayerJetpack(id); break;
            case T::Trail: gm->setPlayerStreak(id); break;
            case T::Death: gm->setPlayerDeathEffect(id); break;
            default: break;
        }
    }

    int getSlotColor(IconKitPopup::ColorSlot slot) {
        auto gm = GameManager::get();
        switch (slot) {
            case IconKitPopup::ColorSlot::Primary: return gm->getPlayerColor();
            case IconKitPopup::ColorSlot::Secondary: return gm->getPlayerColor2();
            default: return gm->getPlayerGlowColor();
        }
    }

    void setSlotColor(IconKitPopup::ColorSlot slot, int id) {
        auto gm = GameManager::get();
        switch (slot) {
            case IconKitPopup::ColorSlot::Primary: gm->setPlayerColor(id); break;
            case IconKitPopup::ColorSlot::Secondary: gm->setPlayerColor2(id); break;
            default: gm->m_playerGlowColor = id; break;
        }
    }

    // Scales a node so its larger side fits in `size` points.
    void fitTo(CCNode* node, float size) {
        auto cs = node->getContentSize();
        float m = std::max(cs.width, cs.height);
        if (m > 0.f) node->setScale(size / m);
    }

    void setOpacityDeep(CCNode* node, GLubyte opacity) {
        if (auto rgba = typeinfo_cast<CCRGBAProtocol*>(node)) {
            rgba->setOpacity(opacity);
        }
        for (auto child : CCArrayExt<CCNode*>(node->getChildren())) {
            setOpacityDeep(child, opacity);
        }
    }

    // Wraps a node in a fixed-size container so menu items line up evenly.
    CCNode* boxed(CCNode* inner, float size) {
        auto box = CCNode::create();
        box->setContentSize({ size, size });
        box->setAnchorPoint({ 0.5f, 0.5f });
        inner->setPosition({ size / 2.f, size / 2.f });
        box->addChild(inner);
        return box;
    }
}

IconKitPopup* IconKitPopup::create(std::function<void()> openFullKit) {
    auto ret = new IconKitPopup();
    if (ret->initPopup(std::move(openFullKit))) {
        ret->autorelease();
        return ret;
    }
    delete ret;
    return nullptr;
}

bool IconKitPopup::initPopup(std::function<void()> openFullKit) {
    if (!this->initWithColor({ 0, 0, 0, 150 })) return false;
    m_openFullKit = std::move(openFullKit);

    auto winSize = CCDirector::get()->getWinSize();
    m_size = CCSize(440.f, 280.f);
    m_origin = ccp((winSize.width - m_size.width) / 2.f, (winSize.height - m_size.height) / 2.f);

    m_mainLayer = CCLayer::create();
    this->addChild(m_mainLayer);

    auto bg = CCScale9Sprite::create("GJ_square01.png", { 0.f, 0.f, 80.f, 80.f });
    bg->setContentSize(m_size);
    bg->setPosition(ccp(winSize.width / 2.f, winSize.height / 2.f));
    m_mainLayer->addChild(bg);

    // Divider between the preview panel and the picker.
    auto divider = CCScale9Sprite::create("square02_small.png", { 0.f, 0.f, 40.f, 40.f });
    divider->setOpacity(70);
    divider->setContentSize({ 112.f, 200.f });
    divider->setPosition(m_origin + ccp(66.f, 110.f));
    m_mainLayer->addChild(divider);

    auto title = CCLabelBMFont::create("Icon Kit", "goldFont.fnt");
    title->setScale(0.85f);
    title->setPosition(m_origin + ccp(m_size.width / 2.f, m_size.height - 18.f));
    m_mainLayer->addChild(title);

    m_preview = SimplePlayer::create(1);
    m_preview->setScale(1.6f);
    m_preview->setPosition(m_origin + ccp(66.f, 150.f));
    m_mainLayer->addChild(m_preview);

    m_tabLabel = CCLabelBMFont::create("", "bigFont.fnt");
    m_tabLabel->setPosition(m_origin + ccp(66.f, 100.f));
    m_mainLayer->addChild(m_tabLabel);

    m_pageLabel = CCLabelBMFont::create("", "goldFont.fnt");
    m_pageLabel->setScale(0.55f);
    m_pageLabel->setPosition(m_origin + ccp(275.f, 24.f));
    m_mainLayer->addChild(m_pageLabel);

    m_dynamic = CCNode::create();
    m_mainLayer->addChild(m_dynamic, 5);

    m_buttonMenu = CCMenu::create();
    m_buttonMenu->setPosition({ 0.f, 0.f });
    m_mainLayer->addChild(m_buttonMenu, 10);

    // Start on the tab for the game mode the player is in right now.
    if (auto pl = PlayLayer::get()) {
        if (auto p = pl->m_player1) {
            if (p->m_isShip) m_tab = p->m_isPlatformer ? Tab::Jetpack : Tab::Ship;
            else if (p->m_isBall) m_tab = Tab::Ball;
            else if (p->m_isBird) m_tab = Tab::Ufo;
            else if (p->m_isDart) m_tab = Tab::Wave;
            else if (p->m_isRobot) m_tab = Tab::Robot;
            else if (p->m_isSpider) m_tab = Tab::Spider;
            else if (p->m_isSwing) m_tab = Tab::Swing;
        }
    }

    // Open each tab on the page that holds the selected icon.
    for (int i = 0; i < static_cast<int>(Tab::Colors); i++) {
        m_pages[i] = std::max(0, getSelected(static_cast<Tab>(i)) - 1) / (ICON_COLS * ICON_ROWS);
    }
    for (int i = 0; i < 3; i++) {
        m_colorPages[i] = getSlotColor(static_cast<ColorSlot>(i)) / (COLOR_COLS * COLOR_ROWS);
    }

    this->setKeypadEnabled(true);
    this->setTouchEnabled(true);
    this->rebuild();
    return true;
}

void IconKitPopup::show() {
    FLAlertLayer::show();
    handleTouchPriority(this);
}

void IconKitPopup::keyBackClicked() {
    this->onClose(nullptr);
}

void IconKitPopup::onClose(CCObject*) {
    this->setKeypadEnabled(false);
    this->setTouchEnabled(false);
    this->removeFromParentAndCleanup(true);
}

int IconKitPopup::pageCount() const {
    if (m_tab == Tab::Colors) {
        return (COLOR_COUNT + COLOR_COLS * COLOR_ROWS - 1) / (COLOR_COLS * COLOR_ROWS);
    }
    int count = GameManager::get()->countForType(tabDef(m_tab).icon);
    int perPage = ICON_COLS * ICON_ROWS;
    return std::max(1, (count + perPage - 1) / perPage);
}

int& IconKitPopup::currentPage() {
    if (m_tab == Tab::Colors) return m_colorPages[static_cast<int>(m_colorSlot)];
    return m_pages[static_cast<int>(m_tab)];
}

// Menu items can't be removed from inside their own callback, so changes
// that redraw the menu are applied on the next frame.
void IconKitPopup::queueRebuild() {
    this->scheduleOnce(schedule_selector(IconKitPopup::rebuildDeferred), 0.f);
}

void IconKitPopup::rebuildDeferred(float) {
    this->rebuild();
}

void IconKitPopup::rebuild() {
    m_buttonMenu->removeAllChildrenWithCleanup(true);
    m_dynamic->removeAllChildrenWithCleanup(true);

    int pages = pageCount();
    auto& page = currentPage();
    page = std::clamp(page, 0, pages - 1);

    this->buildStatic();
    this->buildTabs();
    if (m_tab == Tab::Colors) this->buildColorGrid();
    else this->buildIconGrid();

    m_tabLabel->setString(tabDef(m_tab).name);
    m_tabLabel->limitLabelWidth(100.f, 0.5f, 0.1f);
    m_pageLabel->setString(fmt::format("Page {} / {}", page + 1, pages).c_str());
    this->updatePreview();
}

void IconKitPopup::buildStatic() {
    auto closeSpr = CCSprite::createWithSpriteFrameName("GJ_closeBtn_001.png");
    closeSpr->setScale(0.8f);
    auto closeBtn = CCMenuItemSpriteExtra::create(closeSpr, this, menu_selector(IconKitPopup::onClose));
    closeBtn->setPosition(m_origin + ccp(6.f, m_size.height - 6.f));
    m_buttonMenu->addChild(closeBtn);

    auto prevSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    prevSpr->setScale(0.45f);
    auto prevBtn = CCMenuItemSpriteExtra::create(prevSpr, this, menu_selector(IconKitPopup::onPrevPage));
    prevBtn->setPosition(m_origin + ccp(215.f, 24.f));
    m_buttonMenu->addChild(prevBtn);

    auto nextSpr = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    nextSpr->setFlipX(true);
    nextSpr->setScale(0.45f);
    auto nextBtn = CCMenuItemSpriteExtra::create(nextSpr, this, menu_selector(IconKitPopup::onNextPage));
    nextBtn->setPosition(m_origin + ccp(335.f, 24.f));
    m_buttonMenu->addChild(nextBtn);

    // The vanilla icon kit, for things only it has: More Icons' custom
    // icons, Icon Gradients' editor and Icon Save's saved kits.
    auto fullSpr = ButtonSprite::create("Full Kit", 70, true, "bigFont.fnt", "GJ_button_04.png", 30.f, 0.6f);
    fullSpr->setScale(0.8f);
    auto fullBtn = CCMenuItemSpriteExtra::create(fullSpr, this, menu_selector(IconKitPopup::onFullKit));
    fullBtn->setPosition(m_origin + ccp(66.f, 40.f));
    m_buttonMenu->addChild(fullBtn);
}

void IconKitPopup::buildTabs() {
    constexpr int count = static_cast<int>(Tab::COUNT);
    constexpr float spacing = 33.f;
    float startX = m_size.width / 2.f - spacing * (count - 1) / 2.f;

    for (int i = 0; i < count; i++) {
        auto tab = static_cast<Tab>(i);
        CCNode* icon = nullptr;
        if (tab == Tab::Colors) {
            icon = CCSprite::createWithSpriteFrameName("GJ_paintBtn_001.png");
            if (!icon) icon = CCLabelBMFont::create("C", "bigFont.fnt");
        }
        else {
            icon = GJItemIcon::createBrowserItem(tabDef(tab).unlock, std::max(1, getSelected(tab)));
        }
        fitTo(icon, 24.f);
        auto box = boxed(icon, 30.f);
        if (tab != m_tab) setOpacityDeep(box, 110);

        auto btn = CCMenuItemSpriteExtra::create(box, this, menu_selector(IconKitPopup::onTab));
        btn->setTag(i);
        btn->setPosition(m_origin + ccp(startX + spacing * i, m_size.height - 46.f));
        m_buttonMenu->addChild(btn);

        if (tab == m_tab) {
            if (auto sel = CCSprite::createWithSpriteFrameName("GJ_select_001.png")) {
                fitTo(sel, 32.f);
                sel->setPosition(btn->getPosition());
                m_dynamic->addChild(sel);
            }
        }
    }
}

void IconKitPopup::buildIconGrid() {
    auto gm = GameManager::get();
    auto const& def = tabDef(m_tab);
    int count = gm->countForType(def.icon);
    int selected = getSelected(m_tab);
    int perPage = ICON_COLS * ICON_ROWS;
    int first = currentPage() * perPage + 1;

    constexpr float spacing = 38.f;
    CCPoint gridTopLeft = m_origin + ccp(275.f - spacing * (ICON_COLS - 1) / 2.f, 192.f);

    for (int i = 0; i < perPage; i++) {
        int id = first + i;
        if (id > count) break;

        auto icon = GJItemIcon::createBrowserItem(def.unlock, id);
        fitTo(icon, 30.f);
        auto box = boxed(icon, 34.f);
        if (!gm->isIconUnlocked(id, def.icon)) setOpacityDeep(box, 90);

        auto btn = CCMenuItemSpriteExtra::create(box, this, menu_selector(IconKitPopup::onIcon));
        btn->setTag(id);
        btn->setPosition(gridTopLeft + ccp(spacing * (i % ICON_COLS), -spacing * (i / ICON_COLS)));
        m_buttonMenu->addChild(btn);

        if (id == selected) {
            if (auto sel = CCSprite::createWithSpriteFrameName("GJ_select_001.png")) {
                fitTo(sel, 38.f);
                sel->setPosition(btn->getPosition());
                m_dynamic->addChild(sel);
            }
        }
    }
}

void IconKitPopup::buildColorGrid() {
    auto gm = GameManager::get();

    // Primary / Secondary / Glow selector.
    char const* names[] = { "Primary", "Secondary", "Glow" };
    for (int i = 0; i < 3; i++) {
        bool active = static_cast<int>(m_colorSlot) == i;
        auto spr = ButtonSprite::create(
            names[i], 80, true, "bigFont.fnt",
            active ? "GJ_button_01.png" : "GJ_button_04.png", 28.f, 0.6f
        );
        spr->setScale(0.7f);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(IconKitPopup::onColorSlot));
        btn->setTag(i);
        btn->setPosition(m_origin + ccp(275.f + (i - 1) * 75.f, 198.f));
        m_buttonMenu->addChild(btn);
    }

    if (m_colorSlot == ColorSlot::Glow) {
        auto toggle = CCMenuItemToggler::createWithStandardSprites(
            this, menu_selector(IconKitPopup::onGlowToggle), 0.55f
        );
        toggle->toggle(gm->getPlayerGlow());
        toggle->setPosition(m_origin + ccp(140.f, 24.f));
        m_buttonMenu->addChild(toggle);

        auto label = CCLabelBMFont::create("Glow", "bigFont.fnt");
        label->setScale(0.4f);
        label->setAnchorPoint({ 0.f, 0.5f });
        label->setPosition(m_origin + ccp(155.f, 24.f));
        m_dynamic->addChild(label);
    }

    auto unlockType = m_colorSlot == ColorSlot::Primary ? UnlockType::Col1 : UnlockType::Col2;
    int selected = getSlotColor(m_colorSlot);
    int perPage = COLOR_COLS * COLOR_ROWS;
    int first = currentPage() * perPage;

    constexpr float spacing = 23.f;
    CCPoint gridTopLeft = m_origin + ccp(275.f - spacing * (COLOR_COLS - 1) / 2.f, 166.f);

    for (int i = 0; i < perPage; i++) {
        int id = first + i;
        if (id >= COLOR_COUNT) break;

        bool unlocked = gm->isColorUnlocked(id, unlockType);
        auto swatch = CCLayerColor::create(ccc4(0, 0, 0, 0), 19.f, 19.f);
        auto fill = gm->colorForIdx(id);
        swatch->setColor(fill);
        swatch->setOpacity(unlocked ? 255 : 70);

        auto btn = CCMenuItemSpriteExtra::create(swatch, this, menu_selector(IconKitPopup::onColor));
        btn->setTag(id);
        btn->setPosition(gridTopLeft + ccp(spacing * (i % COLOR_COLS), -spacing * (i / COLOR_COLS)));
        m_buttonMenu->addChild(btn);

        if (id == selected) {
            if (auto sel = CCSprite::createWithSpriteFrameName("GJ_select_001.png")) {
                fitTo(sel, 24.f);
                sel->setPosition(btn->getPosition());
                m_dynamic->addChild(sel);
            }
        }
    }
}

void IconKitPopup::updatePreview() {
    auto gm = GameManager::get();
    auto iconType = IconType::Cube;
    int id = gm->getPlayerFrame();
    if (m_tab < Tab::Trail) {
        iconType = tabDef(m_tab).icon;
        id = getSelected(m_tab);
    }

    m_preview->updatePlayerFrame(id, iconType);
    m_preview->setColor(gm->colorForIdx(gm->getPlayerColor()));
    m_preview->setSecondColor(gm->colorForIdx(gm->getPlayerColor2()));
    if (gm->getPlayerGlow()) {
        m_preview->setGlowOutline(gm->colorForIdx(gm->getPlayerGlowColor()));
    }
    else {
        m_preview->disableGlowOutline();
    }
}

void IconKitPopup::onTab(CCObject* sender) {
    m_tab = static_cast<Tab>(sender->getTag());
    this->queueRebuild();
}

void IconKitPopup::onIcon(CCObject* sender) {
    int id = sender->getTag();
    auto const& def = tabDef(m_tab);
    if (!GameManager::get()->isIconUnlocked(id, def.icon)) {
        Notification::create("You haven't unlocked this yet!", NotificationIcon::Error)->show();
        return;
    }
    setSelected(m_tab, id);
    ikip::refreshAllPlayers();
    this->queueRebuild();
}

void IconKitPopup::onColor(CCObject* sender) {
    int id = sender->getTag();
    auto unlockType = m_colorSlot == ColorSlot::Primary ? UnlockType::Col1 : UnlockType::Col2;
    if (!GameManager::get()->isColorUnlocked(id, unlockType)) {
        Notification::create("You haven't unlocked this color yet!", NotificationIcon::Error)->show();
        return;
    }
    setSlotColor(m_colorSlot, id);
    ikip::refreshAllPlayers();
    this->queueRebuild();
}

void IconKitPopup::onColorSlot(CCObject* sender) {
    m_colorSlot = static_cast<ColorSlot>(sender->getTag());
    this->queueRebuild();
}

void IconKitPopup::onGlowToggle(CCObject*) {
    auto gm = GameManager::get();
    gm->setPlayerGlow(!gm->getPlayerGlow());
    ikip::refreshAllPlayers();
    this->queueRebuild();
}

void IconKitPopup::onPrevPage(CCObject*) {
    int pages = pageCount();
    auto& page = currentPage();
    page = (page - 1 + pages) % pages;
    this->queueRebuild();
}

void IconKitPopup::onNextPage(CCObject*) {
    int pages = pageCount();
    auto& page = currentPage();
    page = (page + 1) % pages;
    this->queueRebuild();
}

void IconKitPopup::onFullKit(CCObject*) {
    auto open = m_openFullKit;
    this->onClose(nullptr);
    if (open) open();
}
