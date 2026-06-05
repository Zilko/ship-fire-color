#pragma once

#include "Includes.hpp"

class ColorSelectLayer : public Popup {

private:

    Function<void(const ccColor3B&)> m_onClose;

    bool init() override;

    void createButton(int, const CCPoint&);

    void onColor(CCObject*);

    ColorSelectLayer(Function<void(const ccColor3B&)> onClose)
        : m_onClose(std::move(onClose)) {}

public:

    static ColorSelectLayer* create(Function<void(const ccColor3B&)>);

};