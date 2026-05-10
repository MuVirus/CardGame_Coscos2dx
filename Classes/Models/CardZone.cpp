#include "CardZone.h"

CardSlot::CardSlot(float x, float y, float angle, float gap)
{
	this->x = x;
	this->y = y;
	this->angle = angle;
	this->gap = gap;
}

CardModel* CardZone::getTopCard() {
	if (!cards.empty()) {
		return &cards.back();
	}
	return nullptr;
}

void CardZone::removeTopCard() {
	if (!cards.empty()) {
		cards.pop_back();
	}
}

void CardZone::appendCard(const CardModel& other) {
	cards.emplace_back(other);
}

int CardZone::size() {
	return cards.size();
}

bool CardZone::isEmpty() {
	return cards.empty();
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