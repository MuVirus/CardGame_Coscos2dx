/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"
#include "SimpleAudioEngine.h"

#include "Models/CardModel.h"
#include "Models/CardZone.h"
#include "Models/GameModel.h"

USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    CCLOG("visible width = %d, height = %d", visibleSize.width, visibleSize.height);
    CCLOG("origin x = %d, y = %d", origin.x, origin.y);

    /////////////////////////////
    // 2. add a menu item with "X" image, which is clicked to quit the program
    //    you may modify it.

    // add a "close" icon to exit the progress. it's an autorelease object
    auto closeItem = MenuItemImage::create(
                                           "CloseNormal.png",
                                           "CloseSelected.png",
                                           CC_CALLBACK_1(HelloWorld::menuCloseCallback, this));

    if (closeItem == nullptr ||
        closeItem->getContentSize().width <= 0 ||
        closeItem->getContentSize().height <= 0)
    {
        problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
    }
    else
    {
        float x = origin.x + visibleSize.width - closeItem->getContentSize().width/2;
        float y = origin.y + closeItem->getContentSize().height/2;
        closeItem->setPosition(Vec2(x,y));
    }

    // create menu, it's an autorelease object
    auto menu = Menu::create(closeItem, NULL);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);

    /////////////////////////////
    // 3. add your codes below...

    // 添加背景
    // 上: 170, 121, 66, 255
    // 下: 148, 33, 146, 255

    // 添加场景卡牌组
    CardZone handZone;
    CardZone topZone;
    CardZone tableZone1;
    CardZone tableZone2;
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
    // 测试牌组顶牌点数与花色
    CCLOG("handZone top: suit=%d point=%d",
        static_cast<int>(handZone.getTopCard()->getSuit()),
        static_cast<int>(handZone.getTopCard()->getPoint()));
    CCLOG("topZone top: suit=%d point=%d",
        static_cast<int>(topZone.getTopCard()->getSuit()),
        static_cast<int>(topZone.getTopCard()->getPoint()));
    CCLOG("tableZone1 top: suit=%d point=%d",
        static_cast<int>(tableZone1.getTopCard()->getSuit()),
        static_cast<int>(tableZone1.getTopCard()->getPoint()));
    CCLOG("tableZone2 top: suit=%d point=%d",
        static_cast<int>(tableZone2.getTopCard()->getSuit()),
        static_cast<int>(tableZone2.getTopCard()->getPoint()));
    // 牌差测试
    CCLOG("tableZone1 3 and topZone 4 result : %s", topZone.getTopCard()->isAdjacentTo(*tableZone1.getTopCard()) ? "true" : "false");

    // add "HelloWorld" splash screen"
    auto sprite = Sprite::create("res/card_general.png");
    if (sprite == nullptr)
    {
        problemLoading("'res/card_general.png'");
    }
    else
    {
        // position the sprite on the center of the screen
        sprite->setPosition(Vec2(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));

        // add the sprite as a child to this layer
        this->addChild(sprite, 0);
    }

    auto spriteNum = Sprite::create("res/number/big_black_2.png");
    spriteNum->setPosition(Vec2(0, 0));
    sprite->addChild(spriteNum);

    return true;
}


void HelloWorld::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();

    /*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() as given above,instead trigger a custom event created in RootViewController.mm as below*/

    //EventCustom customEndEvent("game_scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);


}
