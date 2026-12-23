# ChaseObby

Учебный проект дня 7: обби в Roblox Studio с лобби, магазином, монетами и летающим преследователем. Игрок появляется в лобби, собирает монеты, проходит маршрут по меткам `CHECKPROGRESS` и на финише видит экран победы. Монеты, прогресс и состояние забега считаются на сервере отдельно для каждого игрока.

**Движок:** Roblox Studio, Luau
**Автор:** Мазуренко Мария, группа РПО-1
**Задание:** День 7 · Механики, UI и публикация (GameDev Practice)
**Опубликованная игра:** [CHASE OBBY](https://www.roblox.com/share?code=56ceb936447d1d429b45b8d7081a14c6&type=ExperienceDetails&stamp=1798035290101)

Место сохранено в [ChaseObby.rbxl](ChaseObby.rbxl). Экспорт сцены в OBJ лежит рядом: [ChaseObby.obj](ChaseObby.obj), [ChaseObby.mtl](ChaseObby.mtl) и карты `*_diff.png`, `*_nmap.png`, `*_spec.png`.

## Что умеет игра

- Появление в лобби на площадке `Checkpoint`. Движение WASD или стрелками, прыжок пробелом
- Магазин у продавца `Shop.Noob`: подойти и открыть через `ProximityPrompt`. Улучшения «Скорость» и «Прыжок» стоят 5 монет и действуют 20 секунд
- Покупку проверяет сервер. Если монет не хватает, магазин пишет «Недостаточно монет.»
- 15 монет на маршруте. Монету получает только тот игрок, который её коснулся
- Шесть меток `CHECKPROGRESS` дают прогресс по порядку: 17%, 33%, 50%, 67%, 83% и 100%. Повторное касание и пропуск метки прогресс не меняют
- После шага на старт появляется красный `Noob` и летит по точкам `MonsterWaypoints`. Касание монстра или падение завершает забег
- Смерть возвращает игрока в лобби. Монеты сохраняются, прогресс забега сбрасывается
- На 100% открывается экран «Финиш!» со временем прохождения и кнопкой «В лобби»
- HUD показывает монеты, прогресс, состояние и время
- Монеты пишутся в DataStore `PlayerCoins` и загружаются при следующем входе

## Управление

| Действие | Клавиша |
|---|---|
| Ходьба | WASD или стрелки |
| Прыжок | Пробел |
| Открыть магазин | Подойти к продавцу и активировать подсказку |
| Купить улучшение | Кнопка «Купить» |
| Вернуться в лобби после финиша | Кнопка «В лобби» |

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
| Shop | Model | Workspace | Лобби-магазин и продавец |
| PlayerStats | Script | ServerScriptService | `leaderstats` и сохранение монет |
| CoinService | Script | ServerScriptService | Серверный сбор монет |
| ProgressService | Script | ServerScriptService | Последовательный прогресс по меткам |
| ShopConfig | ModuleScript | ServerScriptService | Цены, длительность и сила улучшений |
| ShopService | Script | ServerScriptService | Проверка покупки и выдача эффекта |
| MonsterConfig | ModuleScript | ServerScriptService | Скорость монстра и запасной маршрут |
| MonsterService | Script | ServerScriptService | Полёт по точкам, удар и видимость |
| RunSession | ModuleScript | ServerScriptService | Состояние забега игрока |
| RunController | Script | ServerScriptService | Смерть, падение и возврат в лобби |
| CheckpointManager | Script | ServerScriptService | Появление в лобби |
| ShopConfig | ModuleScript | ReplicatedStorage | Описания улучшений для интерфейса |
| ShopRemotes | Folder | ReplicatedStorage | `RequestPurchase`, `PurchaseResult`, `OpenShop` |
| ShopClient | LocalScript | StarterPlayer.StarterPlayerScripts | Окно магазина |
| HudClient | LocalScript | StarterPlayer.StarterPlayerScripts | HUD и экран финиша |
| BouncePadManager | LocalScript | StarterPlayer.StarterPlayerScripts | Батут |
| ShopGui | ScreenGui | StarterGui | Интерфейс магазина |
| RunHud | ScreenGui | StarterGui | Монеты, прогресс, таймер и финиш |

Скрипты открываются в Roblox Studio через Explorer. Исходный код лежит внутри [ChaseObby.rbxl](ChaseObby.rbxl). Шаблонные `ConveyorManager` и `TrapManager` оставлены от Basic Obby.

## Запуск

Нужен Roblox Studio. Открыть [ChaseObby.rbxl](ChaseObby.rbxl) и нажать `F5`. Играть можно и в опубликованной версии: [CHASE OBBY](https://www.roblox.com/share?code=56ceb936447d1d429b45b8d7081a14c6&type=ExperienceDetails&stamp=1798035290101).

Для сохранения монет место должно быть опубликовано. В Studio дополнительно включается **Game Settings → Security → Enable Studio Access to API Services**. Без этого монеты живут только до выхода из сессии.

Проверка двух клиентов: в списке теста выбрать Server & Clients, указать 2 игрока и нажать `F7`. Монеты, прогресс и состояние забега у каждого игрока свои.

Готовой сборки `.exe` нет. Сцена запускается из Studio или со страницы опубликованной игры. Файлы блокировки `*.rbxl.lock` в репозиторий не входят.

## Известные ограничения

- Монстр общий для всех игроков. После финиша он скрывается только у победителя
- Метки `CHECKPROGRESS` считают прогресс и не сохраняют точку возрождения
- Сохранение монет работает в опубликованной игре. В неопубликованном файле Studio DataStore недоступен
