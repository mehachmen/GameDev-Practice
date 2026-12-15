using Godot;

// Монета — Area2D: сквозь неё проходят, но касание ловится сигналом.
// Сама никого не ищет (monitoring = false), её можно заметить (monitorable = true).
public partial class Coin : Area2D
{
	[Signal] public delegate void CollectedEventHandler(int amount);

	[Export] public int Value { get; set; } = 10;

	private bool _taken;

	public override void _Ready()
	{
		// Слой coins = 4-й бит = 8. Маска пустая: монета никого не толкает.
		CollisionLayer = 8;
		CollisionMask = 0;
		Monitoring = false;
		Monitorable = true;
		// body_entered подключён в коде. С monitoring = false он молчит,
		// пока сенсор игрока не заберёт монету через Collect().
		BodyEntered += OnBodyEntered;
	}

	private void OnBodyEntered(Node2D body)
	{
		if (body is Player)
			Collect();
	}

	public void Collect()
	{
		if (_taken)
			return;

		_taken = true;
		EmitSignal(SignalName.Collected, Value);
		QueueFree();
	}
}
