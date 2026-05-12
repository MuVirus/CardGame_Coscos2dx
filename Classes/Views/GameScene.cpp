#include "GameScene.h"
#include "Views/BgView.h"
#include "Common/Singleton.h"

USING_NS_CC;

Scene* GameScene::createScene()
{
    return GameScene::create();
}

bool GameScene::init()
{
    if (!Scene::init())
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    // === 背景
    BgView* bg = BgView::create();
    if (bg == nullptr) {
        CCLOG("背景创建失败");
        return false;
    }
    addChild(bg);

    // tip: 先写死
    // === 添加场景卡牌组
    CardZone handZone;
    CardZone topZone;
    CardZone tableZone1;
    CardZone tableZone2;
    // 牌组槽
    CardSlot handSlot(300, 200, 180, 125);
    CardSlot topSlot(600, 200, 0, 0);
    CardSlot tableSlot1(300, 1100, 110, 180);
    CardSlot tableSlot2(600, 1100, 70, 180);
    handZone.setSlot(handSlot);
    topZone.setSlot(topSlot);
    tableZone1.setSlot(tableSlot1);
    tableZone2.setSlot(tableSlot2);
    // 备用牌
    handZone.appendCard(CardSuit::CLUB, CardPoint::THREE);
    handZone.appendCard(CardSuit::HEART, CardPoint::ACE);
    // 底牌
    topZone.appendCard(CardSuit::CLUB, CardPoint::FOUR);
    // 主牌
    tableZone1.appendCard(CardSuit::CLUB, CardPoint::KING);
    tableZone1.appendCard(CardSuit::CLUB, CardPoint::THREE);
    tableZone1.appendCard(CardSuit::DIAMOND, CardPoint::THREE);
    tableZone2.appendCard(CardSuit::CLUB, CardPoint::THREE);
    tableZone2.appendCard(CardSuit::CLUB, CardPoint::THREE);
    tableZone2.appendCard(CardSuit::SPADE, CardPoint::TWO);

    // === 创建GameModel，并加载卡牌堆
    model.setHandZone(std::move(handZone));
    model.setTopZone(std::move(topZone));
    model.addTableZone(std::move(tableZone1));
    model.addTableZone(std::move(tableZone2));

    // === Controller
    _cardController = &Singleton<CardController>::getInstance();
    _gameController = &Singleton<GameController>::getInstance();

    _cardController->init(this);
    _gameController->init(&model);

    _cardController->setGameController(_gameController);
    _gameController->setCardController(_cardController);

    // === 加载卡牌视图
    generateCardView(model);

    return true;
}

void GameScene::generateCardView(GameModel& model) {
    // Table Zone
    for(int i = 0; i < model.getTableZoneCount(); ++i) {
        CardZone& zone = model.getTableZone(i);
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            const CardModel* card = zone.getCardAt(j);
            CardView* view = CardView::create(card->getSuit(), card->getPoint(), &zone);
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);
            // 绑定触摸回调函数
            view->setClickCb([&](CardView* card) {
                _cardController->onCardClicked(card, ZoneType::Table);
            });

            tableCards.push_back(view);
        }
    }
    // Hand Zone
    {
        CardZone& zone = model.getHandZone();
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            const CardModel* card = zone.getCardAt(j);
            CardView* view = CardView::create(card->getSuit(), card->getPoint(), &zone);
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);
            // 绑定触摸回调函数
            view->setClickCb([&](CardView* card) {
                _cardController->onCardClicked(card, ZoneType::Hand);
                });
            
            handCards.push_back(view);
        }
    }
    // Top Zone
    {
        CardZone& zone = model.getTopZone();
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            const CardModel* card = zone.getCardAt(j);
            CardView* view = CardView::create(card->getSuit(), card->getPoint(), &zone);
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);
            // 绑定触摸回调函数
            view->setClickCb([&](CardView* card) {
                _cardController->onCardClicked(card, ZoneType::Top);
                });

            topCards.push_back(view);
        }
    }
}