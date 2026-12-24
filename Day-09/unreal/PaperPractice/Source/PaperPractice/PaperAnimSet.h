#pragma once

#include "CoreMinimal.h"
#include "PaperAnimSet.generated.h"

class UPaperFlipbook;

USTRUCT(BlueprintType)
struct FPaperAnimSet
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, Category = "Idle")
    TObjectPtr<UPaperFlipbook> Idle;

    UPROPERTY(EditAnywhere, Category = "Run")
    TObjectPtr<UPaperFlipbook> Run;

    UPROPERTY(EditAnywhere, Category = "Air")
    TObjectPtr<UPaperFlipbook> Jump;

    UPROPERTY(EditAnywhere, Category = "Air")
    TObjectPtr<UPaperFlipbook> Fall;

    UPROPERTY(EditAnywhere, Category = "Combat")
    TObjectPtr<UPaperFlipbook> Attack;

    UPROPERTY(EditAnywhere, Category = "Combat")
    TObjectPtr<UPaperFlipbook> Hit;

    UPROPERTY(EditAnywhere, Category = "Combat")
    TObjectPtr<UPaperFlipbook> Death;
};
