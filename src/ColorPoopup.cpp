#include "ColorPoopup.hpp"
#include "ColorSelectLayer.hpp"

#include <Geode/ui/Button.hpp>

static bool s_hasCopiedColor = false;
static ccColor3B s_copiedColor;

bool ColorPoopup::init(const ccColor3B& color) {
    Popup::init(240, 205);

    this->setTitle("Select Color");

    auto container = CCNode::create();
    container->setContentWidth(35);
    container->setAnchorPoint({0.5f, 0.5f});
    container->setPosition({m_size.width - 35, m_size.height / 2.f + 7.5f});
    container->setLayout(
        SimpleAxisLayout::create(Axis::Column)
            ->setGap(6.22f)
            ->setMainAxisScaling(AxisScaling::Grow)
    );

    m_mainLayer->addChild(container);

    auto rInput = TextInput::create(50, "R");
    rInput->setScale(0.7f);
    rInput->setString(numToString(color.r));
    
    container->addChild(rInput);

    auto gInput = TextInput::create(50, "G");
    gInput->setScale(0.7f);
    gInput->setString(numToString(color.g));
    
    container->addChild(gInput);

    auto bInput = TextInput::create(50, "B");
    bInput->setScale(0.7f);
    bInput->setString(numToString(color.b));
    
    container->addChild(bInput);

    container->updateLayout();

    auto paste = Button::createWithSprite("paste.png"_spr, [this](Button*) {
        if (s_hasCopiedColor) {
            m_picker->setColorValue(s_copiedColor);
        }
    });
    paste->setPosition({223, 37});
    paste->setScale(0.5f);
    paste->setScaleMultiplier(1.1f);
    paste->setOpacity(s_hasCopiedColor ? 140 : 55);
    paste->setEnabled(s_hasCopiedColor);

    m_mainLayer->addChild(paste);

    auto copy = Button::createWithSprite("copy.png"_spr, [this, paste](Button*) {
        s_hasCopiedColor = true;

        paste->setOpacity(140);
        paste->setEnabled(true);

        s_copiedColor = m_picker->getColorValue();
    });
    copy->setPosition({223, 19});
    copy->setScale(0.5f);
    copy->setScaleMultiplier(1.1f);
    copy->setOpacity(140);

    m_mainLayer->addChild(copy);

    m_picker = CCControlColourPicker::create();
    m_picker->setScale(0.675f);
    m_picker->ignoreAnchorPointForPosition(false);
    m_picker->setPosition(m_size / 2.f + m_picker->getScaledContentSize() / 2.f + CCPoint{0, 7.5f});
    m_picker->setColorValue(color);
    m_picker->setDelegate(this);

    m_mainLayer->addChild(m_picker);

    auto spr = CCSprite::createWithSpriteFrameName("GJ_colorBtn_001.png");
    spr->setColor(color);
    spr->setScale(0.85f);

    auto btn = Button::createWithNode(spr, [this](Button*) {
        ColorSelectLayer::create([this](const ccColor3B& color) {
            m_picker->setColorValue(color);
        })->show();
    });
    btn->setPosition({32, m_size.height / 2.f + 7.5f});
    btn->setScaleMultiplier(1.1f);

    m_mainLayer->addChild(btn);

    btn = Button::createWithNode(ButtonSprite::create("Save"), [this](Button*) {
        m_onClose(m_picker->getColorValue());
        this->onClose(nullptr);
    });
    btn->setPosition({m_size.width / 2.f, 29});
    btn->setScale(0.85f);
    btn->setScaleMultiplier(1.1f);

    m_mainLayer->addChild(btn);

    auto onInput = [this, spr, rInput, gInput, bInput]() {
        m_dontModify = true;

        auto color = ccc3(
            numFromString<int>(rInput->getString()).unwrapOr(255),
            numFromString<int>(gInput->getString()).unwrapOr(255),
            numFromString<int>(bInput->getString()).unwrapOr(255)
        );

        m_picker->setColorValue(color);
        spr->setColor(color);

        m_dontModify = false;
    };

    rInput->setCallback([onInput](const std::string&) { onInput(); });
    gInput->setCallback([onInput](const std::string&) { onInput(); });
    bInput->setCallback([onInput](const std::string&) { onInput(); });

    m_onColorChanged = [this, spr, rInput, gInput, bInput](const ccColor3B& color) {
        if (m_dontModify) {
            return;
        }

        spr->setColor(color);
        rInput->setString(numToString(color.r));
        gInput->setString(numToString(color.g));
        bInput->setString(numToString(color.b));
    };

    return true;
}