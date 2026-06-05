#pragma once

#include "Includes.hpp"

class ColorPoopup : public Popup, public ColorPickerDelegate {

private:

    Function<void(const ccColor3B&)> m_onClose;
    Function<void(const ccColor3B&)> m_onColorChanged;
    bool m_dontModify = false;
    CCControlColourPicker* m_picker = nullptr;

    ColorPoopup(Function<void(const ccColor3B&)> onClose)
        : m_onClose(std::move(onClose)) {}

    void colorValueChanged(ccColor3B color) override {
        m_onColorChanged(color);
    }

    bool init(const ccColor3B&);

public:

    static ColorPoopup* create(const ccColor3B& color, Function<void(const ccColor3B&)> onClose) {
        auto ret = new ColorPoopup(std::move(onClose));

        if (ret->init(color)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

};