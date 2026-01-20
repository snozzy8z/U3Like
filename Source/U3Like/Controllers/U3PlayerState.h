// U3Like Game - Player State
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "U3PlayerState.generated.h"

/**
 * Base Player State for U3Like
 */
UCLASS()
class U3LIKE_API AU3PlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	AU3PlayerState();

	// Player information
	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Player")
	FString PlayerNickname;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Player")
	int32 PlayerTeamID;

	// Game statistics
	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Stats")
	int32 KillCount;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Stats")
	int32 DeathCount;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Stats")
	int32 TotalScore;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Stats")
	float PlayTime;

	// Connection state
	UPROPERTY(BlueprintReadOnly, Replicated, Category = "Player")
	bool bIsConnected;

	virtual void BeginPlay() override;

	virtual void Tick(float DeltaTime) override;

	// Stat updates
	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddKill();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddDeath();

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void AddScore(int32 ScoreAmount);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void SetTeam(int32 TeamID);

	// Getters
	UFUNCTION(BlueprintPure, Category = "Stats")
	float GetKDRatio() const;

	UFUNCTION(BlueprintPure, Category = "Player")
	FString GetPlayerInfo() const;
};
