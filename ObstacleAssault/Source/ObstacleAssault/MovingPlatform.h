// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

UENUM(BlueprintType)
enum class PlatformType : uint8
{
	Move,
	Rotate
};

UCLASS()
class OBSTACLEASSAULT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AMovingPlatform();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	void move(float &DeltaTime);

	void rotate(float &DeltaTime);

	float getDistanceMoved(FVector &a, FVector &b) const;

private:
	UPROPERTY(EditAnyWhere, Category = "Platform Type")
	PlatformType platformType = PlatformType::Move;

	UPROPERTY(EditAnywhere, Category = "Variables")
	FVector initialPosition{0, 0, 0};

	UPROPERTY(EditAnywhere, Category = "Variables")
	FVector platformVelocity{200, 0, 0};

	UPROPERTY(VisibleAnywhere, Category = "Debug")
	float movedDistance;

	UPROPERTY(EditAnywhere, Category = "Variables")
	FRotator rotationVelocity;

	UPROPERTY(EditAnywhere, Category = "Variables")
	float maxTravelDistance{500};
};
