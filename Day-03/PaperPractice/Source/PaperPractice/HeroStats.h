#pragma once

#include "CoreMinimal.h"
#include "HeroStats.generated.h"

UCLASS(BlueprintType)
class PAPERPRACTICE_API UHeroStats : public UObject
{
    GENERATED_BODY()

public:
    UFUNCTION(BlueprintCallable, Category = "Stats")
    void RegisterJump();

    UFUNCTION(BlueprintPure, Category = "Stats")
    int32 GetJumps() const { return Jumps; }

protected:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Stats")
    int32 Jumps = 0;
};
