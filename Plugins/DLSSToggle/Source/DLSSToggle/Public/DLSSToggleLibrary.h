#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DLSSToggleLibrary.generated.h"

struct FDLSSToggleCVar;

UCLASS()
class DLSSTOGGLE_API UDLSSToggleLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/** True when DLSS 5 (or the fallback) is currently on. */
	UFUNCTION(BlueprintPure, Category = "DLSS Toggle")
	static bool IsDLSSEnabled();

	/** Turn DLSS 5 (or the fallback) on or off. Returns false if none of the configured cvars exist. */
	UFUNCTION(BlueprintCallable, Category = "DLSS Toggle")
	static bool SetDLSSEnabled(bool bEnabled);

	/** Flip the current state. Returns the new state. */
	UFUNCTION(BlueprintCallable, Category = "DLSS Toggle")
	static bool ToggleDLSS();

	/** True if at least one configured cvar (primary or fallback) exists in this engine. */
	UFUNCTION(BlueprintPure, Category = "DLSS Toggle")
	static bool IsDLSSAvailable();

	/** Human-readable name of what is being toggled, e.g. "DLSS 5 (r.DLSS5.Enable)". */
	UFUNCTION(BlueprintPure, Category = "DLSS Toggle")
	static FString GetActiveTargetDescription();

private:
	static const TArray<FDLSSToggleCVar>* GetActiveCVars();
};
