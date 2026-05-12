#ifndef _CARD_ZONE_H_
#define _CARD_ZONE_H_

#include <vector>
#include <memory>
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

std::string getZoneTypeStr(ZoneType fromZone);

/**
 * @brief 卡牌堆区, 用于将一堆卡归类
 */
class CardZone {
public:
	CardZone() = default;	// tip: 废弃
	CardZone(ZoneType type, const CardSlot& slot);
	CardZone(const CardZone&) = delete;
	CardZone& operator=(const CardZone&) = delete;
	CardZone(CardZone&&) = default;
	CardZone& operator=(CardZone&&) = default;
public:
	/**
	 * @brief 获取卡牌堆顶部卡牌，只读
	 * @return CardModel裸指针
	 */
	const CardModel* getTopCard() const;
	/**
	 * @brief 移除卡牌堆顶部卡牌，并转移所有权
	 * @return
	 */
	std::unique_ptr<CardModel> removeTopCard();
	/**
	 * @brief 往卡牌堆添加卡牌
	 * @param card 
	 */
	void appendCard(std::unique_ptr<CardModel> card);
	void appendCard(CardSuit suit, CardPoint point);
	/**
	 * @brief 获取卡牌堆指定位置卡牌, 只读
	 * @param index 
	 * @return 
	 */
	const CardModel* getCardAt(int index) const { return cards.at(index).get(); }

	// 卡牌槽操作
	void setSlot(const CardSlot& slot);
	void setSlot(float x, float y, float angle, float gap);
	CardSlot& getSlot() { return cardSlot; }

	inline int size() const { return cards.size(); }
	inline bool isEmpty() const { return cards.empty(); }
	ZoneType type() const { return zoneType; }
private:
	ZoneType zoneType;
	std::vector <std::unique_ptr< CardModel >> cards;	// 最后一张牌就是顶部的牌
	CardSlot cardSlot;
};

#endif