#include "AchievementsLayer.h"
USING_NS_CC;

AchievementsLayer* AchievementsLayer::create()
{
	AchievementsLayer* pRet = new AchievementsLayer();
	if (pRet && pRet->init("Achievements"))
	{
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}

void AchievementsLayer::customSetup()
{
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCMenu* menu = CCMenu::create();
	CCSprite* sprite = CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png");
	unk_0x1b0 = CCMenuItemSpriteExtra::create(sprite, nullptr, this, menu_selector(AchievementsLayer::onPrevPage));
}

void AchievementsLayer::onPrevPage(CCObject* sender)
{
	// loadPage(unk_0x1a8 - 1);
}