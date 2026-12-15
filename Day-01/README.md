# Dodge the Creeps

Учебный проект: 2D-игра «Увернись от крипов» по туториалу Godot «Ваша первая 2D игра». Персонаж двигается по полю и уворачивается от врагов как можно дольше. Счёт увеличивается каждую секунду, пока игрока не заденут.

**Движок:** Godot 4.5, C# (.NET 8)
**Автор:** Мазуренко Мария, группа РПО-1
**Туториал:** [Ваша первая 2D игра](https://docs.godotengine.org/ru/4.x/getting_started/first_2d_game/)
**Исходный код на C#:** [godotengine/godot-demo-projects](https://github.com/godotengine/godot-demo-projects/tree/master/mono/dodge_the_creeps)

Спрайты — Kenney, «Abstract Platformer» (CC0). Музыка — HorrorPen, «House In a Forest Loop» (CC-BY 3.0). Шрифт — Xolonium.

## Что умеет игра
- Движение стрелками или WASD, анимация ходьбы и взгляда вверх и вниз
- Случайный спавн трёх видов врагов: ходят, плавают, летают
- Счёт, сообщения «Get Ready» и «Game Over»
- Старт по кнопке Start, Enter или пробелу

## Состав проекта
| Сцена | Скрипт | Назначение |
|---|---|---|
| [Player.tscn](Player.tscn) | [Player.cs](Player.cs) | Игрок: движение, анимации, столкновение |
| [Mob.tscn](Mob.tscn) | [Mob.cs](Mob.cs) | Враг и выбор его анимации |
| [HUD.tscn](HUD.tscn) | [HUD.cs](HUD.cs) | Счёт, сообщения и кнопка Start |
| [Main.tscn](Main.tscn) | [Main.cs](Main.cs) | Поле, спавн врагов, очки и звук |

Спрайты и звуки лежат в [art/](art/), шрифт — в [fonts/](fonts/).

## Запуск готовой сборки
Собранная игра для Windows лежит в [doudge](doudge/). Запуск:

```
doudge\Doudge.exe
```

Рядом с `Doudge.exe` должны остаться `Doudge.pck` и папка `data_first_windows_x86_64`. Без них игра не запустится.

## Сборка из исходников
Нужны Godot 4.5 с поддержкой .NET и .NET SDK 8. Открыть папку проекта в Godot и нажать F5.

Повторный экспорт для Windows: Project → Export → Windows Desktop. Файл собирается в `doudge/Doudge.exe`.
