#include "MoveCardCommand.h"
#include "Controllers/CardController.h"
#include "Common/Singleton.h"

MoveCardCommand::MoveCardCommand(CardView* card,
	const Vec2& fromPos,
	const Vec2& toPos,
	CardZone* fromZone,
	CardZone* toZone)
	: _card(card), _fromPos(fromPos), _toPos(toPos), _fromZone(fromZone), _toZone(toZone) {

}

void MoveCardCommand::execute() {
	std::unique_ptr<CardModel> removeCard = this->_fromZone->removeTopCard();
	this->_toZone->appendCard(std::move(removeCard));

	Singleton<CardController>::getInstance().moveCardTo(_card, _toPos, 0.3f);
}

void MoveCardCommand::undo() {
	std::unique_ptr<CardModel> removeCard = this->_toZone->removeTopCard();
	this->_fromZone->appendCard(std::move(removeCard));

	Singleton<CardController>::getInstance().moveCardTo(_card, _fromPos, 0.3f);
}