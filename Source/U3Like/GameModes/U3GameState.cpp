// U3Like Game - Game State Implementation
#include "U3GameState.h"
#include "Net/UnrealNetwork.h"

AU3GameState::AU3GameState()
	: bIsMatchActive(false)
	, ElapsedTime(0.0f)
	, TimeRemaining(0.0f)
	, MatchDuration(300.0f) // 5 minutes default
	, ActivePlayerCount(0)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.0f;
	
	// Enable replication
	bReplicates = true;
	bNetLoadOnClient = true;
}

void AU3GameState::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetLocalRole() == ROLE_Authority)
	{
		TimeRemaining = MatchDuration;
	}
}

void AU3GameState::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	if (GetLocalRole() == ROLE_Authority && bIsMatchActive)
	{
		UpdateMatchTimer(DeltaSeconds);
	}
}

void AU3GameState::UpdateMatchTimer(float DeltaTime)
{
	if (!bIsMatchActive)
		return;

	ElapsedTime += DeltaTime;
	TimeRemaining -= DeltaTime;

	if (TimeRemaining <= 0.0f)
	{
		TimeRemaining = 0.0f;
		EndMatch();
	}
}

void AU3GameState::StartMatch()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		bIsMatchActive = true;
		ElapsedTime = 0.0f;
		TimeRemaining = MatchDuration;
		
		UE_LOG(LogTemp, Warning, TEXT("Match started on Game State"));
	}
}

void AU3GameState::EndMatch()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		bIsMatchActive = false;
		
		UE_LOG(LogTemp, Warning, TEXT("Match ended on Game State"));
	}
}

void AU3GameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AU3GameState, bIsMatchActive);
	DOREPLIFETIME(AU3GameState, ElapsedTime);
	DOREPLIFETIME(AU3GameState, TimeRemaining);
	DOREPLIFETIME(AU3GameState, ActivePlayerCount);
}
