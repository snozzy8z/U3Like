// U3Like Game - Game Instance Implementation
#include "U3GameInstance.h"
#include "Kismet/GameplayStatics.h"

UU3GameInstance::UU3GameInstance()
	: SessionName(TEXT("U3Like Session"))
	, MaxSessionPlayers(4)
	, bIsSessionActive(false)
	, ServerName(TEXT("U3Like Server"))
	, ServerPort(7777)
	, bIsServer(false)
	, bIsListenServer(false)
	, PlayerNickname(TEXT("Player"))
	, PlayerTeamID(0)
{
}

void UU3GameInstance::Init()
{
	Super::Init();

	UE_LOG(LogTemp, Warning, TEXT("U3GameInstance initialized - Version: %s"), *GetGameVersion());
}

void UU3GameInstance::Shutdown()
{
	Super::Shutdown();

	UE_LOG(LogTemp, Warning, TEXT("U3GameInstance shutdown"));
}

void UU3GameInstance::CreateSession(const FString& InSessionName, int32 InMaxPlayers, bool bIsLAN)
{
	SessionName = InSessionName;
	MaxSessionPlayers = InMaxPlayers;

	UE_LOG(LogTemp, Warning, TEXT("Creating session: %s (Max Players: %d, LAN: %s)"), 
		*SessionName, MaxSessionPlayers, bIsLAN ? TEXT("true") : TEXT("false"));

	bIsSessionActive = true;
	OnSessionCreated(true);
}

void UU3GameInstance::FindSessions()
{
	UE_LOG(LogTemp, Warning, TEXT("Searching for available sessions..."));
}

void UU3GameInstance::JoinSession(const FString& InSessionName)
{
	UE_LOG(LogTemp, Warning, TEXT("Joining session: %s"), *InSessionName);

	SessionName = InSessionName;
	bIsSessionActive = true;
	OnSessionJoined(true);
}

void UU3GameInstance::DestroySession()
{
	UE_LOG(LogTemp, Warning, TEXT("Destroying session: %s"), *SessionName);

	bIsSessionActive = false;
	OnSessionDestroyed();
}

void UU3GameInstance::TravelToMap(const FString& MapName, bool bAbsolute)
{
	UE_LOG(LogTemp, Warning, TEXT("Traveling to map: %s"), *MapName);

	if (bAbsolute)
	{
		GetWorld()->ServerTravel(MapName);
	}
	else
	{
		GetWorld()->ServerTravel(FString::Printf(TEXT("%s"), *MapName));
	}
}

void UU3GameInstance::LoadLevel(const FString& LevelName)
{
	UE_LOG(LogTemp, Warning, TEXT("Loading level: %s"), *LevelName);

	UGameplayStatics::OpenLevel(GetWorld(), *LevelName);
}

void UU3GameInstance::SetPlayerNickname(const FString& InNickname)
{
	PlayerNickname = InNickname;

	UE_LOG(LogTemp, Warning, TEXT("Player nickname set to: %s"), *PlayerNickname);
}
