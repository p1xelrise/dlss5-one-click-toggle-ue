#include "Modules/ModuleManager.h"
#include "HAL/IConsoleManager.h"
#include "DLSSToggleLibrary.h"

// Console commands work in the editor, in PIE and in packaged builds (`~` console).
static FAutoConsoleCommand GDLSSToggleCmd(
	TEXT("DLSSToggle.Toggle"),
	TEXT("Flip DLSS 5 on/off (falls back to NVIDIA DLSS if DLSS5ForUE5 is not present)."),
	FConsoleCommandDelegate::CreateLambda([]()
	{
		const bool bOn = UDLSSToggleLibrary::ToggleDLSS();
		UE_LOG(LogConsoleResponse, Display, TEXT("%s: %s"), *UDLSSToggleLibrary::GetActiveTargetDescription(), bOn ? TEXT("ON") : TEXT("OFF"));
	}));

static FAutoConsoleCommand GDLSSOnCmd(
	TEXT("DLSSToggle.On"),
	TEXT("Turn DLSS 5 on."),
	FConsoleCommandDelegate::CreateLambda([]() { UDLSSToggleLibrary::SetDLSSEnabled(true); }));

static FAutoConsoleCommand GDLSSOffCmd(
	TEXT("DLSSToggle.Off"),
	TEXT("Turn DLSS 5 off."),
	FConsoleCommandDelegate::CreateLambda([]() { UDLSSToggleLibrary::SetDLSSEnabled(false); }));

static FAutoConsoleCommand GDLSSStatusCmd(
	TEXT("DLSSToggle.Status"),
	TEXT("Print what the toggle controls and whether it is on."),
	FConsoleCommandDelegate::CreateLambda([]()
	{
		UE_LOG(LogConsoleResponse, Display, TEXT("%s: %s"), *UDLSSToggleLibrary::GetActiveTargetDescription(),
			UDLSSToggleLibrary::IsDLSSEnabled() ? TEXT("ON") : TEXT("OFF"));
	}));

IMPLEMENT_MODULE(FDefaultModuleImpl, DLSSToggle)
