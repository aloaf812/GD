#ifndef __GeometryDash__CreatorLayer__
#define __GeometryDash__CreatorLayer__

#include "cocos2d.h"

class CreatorLayer : public cocos2d::CCLayer
{
public:
    CreatorLayer();
    static cocos2d::CCScene* scene();
	CREATE_FUNC(CreatorLayer);
    bool init();

    void onBack(cocos2d::CCObject* sender);
	void onOnlineLevels(cocos2d::CCObject* sender);
	void onMyLevels(cocos2d::CCObject* sender);
	void onMapPacks(cocos2d::CCObject* sender);
	void onSavedLevels(cocos2d::CCObject* sender);
	void onLeaderboards(cocos2d::CCObject* sender);
	void onFeaturedLevels(cocos2d::CCObject* sender);

	void keyBackClicked();
};

#endif /* defined(__GeometryDash__CreatorLayer__) */
