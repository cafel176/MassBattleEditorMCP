#if WITH_DEV_AUTOMATION_TESTS
#include "MassBattleMCPBridge.h"
#include "Misc/AutomationTest.h"
#include "Editor.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"
#include "MassBattleUnitSource.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FMassBattleNiagaraExtensionTest, "MassBattle.MCP.Project.NiagaraBridge",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FMassBattleNiagaraExtensionTest::RunTest(const FString&)
{
	UMassBattleMCPBridge* Bridge = GEditor->GetEditorSubsystem<UMassBattleMCPBridge>();
	if (!TestNotNull(TEXT("Editor bridge"), Bridge)) return false;
	auto Check = [&](const TCHAR* Command)
	{
		// Exercise the game-thread handlers even in sessions that opt out of the TCP listener.
		const FString Reply = Bridge->InternalExecuteCommand(Command, MakeShared<FJsonObject>());
		TSharedPtr<FJsonObject> Object;
		if (!TestTrue(Command, FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Reply), Object) && Object.IsValid())) return false;
		if (FString(Command) == TEXT("MCP_BatchFxGetApiStatus"))
		{
			bool bGraphEditing = false;
			TestTrue(TEXT("Niagara capability advertised"), Object->TryGetBoolField(TEXT("niagaraGraphEditing"), bGraphEditing) && bGraphEditing);
		}
		bool bOk = false;
		return TestTrue(Command, Object->TryGetBoolField(TEXT("success"), bOk) && bOk);
	};
	Check(TEXT("MCP_NiagaraGetApiStatus"));
	Check(TEXT("MCP_BatchFxGetApiStatus"));
	Check(TEXT("MCP_UnitGetApiStatus"));
	const auto* Source = GetDefault<AMassBattleUnitSource>();
	TestTrue(TEXT("Source actor template keeps all six native components"), Source->Body && Source->Turret
		&& Source->Barrel && Source->Muzzle && Source->TurretPivot && Source->BarrelPivot);
	return true;
}
#endif
