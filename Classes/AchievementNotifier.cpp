#include "AchievementNotifier.h"
#include "GameSoundManager.h"
USING_NS_CC;

static int g_achCount = 0;

AchievementNotifier::AchievementNotifier()
{
	unk_0xe8 = nullptr;
	m_achArray = nullptr;
	m_currentAch = nullptr;
}

AchievementNotifier* AchievementNotifier::sharedState()
{
    static AchievementNotifier* pAchNotifier = NULL;
    if (!pAchNotifier)
    {
        pAchNotifier = new AchievementNotifier();
        pAchNotifier->init();
    }
    
    return pAchNotifier;
}

bool AchievementNotifier::init()
{
	m_achArray = CCArray::create();
	m_achArray->retain();
    return true;
}

void AchievementNotifier::notifyAchievement(char const* title, char const* description, char const* icon)
{
	AchievementBar* bar = AchievementBar::create(title, description, icon);
	m_achArray->addObject(bar);

	if (!m_currentAch)
		showNextAchievement();
}

void AchievementNotifier::showNextAchievement()
{
	int achCount = m_achArray->count();
	if (achCount == 0) {
		g_achCount = achCount;
		return;
	}

	GameSoundManager::sharedManager()->playEffect("achievement_01.ogg", (g_achCount * 0.05f) + 1.0f, 0.0f, 1.0f);
	++g_achCount;
	m_currentAch = (AchievementBar*)m_achArray->objectAtIndex(0);
	m_currentAch->retain();
	m_achArray->removeObjectAtIndex(0, true);

	if (unk_0xe8)
		m_currentAch->setTargetScene(nullptr);

	m_currentAch->show();
}

void AchievementNotifier::achievementDisplayFinished()
{
	m_currentAch->removeMeAndCleanup();

	if (m_currentAch) {
		m_currentAch->release();
	}

	m_currentAch = nullptr;
	showNextAchievement();
}

void AchievementNotifier::willSwitchToScene(cocos2d::CCScene* scene)
{
	unk_0xe8 = scene;

	if (unk_0xe8 && m_currentAch->getParent() != scene) {
		m_currentAch->retain();
		m_currentAch->removeFromParentAndCleanup(false);
		scene->addChild(m_currentAch, 105);
		m_currentAch->release();
	}
}