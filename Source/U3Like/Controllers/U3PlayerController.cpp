// U3Like Game - Player Controller Implementation
#include "U3PlayerController.h"
#include "InputActionValue.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/CharacterMovementComponent.h"

AU3PlayerController::AU3PlayerController()
	: ControlledCharacter(nullptr)
	, CameraSensitivity(1.0f)
{
	bShowMouseCursor = false;
	bEnableClickEvents = true;
	bEnableTouchEvents = true;
}

void AU3PlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	ControlledCharacter = GetPawn();
	
	if (!ControlledCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("No pawn possessed by player controller"));
	}
}

void AU3PlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	
	if (InputComponent)
	{
		// Movement inputs
		InputComponent->BindAxis(TEXT("MoveForward"), this, &AU3PlayerController::OnMoveForward);
		InputComponent->BindAxis(TEXT("MoveRight"), this, &AU3PlayerController::OnMoveRight);
		
		// Look inputs
		InputComponent->BindAxis(TEXT("LookUp"), this, &AU3PlayerController::OnLookUp);
		InputComponent->BindAxis(TEXT("TurnRight"), this, &AU3PlayerController::OnTurnRight);
		
		// Action inputs
		InputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AU3PlayerController::OnJumpPressed);
		InputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &AU3PlayerController::OnFirePressed);
		InputComponent->BindAction(TEXT("Fire"), IE_Released, this, &AU3PlayerController::OnFireReleased);
	}
}

void AU3PlayerController::ServerSpawnCharacter_Implementation()
{
	UE_LOG(LogTemp, Warning, TEXT("Server: Spawning character for player"));
}

bool AU3PlayerController::ServerSpawnCharacter_Validate()
{
	return true;
}

void AU3PlayerController::ServerUpdatePlayerState_Implementation(const FString& NewNickname, int32 TeamID)
{
	if (PlayerState)
	{
		UE_LOG(LogTemp, Warning, TEXT("Server: Updating player state - Nickname: %s, Team: %d"), *NewNickname, TeamID);
	}
}

bool AU3PlayerController::ServerUpdatePlayerState_Validate(const FString& NewNickname, int32 TeamID)
{
	return !NewNickname.IsEmpty() && TeamID >= 0;
}

void AU3PlayerController::SendChatMessage(const FString& Message)
{
	if (GetLocalRole() == ROLE_AutonomousProxy)
	{
		UE_LOG(LogTemp, Warning, TEXT("Chat Message: %s"), *Message);
	}
}

void AU3PlayerController::RequestRespawn()
{
	if (GetLocalRole() == ROLE_AutonomousProxy)
	{
		UE_LOG(LogTemp, Warning, TEXT("Respawn requested"));
	}
}
