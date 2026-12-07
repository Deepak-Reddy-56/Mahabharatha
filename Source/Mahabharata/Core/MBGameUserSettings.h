// Copyright (c) Mahabharata project founder. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "MBGameUserSettings.generated.h"

/**
 * Per-player settings saved to Saved/Config/<Platform>/GameUserSettings.ini.
 * Registered in Config/DefaultEngine.ini via GameUserSettingsClassName.
 * A settings menu (Milestone D) will call these setters, then SaveSettings().
 */
UCLASS()
class MAHABHARATA_API UMBGameUserSettings : public UGameUserSettings
{
	GENERATED_BODY()

public:
	static constexpr float MinMouseSensitivity = 0.1f;
	static constexpr float MaxMouseSensitivity = 5.0f;

	/** Returns the active settings object, or nullptr if the engine is using a different class. */
	static UMBGameUserSettings* Get();

	virtual void SetToDefaults() override;

	UFUNCTION(BlueprintPure, Category = "Mahabharata|Settings")
	float GetMouseSensitivity() const { return MouseSensitivity; }

	/** Clamped to [MinMouseSensitivity, MaxMouseSensitivity]. */
	UFUNCTION(BlueprintCallable, Category = "Mahabharata|Settings")
	void SetMouseSensitivity(float NewSensitivity);

	UFUNCTION(BlueprintPure, Category = "Mahabharata|Settings")
	bool GetInvertMouseY() const { return bInvertMouseY; }

	UFUNCTION(BlueprintCallable, Category = "Mahabharata|Settings")
	void SetInvertMouseY(bool bInvert) { bInvertMouseY = bInvert; }

protected:
	/** Multiplier on top of the character's base look rate. 1.0 = default. */
	UPROPERTY(Config)
	float MouseSensitivity = 1.0f;

	UPROPERTY(Config)
	bool bInvertMouseY = false;
};
