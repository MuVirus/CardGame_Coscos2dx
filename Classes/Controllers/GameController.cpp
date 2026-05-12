#include "GameController.h"
#include "CardController.h"
#include "Commands/MoveCardCommand.h"

void GameController::onCardClicked(CardView* cardView, ZoneType fromZone) {
	switch (fromZone) {
	case ZoneType::Hand:
		handleHandCardClick(cardView);
		break;
	case ZoneType::Table:
		handleTableCardClick(cardView);
		break;
	case ZoneType::Top:
		break;
	}
}

void GameController::handleHandCardClick(CardView* cardView) {
	// 查看牌堆里是否有牌
	if (_model && _model->getHandZone().isEmpty()) {
		CCLOG("The handZone is empty, unable to flip!");
		return;
	}
	// 不需要判断(手牌/备用牌)
	// 执行移动操作
	MoveCardCommand cmd(
		cardView,
		cardView->getPosition(),
		Vec2(_model->getTopZone().getSlot().x, _model->getTopZone().getSlot().y),
		&(_model->getHandZone()),
		&(_model->getTopZone())
	);
	cmd.execute();
	// 压入回退栈

}

void GameController::handleTableCardClick(CardView* cardView) {
	// 查看牌堆里是否有牌
	if (_model && _model->getTopZone().isEmpty()) {
		CCLOG("The talbeZone is empty, unable to flip!");
		return;
	}

	// 判断(桌面牌/主牌)与(底牌/顶牌)相差是不是1

	// 执行移动操作
	MoveCardCommand cmd(
		cardView,
		cardView->getPosition(),
		Vec2(_model->getTopZone().getSlot().x, _model->getTopZone().getSlot().y),
		cardView->getZone(),
		&(_model->getTopZone())
	);
	cmd.execute();
	// 压入回退栈

}

void GameController::executeCardMove(CardView* cardView) {

}

void GameController::onUndoClicked() {

}