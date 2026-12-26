# Legacy editor module

This directory preserves the previous standalone implementation for migration comparisons.
The editor builds the [framework bridge](../../../MassBattleFrame/Source/MassBattleEditorMCP) and the [companion extension](../MassBattleEditorMCPExtensions).
Make changes in those modules. Adding a second `MassBattleEditorMCP.Build.cs` here causes duplicate UnrealBuildTool rules.
