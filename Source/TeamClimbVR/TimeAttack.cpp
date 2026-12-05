// Fill out your copyright notice in the Description page of Project Settings.


#include "TimeAttack.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "Engine/Engine.h"

// Sets default values
ATimeAttack::ATimeAttack()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

// Called when the game starts or when spawned
void ATimeAttack::BeginPlay()
{
	Super::BeginPlay();
}

// Called every frame
void ATimeAttack::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bIsPlaying)
	{
		RemainingTime -= DeltaTime;
		APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
		if(Player)
		{
			FVector PlayerLocation = Player->GetActorLocation();
			CurrentHeight = (PlayerLocation.Z - StartZ) / 100.0f; //m
		}
		// 最高到達高度を更新
		if (CurrentHeight > MaxHeight)
		{
			MaxHeight = CurrentHeight;
		}

		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(1, 0.0f, FColor::Green, 
				FString::Printf(TEXT("時間: %.1f / 現在の到達点: %.1f"), RemainingTime, CurrentHeight));
		}

		if (RemainingTime <= 0.0f)
		{
			RemainingTime = 0.0f;
			FinishGame();
		}
	}
}

void ATimeAttack::StartGame()
{
	if (bIsPlaying)
	{
		return;
	}
	APawn* Player = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!Player)return;

	StartZ = Player->GetActorLocation().Z; // 開始地点のZ座標を記録
	// ゲーム状態を初期化
	RemainingTime = TimeLimit;
	CurrentHeight = 0.0f;
	MaxHeight = 0.0f;
	// ゲーム開始
	bIsPlaying = true;
}

void ATimeAttack::FinishGame()
{
	if (!bIsPlaying)
	{
		return;
	}
	bIsPlaying = false;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 9999.0f, FColor::Red,
			FString::Printf(TEXT("終了! / 到達点: %.1f m"), MaxHeight));
	}
	UGameplayStatics::SetGamePaused(this, true);
	// BP側で終了時の処理を行う
	OnGameFinished();
}

