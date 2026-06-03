#include "SteamAchievements.h"
#include "utility.h"

/*
* =======================================================================
* THIS IS STEAMWORKS API BASE CLASS, PLEASE DO NOT CHANGE ANYTHING THANKS
* HANDLER CLASS FOR UNREAL IS ACHIEVEMENTSMANAGER.CSS
* =======================================================================
*/

SteamAchievements* SteamAchievements::instance = nullptr;

/// <summary>
/// Constructor
/// </summary>
SteamAchievements::SteamAchievements():
appID(4126400),
isInitialized(false),
callbackReady(false),
callbackUserStatsReceived(this, &SteamAchievements::OnUserStatsReceived),
callbackUserStatsStored(this, &SteamAchievements::OnUserStatsStored),
callbackAchievementStored(this, &SteamAchievements::OnAchievementStored)
{
	bool _ret = SteamAPI_Init();
	SteamAPI_SetTryCatchCallbacks(true);
}

/// <summary>
/// Destructor
/// </summary>
SteamAchievements::~SteamAchievements()
{
	if (isInitialized && SteamAPI_IsSteamRunning())
		SteamAPI_Shutdown();
	for (SteamAchievement* _steamAchievement : achievements)
		delete _steamAchievement;
	for (SteamStat* _steamStat : stats)
		delete _steamStat;
}

/// <summary>
/// Returns if the steam API is currently running or not
/// </summary>
bool SteamAchievements::IsSteamActive()
{
	return SteamAPI_IsSteamRunning();
}

/// <summary>
/// Used to set achievement data and stat data
/// </summary>
void SteamAchievements::SetAchievementData(std::vector<SteamStat*> _stats, std::vector<SteamAchievement*> _achievements, int _numAchievements, int _numStats)
{
	achievements = _achievements;
	stats = _stats;
	numAchievements = _numAchievements;
	numStats = _numStats;
	callbackReady = true;
	if (IsSteamActive())
		RequestStat();
}

/// <summary>
/// Returns the steam achievements singleton
/// </summary>
SteamAchievements* SteamAchievements::GetSingletonUniqueInstance()
{
	if (!instance)
		instance = new SteamAchievements();

	return instance;
}

/// <summary>
/// Deletes the steam achievements singleton at the end of the game
/// </summary>
void SteamAchievements::DeleteSingletonUniqueInstance()
{
	if (instance)
	{
		delete instance;
		instance = nullptr;
	}
}

/// <summary>
/// Used to get current stats about the achievements from the steamworks API (for the achievements progress and unlocks)
/// </summary>
bool SteamAchievements::RequestStat()
{
	if (!SteamUserStats() || !SteamUser())
		return false;

	if (!SteamUser()->BLoggedOn())
		return false;

	return SteamUserStats()->RequestCurrentStats();
}

/// <summary>
/// Used to unlock a specified achievements with its ID
/// </summary>
bool SteamAchievements::SetAchievement(std::string _ID)
{
	if (isInitialized)
	{
		SteamUserStats()->SetAchievement(_ID.c_str());
		return SteamUserStats()->StoreStats();
	}

	return false;
}

/// <summary>
/// Used to lock a specified achievement again using its ID
/// </summary>
bool SteamAchievements::ResetAchievement(std::string _ID)
{
	if (isInitialized)
	{
		SteamUserStats()->ClearAchievement(_ID.c_str());
		return SteamUserStats()->StoreStats();
	}

	return false;
}

/// <summary>
/// Should be called in a tick, used for steamworks API to trigger and updates achievements unlocks, progress and notifications
/// </summary>
void SteamAchievements::RunCallback()
{
	if (isInitialized && SteamAPI_IsSteamRunning())
		SteamAPI_RunCallbacks();
}

/// <summary>
/// Used to save all statistics to steamworks API
/// </summary>
bool SteamAchievements::StoreStats()
{
	if (isInitialized)
	{
		for (int _i = 0; _i < numStats; _i++)
		{
			SteamStat* _statSteam = stats[_i];
			switch (_statSteam->statType)
			{
			case STAT_INT:
				SteamUserStats()->SetStat(_statSteam->apiName.c_str(), _statSteam->intValue);
				break;
			case STAT_FLOAT:
				SteamUserStats()->SetStat(_statSteam->apiName.c_str(), _statSteam->floatValue);
				break;
			case STAT_AVGRATE:
				SteamUserStats()->UpdateAvgRateStat(_statSteam->apiName.c_str(), _statSteam->avrgNumerator, _statSteam->avrgDenominator);
				SteamUserStats()->GetStat(_statSteam->apiName.c_str(), &_statSteam->floatValue);
				break;

			default:
				break;
			}
		}

		return SteamUserStats()->StoreStats();
	}

	return false;
}

/// <summary>
/// Used to update a statistic to steamworks API using its ID and DATA
/// </summary>
bool SteamAchievements::SetStats(std::string _ID, float _data)
{
	if (isInitialized)
	{
		SteamUserStats()->SetStat(_ID.c_str(), _data);
		for (int _i = 0; _i < numStats; _i++)
		{
			SteamStat* _statSteam = stats[_i];
			if (_statSteam->apiName == _ID)
			{
				switch (_statSteam->statType)
				{
				case STAT_INT:
					_statSteam->intValue = static_cast<int>(_data);
					break;
				case STAT_FLOAT:
				case STAT_AVGRATE:
					_statSteam->floatValue = _data;
					break;

				default:
					break;
				}
			}
			
		}
		return StoreStats();
	}

	return false;
}

/// <summary>
/// Used to show the current progress of a statistics using its ID, progress and max progress
/// </summary>
bool SteamAchievements::IndicateProgress(std::string _ID, float _progress, float _maxProgress)
{
	if (isInitialized)
	{
		SteamUserStats()->IndicateAchievementProgress(_ID.c_str(), (uint32)_progress, (uint32) _maxProgress);
		if (_progress >= _maxProgress)
			SetAchievement(_ID);
		return StoreStats();
	}

	return false;
}

/// <summary>
/// Used to get the current progress from steamworks api using a stat ID
/// </summary>
float SteamAchievements::GetStatProgress(std::string _ID)
{
	if (isInitialized)
	{
		for (int _i = 0; _i < numStats; _i++)
		{
			SteamStat* _statSteam = stats[_i];
			if (_statSteam->apiName == _ID)
			{
				switch (_statSteam->statType)
				{
					case STAT_INT:
						return static_cast<float>(_statSteam->intValue);
						break;
					case STAT_FLOAT:
					case STAT_AVGRATE:
						return _statSteam->floatValue;
						break;
					default:
						break;
				}
			}
		}
		return 0.0f;
	}
	return 0.0f;
}

/// <summary>
/// Callback called when the game received data about UserStats
/// </summary>
void SteamAchievements::OnUserStatsReceived(UserStatsReceived_t* _callback)
{
	if (!callbackReady) return;
	if (appID == _callback->m_nGameID)
	{
		if (_callback->m_eResult == k_EResultOK)
		{
			isInitialized = true;

			//for (int _i = 0; _i < numAchievements; _i++)
			//{
			//	SteamAchievement* _achievement = achievements[_i];
			//	SteamUserStats()->GetAchievement("" + _achievement.achievementID, &_achievement.isAchieved);
			//}

			for (int _i = 0; _i < numStats; _i++)
			{
				SteamStat* _statSteam = stats[_i];
				switch (_statSteam->statType)
				{
					case STAT_INT:
						SteamUserStats()->GetStat(_statSteam->apiName.c_str(), &_statSteam->intValue);
						break;
					case STAT_FLOAT:
					case STAT_AVGRATE:
						SteamUserStats()->GetStat(_statSteam->apiName.c_str(), &_statSteam->floatValue);
						break;
					default:
						break;
				}
			}
		}
	}
}

/// <summary>
/// Callback called when the game received data about the stats stored in steamworks API
/// </summary>
void SteamAchievements::OnUserStatsStored(UserStatsStored_t* _callback)
{
	if (!callbackReady) return;
	if (appID == _callback->m_nGameID)
	{
		if (_callback->m_eResult == k_EResultInvalidParam)
		{
			UserStatsStored_t _newCallback;
			_newCallback.m_eResult = k_EResultOK;
			_newCallback.m_nGameID = appID;
			OnUserStatsStored(&_newCallback);
		}
	}
}

/// <summary>
/// Callback called when the game received data about the achievements stored in steamworks API
/// </summary>
void SteamAchievements::OnAchievementStored(UserAchievementStored_t* _callback)
{
	/*if (!callbackReady) return;
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Yellow, TEXT("c"));
	if (appID == _callback->m_nGameID)
	{
		GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Green, TEXT("Stores achievements for steam "));
	}*/
}