#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/PlayerObject.hpp>
#include <vector>
#include "FrameWindow.hpp"

using namespace geode::prelude;

namespace framescope {
    struct State {
        Ref<CCDrawNode> draw;
        Ref<CCNode> labels;
        std::vector<JumpRecord> jumps;
        bool held[2] = {false, false};
        int lastFrame[2] = {-1, -1};
        int counter = 0;
    };
    inline State& state() { static State s; return s; }

    // Único punto que depende del campo de frames. Si el compilador falla aquí,
    // el binding cambió en 2.2091: solo hay que ajustar esta función.
    inline int currentFrame(PlayLayer* pl) {
        return pl->m_gameState.m_currentProgress;
    }

    void rebuild() {
        auto& s = state();
        if (!s.draw || !s.labels) return;
        s.draw->clear();
        s.labels->removeAllChildren();
        auto mod = Mod::get();
        bool showDots = mod->getSettingValue<bool>("show-trajectory");
        bool showNums = mod->getSettingValue<bool>("show-counter");
        float r = static_cast<float>(mod->getSettingValue<double>("marker-size"));
        float a = static_cast<float>(mod->getSettingValue<double>("marker-opacity"));
        for (auto const& j : s.jumps) {
            CCPoint p = ccp(j.x, j.y);
            if (showDots) {
                ccColor4F c = j.isP1 ? ccc4f(0.2f, 1.f, 0.4f, a) : ccc4f(0.3f, 0.7f, 1.f, a);
                s.draw->drawDot(p, r, c);
            }
            if (showNums) {
                auto l = CCLabelBMFont::create(std::to_string(j.index).c_str(), "bigFont.fnt");
                l->setScale(0.3f);
                l->setOpacity(static_cast<GLubyte>(a * 255.f));
                l->setPosition(p + ccp(0.f, r + 6.f));
                s.labels->addChild(l);
            }
        }
    }

    void clearAll() {
        auto& s = state();
        s.jumps.clear();
        s.counter = 0;
        s.held[0] = s.held[1] = false;
        s.lastFrame[0] = s.lastFrame[1] = -1;
        rebuild();
    }

    void onJumpInput(PlayerObject* p) {
        auto pl = PlayLayer::get();
        auto& s = state();
        if (!pl || !s.draw) return;
        int idx = (p == pl->m_player1) ? 0 : (p == pl->m_player2) ? 1 : -1;
        if (idx < 0) return;
        if (s.held[idx]) return;                 // mismo input mantenido: no recontar
        s.held[idx] = true;
        int frame = currentFrame(pl);
        if (s.lastFrame[idx] == frame) return;   // mismo tick: no duplicar
        s.lastFrame[idx] = frame;
        auto pos = p->getPosition();
        s.jumps.push_back({ ++s.counter, frame, pos.x, pos.y, idx == 0 });
        log::info("FrameScope: salto #{} frame={} pos=({:.2f},{:.2f}) p{}",
                  s.counter, frame, pos.x, pos.y, idx + 1);
        rebuild();
    }

    void onJumpRelease(PlayerObject* p) {
        auto pl = PlayLayer::get();
        if (!pl) return;
        if (p == pl->m_player1) state().held[0] = false;
        else if (p == pl->m_player2) state().held[1] = false;
    }
}

class $modify(FSPlayLayer, PlayLayer) {
    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        auto& s = framescope::state();
        s = framescope::State{};
        s.draw = CCDrawNode::create();
        s.labels = CCNode::create();
        m_objectLayer->addChild(s.draw, 9999);
        m_objectLayer->addChild(s.labels, 10000);
    }
    void resetLevel() {
        PlayLayer::resetLevel();
        auto& s = framescope::state();
        s.held[0] = s.held[1] = false;
        if (Mod::get()->getSettingValue<bool>("clear-on-reset")) framescope::clearAll();
    }
};

class $modify(FSPlayerObject, PlayerObject) {
    bool pushButton(PlayerButton btn) {
        bool ret = PlayerObject::pushButton(btn);
        if (btn == PlayerButton::Jump) framescope::onJumpInput(this);
        return ret;
    }
    bool releaseButton(PlayerButton btn) {
        bool ret = PlayerObject::releaseButton(btn);
        if (btn == PlayerButton::Jump) framescope::onJumpRelease(this);
        return ret;
    }
};
