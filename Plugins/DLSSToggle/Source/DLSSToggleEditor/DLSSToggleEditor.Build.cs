using UnrealBuildTool;

public class DLSSToggleEditor : ModuleRules
{
	public DLSSToggleEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"Slate",
			"SlateCore",
			"ToolMenus",
			"UnrealEd",
			"LevelEditor",
			"DLSSToggle"
		});
	}
}
