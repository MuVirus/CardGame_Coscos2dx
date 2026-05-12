#ifndef _MOVE_CARD_COMMAND_H_
#define _MOVE_CARD_COMMAND_H_

#include <memory>
#include "Command.h"

#include "Views/CardView.h"
#include "Models/CardZone.h"

class MoveCardCommand : public Command {
public:
	MoveCardCommand(CardView* card,
		const Vec2& fromPos,
		const Vec2& toPos,
		CardZone* fromZone,
		CardZone* toZone);
	void execute() override;
	void undo() override;
private:
	CardView* _card;
	Vec2 _fromPos;
	Vec2 _toPos;
	CardZone* _fromZone;
	CardZone* _toZone;
};

#endif