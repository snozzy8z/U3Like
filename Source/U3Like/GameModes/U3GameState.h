// U3Like Game - Game State
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "U3GameState.generated.h"

/**
 * Base Game State for U3Like
 */
UCLASS()
class U3LIKE_API AU3GameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AU3GameState();

	virtual void BeginPlay() override;

	// Match state
	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Game")
	bool bIsMatchActive;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Game")
	float ElapsedTime;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Game")
	float TimeRemaining;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Game")
	float MatchDuration;

	// Player count
	UPROPERTY(BlueprintReadOnly, Replicated, Category = "Game")
	int32 ActivePlayerCount;

	// Server tick
	virtual void Tick(float DeltaSeconds) override;

	// Match timer
	UFUNCTION(BlueprintCallable, Category = "Game")
	void UpdateMatchTimer(float DeltaTime);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartMatch();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void EndMatch();

	// Get remaining time
	UFUNCTION(BlueprintPure, Category = "Game")
	float GetTimeRemaining() const { return TimeRemaining; }

	UFUNCTION(BlueprintPure, Category = "Game")
	float GetElapsedTime() const { return ElapsedTime; }
};
