#include "IconRefresh.hpp"
#include <Geode/modify/PlayerObject.hpp>

using namespace geode::prelude;

// Once icons were changed from the pause menu, the game may still hold on to
// the icon IDs it read when the level started (for example when switching
// back to a game mode later in the level, or after respawning). These hooks
// make sure the newly selected icons are always used for the rest of the
// attempt, for every game mode, not just the one the player was in.
class $modify(IKIPPlayerObject, PlayerObject) {
    void updatePlayerFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerFrame();
        PlayerObject::updatePlayerFrame(id);
    }
    void updatePlayerShipFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerShip();
        PlayerObject::updatePlayerShipFrame(id);
    }
    void updatePlayerJetpackFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerJetpack();
        PlayerObject::updatePlayerJetpackFrame(id);
    }
    void updatePlayerRollFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerBall();
        PlayerObject::updatePlayerRollFrame(id);
    }
    void updatePlayerBirdFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerBird();
        PlayerObject::updatePlayerBirdFrame(id);
    }
    void updatePlayerDartFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerDart();
        PlayerObject::updatePlayerDartFrame(id);
    }
#ifndef GEODE_IS_WINDOWS
    // Inlined on Windows, so they can't be hooked there; the mode toggle
    // hooks below still re-apply the robot and spider icons on every switch.
    void updatePlayerRobotFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerRobot();
        PlayerObject::updatePlayerRobotFrame(id);
    }
    void updatePlayerSpiderFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerSpider();
        PlayerObject::updatePlayerSpiderFrame(id);
    }
#endif
    void updatePlayerSwingFrame(int id) {
        if (ikip::shouldOverride(this)) id = GameManager::get()->getPlayerSwing();
        PlayerObject::updatePlayerSwingFrame(id);
    }

    // Some game modes (robot, spider) build their sprite once when the level
    // loads, so re-apply the current mode's icon whenever the mode changes.
    void afterModeToggle() {
        if (ikip::shouldOverride(this)) ikip::refreshCurrentModeFrames(this);
    }

    void toggleFlyMode(bool enable, bool noEffects) {
        PlayerObject::toggleFlyMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleRollMode(bool enable, bool noEffects) {
        PlayerObject::toggleRollMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleBirdMode(bool enable, bool noEffects) {
        PlayerObject::toggleBirdMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleDartMode(bool enable, bool noEffects) {
        PlayerObject::toggleDartMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleRobotMode(bool enable, bool noEffects) {
        PlayerObject::toggleRobotMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleSpiderMode(bool enable, bool noEffects) {
        PlayerObject::toggleSpiderMode(enable, noEffects);
        this->afterModeToggle();
    }
    void toggleSwingMode(bool enable, bool noEffects) {
        PlayerObject::toggleSwingMode(enable, noEffects);
        this->afterModeToggle();
    }
};
