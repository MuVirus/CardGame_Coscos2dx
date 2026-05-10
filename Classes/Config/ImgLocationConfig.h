#ifndef _IMG_LOCATION_CONFIG_H_
#define _IMG_LOCATION_CONFIG_H_

#include <string>

#include "Models/CardModel.h"

class ImgLocationConfig {
public:
	/**
	 * @brief 获取卡片背景图片路径
	 * @return 路径
	 */
	static std::string getCardGeneral() {
		return "res/card_general.png";
	}

	/**
	 * @brief 获取卡片花色图片路径
	 * @param suit 花色枚举值
	 * @return 为空为不存在
	 */
	static std::string getSuit(CardSuit suit) {
		switch (suit) {
		case CardSuit::HEART:	return "res/suits/heart.png";
		case CardSuit::DIAMOND:	return "res/suits/diamond.png";
		case CardSuit::CLUB:	return "res/suits/club.png";
		case CardSuit::SPADE:	return "res/suits/spade.png";
		default:				return "";
		}
	}

	/**
	 * @brief 获取卡牌点数小图片路径
	 * @param point 
	 * @param suit 
	 * @return 
	 */
	static std::string getSmallNum(CardPoint point, CardSuit suit) {
		std::string color = getSuitColor(suit);
		std::string pointStr = getPointStr(point);
		if (color.empty() || pointStr.empty()) {
			return "";
		}
		return "res/number/small_" + color + "_" + pointStr + ".png";
	}

	/**
	 * @brief 获取卡牌点数大图片路径
	 * @param point 
	 * @param suit 
	 * @return 
	 */
	static std::string getBigNum(CardPoint point, CardSuit suit) {
		std::string color = getSuitColor(suit);
		std::string pointStr = getPointStr(point);
		if (color.empty() || pointStr.empty()) {
			return "";
		}
		return "res/number/big_" + color + "_" + pointStr + ".png";
	}

private:
	/**
	 * @brief 获取花色的颜色
	 * @param suit 
	 * @return 
	 */
	static std::string getSuitColor(CardSuit suit) {
		switch (suit) {
		case CardSuit::HEART:
		case CardSuit::DIAMOND:
			return "red";
		case CardSuit::CLUB:
		case CardSuit::SPADE:
			return "black";
		default:
			return "";
		}
	}

	static std::string getPointStr(CardPoint point) {
		switch (point)
		{
		case CardPoint::ACE:	return "A";
		case CardPoint::TWO:	return "2";
		case CardPoint::THREE:	return "3";
		case CardPoint::FOUR:	return "4";
		case CardPoint::FIVE:	return "5";
		case CardPoint::SIX:	return "6";
		case CardPoint::SEVEN:	return "7";
		case CardPoint::EIGHT:	return "8";
		case CardPoint::NINE:	return "9";
		case CardPoint::TEN:	return "10";
		case CardPoint::JACK:	return "J";
		case CardPoint::QUEEN:	return "Q";
		case CardPoint::KING:	return "K";
		default:				return "";
		}
	}
};

#endif