#include "AppDelegate.h"
#include "RT_COCOS/CCMenuItemSpriteExtra.h"
#include "MenuLayer.h"
#include "GameLevelManager.h"
#include "LevelEditorLayer.h"
#include "GJSearchObject.h"
#include "LevelBrowserLayer.h"
#include "GameManager.h"

#include "CreatorLayer.h"
USING_NS_CC;

CreatorLayer::CreatorLayer()
{
    
}

CCScene* CreatorLayer::scene()
{
    // 'scene' is an autorelease object
    CCScene* scene = CCScene::create();
    
    AppDelegate* pApp = AppDelegate::get();
    pApp->setScenePointer(scene);
    
    // 'layer' is an autorelease object
    CreatorLayer* layer = CreatorLayer::create();
    
    // add layer as a child to scene
    scene->addChild(layer);
    
    // return the scene
    return scene;
}

void CreatorLayer::onBack(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, MenuLayer::scene());
	CCDirector::sharedDirector()->replaceScene(fade);
}

void CreatorLayer::onMyLevels(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::MyLevels));
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);
}

void CreatorLayer::onOnlineLevels(CCObject* sender)
{
	this->setKeypadEnabled(false);
    /*CCScene* scene = LevelSearchLayer::scene();
    CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);*/
}

void CreatorLayer::onLeaderboards(CCObject* sender)
{
	this->setKeypadEnabled(false);
	// GameLevelManager::sharedState()->getLastLeaderboard();
	/*CCScene* scene = LeaderboardsLayer::scene();
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);*/
}

void CreatorLayer::onFeaturedLevels(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::Featured));
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);
	GameManager::sharedState()->setLastScene(LastGameScene::SearchScene);
}

void CreatorLayer::onMapPacks(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::MapPacks));
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);
	GameManager::sharedState()->setLastScene(LastGameScene::SearchScene);
}

void CreatorLayer::onSavedLevels(CCObject* sender)
{
	this->setKeypadEnabled(false);
	CCScene* scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::SavedLevels));
	CCTransitionFade* fade = CCTransitionFade::create(0.5f, scene);
	CCDirector::sharedDirector()->replaceScene(fade);
}

bool CreatorLayer::init()
{
    if (!CCLayer::init())
        return false;

	this->setKeypadEnabled(true);
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
    
	CCSprite* bgSprite = CCSprite::create("GJ_gradientBG.png");
    bgSprite->setAnchorPoint(CCPoint(0.0f, 0.0f));
    this->addChild(bgSprite, -2);
    bgSprite->setScaleX((winSize.width + 10.0f) / bgSprite->getTextureRect().size.width);
    bgSprite->setScaleY((winSize.height + 10.0f) / bgSprite->getTextureRect().size.height);
    bgSprite->setPosition(CCPoint(-5.0f, -5.0f));
    bgSprite->setColor(ccc3(0, 102, 255));
    
    CCMenu* creatorMenu = CCMenu::create();
    this->addChild(creatorMenu);
    
    CCSprite* createBtn = CCSprite::createWithSpriteFrameName("GJ_createBtn_001.png");
	CCMenuItemSpriteExtra* createExtra = CCMenuItemSpriteExtra::create(createBtn, NULL, this, menu_selector(CreatorLayer::onMyLevels));
    creatorMenu->addChild(createExtra);
    
    CCSprite* savedBtn = CCSprite::createWithSpriteFrameName("GJ_savedBtn_001.png");
	CCMenuItemSpriteExtra* savedExtra = CCMenuItemSpriteExtra::create(savedBtn, NULL, this, menu_selector(CreatorLayer::onSavedLevels));
    creatorMenu->addChild(savedExtra);
    
    CCSprite* scoreBtn = CCSprite::createWithSpriteFrameName("GJ_highscoreBtn_001.png");
    CCMenuItemSpriteExtra* scoreExtra = CCMenuItemSpriteExtra::create(scoreBtn, NULL, this, menu_selector(CreatorLayer::onLeaderboards));
    creatorMenu->addChild(scoreExtra);
    
    CCSprite* featuredBtn = CCSprite::createWithSpriteFrameName("GJ_featuredBtn_001.png");
    CCMenuItemSpriteExtra* featuredExtra = CCMenuItemSpriteExtra::create(featuredBtn, NULL, this, menu_selector(CreatorLayer::onFeaturedLevels));
    creatorMenu->addChild(featuredExtra);
    
    CCSprite* mapPacksBtn = CCSprite::createWithSpriteFrameName("GJ_mapPacksBtn_001.png");
	CCMenuItemSpriteExtra* mapPacksExtra = CCMenuItemSpriteExtra::create(mapPacksBtn, NULL, this, menu_selector(CreatorLayer::onMapPacks));
    creatorMenu->addChild(mapPacksExtra);
    
    CCSprite* searchBtn = CCSprite::createWithSpriteFrameName("GJ_searchBtn_001.png");
    CCMenuItemSpriteExtra* searchExtra = CCMenuItemSpriteExtra::create(searchBtn, NULL, this, menu_selector(CreatorLayer::onOnlineLevels));
    creatorMenu->addChild(searchExtra);

	CCPoint bgPoint = ccp(winSize.width * 0.5f, winSize.height * 0.5f);
	CCPoint anchorPoint = creatorMenu->convertToNodeSpace(bgPoint);

	createExtra->setPosition(anchorPoint + CCPoint(-120.0f, 65.0f));
	savedExtra->setPosition(anchorPoint + CCPoint(0.0f, 65.0f));
	scoreExtra->setPosition(anchorPoint + CCPoint(120.0f, 65.0f));
	featuredExtra->setPosition(anchorPoint + CCPoint(-120.0f, -65.0f));
	mapPacksExtra->setPosition(anchorPoint + CCPoint(0.0f, -65.0f));
	searchExtra->setPosition(anchorPoint + CCPoint(120.0f, -65.0f));
    
    CCSprite* sideArtBL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtBL->setAnchorPoint(CCPoint(0.0f, 0.0f));
	sideArtBL->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	this->addChild(sideArtBL, 1);
    
    CCSprite* sideArtBR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtBR->setAnchorPoint(CCPoint(1.0f, 0.0f));
	sideArtBR->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenBottom() - 1.0f));
	sideArtBR->setFlipX(true);
	this->addChild(sideArtBR, 1);
    
    CCSprite* sideArtTL = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtTL->setAnchorPoint(CCPoint(0.0f, 1.0f));
	sideArtTL->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() - 1.0f, CCDirector::sharedDirector()->getScreenTop() + 1.0f));
	sideArtTL->setFlipY(true);
	this->addChild(sideArtTL, -1);
    
    CCSprite* sideArtTR = CCSprite::createWithSpriteFrameName("GJ_sideArt_001.png");
	sideArtTR->setAnchorPoint(CCPoint(1.0f, 1.0f));
	sideArtTR->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenRight() + 1.0f, CCDirector::sharedDirector()->getScreenTop() + 1.0f));
	sideArtTR->setFlipY(true);
	sideArtTR->setFlipX(true);
	this->addChild(sideArtTR, -1);
    
    CCSprite* backBtnSprite = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
    CCMenuItemSpriteExtra* backBtn = CCMenuItemSpriteExtra::create(backBtnSprite, NULL, this, menu_selector(CreatorLayer::onBack));
    backBtn->setSizeMult(2.0f);
    CCMenu* backMenu = CCMenu::create(backBtn, NULL);
    this->addChild(backMenu, 1);
	backMenu->setPosition(CCPoint(CCDirector::sharedDirector()->getScreenLeft() + 24.0f, CCDirector::sharedDirector()->getScreenTop() - 23.0f));
    
	GameManager::sharedState()->setLastLevelID(0);
    return true;
}

void CreatorLayer::keyBackClicked()
{
	onBack(nullptr);
}