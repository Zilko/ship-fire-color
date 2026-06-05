#include "ColorPopup.hpp"
#include "ColorPoopup.hpp"

#include <Geode/ui/GeodeUI.hpp>

ColorPopup* ColorPopup::create() {
    auto ret = new ColorPopup();

    if (ret->init()) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool ColorPopup::init() {
    auto fire = GameManager::get()->getPlayerShipFire();

    if (fire < 2 || fire > 6) {
        return false;
    }

    Popup::init(190, 257);

    auto seting = Button::createWithSpriteFrameName("GJ_optionsBtn_001.png", [](Button*) {
        geode::openSettingsPopup(Mod::get(), false);
    });
    seting->setScale(0.725f);
    seting->setPosition(m_size - CCPoint{2, 2});

    m_mainLayer->addChild(seting);
    
    this->setTitle("Ship Fire Color");

    auto bg = NineSlice::create("square02b_001.png");
    bg->setColor({0, 0, 0});
    bg->setOpacity(59);
    bg->setContentSize({67, 36});
    bg->setPosition({m_size.width / 2.f, 200});

    m_mainLayer->addChild(bg);

    auto spr = CCSprite::create(fmt::format("shipfire0{}_001.png", fire).c_str());
    spr->setRotation(90);
    spr->setFlipY(true);
    spr->setPosition({m_size.width / 2.f, 200});

    m_mainLayer->addChild(spr);

    float mult = 1.f;

    switch (GameManager::get()->m_texQuality) {
        case 1: mult = 0.25f; break;
        case 2: mult = 0.5f; break;
    };

    #ifdef GEODE_IS_MOBILE

    if (!Loader::get()->isModLoaded("weebify.high-graphics-android"))
        mult = 0.5f;

    #endif

    spr->setScale(1.6f * mult);

    auto cache = CCTextureCache::sharedTextureCache();
    auto i = 1;

    while (auto texture = cache->addImage(fmt::format("shipfire0{}_{:03}.png", fire, i).c_str(), false)) {
        i++;
        m_textures.push_back(texture);
    }

    if (m_textures.size() > 1) {
        spr->runAction(CCRepeatForever::create(
            CCSequence::create(
                CCDelayTime::create(1.f / 17.5f),
                CallFuncExt::create([this, spr] {
                    m_currentTexture++;

                    if (m_currentTexture >= m_textures.size()) {
                        m_currentTexture = 0;
                    }

                    spr->setTexture(m_textures[m_currentTexture]);

                    applyBlend(spr);
                }),
                nullptr
            )
        ));
    }

    applyBlend(spr);

    auto lbl = CCLabelBMFont::create("Preview", "goldFont.fnt");
    lbl->setPosition({m_size.width / 2.f, 176});
    lbl->setScale(0.41f);

    m_mainLayer->addChild(lbl);
    
    bg = NineSlice::create("square02b_001.png");
    bg->setColor({0, 0, 0});
    bg->setOpacity(59);
    bg->setContentSize({150, 146});
    bg->setPosition({m_size.width / 2.f, 89});

    m_mainLayer->addChild(bg);

    auto container = CCNode::create();
    container->setAnchorPoint({0.5f, 1});
    container->setPosition({m_size.width / 2.f, 152});
    container->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setMainAxisAlignment(MainAxisAlignment::Start)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setCrossAxisAlignment(CrossAxisAlignment::Start)
            ->setGap(7.5f)
    );

    m_mainLayer->addChild(container);

    auto sub = CCNode::create();
    sub->setScale(0.6f);
    sub->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(9.f)
    );

    container->addChild(sub);

    m_noobButton = Button::createWithSpriteFrameName("GJ_colorBtn_001.png", [spr](Button* self) {
        ColorPoopup::create(Mod::get()->getSavedValue<ccColor3B>("color"), [spr, self](const ccColor3B& color) {
            Mod::get()->setSavedValue("color", color);
            self->setColor(color);
            applyShader(spr);
        })->show();
    });
    m_noobButton->setColor(Mod::get()->getSavedValue<ccColor3B>("color"));
    m_noobButton->setScale(0.8734);

    sub->addChild(m_noobButton);

    lbl = CCLabelBMFont::create("Color", "bigFont.fnt");
    lbl->setScale(0.53f);

    sub->addChild(lbl);

    m_noobLabels.push_back(lbl);

    sub->updateLayout();

    sub = static_cast<CCNode*>(CCMenu::create());
    sub->setContentSize({0, 0});
    sub->setScale(0.6f);
    sub->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(9.f)
    );

    container->addChild(sub);

    auto toggle = CCMenuItemExt::createToggler(
        CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png"),
        CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png"),
        [spr, this](CCMenuItemToggler* toggle) {
            Mod::get()->setSavedValue("override-color", !toggle->isToggled());
            applyShader(spr);
            
            m_noobSlider->setColor(!toggle->isToggled() ? ccColor3B{255, 255, 255} : ccColor3B{120, 120, 120});
            m_noobSlider->setOpacity(!toggle->isToggled() ? 255 : 120);
            m_noobSlider->setReadOnly(toggle->isToggled());

            for (auto label : m_noobLabels) {
                label->setOpacity(!toggle->isToggled() ? 255 : 120);
            }

            m_noobButton->setEnabled(!toggle->isToggled());
            m_noobButton->setOpacity(!toggle->isToggled() ? 255 : 120);
        }
    );
    toggle->toggle(Mod::get()->getSavedValue<bool>("override-color"));

    sub->addChild(toggle);

    lbl = CCLabelBMFont::create("Override Color", "bigFont.fnt");
    lbl->setScale(0.53f);

    sub->addChild(lbl);

    sub->updateLayout();

    sub = static_cast<CCNode*>(CCMenu::create());
    sub->setContentSize({0, 0});
    sub->setScale(0.6f);
    sub->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(9.f)
    );

    container->addChild(sub);

    toggle = CCMenuItemExt::createToggler(
        CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png"),
        CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png"),
        [spr](CCMenuItemToggler* toggle) {
            Mod::get()->setSavedValue("blending", !toggle->isToggled());
            applyBlend(spr);
        }
    );
    toggle->toggle(Mod::get()->getSavedValue<bool>("blending"));

    sub->addChild(toggle);

    lbl = CCLabelBMFont::create("Blending", "bigFont.fnt");
    lbl->setScale(0.53f);

    sub->addChild(lbl);

    sub->updateLayout();

    sub = static_cast<CCNode*>(CCMenu::create());
    sub->setContentSize({0, 0});
    sub->setScale(0.6f);
    sub->setLayout(
        SimpleAxisLayout::create(Axis::Row)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setCrossAxisScaling(AxisScaling::Grow)
            ->setGap(9.f)
    );

    container->addChild(sub);

    toggle = CCMenuItemExt::createToggler(
        CCSprite::createWithSpriteFrameName("GJ_checkOn_001.png"),
        CCSprite::createWithSpriteFrameName("GJ_checkOff_001.png"),
        [spr](CCMenuItemToggler* toggle) {
            Mod::get()->setSavedValue("solid", !toggle->isToggled());
            applyShader(spr);
        }
    );
    toggle->toggle(Mod::get()->getSavedValue<bool>("solid"));

    sub->addChild(toggle);

    lbl = CCLabelBMFont::create("Solid", "bigFont.fnt");
    lbl->setScale(0.53f);

    sub->addChild(lbl);

    sub->updateLayout();

    sub = static_cast<CCNode*>(CCMenu::create());
    sub->setContentSize({150, 0});
    sub->setScale(0.6f);
    sub->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setMainAxisScaling(AxisScaling::Grow)
            ->setGap(6.1f)
    );

    container->addChild(sub);

    lbl = CCLabelBMFont::create("Luma", "bigFont.fnt");
    lbl->setScale(0.43f);

    sub->addChild(lbl);

    m_noobLabels.push_back(lbl);

    m_noobSlider = SliderNode::create([spr](SliderNode*, float value) {
        Mod::get()->setSavedValue("luma", 1.f - value);
        applyShader(spr);
    });
    m_noobSlider->setMin(0.f);
    m_noobSlider->setMax(1.f);
    m_noobSlider->setScale(0.8f);
    m_noobSlider->setValue(1.f - Mod::get()->getSavedValue<float>("luma"));

    sub->addChild(m_noobSlider);

    sub->updateLayout();

    container->updateLayout();

    sub->setContentWidth(container->getContentWidth() / sub->getScale());
    sub->updateLayout();

    container->updateLayout();

    sub->setPositionY(sub->getPositionY() + 2.5f);

    m_noobSlider->setColor(Mod::get()->getSavedValue<bool>("override-color") ? ccColor3B{255, 255, 255} : ccColor3B{120, 120, 120});
    m_noobSlider->setOpacity(Mod::get()->getSavedValue<bool>("override-color") ? 255 : 120);
    m_noobSlider->setReadOnly(!Mod::get()->getSavedValue<bool>("override-color"));

    for (auto label : m_noobLabels) {
        label->setOpacity(Mod::get()->getSavedValue<bool>("override-color") ? 255 : 120);
    }

    m_noobButton->setEnabled(Mod::get()->getSavedValue<bool>("override-color"));
    m_noobButton->setOpacity(Mod::get()->getSavedValue<bool>("override-color") ? 255 : 120);

    return true;
}