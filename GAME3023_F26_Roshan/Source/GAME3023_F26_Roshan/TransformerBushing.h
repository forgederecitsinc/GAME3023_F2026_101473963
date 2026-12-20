#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TransformerBushing.generated.h"

class UStaticMeshComponent;
class USceneComponent;
class UPointLightComponent;
class USoundBase;
class ALaserTarget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTransformerBushingStateChanged, class ATransformerBushing*, Bushing, bool, bIsLit);

UCLASS()
class GAME3023_F26_ROSHAN_API ATransformerBushing : public AActor
{
	GENERATED_BODY()

public:
	// Constructor: creates the bushing mesh and point light.
	ATransformerBushing();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (DisplayName = "Static Mesh Component"))
	TObjectPtr<UStaticMeshComponent> BushingMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (DisplayName = "Bushing Light"))
	TObjectPtr<UPointLightComponent> BushingLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Color")
	FLinearColor NeonLitColor = FLinearColor(0.00f, 0.95f, 1.00f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Color")
	FLinearColor NeonUnlitColor = FLinearColor(0.14f, 0.16f, 0.20f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	bool bOverrideMeshMaterials = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance", meta = (ClampMin = "0.0"))
	float LitEmissiveMultiplier = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance", meta = (ClampMin = "0.0"))
	float UnlitEmissiveMultiplier = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance", meta = (ClampMin = "0.0"))
	float LitLightIntensity = 8000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance", meta = (ClampMin = "0.0"))
	float LightAttenuationRadius = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	bool bEnableNeonIgnitionFlicker = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Appearance")
	bool bPreviewLitInEditor = false;

	UPROPERTY(BlueprintReadOnly, Category = "LiveWire|Gameplay")
	bool bIsLitUp = false;

	// Legacy flag kept for Blueprint compatibility; bushings now always turn off when power is lost.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Gameplay")
	bool bStayLitOnceActivated = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Gameplay")
	TObjectPtr<ALaserTarget> LinkedLaserTarget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Audio")
	TObjectPtr<USoundBase> LightUpSound;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LiveWire|Audio")
	TObjectPtr<USoundBase> PowerDownSound;

	// Delegate broadcast when the bushing turns on or off.
	UPROPERTY(BlueprintAssignable, Category = "LiveWire|Gameplay")
	FOnTransformerBushingStateChanged OnTransformerStateChanged;

	// Blueprint event called when the lit state changes.
	UFUNCTION(BlueprintNativeEvent, Category = "LiveWire|Gameplay")
	void OnLitStateChanged(bool bNewLit);

	// Turns the neon bushing on or off.
	UFUNCTION(BlueprintCallable, Category = "LiveWire|Gameplay")
	void SetLitUp(bool bLit);

	// Compatibility function that uses the same behavior as SetLitUp.
	UFUNCTION(BlueprintCallable, Category = "LiveWire|Gameplay")
	void SetLaserHit(bool bHit, AActor* SourceActor = nullptr);

	// Runs when a linked laser target changes its hit state.
	UFUNCTION()
	void OnTargetHitStateChanged(ALaserTarget* Target, bool bIsHit);

	// Returns the color currently used by the lit bushing.
	UFUNCTION(BlueprintPure, Category = "LiveWire|Color")
	FLinearColor GetActiveLitColor() const;

	// Updates the mesh, light, and emissive appearance.
	UFUNCTION(BlueprintCallable, Category = "LiveWire|Appearance")
	void UpdateAppearance();

protected:
	// Runs when the game starts or the bushing is spawned.
	virtual void BeginPlay() override;

	// Updates the bushing while it is placed or changed in the editor.
	virtual void OnConstruction(const FTransform& Transform) override;

#if WITH_EDITOR
	// Updates the bushing after an editor property is changed.
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
	// Plays a short flicker effect when the bushing turns on.
	void StartNeonIgnitionFlicker();

	// Changes the base and emissive color on the bushing mesh material.
	void SetMeshColors(const FLinearColor& BaseColor, const FLinearColor& EmissiveColor);

	// Changes the emissive color on the bushing mesh material.
	void SetMeshEmissive(const FLinearColor& Color);

	FTimerHandle FlickerTimerHandle;
};
