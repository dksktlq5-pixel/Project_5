#include "MyActor.h"
#include "Engine/Engine.h"
#include "Math/UnrealMathUtility.h"

AMyActor::AMyActor()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AMyActor::BeginPlay()
{
    Super::BeginPlay();

    SetActorLocation(FVector(0.f, 50.f, 0.f));

    for (int32 i = 0; i < 10; i++)
    {
        Move();
        Turn();
    }
}

void AMyActor::Move()
{
    // 랜덤 이동 값 생성
    FVector ActorLocation = GetActorLocation() +
        FVector(
            FMath::RandRange(-100.f, 100.f),
            FMath::RandRange(-100.f, 100.f),
            0.f
        );

    // 위치 적용
    SetActorLocation(ActorLocation);

    // 현재 좌표 화면 출력
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(
            -1,
            2.f,
            FColor::Green,
            ActorLocation.ToString()
        );
    }

    // 🔥 도전 과제: 50% 확률 이벤트
    if (FMath::RandBool())
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(
                -1,
                2.f,
                FColor::Red,
                TEXT("Random Event Triggered!")
            );
        }
    }
}


void AMyActor::Turn()
{
    FRotator ActorRotation = GetActorRotation();
    ActorRotation.Yaw += FMath::RandRange(0.f, 360.f);
    SetActorRotation(ActorRotation);
}

void AMyActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void TriggerEventWithProbability(float Probability)
{
    int32 RandomValue = FMath::RandRange(1, 100); // 1 ~ 100의 난수 생성
    if (RandomValue <= Probability)
    {
        UE_LOG(LogTemp, Log, TEXT("Event Triggered!"));
    }
    else
    {
        UE_LOG(LogTemp, Log, TEXT("Event Not Triggered"));
    }
}