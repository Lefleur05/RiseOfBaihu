#include "GPE/Nodes/UpdateAchievementNode.h"
#include "../../AchievementsManager.h"

/// <summary>
/// Called when triggered by another node, Will either unlock an achievement, change its progression by a value, or set its progression to a value
/// </summary>
void AUpdateAchievementNode::Trigger()
{
	//if (statisticID.IsEmpty())
	//{
	//	// Unlock
	//	UAchievementsManager::UnlockAchievement(achievementID);
	//}
	//else
	//{
	//	if (isAdditive)
	//	{
	//		// Additive
	//		float _currentProgress = UAchievementsManager::GetStat(statisticID);
	//		UAchievementsManager::SetAchievementProgress(statisticID, achievementID, _currentProgress + progress, maxProgress, showProgress);
	//	}
	//	else
	//	{
	//		// Set Progress
	//		UAchievementsManager::SetAchievementProgress(statisticID, achievementID, progress, maxProgress, showProgress);
	//	}
	//}
	Super::Trigger();
}
