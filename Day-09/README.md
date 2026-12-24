# День 9. Сети и Git

Клиент отправляет только намерение. Сервер проверяет запрос и сам меняет состояние. В этом дне та же модель собрана в Roblox, Godot 4, Unreal и LibGDX, а рядом лежит порядок работы с Git.

Тема продолжается от прошлых дней: Roblox — ChaseObby из дня 8, Godot — «Лягушки» из дня 2, Unreal — PaperPractice из дней 3–4, LibGDX — CoinQuest из дня 5.

![Проверка задержки LibGDX: клиент и сервер CoinQuest](docs/libgdx_delay_ok.png)

## Что реализовано

| Часть | Состояние |
|---|---|
| Roblox | Клиент шлёт `RequestDash`. По логу одного игрока сервер проверяет кулдаун и лишний аргумент. Проверка на двух игроков ещё не закрыта |
| Godot | Host/Join по ENet, порт из `godot/settings.gd`. Синхронизация игроков ещё не закрыта |
| Unreal | Копия PaperPractice: репликация здоровья и аптечек, `ServerUseItem`, relevancy |
| LibGDX | Копия CoinQuest: TCP через `Gdx.net`, очередь сообщений, проверка `F` при задержке 3000 мс |
| Git | Ветка `feature/network`, конфликт `PORT` решён, PR #1 слит в `master`, тег и Release `v0.9.1`. Чистый клон запустил LibGDX-сервер |

Подробный журнал с ссылками на логи лежит в [report.md](report.md).

## Версии

| Инструмент | Версия |
|---|---|
| Godot | 4.5, рендерер GL Compatibility |
| Unreal Engine | 5.9, проект `unreal/PaperPractice/PaperPractice.uproject` |
| Java | JDK 17 |
| LibGDX | 1.14.2, Kotlin, Gradle Wrapper |
| Git LFS | нужен для `*.png` |

## Запуск

Клонировать репозиторий нужно вместе с Git LFS. Если LFS не установлен, PNG скачаются как текстовые указатели, и картинки не откроются.

```
git lfs install
git clone <url>
cd GameDev-Practice
git lfs pull
```

### Windows

Godot, из папки `Day-09/godot`:

```
godot --path .
```

Либо открыть `project.godot` в редакторе Godot 4.5. Сервер: кнопка Host или аргумент `--server`. Клиент: Join или `--join=127.0.0.1`. Порт всегда `7099` из `settings.gd`.

Unreal: открыть `Day-09/unreal/PaperPractice/PaperPractice.uproject`. Play → Number of Players = 2, Net Mode = Play As Client.

LibGDX, из папки `Day-09/libgdx`:

```
chcp 65001
.\gradlew.bat lwjgl3:run --args="--server --delay-ms=3000"
.\gradlew.bat lwjgl3:run --args="--join=127.0.0.1"
```

Roblox: открыть место ChaseObby в Roblox Studio. Клиентский скрипт лежит в [roblox/DashClient.luau](roblox/DashClient.luau), серверный — в [roblox/DashServer.luau](roblox/DashServer.luau).

### Linux

Godot:

```
godot --path Day-09/godot
```

LibGDX:

```
cd Day-09/libgdx
./gradlew lwjgl3:run --args="--server --delay-ms=3000"
./gradlew lwjgl3:run --args="--join=127.0.0.1"
```

Unreal на Linux открывается тем же `.uproject`, если установлен Unreal Engine 5.9.

### macOS

Godot:

```
godot --path Day-09/godot
```

LibGDX:

```
cd Day-09/libgdx
./gradlew lwjgl3:run --args="--server --delay-ms=3000"
./gradlew lwjgl3:run --args="--join=127.0.0.1"
```

Unreal на macOS открывается тем же `.uproject`, если установлен Unreal Engine 5.9.

## Управление

| Движок | Действие | Клавиша |
|---|---|---|
| Roblox | Дэш | `Q` или кнопка «Рывок (Q)» |
| Godot | Host / Join | кнопки меню |
| Unreal | Ходьба, прыжок, удар | A/D, пробел, F |
| Unreal | Аптечка / неверный предмет | `E` / `R` |
| Unreal | Пауза | Esc |
| LibGDX | Ходьба, прыжок, пауза | A/D, пробел, Esc |
| LibGDX | Проверка задержки на клиенте | `F` |

## Технические решения

- Roblox: клиент вызывает `RequestDash:FireServer()` без аргументов и ждёт ответ 2 секунды. Сервер проверяет персонажа, здоровье, землю, кулдаун и лишние аргументы
- Godot: `NetworkManager` создаёт `ENetMultiplayerPeer`, порт читается только из `settings.gd`
- Unreal: у героя `bReplicates` и `SetReplicateMovement(true)`, `Health` и `KitCount` идут через `DOREPLIFETIME`, серверные RPC проверяют `HasAuthority()`
- LibGDX: сокеты открывает `Gdx.net`, сеть работает в отдельных потоках, `render()` забирает очередь через `poll()`

## Ограничения

- Серверный дэш Roblox проверен логом одного игрока. Проверка Server & Clients на двух игроков ещё не закрыта
- Godot пока поднимает соединение. Два персонажа, `@rpc`, Spawner и Synchronizer ещё не собраны
- В LibGDX на проверенном скрине видна задержка `F`. Сбор артефакта на том скрине не показан
- Старый черновик `unreal/PaperNet.uproject` не является рабочей копией. Рабочий проект — `unreal/PaperPractice`
- Конфликт Git по `settings.gd` решён, порт снова `7099`. PR: https://github.com/mehachmen/GameDev-Practice/pull/1
- Release `v0.9.1`: https://github.com/mehachmen/GameDev-Practice/releases/tag/v0.9.1. Архив сборки к релизу не приложен
- Сборки и архивы в Git не кладутся. В `godot/` пока нет `export_presets.cfg`
- Roblox на двух игроков и синхронизация Godot ещё не закрыты

## Git LFS

Все `*.png` идут через Git LFS. Правило записано в корневом [`.gitattributes`](../.gitattributes). После клонирования выполните `git lfs pull`. Архивы сборок в LFS тоже не кладутся: их место только в GitHub Release.

Папки `build/`, `.gradle/`, `.godot/`, `Binaries/`, `Intermediate/` и `Saved/` закрыты `.gitignore`.

## Экспорт Godot

Сейчас в `godot/` ещё нет `export_presets.cfg`. Когда пресеты появятся:

1. Открыть `Day-09/godot` в Godot 4.5
2. Project → Export → добавить пресеты Windows Desktop, Linux и macOS
3. Export Project в папку вне репозитория, например `../releases/`
4. Сложить экспорт в zip
5. Zip прикрепить только к GitHub Release

Архивы сборок не добавлять ни в Git, ни в LFS.
