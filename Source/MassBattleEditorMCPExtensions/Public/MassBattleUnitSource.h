// Copyright (c) 2026 Winyunq. All rights reserved.
#pragma once

#include "ActorToUnit/MassBattleUnitSourceActor.h"
#include "MassBattleUnitSource.generated.h"

class UArrowComponent;
class UStaticMeshComponent;

// Preserve the template's native component names. The editor owns export, preview and deletion.
UCLASS(Blueprintable)
class MASSBATTLEEDITORMCPEXTENSIONS_API AMassBattleUnitSource : public AMassBattleUnitSourceActor
{
	GENERATED_BODY()
public:
	AMassBattleUnitSource();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Geometry")
	TObjectPtr<UStaticMeshComponent> Body;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Geometry")
	TObjectPtr<UStaticMeshComponent> Turret;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Geometry")
	TObjectPtr<UStaticMeshComponent> Barrel;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Markers")
	TObjectPtr<UArrowComponent> TurretPivot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Markers")
	TObjectPtr<UArrowComponent> BarrelPivot;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Source Markers")
	TObjectPtr<UArrowComponent> Muzzle;
};
