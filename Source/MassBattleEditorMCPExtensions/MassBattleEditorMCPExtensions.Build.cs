using UnrealBuildTool;

public class MassBattleEditorMCPExtensions : ModuleRules
{
	public MassBattleEditorMCPExtensions(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicIncludePaths.AddRange(
			new string[] {
			}
		);

		PrivateIncludePaths.AddRange(
			new string[] {
			}
		);

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"DeveloperSettings",
				"MassCore",
				"MassEntity",
				"MassAPI",
				"MassBattle",
				"MassBattleEditor"
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"CoreUObject",
				"Engine",
				"InputCore",
				"Slate",
				"SlateCore",
				"UnrealEd",
				"EditorSubsystem",
				"Blutility",
				"UMG",
				"UMGEditor",
				"ToolMenus",
				"PropertyEditor",
				"Settings",
				"Niagara",
				"NiagaraEditor",
				"MassBattleEditorMCP",
				"AnimationBlueprintLibrary",
				"MaterialEditor",
				"AssetTools",
				"AssetRegistry",
				"MeshUtilities",
				"SkeletalMeshUtilitiesCommon",
				"MeshConversion",
				"MeshDescription",
				"SkeletalMeshDescription",
				"StaticMeshDescription",
				"Json",
				"JsonUtilities",
				"BlueprintGraph",
				"Sockets",
				"Networking"
			}
		);
	}
}
