// U3Like Game - Player Controller
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "U3PlayerController.generated.h"

/**
 * Base Player Controller for U3Like
 */
UCLASS()
class U3LIKE_API AU3PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AU3PlayerController();

	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	// Player reference
	UPROPERTY(BlueprintReadWrite, Category = "Player")
	class APawn* ControlledCharacter;

	// Input handling
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnMoveForward(float Value);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnMoveRight(float Value);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnLookUp(float Value);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnTurnRight(float Value);

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnJumpPressed();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnFirePressed();

	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Input")
	void OnFireReleased();

	// Server RPC functions for reliable gameplay
	UFUNCTION(Server, Reliable, WithValidation)
	void ServerSpawnCharacter();

	UFUNCTION(Server, Reliable, WithValidation)
	void ServerUpdatePlayerState(const FString& NewNickname, int32 TeamID);

	// Camera management
	UPROPERTY(BlueprintReadWrite, Category = "Camera")
	float CameraSensitivity;

	// Utility functions
	UFUNCTION(BlueprintCallable, Category = "Utility")
	void SendChatMessage(const FString& Message);

	UFUNCTION(BlueprintCallable, Category = "Utility")
	void RequestRespawn();
};
