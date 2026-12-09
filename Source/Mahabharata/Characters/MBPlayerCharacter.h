// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MBPlayerCharacter.generated.h"

class UCameraComponent;
class UMBVitalsComponent;
class UMBCombatComponent;
class USpringArmComponent;
struct FInputActionValue;

UENUM(BlueprintType)
enum class EMBGait : uint8
{
	Walk,
	Jog,
	Sprint
};

/** Ground speeds per gait, in cm/s. */
USTRUCT(BlueprintType)
struct FMBGaitSpeeds
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0.0"))
	float Walk = 180.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0.0"))
	float Jog = 420.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement", meta = (ClampMin = "0.0"))
	float Sprint = 640.0f;
};

/**
 * Third-person player character (Milestone A: locomotion and camera only).
 *
 * Camera: spring arm with collision probe (pulls in when blocked by geometry on the Camera channel),
 * positional lag, and an over-the-shoulder socket offset. The mesh is hidden from the owner when the
 * camera gets very close, to avoid seeing inside the model.
 *
 * Movement: character faces its movement direction (no strafing until target lock in Milestone C).
 * Gait: Jog by default, toggle Walk, hold Sprint. Stamina cost for sprint is added in Milestone B.
 */
UCLASS()
class MAHABHARATA_API AMBPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMBPlayerCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void PostInitializeComponents() override;
	virtual void Landed(const FHitResult& Hit) override;

	/** Normalized visual landing pulse, available to an animation Blueprint. */
	UFUNCTION(BlueprintPure, Category = "Mahabharata|Movement")
	float GetLandingCompression() const { return LandingCompression; }

	UFUNCTION(BlueprintPure, Category = "Mahabharata|Movement")
	EMBGait GetGait() const { return CurrentGait; }

	USpringArmComponent* GetCameraBoom() const { return CameraBoom; }
	UCameraComponent* GetFollowCamera() const { return FollowCamera; }

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UMBVitalsComponent> Vitals;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	TObjectPtr<UMBCombatComponent> Combat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Movement")
	FMBGaitSpeeds GaitSpeeds;

	/** Mouse look multiplier before the player's sensitivity setting is applied. */
	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = "0.01"))
	float BaseLookRate = 2.5f;

	/** Hide the mesh from the owning player when the camera is closer than this to the capsule centre (cm). */
	UPROPERTY(EditAnywhere, Category = "Camera", meta = (ClampMin = "0.0"))
	float HideMeshCameraDistance = 70.0f;

private:
	void HandleLightAttack();
	void HandleHeavyAttack();
	void HandleBlockStarted();
	void HandleBlockEnded();
	void HandleDodge();
	void HandleJump();
	void HandleMoveEnded();
	FVector GetRequestedMoveDirection() const;
	FVector2D CurrentMoveInput = FVector2D::ZeroVector;
	bool bDodgeRequested = false;
	void HandleMove(const FInputActionValue& Value);
	void HandleLook(const FInputActionValue& Value);
	void HandleSprintStarted();
	void HandleSprintCompleted();
	void HandleToggleWalk();

	/** Picks the gait from current inputs and applies its speed to the movement component. */
	void UpdateGait();

	/** Loads the placeholder mesh and anim class from UMBPlaceholderSettings if no mesh is assigned. */
	void ApplyPlaceholderVisualsIfNeeded();

	void UpdateMeshVisibilityForCamera();
	void UpdateLandingFeedback(float DeltaSeconds);

	float LandingImpact = 0.0f;
	float LandingElapsed = 0.0f;
	float LandingCompression = 0.0f;
	float AppliedLandingCameraDip = 0.0f;
	float LandingCameraDip = 4.0f;
	float LandingRecoverySeconds = 0.22f;

	EMBGait CurrentGait = EMBGait::Jog;
	bool bSprintHeld = false;
	bool bWalkToggled = false;
	bool bMeshHiddenForCamera = false;
};
