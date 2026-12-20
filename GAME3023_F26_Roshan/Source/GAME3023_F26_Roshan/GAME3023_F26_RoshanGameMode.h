#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GAME3023_F26_RoshanGameMode.generated.h"

class AEnemyBatteryThief;

// Main game mode for the LiveWire level.
UCLASS(abstract)
class AGAME3023_F26_RoshanGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AGAME3023_F26_RoshanGameMode();

	// When true, spawns a Battery Thief at each location in BatteryThiefSpawnLocations on BeginPlay.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn")
	bool bAutoSpawnBatteryThieves = true;

	// Blueprint or C++ class to spawn (defaults to BP_EnemyBatteryThief).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn")
	TSubclassOf<AEnemyBatteryThief> BatteryThiefClass;

	// Mat locations where Battery Thieves spawn automatically when the level starts.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn")
	TArray<FVector> BatteryThiefSpawnLocations;

	// Delay in seconds before spawning the second Battery Thief.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn", meta = (ClampMin = "0.0"))
	float SecondThiefSpawnDelay = 30.0f;

	// Delay in seconds before spawning a replacement after a Battery Thief dies.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn", meta = (ClampMin = "0.0"))
	float RespawnDelayAfterDeath = 30.0f;

	// Maximum total Battery Thieves spawned over the course of the level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Battery Thief Spawn", meta = (ClampMin = "1"))
	int32 MaxTotalBatteryThieves = 12;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	void SpawnBatteryThieves();
	void SpawnBatteryThiefAtIndex(int32 SpawnIndex);
	void ScheduleNextReplacementSpawn();

	UFUNCTION()
	void OnBatteryThiefDestroyed(AActor* DestroyedActor);

	FTimerHandle SecondThiefSpawnTimerHandle;
	int32 TotalSpawnedBatteryThieves = 0;
	int32 PendingReplacementSpawns = 0;
};
