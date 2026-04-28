// Fill out your copyright notice in the Description page of Project Settings.


#include "MyActor.h"
#include "Engine/Engine.h"

// Sets default values
AMyActor::AMyActor()
{
	PrimaryActorTick.bCanEverTick = true;

}

void AMyActor::BeginPlay()
{
	Super::BeginPlay();

	SetActorLocation(FVector(0.0f, 0.0f, 50.0f));

	for (int32 i = 0; i < 10; i++)
	{
		Move();
		Turn();

		int32 RandomEventValue = FMath::RandRange(0,1);

		if (RandomEventValue == 1)
			TriggerEvent();
	}

	FString ReportMessage = FString::Printf(
		TEXT("Final Report / Total Move Distance: %.1f / Event Count: %d"),
		TotalMoveDistance,
		EventCount
	);

	GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Cyan, ReportMessage);
}

void AMyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMyActor::Move()
{
	MoveCount++;

	FVector PreviousLocation = GetActorLocation();

	float RandomDistance = FMath::RandRange(50.0f, 200.0f);


	FVector ForwardDirection = GetActorForwardVector();

	FVector NewLocation = PreviousLocation + ForwardDirection * RandomDistance;

	SetActorLocation(NewLocation);

	float MovedDistance = FVector::Dist(PreviousLocation, NewLocation);

	TotalMoveDistance += MovedDistance;

	FString Message = FString::Printf(
		TEXT("Move Distance=%.1f / Location: X=%.1f, Y=%.1f, Z=%.1f"),
		RandomDistance,
		NewLocation.X,
		NewLocation.Y,
		NewLocation.Z
	);

	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Green, Message);
}

void AMyActor::Turn()
{
	FRotator CurrentRotation = GetActorRotation();

	float RandomAngle = FMath::RandRange(0.0f, 360.0f);

	FRotator NewRotation = CurrentRotation + FRotator(0.0f, RandomAngle, 0.0f);

	SetActorRotation(NewRotation);

	FString Message = FString::Printf(
		TEXT("Turn Angle=%.1f / Rotation: Pitch=%.1f, Yaw=%.1f, Roll=%.1f"),
		RandomAngle,
		NewRotation.Pitch,
		NewRotation.Yaw,
		NewRotation.Roll
	);

	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Yellow, Message);
}

void AMyActor::TriggerEvent()
{
	EventCount++;

	FString Message = FString::Printf(
		TEXT("Event Triggered Event Count: %d"),
		EventCount
	);

	GEngine->AddOnScreenDebugMessage(-1, 3.0f, FColor::Blue, Message);
}
