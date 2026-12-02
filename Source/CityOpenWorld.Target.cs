using UnrealBuildTool;

public class CityOpenWorldTarget : TargetRules
{
    public CityOpenWorldTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
        ExtraModuleNames.Add("CityOpenWorld");
    }
}
