# PaperPractice

Учебный проект дня 4: боковой 2D-платформер на Paper2D. Герой бегает, прыгает и бьёт врага, подбирает монету. HUD показывает здоровье и счёт, пауза открывается по Esc, смерть врага оставляет эффект и звук. Камера ортографическая и едет за героем.

**Движок:** Unreal Engine 5.9, C++
**Сборка:** MSVC 14.44, Windows SDK 10.0.26100.0
**Автор:** Мазуренко Мария, группа РПО-1
**Задание:** День 4 · UMG, Niagara, Sound Cue и Shipping-сборка

Спрайты нарисованы вручную, кадры лежат в [RawSprites/](RawSprites/). В игре один пиксель текстуры равен 1 см (`Pixels Per Unit = 1`). Ширина ортокамеры `OrthoWidth = 2048`, длина стрелы камеры `1000`.

## Что умеет игра

- Движение влево и вправо (A/D или стрелки), прыжок (пробел). Отпускание пробела обрывает прыжок
- Удар (F или левая кнопка мыши) проверяет сферу перед героем и снимает урон врагу
- Движение только в плоскости X–Z: `bConstrainToPlane`, нормаль оси Y
- Анимации героя: Idle, Run, Jump, Fall, Death. Скорость бега зависит от скорости персонажа
- HUD `WBP_HUD`: полоска здоровья, текст здоровья и счёт монет. Имена виджетов совпадают с `BindWidget`. Полоска подписана на `OnHealthChanged` и отписывается в `NativeDestruct`
- Esc или кнопка паузы ставят мир на паузу и показывают экран с кнопками «Продолжить» и «Выход». Курсор виден только в паузе
- Враг патрулирует по X и при касании снимает здоровье. Удар по нему играет Sound Cue `SC_Hit`. Смерть запускает Niagara `NS_HitBurst` с `bAutoDestroy`, Sound Cue `SC_Death` и убирает актора через 1,2 с
- Смерть героя перезапускает карту через 1,5 с
- Ортокамера на `SpringArmComponent`. В рендере выключены motion blur, bloom и автоэкспозиция

## Состав проекта

| Файл | Назначение |
|---|---|
| [PaperHero.h](Source/PaperPractice/PaperHero.h) / [PaperHero.cpp](Source/PaperPractice/PaperHero.cpp) | Герой: ввод, бег, прыжок, атака, флипбуки, камера, привязка HUD |
| [PaperHUD.h](Source/PaperPractice/PaperHUD.h) / [PaperHUD.cpp](Source/PaperPractice/PaperHUD.cpp) | Виджет HUD и экран паузы |
| [PaperPlayerController.h](Source/PaperPractice/PaperPlayerController.h) / [PaperPlayerController.cpp](Source/PaperPractice/PaperPlayerController.cpp) | Создаёт HUD, ловит Esc и переключает паузу |
| [PaperEnemy.h](Source/PaperPractice/PaperEnemy.h) / [PaperEnemy.cpp](Source/PaperPractice/PaperEnemy.cpp) | Патруль, урон от касания, эффект и звук смерти |
| [PaperGameMode.h](Source/PaperPractice/PaperGameMode.h) / [PaperGameMode.cpp](Source/PaperPractice/PaperGameMode.cpp) | Перезапуск карты после смерти героя |
| [PaperAnimSet.h](Source/PaperPractice/PaperAnimSet.h) | Набор флипбуков: покой, бег, прыжок, падение, удар, попадание, смерть |
| [HealthComponent.h](Source/PaperPractice/HealthComponent.h) / [HealthComponent.cpp](Source/PaperPractice/HealthComponent.cpp) | Здоровье и делегаты `OnHealthChanged`, `OnDied` |
| [PaperPickup.h](Source/PaperPractice/PaperPickup.h) / [PaperPickup.cpp](Source/PaperPractice/PaperPickup.cpp) | Монета: пересечение увеличивает счёт и вызывает `Destroy` |
| [PaperPractice.Build.cs](Source/PaperPractice/PaperPractice.Build.cs) | Модули: Enhanced Input, Paper2D, UMG, Slate, Niagara |

Карта — `Content/L_SideScroll`. Персонаж — `Content/BP_Hero`, враг — `Content/BP_Enemy`, режим — `Content/BP_GM_SideScroll`, контроллер — `Content/BP_PC_SideScroll`, интерфейс — `Content/UI/WBP_HUD`. Ввод: `IMC_Default`, `IA_Move`, `IA_Jump`, `IA_Attack`. Флипбуки — `Content/Anim/`. Эффект — `Content/FX/NS_HitBurst`. Звук: волны `SW_Hit` и `SW_Death`, cue `SC_Hit` и `SC_Death` с модуляцией питча, затухание `SA_Gameplay`.

## Запуск

Открыть [PaperPractice.uproject](PaperPractice.uproject) в Unreal Engine 5.9 и нажать Play. Стартовая карта и режим игры заданы в `Config/DefaultEngine.ini`: `L_SideScroll` и `BP_GM_SideScroll`.

Shipping-сборка: Platforms → Windows → Package Project. В `Config/DefaultGame.ini` уже стоят конфигурация Shipping, Pak, IoStore и включение prerequisites. Готовый билд лежит в `Build/Windows/`. Эта папка в `.gitignore`: в репозиторий попадают исходники, контент и конфиги, а не скомпилированные `Binaries/`, `Intermediate/`, `Saved/` и `DerivedDataCache/`.
