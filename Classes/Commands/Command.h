#ifndef _COMMAND_H_
#define _COMMAND_H_

class Command {
public:
	virtual ~Command() = default;
	// Ö´ÐÐ
	virtual void execute() = 0;
	// ³·Ïú
	virtual void undo() = 0;
};

#endif