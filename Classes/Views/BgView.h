#ifndef _BG_VIEW_H_
#define _BG_VIEW_H_

#include "cocos2d.h"

USING_NS_CC;

class BgView : public Node {
public:
	CREATE_FUNC(BgView);
	virtual bool init() override;
private:
	bool setBg();
};

#endif