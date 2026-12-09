#include <Geode/Geode.hpp>
#include <Geode/loader/GameEvent.hpp>
#include <Geode/loader/SettingV3.hpp>
#include <Geode/binding/PlayLayer.hpp>

#include <unordered_set>

using namespace geode::prelude;

namespace {
    std::unordered_set<Keybind> heldKeys;
    PlayLayer* activeLayer = nullptr;
    bool jumpDown = false;

    void releaseJumpIfNeeded() {
        if (activeLayer && jumpDown) {
            activeLayer->handleButton(false, 1, false);
        }
        jumpDown = false;
        activeLayer = nullptr;
        heldKeys.clear();
    }

    void updateJumpState(Keybind const& keybind, bool down) {
        auto* layer = PlayLayer::get();

        if (!layer) {
            releaseJumpIfNeeded();
            return;
        }

        if (activeLayer != layer) {
            releaseJumpIfNeeded();
            activeLayer = layer;
        }

        if (down) {
            // Each newly pressed key should create its own jump press.
            // Release the previous held state first so overlapping keys
            // can generate a fresh press instead of being merged together.
            if (heldKeys.insert(keybind).second) {
                if (jumpDown) {
                    layer->handleButton(false, 1, false);
                }

                layer->handleButton(true, 1, false);
                jumpDown = true;
            }
        } else {
            heldKeys.erase(keybind);

            // Keep the jump state held until every configured key is released.
            if (heldKeys.empty() && jumpDown) {
                layer->handleButton(false, 1, false);
                jumpDown = false;
            }
        }
    }
}

$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "jump-keys",
        [](Keybind const& keybind, bool down, bool repeat, double) {
            if (repeat)
                return;

            updateJumpState(keybind, down);
        }
    );

    log::info("Custom Jump Keys loaded.");
}
