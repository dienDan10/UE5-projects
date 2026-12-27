// Fill out your copyright notice in the Description page of Project Settings.


#include "TerrainHeightProbe.h"
#include "Cesium3DTileset.h"
#include "CesiumGeoreference.h"
#include "Engine/StaticMeshActor.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ATerrainHeightProbe::ATerrainHeightProbe()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ATerrainHeightProbe::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATerrainHeightProbe::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ATerrainHeightProbe::SampleHeight()
{
    if (!Tileset)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Probe] Tileset chua gan"));
        return;
    }

    UE_LOG(LogTemp, Log, TEXT("[Probe] input lat=%.9f lon=%.9f"), Latitude, Longitude);

    TArray<FVector> Points{ FVector(Longitude, Latitude, 0.0) };
    TWeakObjectPtr<ATerrainHeightProbe> WeakThis(this);

    Tileset->SampleHeightMostDetailed(
        Points,
        FCesiumSampleHeightMostDetailedCallback::CreateLambda(
            [WeakThis](ACesium3DTileset*,
                const TArray<FCesiumSampleHeightResult>& Results,
                const TArray<FString>& Warnings)
            {
                for (const FString& W : Warnings)
                    UE_LOG(LogTemp, Warning, TEXT("[Probe] warning: %s"), *W);

                for (const FCesiumSampleHeightResult& R : Results)
                {
                    UE_LOG(LogTemp, Log, TEXT("[Probe] ok=%d lon=%.9f lat=%.9f height=%.4f"),
                        R.SampleSuccess,
                        R.LongitudeLatitudeHeight.X,
                        R.LongitudeLatitudeHeight.Y,
                        R.LongitudeLatitudeHeight.Z);

                    if (R.SampleSuccess && WeakThis.IsValid())
                        WeakThis->PlaceMarker(R.LongitudeLatitudeHeight);
                }
            }));
}


void ATerrainHeightProbe::PlaceMarker(const FVector& LonLatHeight)
{
    ACesiumGeoreference* Georef = Tileset ? Tileset->ResolveGeoreference() : nullptr;
    UWorld* World = GetWorld();
    if (!Georef || !World) return;

    // 1. lon/lat/height -> vị trí UE (cm)
    const FVector Location = Georef->TransformLongitudeLatitudeHeightPositionToUnreal(LonLatHeight);

    // 2. Hướng "lên" theo mặt đất tại điểm đó
    const FRotator Rotation = Georef->TransformEastSouthUpRotatorToUnreal(FRotator::ZeroRotator, Location);

    UE_LOG(LogTemp, Log, TEXT("[Probe] unreal loc=%s rot=%s"), *Location.ToString(), *Rotation.ToString());

    // 3. Xóa khối cũ, tạo khối mới
    if (Marker) Marker->Destroy();

    Marker = World->SpawnActor<AStaticMeshActor>(Location, Rotation);
    if (!Marker) return;

    UStaticMeshComponent* Comp = Marker->GetStaticMeshComponent();
    Comp->SetMobility(EComponentMobility::Movable);
    Comp->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));

    // Cube gốc 100cm = 1m, nên scale = số mét
    Marker->SetActorScale3D(FVector(MarkerSizeMeters));
    Marker->SetActorLabel(TEXT("HeightMarker"));
}
