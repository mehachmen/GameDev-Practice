# PaperPractice

Учебный проект Дня 3: боковой 2D-платформер на Paper2D. Герой бегает и прыгает по платформе, разворачивается и меняет покадровую анимацию. Камера ортографическая и едет за ним.

**Движок:** Unreal Engine 5.9, C++
**Сборка:** Visual Studio 2022, MSVC 14.44, Windows SDK 10.0.26100.0
**Автор:** Мазуренко Мария, группа РПО-1
**Задание:** День 3 · Paper2D, рефлексия и Enhanced Input (GameDev Practice)

Спрайты героя нарисованы вручную, кадры лежат в [RawSprites/](RawSprites/). В игре один пиксель текстуры равен 1 см (`Pixels Per Unit = 1`). Ширина ортокамеры `OrthoWidth = 1200`.

## Что умеет игра
- Движение влево и вправо (A/D или стрелки), прыжок (пробел). Отпускание пробела обрывает прыжок
- Движение только в плоскости X–Z: `bConstrainToPlane`, нормаль оси Y
- Анимации Idle, Run (2 кадра), Jump, Fall и Death на `UPaperFlipbookComponent`
- Разворот спрайта влево и вправо
- Ортокамера на `SpringArmComponent`, без сглаживания, motion blur, bloom и автоэкспозиции
- Здоровье в `UHealthComponent`. Счётчик монет у героя. Враг-патруль и монета есть классами, на карте `L_SideScroll` пока только пол, фон и точка старта

## Состав проекта
| Файл | Назначение |
|---|---|
| [PaperHero.h](Source/PaperPractice/PaperHero.h) / [PaperHero.cpp](Source/PaperPractice/PaperHero.cpp) | Герой: ввод, бег, прыжок, флипбуки, камера |
| [HealthComponent.h](Source/PaperPractice/HealthComponent.h) / [HealthComponent.cpp](Source/PaperPractice/HealthComponent.cpp) | Здоровье: урон, лечение, делегаты `OnHealthChanged` и `OnDied` |
| [HeroStats.h](Source/PaperPractice/HeroStats.h) / [HeroStats.cpp](Source/PaperPractice/HeroStats.cpp) | Объект счёта прыжков, создаётся через `NewObject` |
| [PaperBullet.h](Source/PaperPractice/PaperBullet.h) / [PaperBullet.cpp](Source/PaperPractice/PaperBullet.cpp) | Актор примера `SpawnActor`, сразу уничтожается |
| [PaperEnemy.h](Source/PaperPractice/PaperEnemy.h) / [PaperEnemy.cpp](Source/PaperPractice/PaperEnemy.cpp) | Враг: патруль по X и контактный урон |
| [PaperPickup.h](Source/PaperPractice/PaperPickup.h) / [PaperPickup.cpp](Source/PaperPractice/PaperPickup.cpp) | Монета: пересечение увеличивает счёт и вызывает `Destroy` |
| [PaperGameMode.h](Source/PaperPractice/PaperGameMode.h) / [PaperGameMode.cpp](Source/PaperPractice/PaperGameMode.cpp) | GameMode: класс пешки и контроллера |
| [PaperPlayerController.h](Source/PaperPractice/PaperPlayerController.h) / [PaperPlayerController.cpp](Source/PaperPractice/PaperPlayerController.cpp) | Контроллер игрока, режим Game Only |

Карта — `Content/L_SideScroll`. Персонаж — `Content/BP_Hero`, режим игры — `Content/BP_GM_SideScroll`. Ввод: `Content/Input/IMC_Default`, `IA_Move`, `IA_Jump`. Флипбуки — `Content/Anim/FB_Hero_*`, спрайты — `Content/Sprites/`.

## Запуск
Нужен Unreal Engine 5.9. Открыть [PaperPractice.uproject](PaperPractice.uproject) и нажать Play. Стартовая карта — `L_SideScroll`.

Готовой сборки `.exe` в папке проекта нет. Игра запускается из редактора.
