// U3Like Game - Game Mode
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "U3GameMode.generated.h"

/**
 * Base Game Mode for U3Like
 */
UCLASS()
class U3LIKE_API AU3GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AU3GameMode();

	virtual void BeginPlay() override;

	// Called when the game starts
	virtual void StartPlay() override;

	// Player spawn logic
	virtual AActor* ChoosePlayerStart_Implementation(AController* Player) override;

	// Match state management
	UPROPERTY(BlueprintReadWrite, Category = "Game")
	bool bIsMatchInProgress;

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	float MatchDuration;

	// Game parameters
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 MaxPlayers;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 CurrentPlayerCount;

	// Event callbacks
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Game")
	void OnMatchStart();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Game")
	void OnMatchEnd();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Game")
	void OnPlayerJoined(APlayerController* NewPlayer);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Game")
	void OnPlayerLeft(APlayerController* LeftPlayer);
};
