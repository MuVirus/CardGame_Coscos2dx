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