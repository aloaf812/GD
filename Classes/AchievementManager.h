#ifndef _ACHIEVEMENT_MANAGER_H_
#define _ACHIEVEMENT_MANAGER_H_

#include "cocos2d.h"

class AchievementManager : public cocos2d::CCNode {
public:
	inline AchievementManager();
    static AchievementManager* sharedState();
	bool init();
	void setup();
	void notifyAchievementWithID(char const* achID);
	void reportAchievementWithID(char const* achID, int percentage, bool param_3);
	bool isAchievementEarned(char const* achID);
	bool areAchievementsEarned(cocos2d::CCArray* achSet);
	int percentForAchievement(char const* achID);

	cocos2d::CCDictionary* m_allAchievements; // 0xe8
	// unk_0xec // 0xec
	CC_SYNTHESIZE(cocos2d::CCDictionary*, m_reportedAchievements, ReportedAchievements); // 0xf0
	bool m_dontNotifyAch; // 0xf4
};


#endif