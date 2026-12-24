# Журнал задач

Все коммиты взяты из ветки `master`. Дата — это дата коммита, а не начала работы. Если подтверждения нет, так и написано.

## Дни 1–8

| Дата | Задача | Что сделано | Коммит | Проверка |
|---|---|---|---|---|
| 15.12 | День 1. Dodge the Creeps | Движение, случайные враги, счёт, старт и конец игры. Сделано по официальному туториалу Godot | [32e7173](https://github.com/mehachmen/GameDev-Practice/commit/32e7173) | Собран `Doudge.exe` |
| 15.12 | День 2. Лягушка | Платформер: TileMap, слои коллизий, монеты, враги, пауза, победа и поражение | [32e7173](https://github.com/mehachmen/GameDev-Practice/commit/32e7173) | Собран `Frog.exe` |
| 17.12 | День 3. PaperPractice | Герой на Paper2D, ввод, ортокамера, здоровье | [4fbebb2](https://github.com/mehachmen/GameDev-Practice/commit/4fbebb2) | Отдельного лога нет |
| 18.12 | День 4. PaperPractice | HUD, пауза, удар, враг, эффекты и звук | [6e4edc5](https://github.com/mehachmen/GameDev-Practice/commit/6e4edc5) | Итоговая сборка сделана 24.12, см. ниже |
| 22.12 | День 5. CoinQuest | Платформер на Box2D: артефакты, враг, HUD, атлас | [8383997](https://github.com/mehachmen/GameDev-Practice/commit/8383997) | Собран `CoinQuest.exe` |
| 23.12 | День 6. RobloxTest | 3D-сцена, `RemoteEvent`, цвет блока меняет сервер | [791592d](https://github.com/mehachmen/GameDev-Practice/commit/791592d) | Отдельного лога нет |
| 23.12 | День 7. ChaseObby | Лобби, магазин, монеты, прогресс, сохранение, преследователь | [b5e2c51](https://github.com/mehachmen/GameDev-Practice/commit/b5e2c51) | Игра опубликована, ссылка в [README дня 7](../../Day-07/README.md) |
| 23.12 | День 8. ChaseObby | Здоровье, состояния монстра, пул снарядов, эффекты | [bd8613f](https://github.com/mehachmen/GameDev-Practice/commit/bd8613f) | Замеры в [отчёте дня 8](../../Day-08/report.md) |

## День 9

| Дата | Задача | Что сделано | Коммит | Проверка |
|---|---|---|---|---|
| 23.12 | Настройка рывка | Кулдаун 1,25 с | [73e28ac](https://github.com/mehachmen/GameDev-Practice/commit/73e28ac) | Есть в истории |
| 24.12 | Git LFS | Структура дня и правило для PNG | [5ff89ed](https://github.com/mehachmen/GameDev-Practice/commit/5ff89ed) | `git lfs ls-files` |
| 24.12 | Рывок, клиент | Запрос по `Q` и кнопке | [c85a181](https://github.com/mehachmen/GameDev-Practice/commit/c85a181) | [Лог одного игрока](../../Day-09/docs/roblox_dash_server_one_player.txt) |
| 24.12 | Рывок, сервер | Проверка кулдауна, состояния и лишних аргументов | [f1bebaa](https://github.com/mehachmen/GameDev-Practice/commit/f1bebaa) | Тот же лог. Два игрока не проверены |
| 24.12 | Godot | Host и Join через ENet | [b83823e](https://github.com/mehachmen/GameDev-Practice/commit/b83823e) | Не проверено |
| 24.12 | Unreal | Репликация здоровья и серверный RPC | [60216db](https://github.com/mehachmen/GameDev-Practice/commit/60216db) | [Лог PIE](../../Day-09/docs/unreal_pie_log.txt) |
| 24.12 | LibGDX | TCP-соединение, сеть не блокирует отрисовку | [71f5340](https://github.com/mehachmen/GameDev-Practice/commit/71f5340) | [Лог задержки](../../Day-09/docs/libgdx_delay_ok.txt) |
| 24.12 | Описание дня | Запуск, ограничения, результаты | [5774bb2](https://github.com/mehachmen/GameDev-Practice/commit/5774bb2), [3536b43](https://github.com/mehachmen/GameDev-Practice/commit/3536b43) | [Отчёт дня 9](../../Day-09/report.md) |
| 24.12 | Конфликт Git | Порт `7100` в `master`, `7111` в ветке, итог `7099` | [69383f1](https://github.com/mehachmen/GameDev-Practice/commit/69383f1), [be89f7e](https://github.com/mehachmen/GameDev-Practice/commit/be89f7e), [000a479](https://github.com/mehachmen/GameDev-Practice/commit/000a479), [9e10a78](https://github.com/mehachmen/GameDev-Practice/commit/9e10a78) | [Лог слияния](../../Day-09/docs/git_conflict_merge_log.txt) |
| 24.12 | Pull Request | Ветка `feature/network` слита в `master` | [e3cc205](https://github.com/mehachmen/GameDev-Practice/commit/e3cc205) | [PR #1](https://github.com/mehachmen/GameDev-Practice/pull/1) |
| 24.12 | Чистый клон и релиз | Запуск LibGDX из нового клона, релиз `v0.9.1` | [5a1e620](https://github.com/mehachmen/GameDev-Practice/commit/5a1e620) | [Запись запуска](../../Day-09/docs/clean_clone_libgdx_server.txt) |

## Подготовка к защите

| Дата | Задача | Что сделано | Коммит или ссылка | Проверка |
|---|---|---|---|---|
| 24.12 | Общий README | Описание практики и ссылки на дни | [2a393e3](https://github.com/mehachmen/GameDev-Practice/commit/2a393e3) | Есть на главной странице |
| 24.12 | Сборка PaperPractice | Исправлена привязка Esc: в UE 5.9 флаг `bExecuteWhenPaused` ставится самой привязке клавиши | [0b2657c](https://github.com/mehachmen/GameDev-Practice/commit/0b2657c) | После правки Shipping-сборка создана |
| 24.12 | Релиз со сборками | Архивы четырёх игр | [v1.0.0](https://github.com/mehachmen/GameDev-Practice/releases/tag/v1.0.0) | Архивы загружены. Чистая машина не проверена |

## Личный вклад

- Dodge the Creeps: сделана по туториалу Godot.
- Лягушка: своя идея, реализация по заданию и документации Godot.
- PaperPractice: свои спрайты, механики по заданию.
- CoinQuest: своя идея, реализация по заданию.
- ChaseObby: своя идея, механики по заданию, игра доведена до конца и опубликована.

## Самооценка

Шкала из задания: 0 — нет, 1 — частично, 2 — полностью. 

| Критерий | Балл | Почему | Что поднимет оценку |
|---|---|---|---|
| Работоспособность билда | 1 | Четыре сборки лежат в релизе | Нужно запустить на другом компьютере |
| Техническая глубина | 2 | State, Object Pool и Observer в ChaseObby, есть замеры | — |
| Владение материалом | 1 | Код описан, вопросы ещё не отрепетированы | Ответы |
| Сеть, Lua и Roblox | 1 | Сервер проверяет запрос, есть лог одного игрока | Тест Server & Clients на двух игроков |
| 2D-специфика | 1 | TileMap, слои, атлас и камера есть в коде | Объяснить их устно |
| Самостоятельность | 2 | Есть история, PR, README и журнал. Слабое место: дни 1–8 закоммичены крупно | — |
| **Итого** | **8 из 12** | | |

## Известные ограничения

- Синхронизация двух игроков в Godot не сделана, есть только код соединения.
- Рывок в Roblox проверен на одном игроке.
- Сборки не проверены на чистой машине.
- Сборки дней 1, 2 и 5 лежат и в Git, и в релизе. Правильное место для них — релиз.

## Дальнейшие шаги

1. Проверить рывок на двух игроках.
2. Добавить в Godot двух синхронизированных персонажей.
3. Делать небольшой коммит на каждую механику с первого дня проекта.
