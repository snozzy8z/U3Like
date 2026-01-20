// U3Like Game - Character
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Camera/CameraComponent.h"
#include "U3Character.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UCharacterMovementComponent;

/**
 * Base Character for U3Like
 */
UCLASS()
class U3LIKE_API AU3Character : public ACharacter
{
	GENERATED_BODY()

public:
	AU3Character();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// Camera boom
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* CameraBoom;

	// Follow camera
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* FollowCamera;

	// Movement properties
	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	float WalkSpeed;

	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	float SprintSpeed;

	UPROPERTY(BlueprintReadWrite, Category = "Movement")
	bool bIsSprinting;

	// Speed and Direction tracking
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float CurrentSpeed;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	FVector CurrentDirection;

	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	FVector CurrentVelocity;

	// Health system
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Health")
	float MaxHealth;

	UPROPERTY(BlueprintReadWrite, Replicated, Category = "Health")
	float CurrentHealth;

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	bool bIsAlive;

	// Input callback
	void MoveForward(float Value);
	void MoveRight(float Value);
	void Look(float Value);
	void Sprint();
	void StopSprinting();

	// Speed and direction update
	UFUNCTION(BlueprintCallable, Category = "Movement")
	void UpdateSpeedAndDirection();

	UFUNCTION(BlueprintPure, Category = "Movement")
	float GetCurrentSpeed() const { return CurrentSpeed; }

	UFUNCTION(BlueprintPure, Category = "Movement")
	FVector GetCurrentDirection() const { return CurrentDirection; }

	// Health management
	UFUNCTION(BlueprintCallable, Category = "Health")
	void TakeDamage(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Die();

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealthPercent() const;

	// Replication
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
