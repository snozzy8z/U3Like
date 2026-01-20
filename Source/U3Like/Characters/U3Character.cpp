// U3Like Game - Character Implementation
#include "U3Character.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "Kismet/KismetMathLibrary.h"

AU3Character::AU3Character()
	: WalkSpeed(600.0f)
	, SprintSpeed(1200.0f)
	, bIsSprinting(false)
	, CurrentSpeed(0.0f)
	, CurrentDirection(FVector::ZeroVector)
	, CurrentVelocity(FVector::ZeroVector)
	, MaxHealth(100.0f)
	, CurrentHealth(100.0f)
	, bIsAlive(true)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickInterval = 0.0f;

	// Don't rotate character with camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->MaxWalkSpeedCrouched = 400.0f;

	// Create camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Enable replication
	bReplicates = true;
	bNetLoadOnClient = true;
	SetReplicateMovement(true);
}

void AU3Character::BeginPlay()
{
	Super::BeginPlay();

	if (GetLocalRole() == ROLE_Authority)
	{
		CurrentHealth = MaxHealth;
		bIsAlive = true;
	}

	UpdateSpeedAndDirection();
}

void AU3Character::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update speed and direction every frame
	UpdateSpeedAndDirection();
}

void AU3Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (PlayerInputComponent)
	{
		// Movement
		PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AU3Character::MoveForward);
		PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AU3Character::MoveRight);

		// Looking
		PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &APawn::AddControllerPitchInput);
		PlayerInputComponent->BindAxis(TEXT("TurnRight"), this, &APawn::AddControllerYawInput);

		// Actions
		PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &AU3Character::Jump);
		PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AU3Character::Sprint);
		PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AU3Character::StopSprinting);
	}
}

void AU3Character::MoveForward(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		AddMovementInput(Direction, Value);
	}
}

void AU3Character::MoveRight(float Value)
{
	if ((Controller != nullptr) && (Value != 0.0f))
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(Direction, Value);
	}
}

void AU3Character::Look(float Value)
{
	// Implementation for look input
	if (Controller)
	{
		AddControllerYawInput(Value);
	}
}

void AU3Character::Sprint()
{
	if (GetCharacterMovement())
	{
		bIsSprinting = true;
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void AU3Character::StopSprinting()
{
	if (GetCharacterMovement())
	{
		bIsSprinting = false;
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	}
}

void AU3Character::UpdateSpeedAndDirection()
{
	// Get current velocity
	CurrentVelocity = GetCharacterMovement()->Velocity;

	// Calculate speed (magnitude of velocity)
	CurrentSpeed = CurrentVelocity.Length();

	// Calculate direction (normalized velocity)
	if (CurrentSpeed > 0.1f)
	{
		CurrentDirection = CurrentVelocity.GetSafeNormal();
	}
	else
	{
		CurrentDirection = FVector::ZeroVector;
	}
}

void AU3Character::TakeDamage(float DamageAmount)
{
	if (GetLocalRole() == ROLE_Authority && bIsAlive)
	{
		CurrentHealth -= DamageAmount;

		if (CurrentHealth <= 0.0f)
		{
			CurrentHealth = 0.0f;
			Die();
		}

		UE_LOG(LogTemp, Warning, TEXT("Character took %f damage. Health: %f"), DamageAmount, CurrentHealth);
	}
}

void AU3Character::Heal(float HealAmount)
{
	if (GetLocalRole() == ROLE_Authority && bIsAlive)
	{
		CurrentHealth = FMath::Min(CurrentHealth + HealAmount, MaxHealth);

		UE_LOG(LogTemp, Warning, TEXT("Character healed %f. Health: %f"), HealAmount, CurrentHealth);
	}
}

void AU3Character::Die()
{
	if (GetLocalRole() == ROLE_Authority)
	{
		bIsAlive = false;
		GetCharacterMovement()->StopMovementImmediately();

		UE_LOG(LogTemp, Warning, TEXT("Character died"));
	}
}

float AU3Character::GetHealthPercent() const
{
	if (MaxHealth <= 0.0f)
	{
		return 0.0f;
	}

	return CurrentHealth / MaxHealth;
}

void AU3Character::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AU3Character, CurrentHealth);
	DOREPLIFETIME(AU3Character, bIsAlive);
}
