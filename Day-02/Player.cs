using Godot;

// Игрок — CharacterBody2D: ходим кодом через Velocity + MoveAndSlide().
// В Дне 1 это был Area2D и Position += velocity * delta (топ-даун).
// Для платформера нужно другое тело: физика не даёт пройти сквозь пол,
// а прыжок и гравитацию задаём мы сами.
public partial class Player : CharacterBody2D
{
	[Export] public float Speed { get; set; } = 260f;
	[Export] public float JumpVelocity { get; set; } = -560f;

	[Signal] public delegate void HitEventHandler();

	private AnimatedSprite2D _anim;
	private float _gravity;
	private bool _alive;

	public override void _Ready()
	{
		// Слой player (2), маска walls (1) + enemies (3) = биты 1|4 = 5.
		// Монеты в маске нет: их не толкаем, а подбираем отдельным Area2D.
		CollisionLayer = 2;
		CollisionMask = 5;

		_gravity = (float)ProjectSettings.GetSetting("physics/2d/default_gravity").AsDouble();
		_anim = GetNode<AnimatedSprite2D>("AnimatedSprite2D");
		_anim.Animation = "idle";
		GetNode<Area2D>("CoinSensor").AreaEntered += OnCoinSensorAreaEntered;

		Hide();
		_alive = false;
		SetShapesEnabled(false);
	}

	public override void _PhysicsProcess(double delta)
	{
		if (!_alive)
			return;

		float dir = 0f;
		if (Input.IsActionPressed("move_right"))
			dir += 1f;
		if (Input.IsActionPressed("move_left"))
			dir -= 1f;

		// Гравитация — приращение за кадр, поэтому delta нужен.
		// Сам MoveAndSlide() delta уже учитывает, второй раз Velocity не умножаем.
		if (!IsOnFloor())
			Velocity += new Vector2(0, _gravity * (float)delta);

		bool jumpPressed = Input.IsActionJustPressed("jump") || Input.IsActionJustPressed("move_up");
		if (jumpPressed && IsOnFloor())
			Velocity = new Vector2(Velocity.X, JumpVelocity);

		// Отпустили прыжок раньше — прыжок короче, так проще целиться в платформы.
		if ((Input.IsActionJustReleased("jump") || Input.IsActionJustReleased("move_up")) && Velocity.Y < 0f)
			Velocity = new Vector2(Velocity.X, Velocity.Y * 0.45f);

		Velocity = new Vector2(dir * Speed, Velocity.Y);
		MoveAndSlide();

		// Спрайт нарисован влево, поэтому вправо его зеркалим.
		if (dir < 0f)
			_anim.FlipH = false;
		else if (dir > 0f)
			_anim.FlipH = true;

		UpdateAnimation();

		// CharacterBody2D не шлёт body_entered. Врагов ищем среди слайдов после движения.
		for (int i = 0; i < GetSlideCollisionCount(); i++)
		{
			GodotObject collider = GetSlideCollision(i).GetCollider();
			if (collider is Enemy)
			{
				OnHit();
				break;
			}
		}
	}

	private void UpdateAnimation()
	{
		string anim;
		if (!IsOnFloor())
			anim = "jump";
		else if (Mathf.Abs(Velocity.X) > 20f)
			anim = "default";
		else
			anim = "idle";

		if (_anim.Animation != anim || !_anim.IsPlaying())
			_anim.Play(anim);
	}

	// Монета: monitoring = false, её «слышит» этот сенсор (monitorable = true).
	private void OnCoinSensorAreaEntered(Area2D area)
	{
		if (area is Coin coin)
			coin.Collect();
	}

	public void Start(Vector2 position)
	{
		Position = position;
		Velocity = Vector2.Zero;
		_alive = true;
		_anim.Play("idle");
		Show();
		SetShapesEnabled(true);
	}

	public void Vanish()
	{
		_alive = false;
		Hide();
		SetShapesEnabled(false);
	}

	private void OnHit()
	{
		if (!_alive)
			return;

		_alive = false;
		Hide();
		EmitSignal(SignalName.Hit);
		SetShapesEnabled(false);
	}

	private void SetShapesEnabled(bool enabled)
	{
		GetNode<CollisionShape2D>("CollisionShape2D")
			.SetDeferred(CollisionShape2D.PropertyName.Disabled, !enabled);
		GetNode<CollisionShape2D>("CoinSensor/CollisionShape2D")
			.SetDeferred(CollisionShape2D.PropertyName.Disabled, !enabled);
	}
}
