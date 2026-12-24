#include "PaperBullet.h"
#include "Components/SceneComponent.h"

APaperBullet::APaperBullet()
{
    RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
}
