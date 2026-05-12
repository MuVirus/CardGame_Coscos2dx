#ifndef _UNDO_MANAGER_H_
#define _UNDO_MANAGER_H_

#include <stack>
#include "Models/CardZone.h"
#include "Views/CardView.h"

/**
 * @brief 回退记录
 */
struct UndoRecord {
	CardView* cardView;
	CardZone* fromZone;
	CardZone* toZone;
	Vec2 pos;
};

/**
 * @brief 回退管理器(需要单例)
 */
class UndoManager {
public:
	UndoManager() = default;
	~UndoManager() = default;
	UndoManager(const UndoManager&) = delete;
	UndoManager& operator=(const UndoManager&) = delete;
	UndoManager(UndoManager&&) = default;
	UndoManager& operator=(UndoManager&&) = default;
public:
	void push(const UndoRecord& recode);
	UndoRecord pop();
	inline bool isUndo() const { return !_undoStack.empty(); }
private:
	std::stack<UndoRecord> _undoStack;
};

#endif