// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TerrainHeightProbe.generated.h"

UCLASS()
class CESIUMPROTOTYPE_API ATerrainHeightProbe : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATerrainHeightProbe();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere, Category = "Probe")
	TObjectPtr<class ACesium3DTileset> Tileset;

	UPROPERTY(EditAnywhere, Category = "Probe")
	double Latitude = 0.0;

	UPROPERTY(EditAnywhere, Category = "Probe")
	double Longitude = 0.0;

	UFUNCTION(CallInEditor, Category = "Probe")
	void SampleHeight();

	// Kích thước cạnh khối, đơn vị mét
	UPROPERTY(EditAnywhere, Category = "Probe")
	double MarkerSizeMeters = 20.0;

private:
	void PlaceMarker(const FVector& LonLatHeight);

	UPROPERTY(Transient)
	TObjectPtr<AStaticMeshActor> Marker;

};
