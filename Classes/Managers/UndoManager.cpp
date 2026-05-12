#include "UndoManager.h"

void UndoManager::push(const UndoRecord& record) {
	_undoStack.push(record);
}

UndoRecord UndoManager::pop() {
	if (isUndo()) {
		UndoRecord record = _undoStack.top();
		_undoStack.pop();
		return record;
	}
	return UndoRecord{ nullptr, nullptr };
}