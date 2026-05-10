#ifndef _GAME_MODEL_H_
#define _GAME_MODEL_H_

#include "CardModel.h"
#include "CardZone.h"

class GameModel {
public:
	GameModel() = default;

	void setHandZone(const CardZone& zone) { handZone =  zone ; }
	void setTopZone(const CardZone& zone) { topZone = zone; }
	void addTableZone(const CardZone& zone) { tableZones.push_back(zone); };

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