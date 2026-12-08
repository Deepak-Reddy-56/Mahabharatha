// Copyright (c) Mahabharata project founder. All rights reserved.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Characters/MBPlayerCharacter.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"

namespace
{
	// A repeatable real-time profiling route in the clear area around PlayerStart.
	class FMovementRoute final : public IAutomationLatentCommand
	{
	public:
		explicit FMovementRoute(FAutomationTestBase& InTest) : Test(InTest) {}

		virtual bool Update() override
		{
			UWorld* World = GEngine->GetCurrentPlayWorld();
			APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
			AMBPlayerCharacter* Pawn = PC ? Cast<AMBPlayerCharacter>(PC->GetPawn()) : nullptr;
			if (!Pawn || !World->GetMapName().EndsWith(TEXT("L_Dev_Movement")))
			{
				Test.AddError(TEXT("Launch the test on L_Dev_Movement with a possessed player."));
				return true;
			}

			const FVector Position = Pawn->GetActorLocation();
			if (Leg == INDEX_NONE)
			{
				Start = World->GetTimeSeconds();
				Previous = Position;
				PC->ConsoleCommand(TEXT("csvprofile start"));
			}
			const double Elapsed = World->GetTimeSeconds() - Start;
			Distance += FVector::Dist2D(Position, Previous);
			const bool bInAir = Pawn->GetCharacterMovement()->IsFalling();
			if (bInAir && !bWasInAir)
			{
				++Takeoffs;
				Takeoff = Previous;
				MaxRise = 0.0;
			}
			if (bInAir)
			{
				MaxRise = FMath::Max(MaxRise, Position.Z - Takeoff.Z);
			}
			if (!bInAir && bWasInAir)
			{
				Test.AddInfo(FString::Printf(TEXT("Jump %d from %s to %s, rise %.2f cm"),
					Takeoffs, *Takeoff.ToCompactString(), *Position.ToCompactString(), MaxRise));
				Test.TestTrue(TEXT("Flat-ground jump rises 50 to 70 cm"), MaxRise >= 50.0 && MaxRise <= 70.0);
			}
			Previous = Position;
			bWasInAir = bInAir;
			static const TCHAR* Keys[] = { TEXT("W"), TEXT("D"), TEXT("S"), TEXT("A") };
			const int32 NextLeg = FMath::FloorToInt(Elapsed / 2.0);
			if (NextLeg != Leg)
			{
				if (Leg != INDEX_NONE)
				{
					PC->ConsoleCommand(FString::Printf(TEXT("Input.-key %s"), Keys[Leg % 4]));
				}
				if (Elapsed >= 60.0)
				{
					PC->ConsoleCommand(TEXT("csvprofile stop"));
					Test.AddInfo(FString::Printf(TEXT("Route %.2f seconds, %.1f cm, %d takeoffs"),
						Elapsed, Distance, Takeoffs));
					Test.TestTrue(TEXT("At least 200 m travelled on the flat route"), Distance > 20000.0);
					Test.TestEqual(TEXT("One takeoff for each scheduled jump"), Takeoffs, 8);
					return true;
				}
				Leg = NextLeg;
				PC->ConsoleCommand(FString::Printf(TEXT("Input.+key %s"), Keys[Leg % 4]));
			}
			const bool bPressJump = Leg % 4 == 0 && FMath::Fmod(Elapsed, 2.0) < 0.15;
			if (bPressJump != bJumpHeld)
			{
				PC->ConsoleCommand(bPressJump ? TEXT("Input.+key SpaceBar") : TEXT("Input.-key SpaceBar"));
				bJumpHeld = bPressJump;
			}
			return false;
		}

	private:
		FAutomationTestBase& Test;
		FVector Previous = FVector::ZeroVector;
		FVector Takeoff = FVector::ZeroVector;
		double Start = 0.0;
		double Distance = 0.0;
		double MaxRise = 0.0;
		int32 Leg = INDEX_NONE;
		int32 Takeoffs = 0;
		bool bWasInAir = false;
		bool bJumpHeld = false;
	};
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMBMovementRouteTest, "Mahabharata.MilestoneA.Movement.CourtyardRoute",
	EAutomationTestFlags::ClientContext | EAutomationTestFlags::ProductFilter)

bool FMBMovementRouteTest::RunTest(const FString& Parameters)
{
	ADD_LATENT_AUTOMATION_COMMAND(FMovementRoute(*this));
	return true;
}
#endif
