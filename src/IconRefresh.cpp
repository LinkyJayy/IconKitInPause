#include "IconRefresh.hpp"

using namespace geode::prelude;

namespace {
    // The PlayLayer whose icons were changed from the pause menu. Only used
    // for identity comparison, never dereferenced.
    PlayLayer* g_changedLayer = nullptr;
}

void ikip::markIconsChanged() {
    g_changedLayer = PlayLayer::get();
}

bool ikip::shouldOverride(PlayerObject* player) {
    auto pl = PlayLayer::get();
    if (!pl || pl != g_changedLayer || !player) return false;
    return player == pl->m_player1 || player == pl->m_player2;
}

void ikip::refreshCurrentModeFrames(PlayerObject* p) {
    if (!p) return;
    auto gm = GameManager::get();

    // The frame functions below are also hooked (see PlayerHooks.cpp) so
    // that other mods hooking them, such as More Icons, see the call and
    // apply their custom icons on top.
    if (p->m_isShip) {
        if (p->m_isPlatformer) {
            p->updatePlayerJetpackFrame(gm->getPlayerJetpack());
        }
        else {
            p->updatePlayerShipFrame(gm->getPlayerShip());
        }
        p->updatePlayerFrame(gm->getPlayerFrame());
    }
    else if (p->m_isBird) {
        p->updatePlayerBirdFrame(gm->getPlayerBird());
        p->updatePlayerFrame(gm->getPlayerFrame());
    }
    else if (p->m_isBall) {
        p->updatePlayerRollFrame(gm->getPlayerBall());
    }
    else if (p->m_isDart) {
        p->updatePlayerDartFrame(gm->getPlayerDart());
    }
    else if (p->m_isRobot) {
        p->updatePlayerRobotFrame(gm->getPlayerRobot());
    }
    else if (p->m_isSpider) {
        p->updatePlayerSpiderFrame(gm->getPlayerSpider());
    }
    else if (p->m_isSwing) {
        p->updatePlayerSwingFrame(gm->getPlayerSwing());
    }
    else {
        p->updatePlayerFrame(gm->getPlayerFrame());
    }
}

static void refreshColors(PlayerObject* p, bool isPlayer2) {
    auto gm = GameManager::get();
    auto col1 = gm->colorForIdx(gm->getPlayerColor());
    auto col2 = gm->colorForIdx(gm->getPlayerColor2());

    // Vanilla GD swaps the primary and secondary colors for player 2.
    p->setColor(isPlayer2 ? col2 : col1);
    p->setSecondColor(isPlayer2 ? col1 : col2);

    if (gm->getPlayerGlow()) {
        p->m_hasGlow = true;
        p->enableCustomGlowColor(gm->colorForIdx(gm->getPlayerGlowColor()));
    }
    else {
        p->m_hasGlow = false;
        p->disableCustomGlowColor();
    }
    p->updateGlowColor();
    p->updatePlayerGlow();
}

static void refreshTrail(PlayerObject* p) {
    auto gm = GameManager::get();
    int streak = gm->getPlayerStreak();
    if (streak <= 0 || !p->m_regularTrail) return;

    auto file = fmt::format("streak_{:02}_001.png", streak);
    if (auto tex = CCTextureCache::sharedTextureCache()->addImage(file.c_str(), false)) {
        p->m_regularTrail->setTexture(tex);
        p->m_playerStreak = streak;
    }
}

void ikip::refreshPlayer(PlayerObject* p, bool isPlayer2) {
    if (!p) return;
    auto mod = Mod::get();

    refreshCurrentModeFrames(p);
    if (mod->getSettingValue<bool>("apply-colors")) {
        refreshColors(p, isPlayer2);
    }
    if (mod->getSettingValue<bool>("apply-trail")) {
        refreshTrail(p);
    }
}

void ikip::refreshAllPlayers() {
    auto pl = PlayLayer::get();
    if (!pl) return;
    markIconsChanged();
    refreshPlayer(pl->m_player1, false);
    refreshPlayer(pl->m_player2, true);
}
