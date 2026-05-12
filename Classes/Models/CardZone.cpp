#include "CardZone.h"

CardSlot::CardSlot(float x, float y, float angle, float gap)
{
	this->x = x;
	this->y = y;
	this->angle = angle;
	this->gap = gap;
}

const CardModel* CardZone::getTopCard() const {
	if (!cards.empty()) {
		return cards.back().get();
	}
	return nullptr;
}

std::unique_ptr<CardModel> CardZone::removeTopCard() {
	if (!cards.empty()) {
		std::unique_ptr<CardModel> card = std::move(cards.back());
		cards.pop_back();
		return card;
	}
	return nullptr;
}

void CardZone::appendCard(std::unique_ptr<CardModel> other) {
	if (other) {
		cards.push_back(std::move(other));
	}
}

void CardZone::appendCard(CardSuit suit, CardPoint point) {
	cards.push_back(std::make_unique<CardModel>(suit, point));
}

void CardZone::setSlot(const CardSlot& slot) {
	cardSlot = slot;
}

void CardZone::setSlot(float x, float y, float angle, float gap)
{
	cardSlot.x = x;
	cardSlot.y = y;
	cardSlot.angle = angle;
	cardSlot.gap = gap;
}

std::string getZoneTypeStr(ZoneType fromZone) {
	switch (fromZone) {
	case ZoneType::Table:	return "Table";
	case ZoneType::Hand:	return "Hand";
	case ZoneType::Top:		return "Top";
	default: return "";
	}
}