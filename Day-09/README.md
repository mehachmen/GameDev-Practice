# День 9. Сети и Git

Учебный каркас дня 9: сеть в Roblox, Godot 4, Unreal и LibGDX плюс порядок в Git. Главное правило: клиент отправляет только намерение, сервер проверяет запрос и меняет состояние.

Тема продолжается от прошлых дней: Roblox — ChaseObby из дня 8, Godot — «Лягушка» из дня 2, Unreal — PaperPractice из дней 3–4, LibGDX — CoinQuest из дня 5.

## Состав

| Папка или файл | Назначение |
|---|---|
| [roblox/](roblox/) | Место и скрипты Roblox |
| [godot/](godot/) | Проект Godot 4. Порт сети задаётся в [godot/settings.gd](godot/settings.gd) |
| [unreal/](unreal/) | Проект Unreal |
| [libgdx/](libgdx/) | Копия CoinQuest дня 5 с TCP через Gdx.net, порт 7109 |
| [docs/](docs/) | Логи проверок для отчёта, файлы `.txt` |
| [report.md](report.md) | Журнал лабораторных |
| [DashConfig.lua](DashConfig.lua) | Серверные числа дэша ChaseObby |

Игра Godot обязана читать порт из `godot/settings.gd`. Сейчас там `const PORT := 7099`.

## Запуск

Unreal: открыть `unreal/PaperPractice/PaperPractice.uproject`.
LibGDX: из `libgdx/` выполнить `.\gradlew.bat lwjgl3:run --args="--server"` и отдельно клиент `--join=127.0.0.1`.
Для клонирования репозитория нужен Git LFS.

## Проверка

Отметки «проверено» стоят только в [report.md](report.md) после настоящего прогона.
