using UnrealBuildTool;

public class NextGenCrime : ModuleRules
{
	public NextGenCrime(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] {
			"Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput",
			"ChaosVehicles", "Niagara", "UMG", "Slate", "SlateCore",
			"GameplayTasks", "AIModule", "NavigationSystem", "PhysicsCore",
			"OnlineSubsystem", "OnlineSubsystemUtils"
		});
	}
}