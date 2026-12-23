# RobloxTest

Учебный проект дня 6: первая 3D-сцена в Roblox Studio. Игрок появляется на `SpawnLocation`, запрыгивает на платформы модели `Level` и клавишей `E` просит сервер сменить цвет `ColorBlock`. Клиент только отправляет запрос, цвет выбирает и ставит сервер, изменение видят все игроки.

**Движок:** Roblox Studio, Luau
**Автор:** Мазуренко Мария, группа РПО-1
**Задание:** День 6 · Roblox Studio, Luau, RemoteEvent и мини-сцена (GameDev Practice)

Место сохранено в [RobloxTest.rbxl](RobloxTest.rbxl). Экспорт сцены в OBJ лежит рядом: [RobloxTest.obj](RobloxTest.obj), [RobloxTest.mtl](RobloxTest.mtl) и карты `*_diff.png`, `*_nmap.png`, `*_spec.png`.

## Что умеет сцена

- Появление на `SpawnLocation`. Движение WASD или стрелками, прыжок пробелом
- Пять закреплённых платформ `Platform1`–`Platform5` в модели `Level`. `PrimaryPart` модели — `Platform1`
- Красный `ColorBlock` размером 4×4×4. Клавиша `E` переключает цвет по кругу: красный, зелёный, синий, фиолетовый
- Клиентский `ColorClient` ловит `E` и вызывает `ChangeColor:FireServer()`
- Серверный `ColorServer` проверяет паузу `COLOR_CHANGE_COOLDOWN` (0,25 с), сам ставит цвет и пишет в Output строку вида `Имя переключил цвет; индекс: N`
- В режиме Server & Clients (`F7`) смена цвета с одного клиента видна второму

## Состав проекта

| Объект | Класс | Где лежит | Назначение |
|---|---|---|---|
| Baseplate | Part | Workspace | Площадка, `Anchored = true` |
| SpawnLocation | SpawnLocation | Workspace | Точка появления игрока |
| Level | Model | Workspace | Группа платформ, `PrimaryPart = Platform1` |
| Platform1–Platform5 | Part | Workspace.Level | Платформы для прыжков, `Anchored = true` |
| ColorBlock | Part | Workspace | Блок, цвет которого меняет сервер |
| GameConfig | ModuleScript | ReplicatedStorage | Константы и функции модуля, в том числе `COLOR_CHANGE_COOLDOWN` |
| ChangeColor | RemoteEvent | ReplicatedStorage | Запрос клиента на смену цвета |
| ColorServer | Script | ServerScriptService | Проверка частоты, смена цвета, лог в Output |
| ColorClient | LocalScript | StarterPlayer.StarterPlayerScripts | Ввод `E` и `FireServer` |

Скрипты открываются в Roblox Studio через Explorer. Исходный код лежит внутри [RobloxTest.rbxl](RobloxTest.rbxl).

## Запуск

Нужен Roblox Studio. Открыть [RobloxTest.rbxl](RobloxTest.rbxl) и нажать `F5`. Кликнуть по viewport, чтобы игра получила фокус, затем нажать `E`. В Output должна появиться серверная строка о смене цвета.

Проверка двух клиентов: в выпадающем списке теста выбрать Server & Clients, указать 2 игрока и нажать `F7`. Нажатие `E` в одном окне меняет цвет блока в обоих.

Готовой сборки `.exe` нет. Сцена запускается из Studio. Файлы блокировки `*.rbxl.lock` в репозиторий не входят.
