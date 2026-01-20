// U3Like Game - Player State Implementation
#include "U3PlayerState.h"
#include "Net/UnrealNetwork.h"

AU3PlayerState::AU3PlayerState()
	: PlayerNickname(TEXT("Unknown Player"))
	, PlayerTeamID(0)
	, KillCount(0)
	, DeathCount(0)
	, TotalScore(0)
	, PlayTime(0.0f)
	, bIsConnected(true)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.0f;
	
	bReplicates = true;
}

void AU3PlayerState::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetLocalRole() == ROLE_Authority)
	{
		bIsConnected = true;
	}
}

void AU3PlayerState::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (GetLocalRole() == ROLE_Authority && bIsConnected)
	{
		PlayTime += DeltaTime;
	}
}

void AU3PlayerState::AddKill()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		KillCount++;
		TotalScore += 100;
		
		UE_LOG(LogTemp, Warning, TEXT("Player %s got a kill! Total kills: %d"), *PlayerNickname, KillCount);
	}
}

void AU3PlayerState::AddDeath()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		DeathCount++;
		
		UE_LOG(LogTemp, Warning, TEXT("Player %s died! Total deaths: %d"), *PlayerNickname, DeathCount);
	}
}

void AU3PlayerState::AddScore(int32 ScoreAmount)
{
	if (GetLocalRole() == ROLE_Authority)
	{
		TotalScore += ScoreAmount;
		
		UE_LOG(LogTemp, Warning, TEXT("Player %s scored %d points! Total score: %d"), *PlayerNickname, ScoreAmount, TotalScore);
	}
}

void AU3PlayerState::SetTeam(int32 TeamID)
{
	if (GetLocalRole() == ROLE_Authority)
	{
		PlayerTeamID = TeamID;
		
		UE_LOG(LogTemp, Warning, TEXT("Player %s joined team %d"), *PlayerNickname, TeamID);
	}
}

float AU3PlayerState::GetKDRatio() const
{
	if (DeathCount == 0)
	{
		return (KillCount > 0) ? static_cast<float>(KillCount) : 0.0f;
	}
	
	return static_cast<float>(KillCount) / static_cast<float>(DeathCount);
}

FString AU3PlayerState::GetPlayerInfo() const
{
	return FString::Printf(TEXT("Player: %s | Team: %d | Kills: %d | Deaths: %d | K/D: %.2f | Score: %d | Time: %.0fs"),
		*PlayerNickname, PlayerTeamID, KillCount, DeathCount, GetKDRatio(), TotalScore, PlayTime);
}

void AU3PlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AU3PlayerState, PlayerNickname);
	DOREPLIFETIME(AU3PlayerState, PlayerTeamID);
	DOREPLIFETIME(AU3PlayerState, KillCount);
	DOREPLIFETIME(AU3PlayerState, DeathCount);
	DOREPLIFETIME(AU3PlayerState, TotalScore);
	DOREPLIFETIME(AU3PlayerState, PlayTime);
	DOREPLIFETIME(AU3PlayerState, bIsConnected);
}
