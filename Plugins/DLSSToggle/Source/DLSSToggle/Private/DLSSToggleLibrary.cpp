#include "DLSSToggleLibrary.h"
#include "DLSSToggleSettings.h"
#include "HAL/IConsoleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogDLSSToggle, Log, All);

namespace DLSSToggle
{
	// The toolbar queries state every frame; cache lookups so we don't trip UE's FindConsoleObject perf warning.
	// Missing cvars are not cached, so a plugin that registers later is still picked up.
	static IConsoleVariable* Find(const FDLSSToggleCVar& Entry)
	{
		if (Entry.Name.IsEmpty())
		{
			return nullptr;
		}
		static TMap<FString, IConsoleVariable*> Cache;
		if (IConsoleVariable** Hit = Cache.Find(Entry.Name))
		{
			return *Hit;
		}
		IConsoleVariable* CVar = IConsoleManager::Get().FindConsoleVariable(*Entry.Name, /*bTrackFrequentCalls*/ false);
		if (CVar)
		{
			Cache.Add(Entry.Name, CVar);
		}
		return CVar;
	}

	static bool AnyExists(const TArray<FDLSSToggleCVar>& List)
	{
		for (const FDLSSToggleCVar& Entry : List)
		{
			if (Find(Entry))
			{
				return true;
			}
		}
		return false;
	}

	static bool ValuesMatch(const FString& Current, const FString& Expected)
	{
		if (Current.IsNumeric() && Expected.IsNumeric())
		{
			return FMath::IsNearlyEqual(FCString::Atof(*Current), FCString::Atof(*Expected));
		}
		return Current.Equals(Expected, ESearchCase::IgnoreCase);
	}
}

const TArray<FDLSSToggleCVar>* UDLSSToggleLibrary::GetActiveCVars()
{
	const UDLSSToggleSettings* Settings = GetDefault<UDLSSToggleSettings>();
	if (DLSSToggle::AnyExists(Settings->CVars))
	{
		return &Settings->CVars;
	}
	if (DLSSToggle::AnyExists(Settings->FallbackCVars))
	{
		return &Settings->FallbackCVars;
	}
	return nullptr;
}

bool UDLSSToggleLibrary::IsDLSSAvailable()
{
	return GetActiveCVars() != nullptr;
}

bool UDLSSToggleLibrary::IsDLSSEnabled()
{
	const TArray<FDLSSToggleCVar>* List = GetActiveCVars();
	if (!List)
	{
		return false;
	}

	// "On" means the first existing cvar holds its On value.
	for (const FDLSSToggleCVar& Entry : *List)
	{
		if (IConsoleVariable* CVar = DLSSToggle::Find(Entry))
		{
			return DLSSToggle::ValuesMatch(CVar->GetString(), Entry.OnValue);
		}
	}
	return false;
}

bool UDLSSToggleLibrary::SetDLSSEnabled(bool bEnabled)
{
	const TArray<FDLSSToggleCVar>* List = GetActiveCVars();
	if (!List)
	{
		UE_LOG(LogDLSSToggle, Warning,
			TEXT("None of the configured DLSS cvars exist. Is DLSS5ForUE5 or the NVIDIA DLSS plugin enabled? (Project Settings > Plugins > DLSS 5 Toggle)"));
		return false;
	}

	for (const FDLSSToggleCVar& Entry : *List)
	{
		if (IConsoleVariable* CVar = DLSSToggle::Find(Entry))
		{
			const FString& Value = bEnabled ? Entry.OnValue : Entry.OffValue;
			CVar->Set(*Value, ECVF_SetByConsole);
			UE_LOG(LogDLSSToggle, Log, TEXT("%s = %s"), *Entry.Name, *Value);
		}
		else
		{
			UE_LOG(LogDLSSToggle, Verbose, TEXT("Skipping missing cvar %s"), *Entry.Name);
		}
	}

	if (GIsEditor)
	{
		UDLSSToggleUserState* State = GetMutableDefault<UDLSSToggleUserState>();
		State->bLastEnabled = bEnabled;
		State->bHasLastState = true;
		State->SaveConfig();
	}
	return true;
}

bool UDLSSToggleLibrary::ToggleDLSS()
{
	const bool bNew = !IsDLSSEnabled();
	SetDLSSEnabled(bNew);
	return IsDLSSEnabled();
}

FString UDLSSToggleLibrary::GetActiveTargetDescription()
{
	const UDLSSToggleSettings* Settings = GetDefault<UDLSSToggleSettings>();
	const TArray<FDLSSToggleCVar>* List = GetActiveCVars();
	if (!List)
	{
		return TEXT("No DLSS plugin found");
	}

	TArray<FString> Names;
	for (const FDLSSToggleCVar& Entry : *List)
	{
		if (DLSSToggle::Find(Entry))
		{
			Names.Add(Entry.Name);
		}
	}
	const TCHAR* What = (List == &Settings->CVars) ? TEXT("DLSS 5") : TEXT("NVIDIA DLSS (fallback)");
	return FString::Printf(TEXT("%s (%s)"), What, *FString::Join(Names, TEXT(", ")));
}
