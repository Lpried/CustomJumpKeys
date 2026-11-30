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

    void updateJumpState() {
        auto* layer = PlayLayer::get();

        if (!layer) {
            releaseJumpIfNeeded();
            return;
        }

        if (activeLayer != layer) {
            releaseJumpIfNeeded();
            activeLayer = layer;
        }

        const bool shouldBeDown = !heldKeys.empty();
        if (shouldBeDown == jumpDown)
            return;

        jumpDown = shouldBeDown;
        layer->handleButton(shouldBeDown, 1, false);
    }
}

$on_game(Loaded) {
    listenForKeybindSettingPresses(
        "jump-keys",
        [](Keybind const& keybind, bool down, bool repeat, double) {
            if (repeat)
                return;

            if (down)
                heldKeys.insert(keybind);
            else
                heldKeys.erase(keybind);

            updateJumpState();
        }
    );

    log::info("Custom Jump Keys loaded.");
}
