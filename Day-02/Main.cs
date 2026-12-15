using Godot;

// Дирижёр уровня. Подписан на Player.Hit и Hud.StartPressed.
// Три тела физики на этой сцене:
//   TileMapLayer — StaticBody2D (пол и стены, сами не двигаются)
//   Enemy       — RigidBody2D  (падает и отскакивает сам)
//   Player      — CharacterBody2D (бегает и прыгает по нашему Velocity)
public partial class Main : Node
{
	private Player _player;
	private Hud _hud;
	private Marker2D _startPosition;
	private Node2D _coinSpawns;
	private Node2D _coins;
	private Node2D _enemies;
	private AudioStreamPlayer _gameOverSfx;
	private PackedScene _coinScene;
	private int _coinsLeft;
	private GameState _state = GameState.Menu;

	public override void _Ready()
	{
		_player = GetNode<Player>("Player");
		_hud = GetNode<Hud>("HUD");
		_startPosition = GetNode<Marker2D>("StartPosition");
		_coinSpawns = GetNode<Node2D>("CoinSpawns");
		_coins = GetNode<Node2D>("Coins");
		_enemies = GetNode<Node2D>("Enemies");
		_gameOverSfx = GetNode<AudioStreamPlayer>("GameOverSfx");
		_coinScene = GD.Load<PackedScene>("res://coin.tscn");

		_player.Hit += OnPlayerHit;
		_hud.StartPressed += NewGame;
		_hud.PausePressed += OnPause;
		_hud.ResumePressed += OnResume;
		_hud.PauseTogglePressed += OnPauseToggle;

		foreach (Node child in _enemies.GetChildren())
		{
			if (child is Enemy enemy)
				enemy.Hit += OnPlayerHit;
		}

		SpawnCoins();
		SetState(GameState.Menu);
	}

	private void NewGame()
	{
		_hud.ResetScore();
		SpawnCoins();

		foreach (Node child in _enemies.GetChildren())
		{
			if (child is Enemy enemy)
				enemy.Activate();
		}

		_player.Start(_startPosition.Position);
		SetState(GameState.Playing);
	}

	private void OnPlayerHit()
	{
		if (_state != GameState.Playing)
			return;

		foreach (Node child in _enemies.GetChildren())
		{
			if (child is Enemy enemy)
				enemy.CallDeferred(Enemy.MethodName.Deactivate);
		}

		_gameOverSfx.Play();
		SetState(GameState.GameOver);
	}

	private void OnCoinCollected(int amount)
	{
		if (_state != GameState.Playing)
			return;

		_hud.AddScore(amount);
		_coinsLeft--;
		if (_coinsLeft <= 0)
			CallDeferred(MethodName.OnAllCoinsCollected);
	}

	private void OnAllCoinsCollected()
	{
		if (_state != GameState.Playing)
			return;

		foreach (Node child in _enemies.GetChildren())
		{
			if (child is Enemy enemy)
				enemy.Deactivate();
		}

		_player.Vanish();
		SetState(GameState.Complete);
	}

	private void OnPause()
	{
		if (_state == GameState.Playing)
			SetState(GameState.Paused);
	}

	private void OnResume()
	{
		if (_state == GameState.Paused)
			SetState(GameState.Playing);
	}

	private void OnPauseToggle()
	{
		if (_state == GameState.Playing)
			SetState(GameState.Paused);
		else if (_state == GameState.Paused)
			SetState(GameState.Playing);
	}

	private void SetState(GameState newState)
	{
		_state = newState;
		_hud.SetState(newState);

		switch (newState)
		{
			case GameState.Menu:
				GetTree().Paused = false;
				break;
			case GameState.Playing:
				GetTree().Paused = false;
				break;
			case GameState.Paused:
				// Домашка: вся игра замирает, HUD с process_mode = Always остаётся живым.
				GetTree().Paused = true;
				break;
			case GameState.GameOver:
			case GameState.Complete:
				GetTree().Paused = false;
				break;
		}
	}

	private void SpawnCoins()
	{
		foreach (Node child in _coins.GetChildren())
			child.QueueFree();

		_coinsLeft = 0;
		foreach (Node child in _coinSpawns.GetChildren())
		{
			Marker2D mark = child as Marker2D;
			if (mark == null)
				continue;

			Coin coin = _coinScene.Instantiate<Coin>();
			coin.Collected += OnCoinCollected;
			_coins.AddChild(coin);
			coin.GlobalPosition = mark.GlobalPosition;
			_coinsLeft++;
		}
	}
}
