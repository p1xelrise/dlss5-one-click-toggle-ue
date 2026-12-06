#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "DLSSToggleSettings.generated.h"

/** One console variable the toggle drives, with the value to use for "on" and for "off". */
USTRUCT(BlueprintType)
struct DLSSTOGGLE_API FDLSSToggleCVar
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DLSS Toggle")
	FString Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DLSS Toggle")
	FString OnValue = TEXT("1");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "DLSS Toggle")
	FString OffValue = TEXT("0");
};

/**
 * Project Settings > Plugins > DLSS 5 Toggle.
 *
 * The toggle sets every cvar in CVars that exists in the running engine.
 * If none of them exist (for example DLSS5ForUE5 is not installed), it uses FallbackCVars instead.
 */
UCLASS(config = Game, defaultconfig, meta = (DisplayName = "DLSS 5 Toggle"))
class DLSSTOGGLE_API UDLSSToggleSettings : public UDeveloperSettings
{
	GENERATED_BODY()

public:
	UDLSSToggleSettings();

	/** Primary cvars. Default: DLSS5ForUE5 Neural Rendering master switch. */
	UPROPERTY(config, EditAnywhere, Category = "CVars")
	TArray<FDLSSToggleCVar> CVars;

	/** Used only when none of the primary cvars exist. Default: NVIDIA's official DLSS plugin. */
	UPROPERTY(config, EditAnywhere, Category = "CVars")
	TArray<FDLSSToggleCVar> FallbackCVars;

	/** Label shown on the toolbar button. */
	UPROPERTY(config, EditAnywhere, Category = "Editor")
	FString ButtonLabel = TEXT("DLSS 5");

	/** Remember the last state (per user) and re-apply it when the editor starts. */
	UPROPERTY(config, EditAnywhere, Category = "Editor")
	bool bRestoreLastStateOnStartup = false;

	virtual FName GetCategoryName() const override { return TEXT("Plugins"); }
};

/** Per-user state; stored in Saved/Config, never committed. */
UCLASS(config = EditorPerProjectUserSettings)
class DLSSTOGGLE_API UDLSSToggleUserState : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(config)
	bool bLastEnabled = true;

	UPROPERTY(config)
	bool bHasLastState = false;
};
