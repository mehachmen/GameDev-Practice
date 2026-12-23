# ChaseObby

Учебный проект дня 8: обби в Roblox Studio с лобби, магазином, монетами, здоровьем и летающим преследователем. Игрок появляется в лобби, собирает монеты, проходит маршрут по меткам `CHECKPROGRESS` и старается дойти до финиша, пока красный `Noob` патрулирует, замечает игрока в конусе обзора и атакует. Монеты, прогресс, здоровье и состояние забега считаются на сервере отдельно для каждого игрока.

Место сохранено в [ChaseObby.rbxl](ChaseObby.rbxl). Журнал лабораторных лежит в [report.md](report.md).

## Что умеет игра

- Появление в лобби на площадке `Checkpoint`. Движение WASD или стрелками, прыжок пробелом
- Магазин у продавца `Shop.Noob`: подойти и открыть через `ProximityPrompt`. Улучшения «Скорость» и «Прыжок» стоят 5 монет и действуют 20 секунд
- Покупку проверяет сервер. Если монет не хватает, магазин пишет «Недостаточно монет.»
- 15 монет на маршруте. Монету получает только тот игрок, который её коснулся. Сбор даёт звук, вспышку HUD и короткий эффект частиц
- Шесть меток `CHECKPROGRESS` дают прогресс по порядку: 17%, 33%, 50%, 67%, 83% и 100%. Повторное касание и пропуск метки прогресс не меняют
- После шага на старт появляется красный `Noob`. Он летит по точкам `MonsterWaypoints`, видит игрока в радиусе 42 и конусе 90°, преследует и атакует касанием или снарядом
- У игрока 3 единицы здоровья. Урон дают монстр, снаряд, ловушка и падение. Повторный удар проходит не чаще чем раз в 1,25 с
- При уроне играют звук, красная вспышка, подсветка персонажа и короткая тряска камеры. HUD показывает `HP`
- На 100% открывается экран «Финиш!» со временем прохождения. При нулевом здоровье открывается экран «Поражение». В обоих случаях есть кнопка «В лобби»
- HUD показывает монеты, здоровье, прогресс, состояние и время
- Монеты пишутся в DataStore `PlayerCoins` и загружаются при следующем входе, если место опубликовано

## Управление

| Действие | Клавиша |
|---|---|
| Ходьба | WASD или стрелки |
| Прыжок | Пробел |
| Открыть магазин | Подойти к продавцу и активировать подсказку |
| Купить улучшение | Кнопка «Купить» |
| Вернуться в лобби после финиша или поражения | Кнопка «В лобби» |

## Состав проекта

| Объект | Класс | Где лежит | Назначение |
|---|---|---|---|
| Checkpoint | Part | Workspace | Площадка появления в лобби |
| StartSpawn | SpawnLocation | Workspace | Старт обби, `Enabled = false` |
| ObbyStructure | Folder | Workspace | Платформы маршрута |
| Coins | Folder | Workspace | Монеты |
| CHECKPROGRESS | Part | Workspace | Метки прогресса, не точки возрождения |
| BouncePad | Part | Workspace.BouncePad | Батут перед финишем |
| Noob | Model | Workspace | Летающий преследователь |
| MonsterWaypoints | Folder | Workspace | Точки маршрута монстра |
| MonsterProjectiles | Folder | Workspace | Снаряды из пула |
| Shop | Model | Workspace | Лобби-магазин и продавец |
| PlayerStats | Script | ServerScriptService | `leaderstats` и сохранение монет |
| CoinService | Script | ServerScriptService | Серверный сбор монет |
| ProgressService | Script | ServerScriptService | Последовательный прогресс по меткам |
| ShopConfig | ModuleScript | ServerScriptService | Цены, длительность и сила улучшений |
| ShopService | Script | ServerScriptService | Проверка покупки и выдача эффекта |
| MonsterConfig | ModuleScript | ServerScriptService | Скорость, обзор, здоровье и снаряды |
| MonsterBrain | ModuleScript | ServerScriptService | Состояния монстра `Idle`, `Chase`, `Attack` |
| MonsterService | Script | ServerScriptService | Старт забега, полёт, удар и видимость |
| ProjectileService | Script | ServerScriptService | Выстрелы из пула снарядов |
| RunSession | ModuleScript | ServerScriptService | Состояния `Lobby`, `Playing`, `Won`, `Lost` и здоровье |
| RunController | Script | ServerScriptService | Падение, возврат в лобби |
| HealthEvents | ModuleScript | ServerScriptService | Серверное событие изменения здоровья |
| HealthReplication | Script | ServerScriptService | Передача здоровья клиенту |
| CheckpointManager | Script | ServerScriptService | Появление в лобби |
| TrapManager | Script | ServerScriptService | Урон от ловушек |
| ObjectPool | ModuleScript | ReplicatedStorage | Пул из 24 снарядов |
| FeedbackConfig | ModuleScript | ReplicatedStorage | Звуки, тряска, вспышки и `DEBUG_MODE` |
| ShopConfig | ModuleScript | ReplicatedStorage | Описания улучшений для интерфейса |
| ShopRemotes | Folder | ReplicatedStorage | `RequestPurchase`, `PurchaseResult`, `OpenShop` |
| HealthRemotes | Folder | ReplicatedStorage | `HealthChanged` |
| FeedbackRemotes | Folder | ReplicatedStorage | `CoinCollected` |
| ShopClient | LocalScript | StarterPlayer.StarterPlayerScripts | Окно магазина |
| HudClient | LocalScript | StarterPlayer.StarterPlayerScripts | HUD, экран финиша и поражения |
| HealthSoundClient | LocalScript | StarterPlayer.StarterPlayerScripts | Звук урона и восстановления |
| HealthVfxClient | LocalScript | StarterPlayer.StarterPlayerScripts | Вспышка, подсветка и тряска камеры |
| GameFeelClient | LocalScript | StarterPlayer.StarterPlayerScripts | Звук и эффекты монеты, победы и поражения |
| DebugClient | LocalScript | StarterPlayer.StarterPlayerScripts | Отладочный оверлей при `DEBUG_MODE` |
| BouncePadManager | LocalScript | StarterPlayer.StarterPlayerScripts | Батут |
| ShopGui | ScreenGui | StarterGui | Интерфейс магазина |
| RunHud | ScreenGui | StarterGui | Монеты, здоровье, прогресс, таймер, финиш и поражение |

Скрипты открываются в Roblox Studio через Explorer. Исходный код лежит внутри [ChaseObby.rbxl](ChaseObby.rbxl). Шаблонные `ConveyorManager` и `TrapManager` оставлены от Basic Obby.

Состояния забега хранятся в `RunSession`. Монстр переключает `Idle`, `Chase` и `Attack` в `MonsterBrain`. Снаряды берутся из `ObjectPool` и возвращаются после попадания или через 3 секунды. Если свободных снарядов нет, новый объект не создаётся. Изменение здоровья рассылается через `HealthEvents`: на него подписаны HUD, звук и визуальный эффект.

Монстр считает дистанцию через `Magnitude`, направление через `Unit` и конус обзора через Dot Product. Поворот к цели идёт через `CFrame:Lerp` с учётом `delta time`. Тряска камеры строится по локальным осям через Cross Product. Числа баланса лежат в `MonsterConfig`, `ShopConfig` и `FeedbackConfig`. Отладка включается флагом `FeedbackConfig.DEBUG_MODE`.

## Запуск

Нужен Roblox Studio. Открыть [ChaseObby.rbxl](ChaseObby.rbxl) и нажать `F5`.

Для сохранения монет место должно быть опубликовано. В Studio дополнительно включается **Game Settings → Security → Enable Studio Access to API Services**. Без этого монеты живут только до выхода из сессии.

Проверка двух клиентов: в списке теста выбрать Server & Clients, указать 2 игрока и нажать `F7`. Монеты, прогресс, здоровье и состояние забега у каждого игрока свои.

Готовой сборки `.exe` нет. Сцена запускается из Studio. Файлы блокировки `*.rbxl.lock` в репозиторий не входят.
