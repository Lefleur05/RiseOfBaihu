#include "AchievementsManager.h"
#include "utility.h"
#include "SteamAchievements.h"

/// <summary>
/// Called in blueprints with a list of achievements and stats, to setup achievements to the steamworks api
/// </summary>
void UAchievementsManager::SetupAchievements(TArray<FAchievementConstruct> _achievements, TArray<FStatConstruct> _stats)
{
	int _achievementAmount = _achievements.Num();
	int _statAmount = _stats.Num();

	std::vector<SteamStat*> _statsTemp;
	_statsTemp.reserve(_statAmount);
	for (FStatConstruct _steamStat : _stats)
	{
		_statsTemp.push_back(new SteamStat(_steamStat.statID, _steamStat.isFloat ? ESteamStatTypes::STAT_FLOAT : ESteamStatTypes::STAT_INT, TCHAR_TO_UTF8(*_steamStat.apiName)));
	}

	std::vector<SteamAchievement*> _achievementsTemp;
	_achievementsTemp.reserve(_achievementAmount);
	for (FAchievementConstruct _steamAchievement : _achievements)
	{
		_achievementsTemp.push_back(new SteamAchievement(_steamAchievement.achievementID, TCHAR_TO_UTF8(*_steamAchievement.apiName)));
	}

	SteamAchievements::GetSingletonUniqueInstance()->SetAchievementData(_statsTemp, _achievementsTemp, _achievementAmount, _statAmount);
}

/// <summary>
/// Called at the start of the game in blueprints, to start the steam achievements class
/// </summary>
void UAchievementsManager::StartSteam()
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::GetSingletonUniqueInstance();
}

/// <summary>
/// Called at the end of the game in blueprints, to stop the steam achievements class
/// </summary>
void UAchievementsManager::StopSteam()
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::DeleteSingletonUniqueInstance();
}

/// <summary>
/// Called during the custom game instance tick to trigger steam achievements and progressions
/// </summary>
void UAchievementsManager::RunSteamCallbacks()
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::GetSingletonUniqueInstance()->RunCallback();
}

/// <summary>
/// Called to unlock an unlockable achievement using its ID in steamworks api
/// </summary>
void UAchievementsManager::UnlockAchievement(FString _achievementId)
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::GetSingletonUniqueInstance()->SetAchievement(TCHAR_TO_UTF8(*_achievementId));
}

/// <summary>
/// Called to lock an lockable achievement using its ID in steamworks api
/// </summary>
void UAchievementsManager::LockAchievement(FString _achievementId)
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::GetSingletonUniqueInstance()->ResetAchievement(TCHAR_TO_UTF8(*_achievementId));
}

/// <summary>
/// Called to update the progress to a progress achievement using the achievements and stat ID in steamworks api, the current and max progress values, and if steam should show progress as a notification
/// </summary>
void UAchievementsManager::SetAchievementProgress(FString _statID, FString _achievementId, float _currentProgress, float _maxProgress, bool _showProgress)
{
	if (!SteamAchievements::IsSteamActive()) return;
	SteamAchievements::GetSingletonUniqueInstance()->SetStats(TCHAR_TO_UTF8(*_statID), _currentProgress);
	if (_showProgress)
		SteamAchievements::GetSingletonUniqueInstance()->IndicateProgress(TCHAR_TO_UTF8(*_achievementId), _currentProgress, _maxProgress);
}

/// <summary>
/// Called to get the current progress of a stat using the stat id in steamworks api
/// </summary>
float UAchievementsManager::GetStat(FString _statId)
{
	if (!SteamAchievements::IsSteamActive()) return 0.0f;
	return SteamAchievements::GetSingletonUniqueInstance()->GetStatProgress(TCHAR_TO_UTF8(*_statId));
	return 0.0f;
}