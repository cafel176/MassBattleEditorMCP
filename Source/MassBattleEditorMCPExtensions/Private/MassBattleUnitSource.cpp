// Copyright (c) 2026 Winyunq. All rights reserved.
#include "MassBattleUnitSource.h"
#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"

AMassBattleUnitSource::AMassBattleUnitSource()
{
	PrimaryActorTick.bCanEverTick = false;
	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(RootComponent);
	TurretPivot = CreateDefaultSubobject<UArrowComponent>(TEXT("TurretPivot"));
	TurretPivot->SetupAttachment(RootComponent);
	TurretPivot->ComponentTags.Add(TEXT("MBST_TurretYaw"));
	TurretPivot->ArrowColor = FColor::Blue;
	Turret = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret"));
	Turret->SetupAttachment(TurretPivot);
	BarrelPivot = CreateDefaultSubobject<UArrowComponent>(TEXT("BarrelPivot"));
	BarrelPivot->SetupAttachment(TurretPivot);
	BarrelPivot->ComponentTags.Add(TEXT("MBST_BarrelPitch"));
	BarrelPivot->ArrowColor = FColor::Green;
	Barrel = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Barrel"));
	Barrel->SetupAttachment(BarrelPivot);
	Muzzle = CreateDefaultSubobject<UArrowComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(BarrelPivot);
	Muzzle->ComponentTags.Add(TEXT("MBST_Muzzle"));
	Muzzle->ArrowColor = FColor::Red;
}
