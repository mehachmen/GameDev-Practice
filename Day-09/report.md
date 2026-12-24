# День 9. Журнал лабораторных

В отчёте только то, что подтверждено присланными логами и скринами. Остальное помечено как непроверенное.

## 1. Roblox: RemoteEvent с серверной проверкой

Частично проверено по логу студента [docs/roblox_dash_server_one_player.txt](docs/roblox_dash_server_one_player.txt)
и скрину [docs/roblox_dash_server_one_player.png](docs/roblox_dash_server_one_player.png).
Сервер принял дэш игрока `mehachmem (2816642142)`, сразу отклонил повтор из‑за кулдауна,
через несколько секунд снова разрешил дэш и снова отклонил повтор.
После `FireServer("hack")` сервер ответил `лишний аргумент`, эта же надпись видна на клиенте.
В логе только один `UserId`. Второго игрока, двух разных `UserId` и независимых кулдаунов нет.
Проверка Server & Clients на двух игроков ещё не закрыта.

## 2. Godot: два игрока в локальной сети

Не проверено. Код соединения лежит в [godot/](godot/). Порт читается из `godot/settings.gd`: `const PORT := 7099`. Лог Host/Join и синхронизация игроков не присланы.

## 3. Unreal: репликация здоровья и RPC

Проверено по логу студента в [docs/unreal_pie_log.txt](docs/unreal_pie_log.txt),
скрину двух окон [docs/unreal_pie_two_windows.png](docs/unreal_pie_two_windows.png)
и скрину после расхождения [docs/unreal_pie_relevancy.png](docs/unreal_pie_relevancy.png).
На первом скрине оба окна видят карту дня 4, двух героев, врага и HUD.
В логе есть успешная аптечка, отказ при полном здоровье, отказ по кулдауну и отказ `FakeItem`.
На скрине relevancy окна разошлись: в каждом виден свой герой, второй герой не рисуется.
В большом окне враг остаётся, он Always Relevant.
По скрину нельзя отдельно доказать, что пропавший герой скрыт именно cull, а не ушёл за край камеры.

## 4. Git: ветка, конфликт, LFS и репозиторий

Конфликт проверен по логу студента [docs/git_conflict_merge_log.txt](docs/git_conflict_merge_log.txt)
и скрину 3-way Merge Editor [docs/git_conflict_3way.png](docs/git_conflict_3way.png).
На `master` порт стал `7100`, на `feature/network` — `7111`.
`git merge master` дал конфликт в `Day-09/godot/settings.gd`.
В результате оставлен `const PORT := 7099`. Merge-коммит `000a479` имеет двух родителей: `be89f7e` и `69383f1`.
Клиентский коммит дэша — `c85a181`, серверный — `f1bebaa`.
`.gitattributes` закоммичен в `5ff89ed`. `git lfs ls-files` показывает PNG дня 9, включая скрины в `docs/`.
`git check-ignore -v` подтвердил правила для `Day-09/godot/.godot`, `Day-09/libgdx/build/out`, `Day-09/libgdx/.gradle/x` и `Day-09/unreal/PaperPractice/Saved/Logs/x.log`.
Pull Request, новый тег, Release и чистый клон ещё не выполнялись. Тег `v0.9.0` уже занят коммитом `6b0611e`, его нельзя ставить повторно.

## 5. LibGDX: TCP, очередь и render без ожидания

Проверено по скрину студента [docs/libgdx_delay_ok.png](docs/libgdx_delay_ok.png)
и логу [docs/libgdx_delay_ok.txt](docs/libgdx_delay_ok.txt).
Сервер слушал порт 7109 с задержкой 3000 мс и принял клиента.
Клиент получил `WELCOME` и `STATE`, отправил `DELAY`, через 3313 мс пришёл `DELAY_OK`.
За время ожидания клиент отрисовал 167 кадров, FPS был 51, max delta 0.023 с.
Окно не зависло: 167 кадров за 3.3 с и max delta 0.023 с далеки от паузы в 3 секунды.
Сбор артефакта на этом скрине не показан: HUD остался `Артефакты: 0 / 5`.
Предыдущий ложный таймаут сохранён в [docs/libgdx_client_timeout.txt](docs/libgdx_client_timeout.txt).

## Чек-лист

Отмечено только то, что подтверждено логом, скрином или командой проверки.

| Пункт | Статус |
|---|---|
| Roblox: remote в ReplicatedStorage | Проверено в открытом месте ChaseObby: `ReplicatedStorage.RequestDash` |
| Roblox: сервер проверяет аргументы, состояние, кулдаун | Частично: лог одного игрока показал кулдаун и `лишний аргумент`. Два игрока не проверены |
| Roblox: клиент переживает отсутствие ответа | Не проверено после появления сервера |
| Godot: сигналы, `@rpc`, проверка отправителя, Spawner, Synchronizer, authority | Не проверено. Есть только Host/Join в коде, лог запуска не прислан |
| Unreal: `bReplicates`, `DOREPLIFETIME`, RPC с `HasAuthority`, relevancy | Проверено логами и скринами PIE, с оговоркой про cull |
| LibGDX: сеть не блокирует render | Проверено логом задержки: 167 кадров за 3313 мс |
| Git: feature-ветка, атомарные коммиты клиента и сервера | Проверено: `feature/network`, `c85a181`, `f1bebaa` |
| Git: конфликт решён | Проверено merge-коммитом `000a479` и скрином 3-way редактора |
| Git: PR | Не сделано |
| `.gitignore` | Проверено `git check-ignore -v` |
| LFS | Проверено: `.gitattributes` в истории, `git lfs ls-files` показывает PNG дня 9 |
| Тег и релиз | Не сделано. Имя `v0.9.0` уже занято |
| Чистый клон и ссылки README в инкогнито | Не сделано |
