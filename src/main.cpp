#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

class $modify(CompletePause, PauseLayer) {
    void customSetup() {
        PauseLayer::customSetup();

        auto winSize = CCDirector::get()->getWinSize();

        auto spr = ButtonSprite::create("Complete");
        auto btn = CCMenuItemSpriteExtra::create(
            spr, this, menu_selector(CompletePause::onInstantComplete)
        );

        auto menu = CCMenu::create();
        menu->addChild(btn);
        menu->setPosition({winSize.width / 2, 35.f});
        menu->setZOrder(100);
        this->addChild(menu);
    }

    void onInstantComplete(CCObject*) {
        auto pl = PlayLayer::get();
        if (!pl) return;

        auto level = pl->m_level;
        auto stats = GameStatsManager::get();
        int coinNumber = 0;

        for (auto obj : CCArrayExt<GameObject*>(pl->m_objects)) {
            if (obj->m_objectType == GameObjectType::SecretCoin) {
                coinNumber++;
                stats->storeSecretCoin(level->getCoinKey(coinNumber));
                pl->destroyObject(obj);
            } else if (obj->m_objectType == GameObjectType::UserCoin) {
                coinNumber++;
                stats->storePendingUserCoin(level->getCoinKey(coinNumber));
                pl->destroyObject(obj);
            }
        }

        this->onResume(nullptr);
        pl->levelComplete();
    }
};
