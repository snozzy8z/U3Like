// U3Like Game - Game Mode Implementation
#include "U3GameMode.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerStart.h"

AU3GameMode::AU3GameMode()
	: bIsMatchInProgress(false)
	, MatchDuration(0.0f)
	, MaxPlayers(4)
	, CurrentPlayerCount(0)
{
	// Use server ticking
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.0f;
}

void AU3GameMode::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentPlayerCount = GetNumPlayers();
}

void AU3GameMode::StartPlay()
{
	Super::StartPlay();
	
	bIsMatchInProgress = true;
	OnMatchStart();
	
	UE_LOG(LogTemp, Warning, TEXT("Match started! Current players: %d"), GetNumPlayers());
}

AActor* AU3GameMode::ChoosePlayerStart_Implementation(AController* Player)
{
	AActor* ChosenSpawn = Super::ChoosePlayerStart_Implementation(Player);
	
	if (!ChosenSpawn)
	{
		UE_LOG(LogTemp, Warning, TEXT("No player start found for player: %s"), *Player->GetName());
	}
	
	return ChosenSpawn;
}
