#ifndef _GAME_CONTROLLER_H_
#define _GAME_CONTROLLER_H_

#include "Models/GameModel.h"
#include "Models/CardZone.h"
#include "Views/CardView.h"
#include "Managers/UndoManager.h"

class CardController;

class GameController {
public:
	void init(GameModel* model);
	/**
	 * @brief 设置卡牌控制器
	 * @param cardCtrl 
	 */
	void setCardController(CardController* cardCtrl) { _cardCtrl = cardCtrl; }
	void onCardClicked(CardView* cardView, ZoneType fromZone);
	void onUndoClicked();
private:
	/**
	 * @brief 处理手牌/备用牌点击
	 * @param cardView 
	 */
	void handleHandCardClick(CardView* cardView);
	/**
	 * @brief 处理主牌/桌面牌点击
	 * @param cardView 
	 */
	void handleTableCardClick(CardView* cardView);
	/**
	 * @brief 执行卡牌移动
	 * @param cardView 卡牌视图
	 * @param fromZone 卡牌的牌堆
	 * @param toZone	要移动到的牌堆
	 */
	//void executeCardMove(CardView* cardView, CardZone* fromZone, CardZone* toZone);
	//void executeCardMoveNoRecord(CardView* cardView, CardZone* fromZone, CardZone* toZone);
	void executeCardMove(CardView* cardView, CardZone* fromZone, CardZone* toZone);
	void executeCardMoveNoRecord(CardView* cardView, CardZone* fromZone, CardZone* toZone, Vec2 pos);
private:
	GameModel* _model;
	CardController* _cardCtrl;
	UndoManager* _undoManager;
};

#endif