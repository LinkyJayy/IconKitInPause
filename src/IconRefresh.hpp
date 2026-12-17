#pragma once

#include <Geode/Geode.hpp>

namespace ikip {
    // Marks the current PlayLayer as one whose player icons were changed
    // from the pause menu, so later mode switches keep the new icons.
    void markIconsChanged();

    // True if the given player belongs to the running PlayLayer and the
    // icons were changed from the pause menu during this attempt.
    bool shouldOverride(PlayerObject* player);

    // Re-applies the icons, colors, glow and trail currently selected in
    // the icon kit to a gameplay player, without restarting the level.
    void refreshPlayer(PlayerObject* player, bool isPlayer2);

    // Refreshes both players of the running PlayLayer.
    void refreshAllPlayers();

    // Re-applies only the frame(s) for the game mode the player is in now.
    void refreshCurrentModeFrames(PlayerObject* player);

    // Set while GJGarageLayer is being created from the pause menu.
    inline bool g_openingFromPause = false;
}
