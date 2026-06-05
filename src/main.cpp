#include "Includes.hpp"
#include "ColorPopup.hpp"

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>

#include <Geode/ui/Button.hpp>

$on_mod(Loaded) {

    if (!Mod::get()->setSavedValue("firt", true)) {
        // Mod::get()->setSavedValue("blending", true);
        Mod::get()->setSavedValue("luma", 0.4f);
        Mod::get()->setSavedValue("color", ccColor3B{255, 255, 255});
    }

};

class $modify(GJGarageLayer) {

    void setupSpecialPage() {
        GJGarageLayer::setupSpecialPage();

        if (m_iconSelection) {
            auto btn = Button::createWithSpriteFrameName("GJ_paintBtn_001.png", [](Button*) {
                if (auto popup = ColorPopup::create()) {
                    popup->show();
                }
            });
            btn->setScaleMultiplier(1.07f);
            btn->setScale(0.6f);
            btn->setPosition({298, 95});
            btn->setID("color-button"_spr);

            m_iconSelection->addChild(btn);
        }
    }

};

class $modify(ProPlayLayer, PlayLayer) {

    void fapPlayers() {
        auto fire = GameManager::get()->getPlayerShipFire();

        if (fire < 2 || fire > 6) {
            return;
        }

        if (m_player1->m_shipStreak) {
            applyBlend(m_player1->m_shipStreak);
            applyShader(m_player1->m_shipStreak);
        }

        if (m_player2->m_shipStreak) {
            applyBlend(m_player2->m_shipStreak);
            applyShader(m_player2->m_shipStreak);
        }
    }

    void setupHasCompleted() {
        PlayLayer::setupHasCompleted();
        this->fapPlayers();
    }    

};

class $modify(ProLevelEditorLayer, LevelEditorLayer) {

    void fapPlayers() {
        auto fire = GameManager::get()->getPlayerShipFire();

        if (fire < 2 || fire > 6) {
            return;
        }

        if (m_player1->m_shipStreak) {
            applyBlend(m_player1->m_shipStreak);
            applyShader(m_player1->m_shipStreak);
        }

        if (m_player2->m_shipStreak) {
            applyBlend(m_player2->m_shipStreak);
            applyShader(m_player2->m_shipStreak);
        }
    }

    bool init(GJGameLevel* p0, bool p1) {
        if (!LevelEditorLayer::init(p0, p1)) {
            return false;
        }

        this->fapPlayers();

        return true;
    }    

};

$on_mod(Loaded) {
    listenForAllSettingChanges([](std::string_view, std::shared_ptr<SettingV3>) {
        queueInMainThread([] {
            if (auto pl = PlayLayer::get()) {
                static_cast<ProPlayLayer*>(pl)->fapPlayers();
            }

            if (auto lel = LevelEditorLayer::get()) {
                static_cast<ProLevelEditorLayer*>(lel)->fapPlayers();
            }
        });
    });
}