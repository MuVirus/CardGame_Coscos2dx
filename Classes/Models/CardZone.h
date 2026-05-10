#ifndef _CARD_ZONE_H_
#define _CARD_ZONE_H_

#include <vector>
#include "CardModel.h"

/**
 * @brief 卡牌槽
 * - 用与表示位置, 排列方向, 卡牌间隔
 */
struct CardSlot {
	float x;
	float y;
	float angle;
	float gap;
	CardSlot() = default;	// tip: 废弃
	CardSlot(float x, float y);
	CardSlot(float x, float y, float angle, float gap);
	// tip: 这个cosf / sinf 是否替换待商榷
	float calcX(int index) const {
		return x + index * gap * cosf(angle * M_PI / 180.0f);
	}
	float calcY(int index) const {
		return y + index * gap * sinf(angle * M_PI / 180.0f);
	}
};

/**
 * @brief 表示是那个牌区
 * - 就用于简单区分
 */
enum class ZoneType {
	Table = 1,		// 桌面牌 / 主牌
	Hand,			// 手牌	/ 备用牌
	Top,			// 顶牌	/ 底牌
};

/**
 * @brief 卡牌堆区, 用于将一堆卡归类
 */
class CardZone {
public:
	CardZone() = default;	// tip: 废弃
	CardZone(ZoneType type, const CardSlot& slot);
public:
	CardModel* getTopCard();
	void removeTopCard();
	void appendCard(const CardModel&);
	int size();
	bool isEmpty();
	void CardZone::setSlot(const CardSlot& slot);
	void setSlot(float x, float y, float angle, float gap);
	CardSlot& getSlot() { return cardSlot; }
	CardModel& getCardAt(int index) { return cards.at(index); }
private:
	ZoneType zoneType;
	std::vector<CardModel> cards;	// 最后一张牌就是顶部的牌
	CardSlot cardSlot;
};

#endif