#include "CardModel.h"

CardModel::CardModel(CardSuit suit, CardPoint point)
	: _suit(suit), _point(point)
{

}

bool CardModel::isAdjacentTo(const CardModel& other) {
	if (static_cast<int>(other._point) - static_cast<int>(_point) == 1
		|| static_cast<int>(other._point) - static_cast<int>(_point) == -1) {
		return true;
	}
	return false;
}

std::string getSuitStr(CardSuit suit) {
	switch (suit) {
	case CardSuit::HEART:	return "HEART";
	case CardSuit::DIAMOND:	return "DIAMOND";
	case CardSuit::CLUB:	return "CLUB";
	case CardSuit::SPADE:	return "SPADE";
	default:				return "";
	}
}