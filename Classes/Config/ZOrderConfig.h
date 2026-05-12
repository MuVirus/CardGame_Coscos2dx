#ifndef _ZORDER_CONFIG_H_
#define _ZORDER_CONFIG_H_

class ZOrderConfig {
public:
	static const int BG_BASE = 0;
	static const int CARD_BASE = 10;
	static const int UI_BASE = 110;

	static int cardZOrder(int size) {
		return CARD_BASE + size;
	}
};

#endif