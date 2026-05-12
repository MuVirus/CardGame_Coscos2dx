#include "CardController.h"
#include "GameController.h"

void CardController::onCardClicked(CardView* cardView, ZoneType fromzone) {
	if (_gameCtrl) {
		_gameCtrl->onCardClicked(cardView, fromzone);
	}
}

void CardController::moveCardTo(CardView* card, const Vec2& targetPos, float duration) {
	card->runAction(MoveTo::create(duration, targetPos));
}