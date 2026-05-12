#ifndef  _CARD_MODEL_H_
#define  _CARD_MODEL_H_

#include <string>

/**
 * @brief 卡牌花色枚举类型
 */
enum class CardSuit {
	HEART,		// 红桃
	DIAMOND,	// 方块
	CLUB,		// 梅花
	SPADE,		// 黑桃
	NONE
};

std::string getSuitStr(CardSuit suit);
// 卡牌点数
enum class CardPoint {
	ACE = 1,
	TWO,
	THREE,
	FOUR,
	FIVE,
	SIX,
	SEVEN,
	EIGHT,
	NINE,
	TEN,
	JACK,
	QUEEN,
	KING
};

/**
 * @brief 卡牌模型
 * 
 * @成员方法 public
 * - isAdjacentTo 判断点数是否差1
 * 
 */
class CardModel {
public:
	CardModel(CardSuit suit, CardPoint point);
	bool isAdjacentTo(const CardModel& other);
public:
	CardSuit getSuit() const { return _suit; }
	CardPoint getPoint() const { return _point; }
private:
	CardSuit _suit;	// 花色
	CardPoint _point;	// 点数
};

#endif