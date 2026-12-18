#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PowerGenerator.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USphereComponent;
class UPointLightComponent;
class UMaterialInstanceDynamic;
class USoundBase;
class ATransformerBushing;
class AGAME3023_F26_RoshanCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnGeneratorActivated, class APowerGenerator*, Generator);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGeneratorHoldProgressChanged, class APowerGenerator*, Generator, float, Progress);

// Win-condition generator: unlocked once all transformer bushings are lit, activated by holding interact.
UCLASS()
class GAME3023_F26_ROSHAN_API APowerGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Constructor: creates the generator mesh, status light, and interaction zone.
	APowerGenerator();

	// Runs every frame while the player is holding interact to advance activation progress.
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> GeneratorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> LowerCollarMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PrimaryCoilRingMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> CoilTowerMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> UpperInsulatorMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> TopTerminalMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> TopFinialMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> InteractionZone;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UPointLightComponent> StatusLight;

	// Seconds the player must hold the interact button to activate the generator.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Generator", meta = (ClampMin = "0.1"))
	float HoldDuration = 2.5f;

	// Maximum distance at which the player can start or maintain the hold interaction.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Generator", meta = (ClampMin = "50.0"))
	float InteractionRadius = 260.0f;

	// Optional explicit list of bushings to check; if empty, all ATransformerBushing actors in the level are checked.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Generator")
	TArray<TObjectPtr<ATransformerBushing>> RequiredBushings;

	// When true, releasing interact or walking away resets hold progress to 0.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Generator")
	bool bResetProgressOnRelease = true;

	// Optional sound played when the generator finishes activating and the player wins.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Audio")
	TObjectPtr<USoundBase> ActivationSound;

	// Optional sound played if the player tries to interact while bushings are still off.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Audio")
	TObjectPtr<USoundBase> LockedSound;

	// When true, applies the default Tesla coil colors (charcoal base, copper coils, silver dome, glowing tip).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	bool bApplyDefaultTeslaCoilColors = true;

	// Color used when bushings are not all lit yet.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	FLinearColor LockedColor = FLinearColor(0.85f, 0.12f, 0.08f);

	// Color used when all bushings are lit and the generator is ready to activate.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	FLinearColor ReadyColor = FLinearColor(0.00f, 0.95f, 1.00f);

	// Color used after the generator is activated.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	FLinearColor ActivatedColor = FLinearColor(0.10f, 1.00f, 0.35f);

	// Broadcast when the generator is fully activated (win condition reached).
	UPROPERTY(BlueprintAssignable, Category = "LiveWire|Generator")
	FOnGeneratorActivated OnGeneratorActivated;

	// Broadcast whenever hold progress changes (0.0 to 1.0).
	UPROPERTY(BlueprintAssignable, Category = "LiveWire|Generator")
	FOnGeneratorHoldProgressChanged OnHoldProgressChanged;

	// Returns true if all required transformer bushings are currently lit.
	UFUNCTION(BlueprintPure, Category = "LiveWire|Generator")
	bool AreAllBushingsActivated(int32& OutLitCount, int32& OutTotalCount) const;

	// Checks whether the player is within interaction range.
	UFUNCTION(BlueprintPure, Category = "LiveWire|Generator")
	bool CanPlayerInteract(const AActor* InPlayerActor) const;

	// Begins holding interact on the generator.
	UFUNCTION(BlueprintCallable, Category = "LiveWire|Generator")
	bool BeginHoldInteract(AGAME3023_F26_RoshanCharacter* Player);

	// Ends holding interact before completion.
	UFUNCTION(BlueprintCallable, Category = "LiveWire|Generator")
	void EndHoldInteract(AGAME3023_F26_RoshanCharacter* Player);

	// Returns true once the generator has been activated.
	UFUNCTION(BlueprintPure, Category = "LiveWire|Generator")
	bool IsActivated() const { return bIsActivated; }

	// Returns true while a player is actively holding interact on the generator.
	UFUNCTION(BlueprintPure, Category = "LiveWire|Generator")
	bool IsBeingHeld() const { return bIsPlayerHolding && !bIsActivated; }

	// Returns normalized hold progress in [0, 1].
	UFUNCTION(BlueprintPure, Category = "LiveWire|Generator")
	float GetHoldProgress() const;

	// Blueprint event called when the generator finishes activating.
	UFUNCTION(BlueprintNativeEvent, Category = "LiveWire|Generator")
	void OnActivated(AGAME3023_F26_RoshanCharacter* ActivatingPlayer);

protected:
	virtual void BeginPlay() override;
	virtual void OnConstruction(const FTransform& Transform) override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	UFUNCTION()
	void OnInteractionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnInteractionEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void OnBushingStateChanged(ATransformerBushing* Bushing, bool bIsLit);

private:
	// Collects the bushings to monitor (explicit list or all in world).
	void GatherMonitoredBushings(TArray<ATransformerBushing*>& OutBushings) const;

	// Completes activation and triggers the player's win state.
	void CompleteActivation(AGAME3023_F26_RoshanCharacter* Player);

	// Applies a base and emissive color to a mesh component via a dynamic material instance.
	void ApplyMeshColor(UStaticMeshComponent* MeshComp, const FLinearColor& BaseColor, const FLinearColor& EmissiveColor = FLinearColor::Black);

	// Updates the generator's light and emissive color based on locked/ready/activated state.
	void UpdateAppearance();

	bool bIsActivated = false;
	bool bIsPlayerHolding = false;
	float CurrentHoldTime = 0.0f;

	TWeakObjectPtr<AGAME3023_F26_RoshanCharacter> HoldingPlayer;
};
