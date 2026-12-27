// Fill out your copyright notice in the Description page of Project Settings.

#include "MovingPlatform.h"

// Sets default values
AMovingPlatform::AMovingPlatform()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();
	initialPosition = GetActorLocation();
	SetActorLocation(initialPosition);

	UE_LOG(LogTemp, Display, TEXT("Hello world"));
}

// Called every frame
void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (platformType == PlatformType::Move)
	{
		move(DeltaTime);
	}
	else
	{
		rotate(DeltaTime);
	}
}

void AMovingPlatform::move(float &DeltaTime)
{
	auto nextPosition = GetActorLocation() + platformVelocity * DeltaTime;
	SetActorLocation(nextPosition);

	movedDistance = getDistanceMoved(initialPosition, nextPosition);

	if (movedDistance > maxTravelDistance)
	{
		initialPosition += platformVelocity.GetSafeNormal() * maxTravelDistance;
		SetActorLocation(initialPosition);
		platformVelocity *= -1;
	}
}

void AMovingPlatform::rotate(float &DeltaTime)
{
	AddActorLocalRotation(rotationVelocity * DeltaTime);
}

float AMovingPlatform::getDistanceMoved(FVector &a, FVector &b) const
{
	return FVector::Distance(a, b);
}
