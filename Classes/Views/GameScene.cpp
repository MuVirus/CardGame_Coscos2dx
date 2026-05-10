#include "GameScene.h"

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

    // tip: 先写死
    // 添加场景卡牌组
    CardZone handZone;
    CardZone topZone;
    CardZone tableZone1;
    CardZone tableZone2;
    // 牌组槽
    CardSlot handSlot(400, 300, 180, 125);
    CardSlot topSlot(700, 300, 0, 0);
    CardSlot tableSlot1(400, 1200, 110, 180);
    CardSlot tableSlot2(700, 1200, 70, 180);
    handZone.setSlot(handSlot);
    topZone.setSlot(topSlot);
    tableZone1.setSlot(tableSlot1);
    tableZone2.setSlot(tableSlot2);
    // 备用牌
    handZone.appendCard(CardModel(CardSuit::CLUB, CardPoint::THREE));
    handZone.appendCard(CardModel(CardSuit::HEART, CardPoint::ACE));
    // 底牌
    topZone.appendCard(CardModel(CardSuit::CLUB, CardPoint::FOUR));
    // 主牌
    tableZone1.appendCard(CardModel(CardSuit::CLUB, CardPoint::KING));
    tableZone1.appendCard(CardModel(CardSuit::CLUB, CardPoint::THREE));
    tableZone1.appendCard(CardModel(CardSuit::DIAMOND, CardPoint::THREE));
    tableZone2.appendCard(CardModel(CardSuit::CLUB, CardPoint::THREE));
    tableZone2.appendCard(CardModel(CardSuit::CLUB, CardPoint::THREE));
    tableZone2.appendCard(CardModel(CardSuit::SPADE, CardPoint::TWO));

    // 创建GameModel，并加载卡牌堆
    model.setHandZone(handZone);
    model.setTopZone(topZone);
    model.addTableZone(tableZone1);
    model.addTableZone(tableZone2);

    // 将GameModel中的所有CardZone取出，然后按照CardSlot与CardZone中的CardModel创建CardView
    generateCardView(model);

    return true;
}

void GameScene::generateCardView(GameModel& model) {
    // Table Zone
    for(int i = 0; i < model.getTableZoneCount(); ++i) {
        CardZone& zone = model.getTableZone(i);
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            CardModel& card = zone.getCardAt(j);
            CardView* view = CardView::create(card.getSuit(), card.getPoint());
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);

            tableCards.push_back(view);
        }
    }
    // Hand Zone
    {
        CardZone& zone = model.getHandZone();
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            CardModel& card = zone.getCardAt(j);
            CardView* view = CardView::create(card.getSuit(), card.getPoint());
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);
            
            handCards.push_back(view);
        }
    }
    // Top Zone
    {
        CardZone& zone = model.getTopZone();
        CardSlot& slot = zone.getSlot();
        for (int j = 0; j < zone.size(); ++j) {
            CardModel& card = zone.getCardAt(j);
            CardView* view = CardView::create(card.getSuit(), card.getPoint());
            // 设置位置
            view->setPosition(slot.calcX(zone.size() - j - 1), slot.calcY(zone.size() - j - 1));
            // 设置child
            this->addChild(view);

            topCards.push_back(view);
        }
    }
}