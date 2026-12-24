# PaperPractice · день 9

Копия рабочего проекта дня 4. Карта `L_SideScroll`, герой, враг, HUD и ввод не пересобирались с нуля. Поверх копии добавлена сеть: сервер хранит здоровье и аптечки, клиент только просит `ServerUseItem`.

**Движок:** Unreal Engine 5.9, C++
**Основа:** `Day-04/PaperPractice`

## Сеть

- У героя `bReplicates = true` и `SetReplicateMovement(true)`
- `Health` и `KitCount` реплицируются, `OnRep_Health` обновляет полоску, текст и цвет спрайта
- `E` — аптечка, `R` — неверный предмет `FakeItem`
- Чужой герой перестаёт реплицироваться дальше 900 единиц
- GameState, враг и монеты помечены Always Relevant

## Запуск

Открыть `PaperPractice.uproject`. Play → Number of Players = 2, Net Mode = Play As Client.
