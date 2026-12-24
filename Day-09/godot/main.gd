extends Control

# Menu for host/join. Command line: --server or --join=IP

@onready var _menu: VBoxContainer = $Menu
@onready var _ip_edit: LineEdit = $Menu/IpEdit
@onready var _status: Label = $Menu/StatusLabel
@onready var _session: ColorRect = $SessionPanel
@onready var _session_label: Label = $SessionPanel/SessionLabel


func _ready() -> void:
	NetworkManager.status_changed.connect(_on_status_changed)
	NetworkManager.session_started.connect(_on_session_started)
	NetworkManager.session_ended.connect(_on_session_ended)
	_show_menu("Нажмите Host или Join. Порт берётся из settings.gd.")
	_apply_cmdline()


func _apply_cmdline() -> void:
	var args := OS.get_cmdline_user_args()
	if args.has("--server"):
		NetworkManager.host_game()
		return
	for arg in args:
		if arg.begins_with("--join="):
			NetworkManager.join_game(arg.substr("--join=".length()))
			return


func _on_host_pressed() -> void:
	NetworkManager.host_game()


func _on_join_pressed() -> void:
	NetworkManager.join_game(_ip_edit.text)


func _on_disconnect_pressed() -> void:
	NetworkManager.disconnect_game()


func _on_status_changed(text: String) -> void:
	_status.text = text
	_session_label.text = text


func _on_session_started() -> void:
	_menu.visible = false
	_session.visible = true
	if NetworkManager.is_hosting:
		_session_label.text = "Сервер запущен. Ждём второго игрока."
	else:
		_session_label.text = "Клиент подключён."


func _on_session_ended(_reason: String) -> void:
	_show_menu(_status.text)


func _show_menu(text: String) -> void:
	_menu.visible = true
	_session.visible = false
	_status.text = text
