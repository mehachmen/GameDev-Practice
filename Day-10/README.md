# День 10. Защита

Итог учебной практики: шесть игр на четырёх движках, готовые сборки, журнал задач и отчёт.

**Студент:** Мазуренко Мария Константиновна  
**Группа:** 9/3-РПО-24/1  
**Сборки:** [Release v1.0.0](https://github.com/mehachmen/GameDev-Practice/releases/tag/v1.0.0)

| Документ | Что внутри |
|---|---|
| [docs/journal.md](docs/journal.md) | Задачи, коммиты, проверки и самооценка |
| [docs/report.md](docs/report.md) | Итоговый отчёт по практике |

## Игры

| Игра                                      | Движок                 | Суть                                            | Как запустить                                                                                                      |
| ----------------------------------------- | ---------------------- | ----------------------------------------------- | ------------------------------------------------------------------------------------------------------------------ |
| [Dodge the Creeps](../Day-01/)            | Godot 4.5, C#          | Уворачиваться от врагов как можно дольше        | `Dodge.zip` → `Doudge.exe`                                                                                         |
| [Лягушка](../Day-02/)                     | Godot 4.5, C#          | Собрать все монеты и не задеть врагов           | `Frog.zip` → `Frog.exe`                                                                                            |
| [PaperPractice](../Day-04/PaperPractice/) | Unreal Engine 5.9, C++ | Пробежать уровень, победить врага, взять монету | `PaperPractice.zip` → `PaperPractice.exe`                                                                          |
| [CoinQuest](../Day-05/CoinQuest/)         | LibGDX 1.14.2, Kotlin  | Собрать 5 артефактов и сохранить здоровье       | `CoinQuest.zip` → `CoinQuest.exe`                                                                                  |
| [RobloxTest](../Day-06/)                  | Roblox Studio, Luau    | Первая 3D-сцена: сервер меняет цвет блока       | Открыть `RobloxTest.rbxl`, нажать `F5`                                                                             |
| [ChaseObby](../Day-08/)                   | Roblox Studio, Luau    | Пройти обби и не попасться преследователю       | [https://www.roblox.com/games/121997293882589/CHASE-OBBY](https://www.roblox.com/games/121997293882589/CHASE-OBBY) |

PaperPractice начата в [дне 3](../Day-03/PaperPractice/) и закончена в дне 4. ChaseObby начата в [дне 7](../Day-07/), продолжена в дне 8, а рывок с серверной проверкой добавлен в [дне 9](../Day-09/).

Опубликованная ChaseObby: [CHASE OBBY](https://www.roblox.com/share?code=56ceb936447d1d429b45b8d7081a14c6&type=ExperienceDetails&stamp=1798035290101). Ссылка взята из дня 7. Совпадает ли опубликованная версия с последней, не проверено.

## Запуск сборок

1. Скачать архив из [Release v1.0.0](https://github.com/mehachmen/GameDev-Practice/releases/tag/v1.0.0).
2. Распаковать целиком в папку без кириллицы и пробелов, например `C:\Games`.
3. Запустить `.exe`. Файлы рядом с ним не удалять и не переносить.

Java для CoinQuest лежит в папке `runtime`, библиотеки .NET для игр на Godot — в папке `data_*`. Отдельно их ставить не нужно. Если PaperPractice попросит Visual C++ Runtime, установщик лежит в `Engine\Extras\Redist\en-us`.

У игр Roblox нет `.exe`: они запускаются в Studio или в клиенте Roblox.

Для работы с исходниками нужен Git LFS:

```
git lfs install
git clone https://github.com/mehachmen/GameDev-Practice.git
```

## Управление

| Игра | Клавиши |
|---|---|
| Dodge the Creeps | WASD или стрелки, старт — Enter или пробел |
| Лягушка | A/D или стрелки, прыжок — пробел или W, пауза — Esc |
| PaperPractice | A/D или стрелки, прыжок — пробел, удар — F или левая кнопка мыши, пауза — Esc |
| CoinQuest | A/D или стрелки, прыжок — пробел или W, пауза — Esc |
| RobloxTest | WASD, прыжок — пробел, цвет блока — E |
| ChaseObby | WASD, прыжок — пробел, рывок в версии дня 9 — Q |

## Технические решения

| Приём | Где сделан |
|---|---|
| Состояния игры | [GameState.cs](../Day-02/GameState.cs), [GameState.kt](../Day-05/CoinQuest/core/src/main/kotlin/ru/practice/coinquest/GameState.kt), `RunSession` и `MonsterBrain` в ChaseObby |
| Object Pool | `ObjectPool` в ChaseObby: 24 снаряда |
| Observer | Сигналы в [Main.cs](../Day-02/Main.cs), делегаты в [HealthComponent.h](../Day-04/PaperPractice/Source/PaperPractice/HealthComponent.h), `HealthEvents` в ChaseObby |
| Слои коллизий и TileMap | [Player.cs](../Day-02/Player.cs), [level.tscn](../Day-02/level.tscn) |
| Атлас и камера | [Assets.kt](../Day-05/CoinQuest/core/src/main/kotlin/ru/practice/coinquest/Assets.kt), [Level.kt](../Day-05/CoinQuest/core/src/main/kotlin/ru/practice/coinquest/Level.kt) |
| Проверка запроса на сервере | [DashServer.luau](../Day-09/roblox/DashServer.luau) |
| Замеры производительности | [Отчёт дня 8](../Day-08/report.md) |

## Чему научилась

- Делать 2D-игры на трёх движках: спрайты, анимации, коллизии, камера, интерфейс
- Применять State, Object Pool и Observer и объяснять, зачем они нужны
- Разделять клиент и сервер: клиент просит, сервер проверяет и меняет состояние
- Измерять производительность до и после изменения
- Работать с ветками, конфликтами, Pull Request, Git LFS и релизами
