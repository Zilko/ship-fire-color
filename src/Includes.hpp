#pragma once

using namespace geode::prelude;

inline const ZStringView vert = R"(
    attribute vec4 a_position;
    attribute vec2 a_texCoord;
    attribute vec4 a_color;

    #ifdef GL_ES
    varying lowp vec4 v_fragmentColor;
    varying mediump vec2 v_texCoord;
    #else
    varying vec4 v_fragmentColor;
    varying vec2 v_texCoord;
    #endif

    void main() {
        gl_Position = CC_MVPMatrix * a_position;
        v_fragmentColor = a_color;
        v_texCoord = a_texCoord;
    }
)";

inline const ZStringView color = R"(
    #ifdef GL_ES
    precision mediump float;
    #endif

    varying vec2 v_texCoord;
    uniform sampler2D u_texture;

    uniform vec3 u_color;
    uniform float u_luma;
    uniform int u_solid;

    void main() {
        vec4 tex = texture2D(u_texture, v_texCoord);

        if (u_solid == 1) {
            gl_FragColor = vec4(u_color, tex.a);
            return;
        }

        float luma = dot(tex.rgb, vec3(0.299, 0.587, 0.114));

        vec3 mapped;

        if (luma < u_luma) {
            mapped = mix(vec3(0.0), u_color, luma * 2.0);
        } else {
            mapped = mix(u_color, vec3(1.0), (luma - 0.5) * 2.0);
        }

        vec3 finalColor = mix(tex.rgb, mapped, 1.0);

        gl_FragColor = vec4(finalColor, tex.a);
    }
)";

static void applyBlend(CCSprite* node) {
    if (Mod::get()->getSavedValue<bool>("blending")) {
        node->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
    } else {
        node->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
    }
}

static void applyBlend(CCMotionStreak* node) {
    if (Mod::get()->getSavedValue<bool>("blending") || (Mod::get()->getSettingValue<bool>("disable") && (PlayLayer::get() || LevelEditorLayer::get()))) {
        node->setBlendFunc({GL_SRC_ALPHA, GL_ONE});
    } else {
        node->setBlendFunc({GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA});
    }
}

static void applyShader(CCNode* node) {
    auto cache = CCShaderCache::sharedShaderCache();

    if (
        !(Mod::get()->getSettingValue<bool>("disable") && (PlayLayer::get() || LevelEditorLayer::get()))
        && (Mod::get()->getSavedValue<bool>("override-color") || Mod::get()->getSavedValue<bool>("solid"))
    ) {
        auto shader = cache->programForKey("color-shader"_spr);

        if (!shader) {
            shader = new CCGLProgram();
            shader->initWithVertexShaderByteArray(vert.c_str(), color.c_str());
            shader->addAttribute(kCCAttributeNamePosition, kCCVertexAttrib_Position);
            shader->addAttribute(kCCAttributeNameColor, kCCVertexAttrib_Color);
            shader->addAttribute(kCCAttributeNameTexCoord, kCCVertexAttrib_TexCoords);
            shader->link();
            shader->updateUniforms();
            shader->autorelease();
            shader->use();
        }

        node->setShaderProgram(shader);

        auto color = ccc4FFromccc3B(Mod::get()->getSavedValue<ccColor3B>("color"));

        if (!Mod::get()->getSavedValue<bool>("override-color")) {
            auto fire = GameManager::get()->getPlayerShipFire();
            
            switch (fire) {
                case 6: color = ccc4FFromccc3B(ccColor3B{255, 0, 98}); break;
                case 5: color = ccc4FFromccc3B(ccColor3B{147, 68, 251}); break;
                default:
                case 4:
                case 3: color = ccc4FFromccc3B(ccColor3B{255, 0, 0}); break;
                case 2: color = ccc4FFromccc3B(ccColor3B{1, 101, 252}); break;
            }
        }

        glUniform3f(glGetUniformLocation(shader->getProgram(), "u_color"), color.r, color.g, color.b);
        glUniform1f(glGetUniformLocation(shader->getProgram(), "u_luma"), Mod::get()->getSavedValue<float>("luma"));
        glUniform1i(glGetUniformLocation(shader->getProgram(), "u_solid"), Mod::get()->getSavedValue<bool>("solid") ? 1 : 0);
    } else {
        node->setShaderProgram(cache->programForKey(kCCShader_PositionTextureColor));
    }
}