#ifndef _GAME_CONTROLLER_H_
#define _GAME_CONTROLLER_H_

#include "Models/GameModel.h"
#include "Models/CardZone.h"
#include "Views/CardView.h"

class CardController;

class GameController {
public:
	void init(GameModel* model) { _model = model; }
	/**
	 * @brief …Ë÷√ø®≈∆øÿ÷∆∆˜
	 * @param cardCtrl 
	 */
	void setCardController(CardController* cardCtrl) { _cardCtrl = cardCtrl; }
	void onCardClicked(CardView* cardView, ZoneType fromZone);
	void onUndoClicked();
private:
	void handleHandCardClick(CardView* cardView);
	void handleTableCardClick(CardView* cardView);
	void executeCardMove(CardView* cardView);
private:
	GameModel* _model;
	CardController* _cardCtrl;
};

#endif