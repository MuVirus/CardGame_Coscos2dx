#include "GameController.h"
#include "CardController.h"
#include "Commands/MoveCardCommand.h"
#include "Common/Singleton.h"
#include "Config/ZOrderConfig.h"

void GameController::init(GameModel* model) {
	_model = model;
	_undoManager = &Singleton<UndoManager>::getInstance();
}

void GameController::onCardClicked(CardView* cardView, ZoneType fromZone) {
	// 只有牌堆顶牌才能点击
	CardZone* zone = cardView->getZone();
	if (zone->getTopCard() != cardView->getModel()) {
		return;
	}
	// 处理牌堆顶牌动作
	switch (fromZone) {
	case ZoneType::Hand:
		CCLOG("Hand");
		handleHandCardClick(cardView);
		break;
	case ZoneType::Table:
		CCLOG("Table");
		handleTableCardClick(cardView);
		break;
	case ZoneType::Top:
		CCLOG("Top");
		break;
	}
}

// 处理手牌/备用牌点击
void GameController::handleHandCardClick(CardView* cardView) {
	// 查看牌堆里是否有牌
	if (_model && _model->getHandZone().isEmpty()) {
		CCLOG("The handZone is empty, unable to flip!");
		return;
	}
	// 不需要判断(手牌/备用牌)
	// 获取双向的牌堆来源
	CardZone* fromZone = cardView->getZone();
	CardZone* toZone = &_model->getTopZone();
	// 执行移动操作(移动到顶牌堆)
	executeCardMove(cardView, fromZone, toZone);
}

// 处理主牌/桌面牌点击
void GameController::handleTableCardClick(CardView* cardView) {
	// 查看牌堆里是否有牌
	if (_model && _model->getTopZone().isEmpty()) {
		CCLOG("The talbeZone is empty, unable to flip!");
		return;
	}

	// 获取双向的牌堆来源
	CardZone* fromZone = cardView->getZone();
	CardZone* toZone = &_model->getTopZone();

	// 判断(桌面牌/主牌)与(底牌/顶牌)相差是不是1
	if (!cardView->getModel()->isAdjacentTo(*toZone->getTopCard())) {
		return;
	}

	// 执行移动操作(移动到顶牌堆)
	executeCardMove(cardView, fromZone, toZone);

}

// 执行卡牌移动，当有卡牌移动的时候才有回退记录
void GameController::executeCardMove(CardView* cardView, CardZone* fromZone, CardZone* toZone) {
	// === 先更新数据
	// 1、将CardModel的所有权从fromZone转移到toZone
	std::unique_ptr<CardModel> removedCard = fromZone->removeTopCard();
	toZone->appendCard(std::move(removedCard));
	// 2、更新牌组视图CardView的fromZone
	cardView->setZone(toZone);
	// === 保存回退数据
	UndoRecord record{ cardView, fromZone, toZone, cardView->getPosition()};
	_undoManager->push(record);
	// === 再执行移动等动画
	cardView->setZOrder(ZOrderConfig::cardZOrder(toZone->size() - 1));
	// 将单张牌移动到牌堆顶部（卡牌槽处）
	Singleton<CardController>::getInstance().moveCardTo(cardView, Vec2(toZone->getSlot().x, toZone->getSlot().y), 0.3f);
	// 牌堆中牌的移动调整（策略）

}

// 执行卡牌移动，当有卡牌移动的时候，不记录
void GameController::executeCardMoveNoRecord(CardView* cardView, CardZone* fromZone, CardZone* toZone, Vec2 pos) {
	// === 先更新数据
	// 1、将CardModel的所有权从fromZone转移到toZone
	std::unique_ptr<CardModel> removedCard = fromZone->removeTopCard();
	toZone->appendCard(std::move(removedCard));
	// 2、更新牌组视图CardView的fromZone
	cardView->setZone(toZone);
	// === 再执行移动等动画
	cardView->setZOrder(ZOrderConfig::cardZOrder(toZone->size() - 1));
	// 将单张牌移动到牌堆顶部（卡牌槽处）
	Singleton<CardController>::getInstance().moveCardTo(cardView, pos, 0.3f);
	//Singleton<CardController>::getInstance().moveCardTo(cardView, Vec2(toZone->getSlot().x, toZone->getSlot().y), 0.3f);
	// 牌堆中牌的移动调整（策略）

}

void GameController::onUndoClicked() {
	// 看回退栈是否为空
	if (_undoManager->isUndo()) {
		// 简单逻辑，将牌移动到卡牌槽位置即可
		auto record = _undoManager->pop();
		// 获取toZone堆中的顶牌视图，并移动(tip: 我这里直接认为toZone就是topZone区域，因为事实就是这样)
		executeCardMoveNoRecord(record.cardView, record.toZone, record.fromZone, record.pos);
	}
}