#include "Macros.hpp"
#include <Geode/Geode.hpp>
#include <Geode/modify/ProfilePage.hpp>

using namespace geode::prelude;

class $modify(MyProfilePage, ProfilePage) {
    struct Fields {
        bool hasLoaded = false;
    };

    SimplePlayer* getPlayer(CCNode* node) {
        if (!node) return nullptr;
        return findFirstChildRecursive<SimplePlayer>(node, [](auto) { return true; });
    }

    void applyPlayerVisuals(SimplePlayer* player, int frame, IconType type, int color1, int color2, int glowIdx, bool hasGlow) {
        if (!player) return;
        auto GM = GameManager::get();
        if (glowIdx == -1) glowIdx = 0;
        player->updatePlayerFrame(frame, type);
        player->setColor(GM->colorForIdx(color1));
        player->setSecondColor(GM->colorForIdx(color2));
        player->enableCustomGlowColor(GM->colorForIdx(glowIdx));
        player->m_hasGlowOutline = hasGlow;
        player->updateColors();
    }

    void on2PToggle(CCObject* sender) {
        auto toggler = typeinfo_cast<CCMenuItemToggler*>(sender);
        if (!toggler || !m_mainLayer) return;

        auto menu = m_mainLayer->getChildByID("player-menu");
        if (!menu) return;

        auto GM = GameManager::get();
        auto shipNode = menu->getChildByID("player-ship");
        auto shipType = shipNode ? static_cast<IconType>(shipNode->getTag()) : IconType::Ship;

        auto cube = getPlayer(menu->getChildByID("player-icon"));
        auto ship = getPlayer(shipNode);
        auto ball = getPlayer(menu->getChildByID("player-ball"));
        auto ufo = getPlayer(menu->getChildByID("player-ufo"));
        auto wave = getPlayer(menu->getChildByID("player-wave"));
        auto robot = getPlayer(menu->getChildByID("player-robot"));
        auto spider = getPlayer(menu->getChildByID("player-spider"));
        auto swing = getPlayer(menu->getChildByID("player-swing"));
        auto jetpack = getPlayer(menu->getChildByID("player-jetpack"));

        if (toggler->isOn()) {
            SDI_SET_VALUE(bool, "2pselected", false);
            int c1 = GM->getPlayerColor();
            int c2 = GM->getPlayerColor2();
            int glowidx = GM->getPlayerGlowColor();
            bool hasGlow = GM->getPlayerGlow();

            applyPlayerVisuals(cube, GM->getPlayerFrame(), IconType::Cube, c1, c2, glowidx, hasGlow);
            if (jetpack) {
                applyPlayerVisuals(ship, GM->getPlayerShip(), IconType::Ship, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(jetpack, GM->getPlayerJetpack(), IconType::Jetpack, c1, c2, glowidx, hasGlow);
            } else {
                if (shipType == IconType::Ship)
                    applyPlayerVisuals(ship, GM->getPlayerShip(), IconType::Ship, c1, c2, glowidx, hasGlow);
                else
                    applyPlayerVisuals(ship, GM->getPlayerJetpack(), IconType::Jetpack, c1, c2, glowidx, hasGlow);
            }
            applyPlayerVisuals(ball, GM->getPlayerBall(), IconType::Ball, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(ufo, GM->getPlayerBird(), IconType::Ufo, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(wave, GM->getPlayerDart(), IconType::Wave, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(robot, GM->getPlayerRobot(), IconType::Robot, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(spider, GM->getPlayerSpider(), IconType::Spider, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(swing, GM->getPlayerSwing(), IconType::Swing, c1, c2, glowidx, hasGlow);
        } else {
            SDI_SET_VALUE(bool, "2pselected", true);
            int c1 = SDI_GET_VALUE(int64_t, "color1", 0);
            int c2 = SDI_GET_VALUE(int64_t, "color2", 0);
            int glowidx = SDI_GET_VALUE(int64_t, "colorglow", 0);
            bool hasGlow = SDI_GET_VALUE(bool, "glow", false);

            applyPlayerVisuals(cube, SDI_GET_VALUE(int64_t, "cube", 1), IconType::Cube, c1, c2, glowidx, hasGlow);
            if (jetpack) {
                applyPlayerVisuals(ship, SDI_GET_VALUE(int64_t, "ship", 1), IconType::Ship, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(jetpack, SDI_GET_VALUE(int64_t, "jetpack", 1), IconType::Jetpack, c1, c2, glowidx, hasGlow);
            } else {
                if (shipType == IconType::Ship)
                    applyPlayerVisuals(ship, SDI_GET_VALUE(int64_t, "ship", 1), IconType::Ship, c1, c2, glowidx, hasGlow);
                else
                    applyPlayerVisuals(ship, SDI_GET_VALUE(int64_t, "jetpack", 1), IconType::Jetpack, c1, c2, glowidx, hasGlow);
            }
            applyPlayerVisuals(ball, SDI_GET_VALUE(int64_t, "roll", 1), IconType::Ball, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(ufo, SDI_GET_VALUE(int64_t, "bird", 1), IconType::Ufo, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(wave, SDI_GET_VALUE(int64_t, "dart", 1), IconType::Wave, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(robot, SDI_GET_VALUE(int64_t, "robot", 1), IconType::Robot, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(spider, SDI_GET_VALUE(int64_t, "spider", 1), IconType::Spider, c1, c2, glowidx, hasGlow);
            applyPlayerVisuals(swing, SDI_GET_VALUE(int64_t, "swing", 1), IconType::Swing, c1, c2, glowidx, hasGlow);
        }
    }

    void loadPageFromUserInfo(GJUserScore* p0) {
        ProfilePage::loadPageFromUserInfo(p0);

        SDI_SET_VALUE(bool, "2pselected", false);
        auto GM = GameManager::get();

        if (this->m_ownProfile && m_mainLayer) {
            if (auto menu = m_mainLayer->getChildByID("player-menu")) {
                int c1 = GM->getPlayerColor();
                int c2 = GM->getPlayerColor2();
                int glowidx = GM->getPlayerGlowColor();
                bool hasGlow = GM->getPlayerGlow();

                applyPlayerVisuals(getPlayer(menu->getChildByID("player-icon")), GM->getPlayerFrame(), IconType::Cube, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-ship")), GM->getPlayerShip(), IconType::Ship, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-ball")), GM->getPlayerBall(), IconType::Ball, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-ufo")), GM->getPlayerBird(), IconType::Ufo, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-wave")), GM->getPlayerDart(), IconType::Wave, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-robot")), GM->getPlayerRobot(), IconType::Robot, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-spider")), GM->getPlayerSpider(), IconType::Spider, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-swing")), GM->getPlayerSwing(), IconType::Swing, c1, c2, glowidx, hasGlow);
                applyPlayerVisuals(getPlayer(menu->getChildByID("player-jetpack")), GM->getPlayerJetpack(), IconType::Jetpack, c1, c2, glowidx, hasGlow);
            }
        }

        if (this->m_ownProfile && !m_fields->hasLoaded && m_mainLayer) {
            m_fields->hasLoaded = true;

            if (auto menu = m_mainLayer->getChildByID("left-menu")) {
                menu->setContentHeight(menu->getContentHeight() * 2);
                menu->setPositionY(menu->getPositionY() - menu->getContentHeight() / 4);

                auto labelOff = CCLabelBMFont::create("2P", "bigFont.fnt");
                auto labelOn = CCLabelBMFont::create("2P", "bigFont.fnt");
                auto sprite2POff = CircleButtonSprite::create(labelOff, CircleBaseColor::Green, CircleBaseSize::Medium);
                sprite2POff->setScale(0.7f);
                auto sprite2POn = CircleButtonSprite::create(labelOn, CircleBaseColor::Cyan, CircleBaseSize::Medium);
                sprite2POn->setScale(0.7f);

                auto toggler = CCMenuItemToggler::create(sprite2POff, sprite2POn, this, menu_selector(MyProfilePage::on2PToggle));
                toggler->setID("2p-toggler");
                menu->addChild(toggler);
                menu->updateLayout();
            }
        }
    }
};
