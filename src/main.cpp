#include "Includes.hpp"
#include "ColorPopup.hpp"

#include <Geode/modify/PlayLayer.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <Geode/modify/GJGarageLayer.hpp>
#include <Geode/modify/GameManager.hpp>

#include <Geode/ui/Button.hpp>

$on_mod(Loaded) {

    if (!Mod::get()->setSavedValue("firt", true)) {
        
        // Mod::get()->setSavedValue("blending", true);

        Mod::get()->setSavedValue("luma", 0.6f);
        Mod::get()->setSavedValue("color", ccColor3B{255, 255, 255});
    }

};

class $modify(GameManager) {

    $override
    bool isIconUnlocked(int id, IconType type) {
        if (!GameManager::isIconUnlocked(id, type)) {
            return type == IconType::ShipFire && Mod::get()->getSettingValue<bool>("unlock-all");
        }

        return true;
    }

};

class $modify(GJGarageLayer) {

    struct Fields {
        Button* button = nullptr;
    };

    void updateButton() {
        auto f = m_fields.self();
        
        if (f->button) {
            auto fire = GameManager::get()->getPlayerShipFire();
            auto enabled = fire > 1 && fire < 7;

            f->button->setOpacity(enabled ? 255 : 120);
            f->button->setEnabled(enabled);
        }
    }

    $override
    void setupPage(int p0, IconType p1) {
        GJGarageLayer::setupPage(p0, p1);

        auto f = m_fields.self();

        if (p1 != IconType::Special) {
            f->button = nullptr;
            return;
        }

        if (m_iconSelection) {
            auto btn = Button::createWithSpriteFrameName("GJ_paintBtn_001.png", [](Button*) {
                if (auto popup = ColorPopup::create()) {
                    popup->show();
                }
            });
            btn->setScaleMultiplier(1.07f);
            btn->setScale(0.6f);
            btn->setPosition(CCDirector::get()->getWinSize() / 2.f + CCPoint{15.f, -65});
            btn->setID("color-button"_spr);

            m_iconSelection->addChild(btn);

            f->button = btn;
            
            this->updateButton();
        }
    }

    void onSelect(CCObject* p0) {
        GJGarageLayer::onSelect(p0);
        this->updateButton();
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

    $override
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

    $override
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