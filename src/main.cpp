#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(CompletePause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto spr = ButtonSprite::create("Complete");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(CompletePause::onInstantComplete)
        );
        btn->setPosition({0.f, -120.f});

        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition(CCDirector::get()->getWinSize() / 2);
        this->addChild(menu);
    }

    void onInstantComplete(CCObject*) {
        auto pl = PlayLayer::get();
        if (!pl) return;

        for (auto obj : CCArrayExt<GameObject*>(pl->m_objects)) {
            if (obj->m_objectType == GameObjectType::SecretCoin ||
                obj->m_objectType == GameObjectType::UserCoin) {
                pl->destroyObject(obj);
            }
        }

        this->onResume(nullptr);
        pl->levelComplete();
    }
};
