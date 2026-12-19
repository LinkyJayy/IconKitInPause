#pragma once

#include <Geode/Geode.hpp>
#include <functional>

// The mod's own icon kit menu. Opens on top of the pause menu without leaving
// the level, and every pick is applied to the player immediately.
class IconKitPopup : public FLAlertLayer {
public:
    enum class Tab {
        Cube, Ship, Ball, Ufo, Wave, Robot, Spider, Swing, Jetpack,
        Trail, Death, Colors, COUNT
    };
    enum class ColorSlot { Primary, Secondary, Glow };

    static IconKitPopup* create(std::function<void()> openFullKit);

    void show() override;
    void keyBackClicked() override;

protected:
    std::function<void()> m_openFullKit;
    cocos2d::CCSize m_size;
    cocos2d::CCPoint m_origin;
    Tab m_tab = Tab::Cube;
    ColorSlot m_colorSlot = ColorSlot::Primary;
    int m_pages[static_cast<int>(Tab::COUNT)] = {};
    int m_colorPages[3] = {};
    SimplePlayer* m_preview = nullptr;
    cocos2d::CCLabelBMFont* m_tabLabel = nullptr;
    cocos2d::CCLabelBMFont* m_pageLabel = nullptr;
    cocos2d::CCNode* m_dynamic = nullptr;

    bool initPopup(std::function<void()> openFullKit);
    void rebuild();
    void rebuildDeferred(float);
    void queueRebuild();

    void buildTabs();
    void buildIconGrid();
    void buildColorGrid();
    void buildStatic();
    void updatePreview();

    void onClose(cocos2d::CCObject*);
    void onTab(cocos2d::CCObject* sender);
    void onIcon(cocos2d::CCObject* sender);
    void onColor(cocos2d::CCObject* sender);
    void onColorSlot(cocos2d::CCObject* sender);
    void onGlowToggle(cocos2d::CCObject* sender);
    void onPrevPage(cocos2d::CCObject*);
    void onNextPage(cocos2d::CCObject*);
    void onFullKit(cocos2d::CCObject*);

    int pageCount() const;
    int& currentPage();
};
