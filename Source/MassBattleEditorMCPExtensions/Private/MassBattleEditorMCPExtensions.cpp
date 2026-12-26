// Copyright (c) 2026 Winyunq. All rights reserved.
#include "Modules/ModuleManager.h"
#include "MassBattleMCPBridge.h"
#include "BatchEffects/MassBattleNiagaraMCPApi.h"
#include "Dom/JsonObject.h"
#include "Serialization/JsonSerializer.h"

#include "Editor.h"
#include "EditorUtilitySubsystem.h"
#include "EditorUtilityWidgetBlueprint.h"
#include "Misc/MessageDialog.h"
#include "ToolMenus.h"
#include "MassBattleUnitSource.h"
#include "ISettingsModule.h"

#define LOCTEXT_NAMESPACE "FMassBattleEditorMCPExtensionsModule"

class FMassBattleEditorMCPExtensionsModule final : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};

namespace
{
	FString StringParam(const TSharedPtr<FJsonObject>& Params, const TCHAR* Name, const FString& DefaultValue = TEXT(""))
	{
		FString Value;
		if (Params.IsValid() && Params->TryGetStringField(Name, Value))
		{
			return Value;
		}
		return DefaultValue;
	}

	bool BoolParam(const TSharedPtr<FJsonObject>& Params, const TCHAR* Name, bool bDefaultValue = false)
	{
		bool bValue = bDefaultValue;
		if (Params.IsValid())
		{
			Params->TryGetBoolField(Name, bValue);
		}
		return bValue;
	}

	FString JsonParam(const TSharedPtr<FJsonObject>& Params, const TCHAR* Name, const FString& DefaultValue = TEXT("{}"))
	{
		if (!Params.IsValid())
		{
			return DefaultValue;
		}

		FString StringValue;
		if (Params->TryGetStringField(Name, StringValue))
		{
			return StringValue.IsEmpty() ? DefaultValue : StringValue;
		}

		const TSharedPtr<FJsonObject>* ObjectValue = nullptr;
		if (Params->TryGetObjectField(Name, ObjectValue) && ObjectValue && ObjectValue->IsValid())
		{
			FString Output;
			const TSharedRef<TJsonWriter<>> Writer = TJsonWriterFactory<>::Create(&Output);
			FJsonSerializer::Serialize(ObjectValue->ToSharedRef(), Writer);
			return Output;
		}

		return DefaultValue;
	}

	FString ExecuteNiagara(const FString& CommandType, const TSharedPtr<FJsonObject>& Params)
	{
		if (CommandType == TEXT("MCP_NiagaraGetApiStatus")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraGetApiStatus(); }
		if (CommandType == TEXT("MCP_NiagaraQuery")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraQuery(JsonParam(Params, TEXT("QueryJson"))); }
		if (CommandType == TEXT("MCP_NiagaraReadSummary")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraReadSummary(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("OptionsJson"))); }
		if (CommandType == TEXT("MCP_NiagaraReadModule")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraReadModule(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("SelectorJson"))); }
		if (CommandType == TEXT("MCP_NiagaraReadGraph")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraReadGraph(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("SelectorJson"))); }
		if (CommandType == TEXT("MCP_NiagaraCompareSystems")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraCompareSystems(StringParam(Params, TEXT("SourceSystemPath")), StringParam(Params, TEXT("TargetSystemPath")), JsonParam(Params, TEXT("OptionsJson"))); }
		if (CommandType == TEXT("MCP_NiagaraReadAll")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraReadAll(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("OptionsJson"))); }
		if (CommandType == TEXT("MCP_NiagaraExportText")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraExportText(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("OptionsJson"))); }
		if (CommandType == TEXT("MCP_NiagaraMergeWrite")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraMergeWrite(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("PatchJson")), BoolParam(Params, TEXT("bSaveAssets"))); }
		if (CommandType == TEXT("MCP_NiagaraSetModulePin")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraSetModulePin(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("SelectorJson")), StringParam(Params, TEXT("PinName")), StringParam(Params, TEXT("ValueText")), BoolParam(Params, TEXT("bSaveAssets"))); }
		if (CommandType == TEXT("MCP_NiagaraApplyGraphEdit")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraApplyGraphEdit(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("EditJson")), BoolParam(Params, TEXT("bSaveAssets"))); }
		if (CommandType == TEXT("MCP_NiagaraSetEmitterEnabled")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraSetEmitterEnabled(StringParam(Params, TEXT("SystemPath")), StringParam(Params, TEXT("EmitterName")), BoolParam(Params, TEXT("bEnabled")), BoolParam(Params, TEXT("bSaveAssets"))); }
		if (CommandType == TEXT("MCP_NiagaraDelete")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraDelete(StringParam(Params, TEXT("SystemPath")), JsonParam(Params, TEXT("DeleteJson")), BoolParam(Params, TEXT("bSaveAssets"))); }
		if (CommandType == TEXT("MCP_NiagaraAddSpriteRenderer")) { return UMassBattleNiagaraMCPApi::MCP_NiagaraAddSpriteRenderer(StringParam(Params, TEXT("SystemPath")), StringParam(Params, TEXT("EmitterName")), JsonParam(Params, TEXT("RendererJson")), BoolParam(Params, TEXT("bSaveAssets"))); }
		return TEXT(R"({"success":false,"code":"UnsupportedOperation","error":"Unknown Niagara command."})");
	}
}

static FDelegateHandle ActorToUnitMenuStartupHandle;

void FMassBattleEditorMCPExtensionsModule::StartupModule()
{
	UMassBattleMCPBridge::NiagaraCommand().BindStatic(&ExecuteNiagara);
	if (IsRunningCommandlet() || IsRunningGame())
	{
		return;
	}
	FModuleManager::LoadModuleChecked<ISettingsModule>("Settings").RegisterSettings(
		"Project", "Plugins", "MassBattleUnitSourceSettings", LOCTEXT("UnitSourceTitle", "MassBattle Unit Export"),
		LOCTEXT("UnitSourceHelp", "Source Actor export defaults and conversion options."),
		GetMutableDefault<UMassBattleUnitSourceActorSettings>());
	ActorToUnitMenuStartupHandle = UToolMenus::RegisterStartupCallback(FSimpleMulticastDelegate::FDelegate::CreateLambda([this]()
	{
		FToolMenuOwnerScoped Owner(this);
		UToolMenu* Menu = UToolMenus::Get()->ExtendMenu("LevelEditor.MainMenu.Tools");
		FToolMenuSection& Section = Menu->FindOrAddSection("MassBattleEditorMCP",
			LOCTEXT("MCPSection", "MassBattle Editor MCP"));
		Section.AddMenuEntry("MassBattleMCPActorToUnit",
			LOCTEXT("ActorToUnit", "Actor to Mass Unit"),
			LOCTEXT("ActorToUnitTooltip", "Open the Actor-to-unit editor UI migrated by Winyunq."),
			FSlateIcon(), FUIAction(FExecuteAction::CreateLambda([]()
			{
				UEditorUtilityWidgetBlueprint* Widget = LoadObject<UEditorUtilityWidgetBlueprint>(nullptr,
					TEXT("/MassBattleEditorMCP/ActorToMassBattleUnitEditor/MassBattleTools.MassBattleTools"));
				UEditorUtilitySubsystem* Subsystem = GEditor ? GEditor->GetEditorSubsystem<UEditorUtilitySubsystem>() : nullptr;
				if (!Widget || !Subsystem || !Subsystem->SpawnAndRegisterTab(Widget))
				{
					FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("OpenFailed",
						"Could not open the MassBattle Actor-to-unit editor. See the Output Log for asset or dependency errors."));
				}
			})));
		Section.AddMenuEntry("MassBattleMCPExportRules", LOCTEXT("ExportRules", "Unit Export Rules"),
			LOCTEXT("ExportRulesTooltip", "Shared source Actor export defaults."), FSlateIcon(),
			FUIAction(FExecuteAction::CreateLambda([]()
			{
				FModuleManager::LoadModuleChecked<ISettingsModule>("Settings").ShowViewer(
					"Project", "Plugins", "MassBattleUnitSourceSettings");
			})));
	}));
}

void FMassBattleEditorMCPExtensionsModule::ShutdownModule()
{
	UMassBattleMCPBridge::NiagaraCommand().Unbind();
	if (IsRunningCommandlet() || IsRunningGame()) return;
	if (ISettingsModule* Settings = FModuleManager::GetModulePtr<ISettingsModule>("Settings"))
	{
		Settings->UnregisterSettings("Project", "Plugins", "MassBattleUnitSourceSettings");
	}
	UToolMenus::UnRegisterStartupCallback(ActorToUnitMenuStartupHandle);
	UToolMenus::UnregisterOwner(this);
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FMassBattleEditorMCPExtensionsModule, MassBattleEditorMCPExtensions)
