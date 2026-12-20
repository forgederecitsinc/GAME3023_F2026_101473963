#include "PowerGenerator.h"
#include "TransformerBushing.h"
#include "GAME3023_F26_RoshanCharacter.h"
#include "GAME3023_F26_Roshan.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "Components/PointLightComponent.h"
#include "Materials/MaterialInterface.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"

APowerGenerator::APowerGenerator()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereAsset(TEXT("/Engine/BasicShapes/Sphere.Sphere"));

	auto SetupPart = [&](UStaticMeshComponent* MeshComp, UStaticMesh* Asset, const FVector& RelLoc, const FVector& RelScale)
	{
		MeshComp->SetupAttachment(RootComponent);
		MeshComp->SetCollisionProfileName(TEXT("BlockAllDynamic"));
		if (Asset)
		{
			MeshComp->SetStaticMesh(Asset);
		}
		MeshComp->SetRelativeLocation(RelLoc);
		MeshComp->SetRelativeScale3D(RelScale);
	};

	// Wide base pedestal
	GeneratorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GeneratorMesh"));
	SetupPart(GeneratorMesh, CylinderAsset.Object, FVector(0.0f, 0.0f, 17.5f), FVector(1.8f, 1.8f, 0.35f));

	// Stepped lower collar
	LowerCollarMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LowerCollarMesh"));
	SetupPart(LowerCollarMesh, CylinderAsset.Object, FVector(0.0f, 0.0f, 47.5f), FVector(1.25f, 1.25f, 0.25f));

	// Primary coil ring around the lower tower
	PrimaryCoilRingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrimaryCoilRingMesh"));
	SetupPart(PrimaryCoilRingMesh, CylinderAsset.Object, FVector(0.0f, 0.0f, 75.0f), FVector(1.45f, 1.45f, 0.14f));

	// Tall secondary coil column
	CoilTowerMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CoilTowerMesh"));
	SetupPart(CoilTowerMesh, CylinderAsset.Object, FVector(0.0f, 0.0f, 155.0f), FVector(0.55f, 0.55f, 1.9f));

	// Upper neck insulator ring
	UpperInsulatorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("UpperInsulatorMesh"));
	SetupPart(UpperInsulatorMesh, CylinderAsset.Object, FVector(0.0f, 0.0f, 250.0f), FVector(0.75f, 0.75f, 0.16f));

	// Top toroid / discharge dome
	TopTerminalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TopTerminalMesh"));
	SetupPart(TopTerminalMesh, SphereAsset.Object, FVector(0.0f, 0.0f, 278.0f), FVector(1.65f, 1.65f, 0.55f));

	// Small top discharge finial
	TopFinialMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TopFinialMesh"));
	SetupPart(TopFinialMesh, SphereAsset.Object, FVector(0.0f, 0.0f, 310.0f), FVector(0.28f, 0.28f, 0.28f));

	InteractionZone = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionZone"));
	InteractionZone->SetupAttachment(RootComponent);
	InteractionZone->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));
	InteractionZone->SetSphereRadius(InteractionRadius);
	InteractionZone->SetCollisionProfileName(TEXT("Trigger"));

	StatusLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("StatusLight"));
	StatusLight->SetupAttachment(RootComponent);
	StatusLight->SetRelativeLocation(FVector(0.0f, 0.0f, 345.0f));
	StatusLight->SetIntensity(4000.0f);
	StatusLight->SetAttenuationRadius(700.0f);
	StatusLight->SetCastShadows(false);
}

void APowerGenerator::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (InteractionZone)
	{
		InteractionZone->SetSphereRadius(InteractionRadius);
	}

	UpdateAppearance();
}

#if WITH_EDITOR
void APowerGenerator::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (InteractionZone)
	{
		InteractionZone->SetSphereRadius(InteractionRadius);
	}

	UpdateAppearance();
}
#endif

void APowerGenerator::BeginPlay()
{
	Super::BeginPlay();

	if (InteractionZone)
	{
		InteractionZone->SetSphereRadius(InteractionRadius);
		InteractionZone->OnComponentBeginOverlap.AddDynamic(this, &APowerGenerator::OnInteractionBeginOverlap);
		InteractionZone->OnComponentEndOverlap.AddDynamic(this, &APowerGenerator::OnInteractionEndOverlap);
	}

	TArray<ATransformerBushing*> Bushings;
	GatherMonitoredBushings(Bushings);
	for (ATransformerBushing* Bushing : Bushings)
	{
		if (Bushing)
		{
			Bushing->OnTransformerStateChanged.RemoveDynamic(this, &APowerGenerator::OnBushingStateChanged);
			Bushing->OnTransformerStateChanged.AddDynamic(this, &APowerGenerator::OnBushingStateChanged);
		}
	}

	UpdateAppearance();
}

void APowerGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bIsActivated || !bIsPlayerHolding)
	{
		return;
	}

	AGAME3023_F26_RoshanCharacter* Player = HoldingPlayer.Get();
	int32 LitCount = 0;
	int32 TotalCount = 0;
	if (!Player || Player->IsDead() || !CanPlayerInteract(Player) || !AreAllBushingsActivated(LitCount, TotalCount))
	{
		EndHoldInteract(Player);
		return;
	}

	CurrentHoldTime += DeltaTime;
	const float Progress = GetHoldProgress();
	OnHoldProgressChanged.Broadcast(this, Progress);

	if (CurrentHoldTime >= HoldDuration)
	{
		CompleteActivation(Player);
	}
}

void APowerGenerator::GatherMonitoredBushings(TArray<ATransformerBushing*>& OutBushings) const
{
	OutBushings.Reset();

	//add required bushings to the list
	if (RequiredBushings.Num() > 0)
	{
		for (ATransformerBushing* Bushing : RequiredBushings)
		{
			if (IsValid(Bushing))
			{
				OutBushings.AddUnique(Bushing); //add unique bushings to the list
			}
		}
		return; //now that we know which bushings to monitor, you dont need to check for all bushings in the level
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	//checks for all bushings in the level and adds them to the list
	for (TActorIterator<ATransformerBushing> It(World); It; ++It)
	{
		if (IsValid(*It))
		{
			OutBushings.Add(*It);
		}
	}
}

bool APowerGenerator::AreAllBushingsActivated(int32& OutLitCount, int32& OutTotalCount) const
{
	OutLitCount = 0;
	OutTotalCount = 0;

	TArray<ATransformerBushing*> Bushings;
	GatherMonitoredBushings(Bushings);

	OutTotalCount = Bushings.Num();
	if (OutTotalCount == 0) //if there are no bushings in level
	{
		return false;
	}

	for (const ATransformerBushing* Bushing : Bushings)
	{
		if (Bushing && Bushing->bIsLitUp)
		{
			++OutLitCount; //count how many bushings are lit up
		}
	}

	return OutLitCount == OutTotalCount; //if all of them are lit
}

//the generator checks for every bushings in the level
// maxbushing = 4;
// for (const ATransformerBushing* Bushing : Bushings)
// 	{
// 		if (Bushing && Bushing->bIsLitUp)
// 		{
// 			++OutLitCount;
// 		}
// 	}

bool APowerGenerator::CanPlayerInteract(const AActor* InPlayerActor) const
{
	if (!InPlayerActor)
	{
		return false;
	}

	const float MaxRange = InteractionRadius + 80.0f;
	return FVector::DistSquared(GetActorLocation(), InPlayerActor->GetActorLocation()) <= FMath::Square(MaxRange);
}

bool APowerGenerator::BeginHoldInteract(AGAME3023_F26_RoshanCharacter* Player)
{
	if (bIsActivated || !Player || Player->IsDead() || !CanPlayerInteract(Player))
	{
		return false;
	}

	int32 LitCount = 0;
	int32 TotalCount = 0;
	if (!AreAllBushingsActivated(LitCount, TotalCount))
	{
		if (LockedSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, LockedSound, GetActorLocation());
		}

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1,
				2.5f,
				FColor::Orange,
				FString::Printf(TEXT("Generator locked! Activate all transformer bushings first (%d/%d)."), LitCount, TotalCount)
			);
		}
		return false;
	}

	bIsPlayerHolding = true;
	HoldingPlayer = Player;
	OnHoldProgressChanged.Broadcast(this, GetHoldProgress());
	return true;
}

void APowerGenerator::EndHoldInteract(AGAME3023_F26_RoshanCharacter* Player)
{
	if (!bIsPlayerHolding)
	{
		return;
	}

	if (Player && HoldingPlayer.IsValid() && HoldingPlayer.Get() != Player)
	{
		return;
	}

	bIsPlayerHolding = false;
	HoldingPlayer.Reset();

	if (bResetProgressOnRelease && !bIsActivated)
	{
		CurrentHoldTime = 0.0f;
	}

	OnHoldProgressChanged.Broadcast(this, GetHoldProgress());
}

float APowerGenerator::GetHoldProgress() const
{
	if (bIsActivated)
	{
		return 1.0f;
	}
	if (HoldDuration <= 0.0f)
	{
		return 1.0f;
	}
	return FMath::Clamp(CurrentHoldTime / HoldDuration, 0.0f, 1.0f);
}

void APowerGenerator::CompleteActivation(AGAME3023_F26_RoshanCharacter* Player)
{
	if (bIsActivated)
	{
		return;
	}

	bIsActivated = true;
	bIsPlayerHolding = false;
	CurrentHoldTime = HoldDuration;
	HoldingPlayer.Reset();

	UpdateAppearance();

	if (ActivationSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, ActivationSound, GetActorLocation());
	}

	OnHoldProgressChanged.Broadcast(this, 1.0f);
	OnActivated(Player);
	OnGeneratorActivated.Broadcast(this);

	if (Player)
	{
		Player->HandleWin();
	}
}

void APowerGenerator::OnActivated_Implementation(AGAME3023_F26_RoshanCharacter* ActivatingPlayer)
{
}

void APowerGenerator::OnBushingStateChanged(ATransformerBushing* Bushing, bool bIsLit)
{
	UpdateAppearance();
}

void APowerGenerator::OnInteractionBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AGAME3023_F26_RoshanCharacter* Player = Cast<AGAME3023_F26_RoshanCharacter>(OtherActor);
	if (!Player || !CanPlayerInteract(Player))
	{
		return;
	}

	Player->SetCurrentInteractable(this);
}

void APowerGenerator::OnInteractionEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	AGAME3023_F26_RoshanCharacter* Player = Cast<AGAME3023_F26_RoshanCharacter>(OtherActor);
	if (!Player)
	{
		return;
	}

	if (HoldingPlayer.Get() == Player)
	{
		EndHoldInteract(Player);
	}

	if (Player->GetCurrentInteractable() == this)
	{
		Player->SetCurrentInteractable(nullptr);
	}
}

void APowerGenerator::ApplyMeshColor(UStaticMeshComponent* MeshComp, const FLinearColor& BaseColor, const FLinearColor& EmissiveColor)
{
	if (!MeshComp)
	{
		return;
	}

	UMaterialInstanceDynamic* DynMat = Cast<UMaterialInstanceDynamic>(MeshComp->GetMaterial(0));
	if (!DynMat)
	{
		UMaterialInterface* BaseMat = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
		if (!BaseMat)
		{
			BaseMat = MeshComp->GetMaterial(0);
		}
		if (BaseMat)
		{
			DynMat = UMaterialInstanceDynamic::Create(BaseMat, this);
			if (DynMat)
			{
				MeshComp->SetMaterial(0, DynMat);
			}
		}
	}

	if (DynMat)
	{
		DynMat->SetVectorParameterValue(TEXT("Color"), BaseColor);
		DynMat->SetVectorParameterValue(TEXT("BaseColor"), BaseColor);
		DynMat->SetVectorParameterValue(TEXT("Emissive Color"), EmissiveColor);
		DynMat->SetVectorParameterValue(TEXT("EmissiveColor"), EmissiveColor);
		DynMat->SetVectorParameterValue(TEXT("Emissive"), EmissiveColor);
	}
}

void APowerGenerator::UpdateAppearance()
{
	int32 LitCount = 0;
	int32 TotalCount = 0;
	const bool bReady = AreAllBushingsActivated(LitCount, TotalCount);

	const FLinearColor TargetColor = bIsActivated ? ActivatedColor : (bReady ? ReadyColor : LockedColor);
	const float EmissiveScale = bIsActivated ? 14.0f : (bReady ? 8.0f : 2.5f);

	if (StatusLight)
	{
		StatusLight->SetLightColor(TargetColor, true);
		StatusLight->SetIntensity(bIsActivated ? 8000.0f : (bReady ? 5000.0f : 2000.0f));
	}

	if (bApplyDefaultTeslaCoilColors)
	{
		ApplyMeshColor(GeneratorMesh, FLinearColor(0.08f, 0.09f, 0.11f));
		ApplyMeshColor(LowerCollarMesh, FLinearColor(0.18f, 0.20f, 0.24f));
		ApplyMeshColor(PrimaryCoilRingMesh, FLinearColor(0.76f, 0.36f, 0.14f));
		ApplyMeshColor(CoilTowerMesh, FLinearColor(0.62f, 0.26f, 0.10f));
		ApplyMeshColor(UpperInsulatorMesh, FLinearColor(0.78f, 0.80f, 0.84f));
		ApplyMeshColor(TopTerminalMesh, FLinearColor(0.68f, 0.72f, 0.78f));
		ApplyMeshColor(TopFinialMesh, TargetColor, TargetColor * EmissiveScale);
	}
}
