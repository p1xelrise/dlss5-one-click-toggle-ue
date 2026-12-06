#include "Modules/ModuleManager.h"
#include "Framework/Commands/Commands.h"
#include "Framework/Commands/UICommandList.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "Styling/AppStyle.h"
#include "ToolMenus.h"
#include "LevelEditor.h"
#include "Containers/Ticker.h"
#include "DLSSToggleLibrary.h"
#include "DLSSToggleSettings.h"

#define LOCTEXT_NAMESPACE "DLSSToggleEditor"

class FDLSSToggleCommands : public TCommands<FDLSSToggleCommands>
{
public:
	FDLSSToggleCommands()
		: TCommands<FDLSSToggleCommands>(
			TEXT("DLSSToggle"),
			LOCTEXT("Context", "DLSS 5 Toggle"),
			TEXT("LevelEditor"),
			FAppStyle::GetAppStyleSetName())
	{
	}

	virtual void RegisterCommands() override
	{
		// Rebind in Editor Preferences > Keyboard Shortcuts > DLSS 5 Toggle.
		// Ctrl+Shift+F8 is unused by UE 5.8 and its plugins. Avoid Ctrl+Alt+<key> (taken by the level editor's
		// "Select Immediate Children" for D, and read as AltGr on many non-US layouts) and Alt+Shift (Windows'
		// input-language switch).
		UI_COMMAND(Toggle, "Toggle DLSS 5", "Turn DLSS 5 on or off", EUserInterfaceActionType::ToggleButton,
			FInputChord(EModifierKey::Control | EModifierKey::Shift, EKeys::F8));
	}

	TSharedPtr<FUICommandInfo> Toggle;
};

class FDLSSToggleEditorModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		FDLSSToggleCommands::Register();

		CommandList = MakeShared<FUICommandList>();
		CommandList->MapAction(
			FDLSSToggleCommands::Get().Toggle,
			FExecuteAction::CreateStatic(&FDLSSToggleEditorModule::OnToggle),
			FCanExecuteAction::CreateStatic(&UDLSSToggleLibrary::IsDLSSAvailable),
			FIsActionChecked::CreateStatic(&UDLSSToggleLibrary::IsDLSSEnabled));

		// Makes the hotkey work anywhere in the level editor.
		FLevelEditorModule& LevelEditor = FModuleManager::LoadModuleChecked<FLevelEditorModule>("LevelEditor");
		LevelEditor.GetGlobalLevelEditorActions()->Append(CommandList.ToSharedRef());

		UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateRaw(this, &FDLSSToggleEditorModule::RegisterMenus));

		// Restore last state one tick later, once every plugin has registered its cvars.
		FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda([](float)
		{
			const UDLSSToggleUserState* State = GetDefault<UDLSSToggleUserState>();
			if (GetDefault<UDLSSToggleSettings>()->bRestoreLastStateOnStartup && State->bHasLastState)
			{
				UDLSSToggleLibrary::SetDLSSEnabled(State->bLastEnabled);
			}
			return false;
		}), 0.0f);
	}

	virtual void ShutdownModule() override
	{
		if (UObjectInitialized())
		{
			UToolMenus::UnRegisterStartupCallback(this);
			UToolMenus::UnregisterOwner(this);
		}
		FDLSSToggleCommands::Unregister();
	}

private:
	void RegisterMenus()
	{
		FToolMenuOwnerScoped OwnerScoped(this);

		UToolMenu* ToolBar = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.User");
		FToolMenuSection& Section = ToolBar->FindOrAddSection("DLSSToggle");

		FToolMenuEntry Entry = FToolMenuEntry::InitToolBarButton(
			FDLSSToggleCommands::Get().Toggle,
			TAttribute<FText>::CreateStatic(&FDLSSToggleEditorModule::GetLabel),
			TAttribute<FText>::CreateStatic(&FDLSSToggleEditorModule::GetTooltip),
			TAttribute<FSlateIcon>::CreateStatic(&FDLSSToggleEditorModule::GetIcon));
		Entry.SetCommandList(CommandList);
		Section.AddEntry(Entry);
	}

	static void OnToggle()
	{
		const bool bOn = UDLSSToggleLibrary::ToggleDLSS();

		FNotificationInfo Info(FText::Format(LOCTEXT("Toast", "{0}: {1}"),
			FText::FromString(UDLSSToggleLibrary::GetActiveTargetDescription()),
			bOn ? LOCTEXT("On", "ON") : LOCTEXT("Off", "OFF")));
		Info.ExpireDuration = 2.0f;
		FSlateNotificationManager::Get().AddNotification(Info);
	}

	static FText GetLabel()
	{
		const FString Base = GetDefault<UDLSSToggleSettings>()->ButtonLabel;
		if (!UDLSSToggleLibrary::IsDLSSAvailable())
		{
			return FText::Format(LOCTEXT("LabelNA", "{0}: N/A"), FText::FromString(Base));
		}
		return FText::Format(LOCTEXT("Label", "{0}: {1}"), FText::FromString(Base),
			UDLSSToggleLibrary::IsDLSSEnabled() ? LOCTEXT("On", "ON") : LOCTEXT("Off", "OFF"));
	}

	static FText GetTooltip()
	{
		return FText::Format(LOCTEXT("Tooltip", "Click (or {0}) to toggle.\nControls: {1}"),
			FDLSSToggleCommands::Get().Toggle->GetInputText(),
			FText::FromString(UDLSSToggleLibrary::GetActiveTargetDescription()));
	}

	static FSlateIcon GetIcon()
	{
		return FSlateIcon(FAppStyle::GetAppStyleSetName(),
			UDLSSToggleLibrary::IsDLSSEnabled() ? "Icons.Visible" : "Icons.Hidden");
	}

	TSharedPtr<FUICommandList> CommandList;
};

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FDLSSToggleEditorModule, DLSSToggleEditor)
