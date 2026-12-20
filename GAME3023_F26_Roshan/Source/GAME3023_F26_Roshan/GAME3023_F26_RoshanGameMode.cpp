#include "GAME3023_F26_RoshanGameMode.h"
#include "EnemyBatteryThief.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/GameplayStatics.h"

AGAME3023_F26_RoshanGameMode::AGAME3023_F26_RoshanGameMode()
{
	static ConstructorHelpers::FClassFinder<AEnemyBatteryThief> ThiefBPClass(TEXT("/Game/_Blueprints/Enemy/BP_EnemyBatteryThief"));
	if (ThiefBPClass.Succeeded())
	{
		BatteryThiefClass = ThiefBPClass.Class;
	}
	else
	{
		BatteryThiefClass = AEnemyBatteryThief::StaticClass();
	}

	BatteryThiefSpawnLocations = {
		FVector(-878.0f, -3679.0f, 40.0f),
		FVector(1700.0f, 2900.0f, 40.0f),
		FVector(-1680.0f, 2900.0f, 40.0f)
	};
}

void AGAME3023_F26_RoshanGameMode::BeginPlay()
{
	Super::BeginPlay();

	TotalSpawnedBatteryThieves = 0;
	PendingReplacementSpawns = 0;

	if (bAutoSpawnBatteryThieves)
	{
		SpawnBatteryThieves();
	}
}

void AGAME3023_F26_RoshanGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearAllTimersForObject(this);
	}

	Super::EndPlay(EndPlayReason);
}

void AGAME3023_F26_RoshanGameMode::SpawnBatteryThieves()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	UClass* ClassToSpawn = BatteryThiefClass ? BatteryThiefClass.Get() : AEnemyBatteryThief::StaticClass();
	if (!ClassToSpawn)
	{
		return;
	}

	// Skip if thieves were already manually placed in the level.
	TArray<AActor*> ExistingThieves;
	UGameplayStatics::GetAllActorsOfClass(World, AEnemyBatteryThief::StaticClass(), ExistingThieves);
	if (ExistingThieves.Num() > 0)
	{
		return;
	}

	if (BatteryThiefSpawnLocations.IsValidIndex(0) && TotalSpawnedBatteryThieves < MaxTotalBatteryThieves)
	{
		SpawnBatteryThiefAtIndex(0); //spawns the first battery thief
	}

	if (BatteryThiefSpawnLocations.IsValidIndex(1) && (TotalSpawnedBatteryThieves + PendingReplacementSpawns) < MaxTotalBatteryThieves)
	{
		if (SecondThiefSpawnDelay > 0.0f)
		{
			++PendingReplacementSpawns; //reserves a slot
			FTimerDelegate SpawnDelegate = FTimerDelegate::CreateUObject(this, &AGAME3023_F26_RoshanGameMode::SpawnBatteryThiefAtIndex, 1);
			World->GetTimerManager().SetTimer(SecondThiefSpawnTimerHandle, SpawnDelegate, SecondThiefSpawnDelay, false); //fires once
		}
		else
		{
			SpawnBatteryThiefAtIndex(1);
		}
	}
}

void AGAME3023_F26_RoshanGameMode::SpawnBatteryThiefAtIndex(int32 SpawnIndex)
{
	if (PendingReplacementSpawns > 0)
	{
		--PendingReplacementSpawns; //reduce a spot from the slot
	}

	UWorld* World = GetWorld();
	if (!World || World->bIsTearingDown || TotalSpawnedBatteryThieves >= MaxTotalBatteryThieves)
	{
		return;
	}

	if (BatteryThiefSpawnLocations.Num() == 0)
	{
		return;
	}

	const int32 SafeIndex = SpawnIndex % BatteryThiefSpawnLocations.Num();
	UClass* ClassToSpawn = BatteryThiefClass ? BatteryThiefClass.Get() : AEnemyBatteryThief::StaticClass();
	if (!ClassToSpawn)
	{
		return;
	}

	const FTransform SpawnTransform(FRotator::ZeroRotator, BatteryThiefSpawnLocations[SafeIndex]);
	AEnemyBatteryThief* SpawnedThief = World->SpawnActorDeferred<AEnemyBatteryThief>(
		ClassToSpawn,
		SpawnTransform,
		this,
		nullptr,
		ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn
	);

	if (SpawnedThief)
	{
		// Keep each thief at its assigned mat location instead of re-randomizing in BeginPlay.
		SpawnedThief->bSnapToSpawnLocationOnStart = false;
		SpawnedThief->SpawnPoints.Reset();
		SpawnedThief->SpawnLocations.Reset();
		UGameplayStatics::FinishSpawningActor(SpawnedThief, SpawnTransform);

		++TotalSpawnedBatteryThieves;
		SpawnedThief->OnDestroyed.AddDynamic(this, &AGAME3023_F26_RoshanGameMode::OnBatteryThiefDestroyed); //when battery thief is dead
	}
}

void AGAME3023_F26_RoshanGameMode::OnBatteryThiefDestroyed(AActor* DestroyedActor)
{
	UWorld* World = GetWorld();
	if (!bAutoSpawnBatteryThieves || !World || World->bIsTearingDown)
	{
		return;
	}

	if ((TotalSpawnedBatteryThieves + PendingReplacementSpawns) >= MaxTotalBatteryThieves)
	{
		return;
	}

	ScheduleNextReplacementSpawn();
}

void AGAME3023_F26_RoshanGameMode::ScheduleNextReplacementSpawn()
{
	UWorld* World = GetWorld();
	if (!World || World->bIsTearingDown || BatteryThiefSpawnLocations.Num() == 0)
	{
		return;
	}

	const int32 NextIndex = (TotalSpawnedBatteryThieves + PendingReplacementSpawns) % BatteryThiefSpawnLocations.Num();
	++PendingReplacementSpawns;

	if (RespawnDelayAfterDeath > 0.0f)
	{
		FTimerHandle RespawnHandle;
		FTimerDelegate SpawnDelegate = FTimerDelegate::CreateUObject(this, &AGAME3023_F26_RoshanGameMode::SpawnBatteryThiefAtIndex, NextIndex);
		World->GetTimerManager().SetTimer(RespawnHandle, SpawnDelegate, RespawnDelayAfterDeath, false);
	}
	else
	{
		SpawnBatteryThiefAtIndex(NextIndex);
	}
}
