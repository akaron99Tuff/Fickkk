#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>

using namespace geode::prelude;

class $modify(ThumbsUpMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) {
            return false;
        }

        auto winSize = CCDirector::sharedDirector()->getWinSize();

        // Use the game's built-in like-button sprite, falling back to a button sprite.
        CCSprite* spr = CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png");
        if (!spr) {
            spr = CCSprite::createWithSpriteFrameName("GJ_button_01.png");
        }
        if (!spr) {
            return true;
        }
        spr->setScale(0.8f);

        auto button = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(ThumbsUpMenuLayer::onThumbsUpButton)
        );

        auto menu = CCMenu::createWithItem(button);
        menu->setPosition(winSize.width - 40.f, 40.f);
        menu->setID("thumbs-up-menu");
        this->addChild(menu, 100);

        return true;
    }

    void onThumbsUpButton(CCObject*) {
        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto scene = CCDirector::sharedDirector()->getRunningScene();

        // Popup root with a dark background covering the screen.
        auto popup = CCLayerColor::create(ccc4(0, 0, 0, 180));
        popup->setID("thumbs-up-popup");
        scene->addChild(popup, 1000);

        // Big thumbs up
        CCSprite* big = CCSprite::createWithSpriteFrameName("GJ_likeBtn_001.png");
        if (!big) {
            big = CCSprite::createWithSpriteFrameName("GJ_button_01.png");
        }
        if (big) {
            big->setScale(3.f);
            big->setPosition({winSize.width / 2, winSize.height / 2 + 40.f});
            popup->addChild(big);
        }

        // Title
        auto title = CCLabelBMFont::create("Thumbs Up", "bigFont.fnt");
        title->setScale(0.6f);
        title->setPosition({winSize.width / 2, winSize.height / 2 + 120.f});
        popup->addChild(title);

        // Credits
        auto credits = CCLabelBMFont::create("Credits: akaron99", "goldFont.fnt");
        credits->setScale(0.6f);
        credits->setPosition({winSize.width / 2, winSize.height / 2 - 80.f});
        popup->addChild(credits);

        // Close button (its parent is a menu, and that menu's parent is the popup)
        auto closeSpr = ButtonSprite::create("Close");
        auto closeBtn = CCMenuItemSpriteExtra::create(
            closeSpr, this, menu_selector(ThumbsUpMenuLayer::onThumbsUpClose)
        );
        auto closeMenu = CCMenu::createWithItem(closeBtn);
        closeMenu->setPosition({winSize.width / 2, winSize.height / 2 - 140.f});
        popup->addChild(closeMenu);
    }

    void onThumbsUpClose(CCObject* sender) {
        auto node = static_cast<CCNode*>(sender);
        auto popup = node->getParent()->getParent();
        if (popup) {
            popup->removeFromParent();
        }
    }
};
