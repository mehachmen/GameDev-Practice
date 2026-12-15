using Godot;

// HUD живёт на CanvasLayer (layer = 1) и не едет за камерой.
// Он только рисует счёт и кнопки. Запускает игру сцена Main, подписанная на сигналы.
public partial class Hud : CanvasLayer
{
	[Signal] public delegate void StartPressedEventHandler();
	[Signal] public delegate void PausePressedEventHandler();
	[Signal] public delegate void ResumePressedEventHandler();
	[Signal] public delegate void PauseTogglePressedEventHandler();

	private Label _scoreLabel;
	private Label _messageLabel;
	private Button _startButton;
	private Button _resumeButton;
	private Button _pauseButton;
	private ColorRect _dim;
	private int _score;

	public override void _Ready()
	{
		_scoreLabel = GetNode<Label>("ScoreLabel");
		_messageLabel = GetNode<Label>("MessageLabel");
		_startButton = GetNode<Button>("StartButton");
		_resumeButton = GetNode<Button>("ResumeButton");
		_pauseButton = GetNode<Button>("PauseButton");
		_dim = GetNode<ColorRect>("Dim");

		// Button.Pressed пробрасываем своим сигналом — HUD не знает про уровень.
		_startButton.Pressed += OnStartPressed;
		_resumeButton.Pressed += OnResumePressed;
		_pauseButton.Pressed += OnPausePressed;
		SetState(GameState.Menu);
	}

	public override void _UnhandledInput(InputEvent @event)
	{
		if (@event.IsActionPressed("pause"))
		{
			EmitSignal(SignalName.PauseTogglePressed);
			GetViewport().SetInputAsHandled();
		}
	}

	public void AddScore(int amount)
	{
		_score += amount;
		_scoreLabel.Text = $"Счёт: {_score}";
	}

	public void ResetScore()
	{
		_score = 0;
		_scoreLabel.Text = "Счёт: 0";
	}

	public void SetState(GameState state)
	{
		switch (state)
		{
			case GameState.Menu:
				_messageLabel.Text = "Лягушка. Прыгай по платформам и собирай монеты";
				_messageLabel.Show();
				_startButton.Text = "Старт";
				_startButton.Show();
				_resumeButton.Hide();
				_pauseButton.Hide();
				_dim.Show();
				break;
			case GameState.Playing:
				_messageLabel.Hide();
				_startButton.Hide();
				_resumeButton.Hide();
				_pauseButton.Show();
				_dim.Hide();
				break;
			case GameState.Paused:
				_messageLabel.Text = "Пауза";
				_messageLabel.Show();
				_startButton.Hide();
				_resumeButton.Show();
				_pauseButton.Hide();
				_dim.Show();
				break;
			case GameState.GameOver:
				_messageLabel.Text = $"Конец игры\nСчёт: {_score}";
				_messageLabel.Show();
				_startButton.Text = "Ещё раз";
				_startButton.Show();
				_resumeButton.Hide();
				_pauseButton.Hide();
				_dim.Show();
				break;
			case GameState.Complete:
				_messageLabel.Text = "Это все. Можно выходить. Лягушка выполнила свое предназначение и теперь должна самоуничтожится";
				_messageLabel.Show();
				_startButton.Text = "Старт";
				_startButton.Show();
				_resumeButton.Hide();
				_pauseButton.Hide();
				_dim.Show();
				break;
		}
	}

	private void OnStartPressed()
	{
		EmitSignal(SignalName.StartPressed);
	}

	private void OnResumePressed()
	{
		EmitSignal(SignalName.ResumePressed);
	}

	private void OnPausePressed()
	{
		EmitSignal(SignalName.PausePressed);
	}
}
