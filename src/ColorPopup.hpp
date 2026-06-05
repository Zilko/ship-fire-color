#pragma once

#include "Includes.hpp"

#include <Geode/ui/Button.hpp>
#include <Geode/ui/SliderNode.hpp>

class ColorPopup : public Popup {

private:

    std::vector<CCLabelBMFont*> m_noobLabels;
    std::vector<CCTexture2D*> m_textures;
    Button* m_noobButton = nullptr;
    SliderNode* m_noobSlider = nullptr;
    int m_currentTexture = 0;

    bool init() override;

public:

    static ColorPopup* create();

};