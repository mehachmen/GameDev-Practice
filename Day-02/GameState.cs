// Состояния игры. Одновременно возможно только одно —
// поэтому enum, а не пачка bool (isPlaying && !isGameOver && !isPaused).
// Menu / Playing / GameOver — чекпоинт Дня 2.
// Paused — домашка: пауза через GetTree().Paused.
public enum GameState
{
	Menu,
	Playing,
	Paused,
	GameOver,
	Complete
}
