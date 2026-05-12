#include "CardController.h"
#include "GameController.h"

const int ACTION_MOVE_TAG = 1000;

void CardController::onCardClicked(CardView* cardView, ZoneType fromzone) {
	if (_gameCtrl) {
		_gameCtrl->onCardClicked(cardView, fromzone);
	}
}

void CardController::moveCardTo(CardView* card, const Vec2& targetPos, float duration) {
	card->stopActionByTag(ACTION_MOVE_TAG);
	auto runAction = MoveTo::create(duration, targetPos);
	runAction->setTag(ACTION_MOVE_TAG);
	card->runAction(runAction);
}