#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <cstdlib>

using namespace geode::prelude;

struct DecoTheme {
    const char* name;
    ccColor3B bg;
    ccColor3B ground1;
    ccColor3B ground2;
    ccColor3B line;
    ccColor3B mainBlock;
    ccColor3B detailGlow;
    ccColor3B spikeAccent;
};

static DecoTheme getThemeByIndex(int idx) {
    switch (idx) {
        case 0: // Ates / Hell
            return {"Ates", {42, 6, 4}, {24, 4, 2}, {60, 10, 4}, {255, 110, 25}, {210, 35, 10}, {255, 165, 30}, {255, 45, 20}};
        case 1: // Neon / Cyber
            return {"Neon", {8, 10, 34}, {6, 8, 24}, {18, 22, 60}, {0, 245, 212}, {15, 40, 105}, {0, 245, 212}, {255, 0, 128}};
        case 2: // Curumus / Toxic
            return {"Curumus", {14, 22, 10}, {10, 15, 8}, {30, 18, 38}, {132, 204, 22}, {48, 70, 26}, {163, 230, 53}, {168, 85, 247}};
        case 3: // Uzay / Galaxy
            return {"Uzay", {4, 6, 22}, {6, 8, 24}, {20, 14, 52}, {168, 85, 247}, {26, 20, 72}, {56, 189, 248}, {192, 132, 252}};
        default: // Chess.yom Zumrut
            return {"Chess.yom", {6, 20, 13}, {5, 14, 10}, {14, 40, 24}, {34, 197, 94}, {16, 56, 36}, {34, 197, 94}, {251, 191, 36}};
    }
}

static void setChannel(GJEffectManager* em, int ch, ccColor3B col, bool blending) {
    if (!em) return;
    if (auto* ca = em->getColorAction(ch)) {
        ca->m_fromColor = col;
        ca->m_toColor = col;
        ca->m_color = col;
        ca->m_blending = blending;
    }
}

class AutoDecoPopup : public geode::Popup {
protected:
    EditorUI* m_ui = nullptr;

    bool init(EditorUI* ui) {
        if (!Popup::init(360.f, 255.f)) return false;
        m_ui = ui;
        this->setTitle("Hangi deco istersin?");

        auto winSize = m_mainLayer->getContentSize();
        auto menu = CCMenu::create();
        menu->setPosition({winSize.width / 2.f, winSize.height / 2.f - 14.f});
        m_mainLayer->addChild(menu);

        const char* labels[6] = {
            "Ates / Hell",
            "Neon / Cyber",
            "Curumus / Toxic",
            "Uzay / Galaxy",
            "Chess.yom",
            "Rastgele!"
        };

        for (int i = 0; i < 6; i++) {
            auto spr = ButtonSprite::create(labels[i], "goldFont.fnt", "GJ_button_01.png", 0.65f);
            spr->setScale(0.68f);
            auto btn = CCMenuItemExt::createSpriteExtra(spr, [this, i](CCObject*) {
                int chosen = (i == 5) ? (std::rand() % 5) : i;
                this->applyDeco(chosen);
            });
            float colX = (i % 2 == 0) ? -80.f : 80.f;
            float rowY = 50.f - (i / 2) * 48.f;
            btn->setPosition({colX, rowY});
            menu->addChild(btn);
        }
        return true;
    }

    void applyDeco(int themeIdx) {
        if (!m_ui || !m_ui->m_editorLayer) return;
        auto* lel = m_ui->m_editorLayer;
        auto theme = getThemeByIndex(themeIdx);

        if (auto* em = lel->m_effectManager) {
            setChannel(em, 1000, theme.bg, false);
            setChannel(em, 1001, theme.ground1, false);
            setChannel(em, 1009, theme.ground2, false);
            setChannel(em, 1002, theme.line, true);
            setChannel(em, 1004, theme.detailGlow, false);
            setChannel(em, 1, theme.mainBlock, false);
            setChannel(em, 2, theme.detailGlow, true);
            setChannel(em, 3, theme.spikeAccent, true);
        }

        if (auto* selected = m_ui->getSelectedObjects()) {
            for (auto* obj : CCArrayExt<GameObject*>(selected)) {
                if (!obj) continue;
                int oid = obj->m_objectID;
                if (oid == 8 || oid == 39 || oid == 103 || oid == 144 || oid == 145) {
                    obj->setMainColorMode(3);
                    if (obj->m_detailColor) obj->m_detailColor->m_colorID = 2;
                } else {
                    obj->setMainColorMode(1);
                    if (obj->m_detailColor) obj->m_detailColor->m_colorID = 2;
                }
            }
        }

        lel->updateLevelColors();
        this->onClose(nullptr);

        FLAlertLayer::create(
            "GDDR",
            fmt::format("Tamam! {} decosu butun levele uygulandi!", theme.name).c_str(),
            "Tamam"
        )->show();
    }

public:
    static AutoDecoPopup* create(EditorUI* ui) {
        auto ret = new AutoDecoPopup();
        if (ret->init(ui)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(GddrEditorUI, EditorUI) {
    bool init(LevelEditorLayer* editorLayer) {
        if (!EditorUI::init(editorLayer)) return false;

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto spr = ButtonSprite::create("GDDR", "goldFont.fnt", "GJ_button_01.png", 0.7f);
        spr->setScale(0.68f);

        auto btn = CCMenuItemExt::createSpriteExtra(spr, [this](CCObject*) {
            this->selectAll();
            if (auto popup = AutoDecoPopup::create(this)) {
                popup->show();
            }
        });

        auto menu = CCMenu::create();
        menu->setID("gddr-button-menu"_spr);
        menu->setPosition({winSize.width - 55.f, winSize.height - 58.f});
        menu->addChild(btn);
        this->addChild(menu, 100);

        return true;
    }
};
