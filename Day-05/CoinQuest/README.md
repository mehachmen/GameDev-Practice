# CoinQuest

Учебный проект дня 5: 2D-платформер на LibGDX и Box2D. Астронавт бегает и прыгает по лунным платформам, собирает артефакты и избегает зомби. HUD показывает здоровье и счёт, пауза открывается по Esc или кнопке. Все артефакты — победа, нулевое здоровье — поражение.

**Движок:** LibGDX 1.14.2, Kotlin, Box2D
**Сборка:** JDK 17, Gradle Wrapper, IntelliJ IDEA 2026.3.2
**Автор:** Мазуренко Мария, группа РПО-1
**Задание:** День 5 · Кроссплатформенный 2D на LibGDX + Kotlin (GameDev Practice)

Спрайты героя, врага, артефакта, платформ и лунного фона лежат в [assets/raw/](assets/raw/) и [assets/images/](assets/images/). Атлас игры — `assets/images/game.atlas`. Интерфейс использует скин LibGDX в [assets/ui/](assets/ui/). Шрифт `hud.fnt` содержит кириллицу.

## Что умеет игра

- Движение влево и вправо (A/D или стрелки), прыжок (пробел, W или стрелка вверх)
- Гравитация, столкновения и приземление через Box2D. Прыжок срабатывает с коротким запасом после схода с края и с буфером нажатия
- Артефакт исчезает при касании и увеличивает счёт. Нужно собрать 5 артефактов
- Зомби патрулирует и при касании снимает здоровье. Всего 3 жизни
- HUD: полоска здоровья, счёт артефактов, пауза, экраны победы и поражения, кнопка «ОПЯТЬ!!»
- Камера следует за игроком по X и не выходит за границы уровня

## Состав проекта

| Файл | Назначение |
|---|---|
| [CoinQuest.kt](core/src/main/kotlin/ru/practice/coinquest/CoinQuest.kt) | Запуск, ввод, камера, пауза и перезапуск уровня |
| [Level.kt](core/src/main/kotlin/ru/practice/coinquest/Level.kt) | Мир Box2D, платформы, артефакты, фон и отрисовка |
| [Player.kt](core/src/main/kotlin/ru/practice/coinquest/Player.kt) | Астронавт: бег, прыжок, датчик ног и неуязвимость после удара |
| [Enemy.kt](core/src/main/kotlin/ru/practice/coinquest/Enemy.kt) | Зомби: патруль по X и разворот спрайта |
| [Hud.kt](core/src/main/kotlin/ru/practice/coinquest/Hud.kt) | Здоровье, счёт, пауза и экран результата |
| [Assets.kt](core/src/main/kotlin/ru/practice/coinquest/Assets.kt) | Атлас, лунный фон и скин интерфейса |
| [Constants.kt](core/src/main/kotlin/ru/practice/coinquest/Constants.kt) | Размер мира, скорость, прыжок и число артефактов |
| [GameState.kt](core/src/main/kotlin/ru/practice/coinquest/GameState.kt) | Состояния `Playing`, `Won`, `Lost` |
| [Lwjgl3Launcher.kt](lwjgl3/src/main/kotlin/ru/practice/coinquest/lwjgl3/Lwjgl3Launcher.kt) | Окно рабочего стола 1280×720 |

Исходные спрайты лежат в [assets/raw/](assets/raw/), фон — `assets/images/moon_background.png`, интерфейс — в [assets/ui/](assets/ui/).

## Запуск готовой сборки

Собранная игра для Windows лежит в [CoinQuest-win](CoinQuest-win/). Запуск:

```
CoinQuest-win\CoinQuest.exe
```

Рядом с `CoinQuest.exe` должны остаться `CoinQuest-1.0.0-win.jar` и папки `app` и `runtime`. В `runtime` уже лежит Java 17, отдельно её ставить не нужно. Без этих файлов игра не запустится.

## Сборка из исходников

Нужны JDK 17 и Gradle Wrapper. Сборка, запуск и упаковка `exe` рассчитаны на Java 17. Открыть папку `CoinQuest` в IntelliJ IDEA 2026.3.2 и дождаться синхронизации Gradle. Запуск из терминала:

```
gradlew.bat lwjgl3:run
```

Сборка JAR:

```
gradlew.bat lwjgl3:jar
java -jar lwjgl3\build\libs\CoinQuest-1.0.0.jar
```

Повторная упаковка для Windows:

```
gradlew.bat lwjgl3:packageWinX64
```

Архив появляется в `lwjgl3/build/construo/dist/CoinQuest-winX64.zip`. Его содержимое нужно положить в `CoinQuest-win/`. Папки `build/` и `.gradle/` в репозиторий не входят. Готовая игра в `CoinQuest-win/` в репозиторий входит.
