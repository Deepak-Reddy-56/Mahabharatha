// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Characters/MBPlayerCharacter.h"

#include "Animation/AnimInstance.h"
#include "Combat/MBVitalsComponent.h"
#include "Combat/MBCombatComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Core/MBGameUserSettings.h"
#include "Core/MBMovementSettings.h"
#include "Core/MBPlaceholderSettings.h"
#include "Core/MBPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputActionValue.h"
#include "Mahabharata.h"

AMBPlayerCharacter::AMBPlayerCharacter()
{
	// Tick drives camera proximity and a short visual landing response.
	PrimaryActorTick.bCanEverTick = true;

	Vitals = CreateDefaultSubobject<UMBVitalsComponent>(TEXT("Vitals"));
	Combat = CreateDefaultSubobject<UMBCombatComponent>(TEXT("Combat"));

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// The controller rotates the camera, not the body.
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->bOrientRotationToMovement = true;
	Movement->RotationRate = FRotator(0.0f, 600.0f, 0.0f);
	Movement->MaxWalkSpeed = GaitSpeeds.Jog;
	Movement->MinAnalogWalkSpeed = 20.0f;
	Movement->MaxAcceleration = 1600.0f;
	Movement->BrakingDecelerationWalking = 1800.0f;
	JumpMaxCount = 1;
	JumpMaxHoldTime = 0.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 350.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 40.0f, 55.0f);
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = true;
	CameraBoom->ProbeSize = 12.0f;
	CameraBoom->ProbeChannel = ECC_Camera;
	CameraBoom->bEnableCameraLag = true;
	CameraBoom->CameraLagSpeed = 12.0f;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Standard UE5 Mannequin alignment: feet at capsule bottom, facing +X.
	GetMesh()->SetRelativeLocationAndRotation(FVector(0.0f, 0.0f, -96.0f), FRotator(0.0f, -90.0f, 0.0f));
	// Combat contact uses evaluated hand bones even when the camera hides Manny.
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

void AMBPlayerCharacter::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	const UMBMovementSettings* Settings = GetDefault<UMBMovementSettings>();
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	Movement->JumpZVelocity = FMath::Max(0.0f, Settings->JumpZVelocity);
	Movement->GravityScale = FMath::Max(0.01f, Settings->GravityScale);
	Movement->AirControl = FMath::Clamp(Settings->AirControl, 0.0f, 1.0f);
	Movement->BrakingDecelerationFalling = FMath::Max(0.0f, Settings->BrakingDecelerationFalling);

	LandingCameraDip = FMath::Clamp(Settings->LandingCameraDip, 0.0f, 6.0f);
	LandingRecoverySeconds = FMath::Clamp(Settings->LandingRecoverySeconds, 0.1f, 0.5f);

	// Apply after Blueprint defaults are loaded so a BP subclass can tune GaitSpeeds.
	UpdateGait();
}

void AMBPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	ApplyPlaceholderVisualsIfNeeded();
}

void AMBPlayerCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// Resolve after Enhanced Input dispatches all actions, including same-frame WASD + Alt.
	if (bDodgeRequested)
	{
		bDodgeRequested = false;
		Combat->DodgeInDirection(GetRequestedMoveDirection());
	}
	UpdateLandingFeedback(DeltaSeconds);
	UpdateMeshVisibilityForCamera();
}

void AMBPlayerCharacter::Landed(const FHitResult& Hit)
{
	// Landed is called before CharacterMovement clears the falling velocity.
	LandingImpact = UMBMovementSettings::ImpactStrength(-GetVelocity().Z);
	LandingElapsed = 0.0f;
	LandingCompression = 0.0f;
	Super::Landed(Hit);
}

void AMBPlayerCharacter::UpdateLandingFeedback(float DeltaSeconds)
{
	if (LandingImpact <= 0.0f && AppliedLandingCameraDip == 0.0f)
	{
		return;
	}

	LandingElapsed = FMath::Min(LandingElapsed + DeltaSeconds, LandingRecoverySeconds);
	LandingCompression = LandingImpact * UMBMovementSettings::LandingPulse(LandingElapsed / LandingRecoverySeconds);
	const float NewDip = IsLocallyControlled() ? LandingCameraDip * LandingCompression : 0.0f;
	// Modify the spring-arm socket offset, not the camera transform, to preserve collision tracing.
	CameraBoom->SocketOffset.Z += AppliedLandingCameraDip - NewDip;
	AppliedLandingCameraDip = NewDip;
	if (LandingElapsed >= LandingRecoverySeconds)
	{
		LandingImpact = 0.0f;
		LandingCompression = 0.0f;
	}
}

void AMBPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	AMBPlayerController* PlayerController = Cast<AMBPlayerController>(GetController());
	if (!EnhancedInput || !PlayerController)
	{
		UE_LOG(LogMahabharata, Error,
			TEXT("%s: input not bound. Needs UEnhancedInputComponent (Config/DefaultInput.ini) and AMBPlayerController."),
			*GetName());
		return;
	}

	const FMBInputActions& Actions = PlayerController->GetInputActions();

	EnhancedInput->BindAction(Actions.Move, ETriggerEvent::Triggered, this, &ThisClass::HandleMove);
	EnhancedInput->BindAction(Actions.Move, ETriggerEvent::Completed, this, &ThisClass::HandleMoveEnded);
	EnhancedInput->BindAction(Actions.Move, ETriggerEvent::Canceled, this, &ThisClass::HandleMoveEnded);
	EnhancedInput->BindAction(Actions.Look, ETriggerEvent::Triggered, this, &ThisClass::HandleLook);
	EnhancedInput->BindAction(Actions.Jump, ETriggerEvent::Started, this, &ThisClass::HandleJump);
	EnhancedInput->BindAction(Actions.Jump, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	EnhancedInput->BindAction(Actions.Sprint, ETriggerEvent::Started, this, &ThisClass::HandleSprintStarted);
	EnhancedInput->BindAction(Actions.Sprint, ETriggerEvent::Completed, this, &ThisClass::HandleSprintCompleted);
	EnhancedInput->BindAction(Actions.Sprint, ETriggerEvent::Canceled, this, &ThisClass::HandleSprintCompleted);
	EnhancedInput->BindAction(Actions.ToggleWalk, ETriggerEvent::Started, this, &ThisClass::HandleToggleWalk);
	EnhancedInput->BindAction(Actions.LightAttack, ETriggerEvent::Started, this, &ThisClass::HandleLightAttack);
	EnhancedInput->BindAction(Actions.HeavyAttack, ETriggerEvent::Started, this, &ThisClass::HandleHeavyAttack);
	EnhancedInput->BindAction(Actions.Block, ETriggerEvent::Started, this, &ThisClass::HandleBlockStarted);
	EnhancedInput->BindAction(Actions.Block, ETriggerEvent::Completed, this, &ThisClass::HandleBlockEnded);
	EnhancedInput->BindAction(Actions.Block, ETriggerEvent::Canceled, this, &ThisClass::HandleBlockEnded);
	EnhancedInput->BindAction(Actions.Dodge, ETriggerEvent::Started, this, &ThisClass::HandleDodge);
}

void AMBPlayerCharacter::HandleLightAttack() { Combat->Attack(false); }
void AMBPlayerCharacter::HandleHeavyAttack() { Combat->Attack(true); }
void AMBPlayerCharacter::HandleBlockStarted() { Combat->SetBlocking(true); }
void AMBPlayerCharacter::HandleBlockEnded() { Combat->SetBlocking(false); }
void AMBPlayerCharacter::HandleDodge() { bDodgeRequested = true; }

void AMBPlayerCharacter::HandleJump()
{
	const EMBCombatState State = Combat->GetState();
	if (!Vitals->IsDead() && State != EMBCombatState::Blocking && State != EMBCombatState::Dodging)
		Jump();
}

void AMBPlayerCharacter::HandleMoveEnded()
{
	CurrentMoveInput = FVector2D::ZeroVector;
}

FVector AMBPlayerCharacter::GetRequestedMoveDirection() const
{
	if (!Controller) return FVector::ZeroVector;
	const FRotationMatrix YawMatrix(FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f));
	return (YawMatrix.GetUnitAxis(EAxis::X) * CurrentMoveInput.Y +
		YawMatrix.GetUnitAxis(EAxis::Y) * CurrentMoveInput.X).GetSafeNormal2D();
}

void AMBPlayerCharacter::HandleMove(const FInputActionValue& Value)
{
	// Cache live intent even when guard/roll suppresses locomotion.
	CurrentMoveInput = Value.Get<FVector2D>();
	const EMBCombatState State = Combat->GetState();
	if (!Controller || Vitals->IsDead() || State == EMBCombatState::Dodging || State == EMBCombatState::Blocking)
	{
		return;
	}

	const FVector2D Input = CurrentMoveInput;
	const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
	const FRotationMatrix YawMatrix(YawRotation);

	// The movement component clamps the summed input to length 1, so diagonals are not faster.
	AddMovementInput(YawMatrix.GetUnitAxis(EAxis::X), Input.Y);
	AddMovementInput(YawMatrix.GetUnitAxis(EAxis::Y), Input.X);
}

void AMBPlayerCharacter::HandleLook(const FInputActionValue& Value)
{
	const FVector2D Input = Value.Get<FVector2D>();

	float Sensitivity = BaseLookRate;
	bool bInvertY = false;
	if (const UMBGameUserSettings* Settings = UMBGameUserSettings::Get())
	{
		Sensitivity *= Settings->GetMouseSensitivity();
		bInvertY = Settings->GetInvertMouseY();
	}

	// Legacy input scales are disabled (Config/DefaultInput.ini), so positive pitch input looks up
	// and mouse-up arrives as positive Y.
	AddControllerYawInput(Input.X * Sensitivity);
	AddControllerPitchInput(Input.Y * Sensitivity * (bInvertY ? -1.0f : 1.0f));
}

void AMBPlayerCharacter::HandleSprintStarted()
{
	bSprintHeld = true;
	UpdateGait();
}

void AMBPlayerCharacter::HandleSprintCompleted()
{
	bSprintHeld = false;
	UpdateGait();
}

void AMBPlayerCharacter::HandleToggleWalk()
{
	bWalkToggled = !bWalkToggled;
	UpdateGait();
}

void AMBPlayerCharacter::UpdateGait()
{
	if (bSprintHeld)
	{
		CurrentGait = EMBGait::Sprint;
	}
	else
	{
		CurrentGait = bWalkToggled ? EMBGait::Walk : EMBGait::Jog;
	}

	float Speed = GaitSpeeds.Jog;
	switch (CurrentGait)
	{
	case EMBGait::Walk:   Speed = GaitSpeeds.Walk;   break;
	case EMBGait::Jog:    Speed = GaitSpeeds.Jog;    break;
	case EMBGait::Sprint: Speed = GaitSpeeds.Sprint; break;
	}

	GetCharacterMovement()->MaxWalkSpeed = Speed;
}

void AMBPlayerCharacter::ApplyPlaceholderVisualsIfNeeded()
{
	USkeletalMeshComponent* MeshComponent = GetMesh();
	if (MeshComponent->GetSkeletalMeshAsset())
	{
		return; // A Blueprint subclass or level instance already chose a mesh.
	}

	const UMBPlaceholderSettings* Placeholders = GetDefault<UMBPlaceholderSettings>();
	USkeletalMesh* PlaceholderMesh = Placeholders->PlayerMesh.LoadSynchronous();
	if (!PlaceholderMesh)
	{
		UE_LOG(LogMahabharata, Warning,
			TEXT("No player mesh. Add the Third Person content pack or set Project Settings > Game > Mahabharata Placeholders. Path tried: '%s'"),
			*Placeholders->PlayerMesh.ToString());
		return;
	}

	MeshComponent->SetSkeletalMeshAsset(PlaceholderMesh);

	if (UClass* AnimClass = Placeholders->PlayerAnimClass.LoadSynchronous())
	{
		MeshComponent->SetAnimInstanceClass(AnimClass);
	}
	else
	{
		UE_LOG(LogMahabharata, Warning, TEXT("Placeholder anim class not found at '%s'; character will T-pose."),
			*Placeholders->PlayerAnimClass.ToString());
	}
}

void AMBPlayerCharacter::UpdateMeshVisibilityForCamera()
{
	if (!IsLocallyControlled() || !FollowCamera)
	{
		return;
	}

	const float DistanceSq = FVector::DistSquared(FollowCamera->GetComponentLocation(), GetActorLocation());
	const bool bShouldHide = DistanceSq < FMath::Square(HideMeshCameraDistance);
	if (bShouldHide != bMeshHiddenForCamera)
	{
		bMeshHiddenForCamera = bShouldHide;
		GetMesh()->SetOwnerNoSee(bShouldHide);
	}
}
