#pragma once

#include "CoreMinimal.h"
#include "string"
#include "vector"
#include "steam/steam_api.h"

enum ESteamStatTypes
{
	STAT_INT = 0,
	STAT_FLOAT = 1,
	STAT_AVGRATE = 2,
};

struct SteamStat
{
	int statID;
	ESteamStatTypes statType;
	std::string apiName;
	int intValue;
	float floatValue;
	float avrgNumerator;
	float avrgDenominator;

	SteamStat(int _ID, ESteamStatTypes _statType, std::string _apiName)
	{
		statID = _ID;
		statType = _statType;
		apiName = _apiName;
		intValue = 0;
		floatValue = 0.0f;
		avrgNumerator = 0.0f;
		avrgDenominator = 0.0f;
	}
};

struct SteamAchievement
{
	int achievementID;
	std::string apiName;
	std::string description;
	bool isAchieved;

	SteamAchievement(int _id, std::string _apiName)
	{
		achievementID = _id;
		apiName = _apiName;
		description = "";
		isAchieved = false;
	}
};

class SteamAchievements
{
	static SteamAchievements* instance;
	std::vector<SteamStat*> stats;
	std::vector<SteamAchievement*> achievements;
	int appID;
	int numAchievements;
	int numStats;
	bool isInitialized;
	bool callbackReady;

public:
	SteamAchievements();
	SteamAchievements(SteamAchievement& _other) = delete;
	~SteamAchievements();

public:
	static bool IsSteamActive();
	void SetAchievementData(std::vector<SteamStat*> _stats, std::vector<SteamAchievement*> _achievements, int _numAchievements, int _numStats);
	void operator=(const SteamAchievement&) = delete;
	static SteamAchievements* GetSingletonUniqueInstance();
	static void DeleteSingletonUniqueInstance();
	bool RequestStat();
	bool SetAchievement(std::string _ID);
	bool ResetAchievement(std::string _ID);
	void RunCallback();
	bool StoreStats();
	bool SetStats(std::string _ID, float _data);
	bool IndicateProgress(std::string _ID, float _progress, float _maxProgress);
	float GetStatProgress(std::string _ID);
	STEAM_CALLBACK(SteamAchievements, OnUserStatsReceived, UserStatsReceived_t,callbackUserStatsReceived);
	STEAM_CALLBACK(SteamAchievements, OnUserStatsStored, UserStatsStored_t,callbackUserStatsStored);
	STEAM_CALLBACK(SteamAchievements, OnAchievementStored,UserAchievementStored_t, callbackAchievementStored);
};
