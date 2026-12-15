using Godot;

// Домашка: враг — RigidBody2D. Его двигает движок (гравитация и отскок),
// а не наш Velocity. Позицию напрямую не пишем, кроме респауна в _IntegrateForces.
public partial class Enemy : RigidBody2D
{
	[Signal] public delegate void HitEventHandler();

	private Vector2 _spawn;
	private double _nudgeIn;

	public override void _Ready()
	{
		// Слой enemies (3) = бит 4. Маска walls + player, чтобы падал на пол
		// и касание игрока вообще случилось.
		CollisionLayer = 4;
		CollisionMask = 3;
		ContactMonitor = true;
		MaxContactsReported = 8;
		LockRotation = true;
		CanSleep = false;
		ContinuousCd = CcdMode.CastShape;
		Freeze = true;
		_spawn = GlobalPosition;
		BodyEntered += OnBodyEntered;
	}

	public override void _PhysicsProcess(double delta)
	{
		if (Freeze)
			return;

		// Если застрял на полке — снова подбрасываем, чтобы он продолжал прыгать по уровню.
		_nudgeIn -= delta;
		if (LinearVelocity.Length() < 60f && _nudgeIn <= 0.0)
		{
			float side = GD.Randf() > 0.5f ? 90f : -90f;
			ApplyCentralImpulse(new Vector2(side, -160f));
			_nudgeIn = 1.4;
		}
	}

	public override void _IntegrateForces(PhysicsDirectBodyState2D state)
	{
		// Упал мимо уровня — снова сверху. Transform у RigidBody меняем только здесь.
		if (state.Transform.Origin.Y > 640f)
		{
			float x = (float)GD.RandRange(64, 1400);
			state.Transform = new Transform2D(0, new Vector2(x, -40));
			state.LinearVelocity = new Vector2((float)GD.RandRange(-120, 120), 40);
		}
	}

	private void OnBodyEntered(Node body)
	{
		if (body is Player)
			EmitSignal(SignalName.Hit);
	}

	public void Activate()
	{
		Freeze = true;
		LinearVelocity = Vector2.Zero;
		AngularVelocity = 0f;
		GlobalPosition = _spawn;
		_nudgeIn = 0.6;
		Freeze = false;
		ApplyCentralImpulse(new Vector2((float)GD.RandRange(-80, 80), 0));
	}

	public void Deactivate()
	{
		Freeze = true;
		LinearVelocity = Vector2.Zero;
		GlobalPosition = _spawn;
	}
}
