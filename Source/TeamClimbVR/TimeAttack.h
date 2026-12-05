// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimeAttack.generated.h"

UCLASS()
class TEAMCLIMBVR_API ATimeAttack : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ATimeAttack();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

    //制限時間
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "TimeAttack")
    float TimeLimit = 180.0f;

    //残り時間
    UPROPERTY(BlueprintReadOnly, Category = "TimeAttack")
    float RemainingTime = 0.0f;

    //現在の高さ
    UPROPERTY(BlueprintReadOnly, Category = "TimeAttack")
    float CurrentHeight = 0.0f;

    //最高到達高度（m）
    UPROPERTY(BlueprintReadOnly, Category = "TimeAttack")
    float MaxHeight = 0.0f;

    //ゲーム進行中か
    UPROPERTY(BlueprintReadOnly, Category = "TimeAttack")
    bool bIsPlaying = false;

    //ゲーム開始
    UFUNCTION(BlueprintCallable)
    void StartGame();

    //ゲーム終了
    UFUNCTION(BlueprintCallable)
    void FinishGame();

    //BP側で終了時の処理を行う
    UFUNCTION(BlueprintImplementableEvent)
    void OnGameFinished();

private:
    //開始地点のZ座標
    float StartZ = 0.0f;
};
