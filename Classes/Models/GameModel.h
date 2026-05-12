#ifndef _GAME_MODEL_H_
#define _GAME_MODEL_H_

#include "CardModel.h"
#include "CardZone.h"

class GameModel {
public:
	GameModel() = default;
	~GameModel() = default;
	GameModel(const GameModel&) = delete;
	GameModel& operator=(const GameModel&) = delete;
	GameModel(GameModel&&) = default;
	GameModel& operator=(GameModel&&) = default;

	void setHandZone(CardZone&& zone) { handZone = std::move(zone); }
	void setTopZone(CardZone&& zone) { topZone = std::move(zone); }
	void addTableZone(CardZone&& zone) { tableZones.push_back(std::move(zone)); };

	CardZone& getHandZone() { return handZone; }
	CardZone& getTopZone() { return topZone; }
	CardZone& getTableZone(int pos) { return tableZones.at(pos); }
	int getTableZoneCount() { return tableZones.size(); }
private:
	CardZone handZone;	// 手牌区(1组)
	CardZone topZone;	// 顶牌区(1组)
	std::vector<CardZone> tableZones;	// 桌面区(多组, 多个顶部牌)
};

#endif