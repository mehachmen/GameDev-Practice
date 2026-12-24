extends Node

# Host and join through ENet. The port always comes from settings.gd.

const Settings := preload("res://settings.gd")
const CONNECT_TIMEOUT_SEC := 5.0
const MAX_CLIENTS := 1

signal status_changed(text: String)
signal session_started
signal session_ended(reason: String)

var is_hosting := false
var is_joining := false

var _timeout_left := 0.0


func _ready() -> void:
	multiplayer.peer_connected.connect(_on_peer_connected)
	multiplayer.peer_disconnected.connect(_on_peer_disconnected)
	multiplayer.connected_to_server.connect(_on_connected_to_server)
	multiplayer.connection_failed.connect(_on_connection_failed)
	multiplayer.server_disconnected.connect(_on_server_disconnected)
	status_changed.connect(func(text: String) -> void: print("[Network] ", text))


func _process(delta: float) -> void:
	if not is_joining or _timeout_left <= 0.0:
		return
	_timeout_left -= delta
	if _timeout_left <= 0.0:
		_fail_and_reset("Таймаут подключения")


func host_game() -> void:
	if _has_live_peer():
		status_changed.emit("Сначала отключитесь")
		return

	var peer := ENetMultiplayerPeer.new()
	var err := peer.create_server(Settings.PORT, MAX_CLIENTS)
	if err != OK:
		status_changed.emit("Не удалось поднять сервер: %s" % error_string(err))
		return

	multiplayer.multiplayer_peer = peer
	is_hosting = true
	is_joining = false
	_timeout_left = 0.0
	status_changed.emit("Сервер слушает порт %d" % Settings.PORT)
	session_started.emit()


func join_game(ip: String) -> void:
	if _has_live_peer():
		status_changed.emit("Сначала отключитесь")
		return

	var host_ip := ip.strip_edges()
	if host_ip.is_empty():
		status_changed.emit("Введите IP сервера")
		return

	var peer := ENetMultiplayerPeer.new()
	var err := peer.create_client(host_ip, Settings.PORT)
	if err != OK:
		status_changed.emit("Не удалось начать подключение: %s" % error_string(err))
		return

	multiplayer.multiplayer_peer = peer
	is_hosting = false
	is_joining = true
	_timeout_left = CONNECT_TIMEOUT_SEC
	status_changed.emit("Подключение к %s:%d…" % [host_ip, Settings.PORT])


func disconnect_game() -> void:
	_reset_peer()
	status_changed.emit("Отключено")
	session_ended.emit("local_disconnect")


func _has_live_peer() -> bool:
	return multiplayer.multiplayer_peer != null and not (multiplayer.multiplayer_peer is OfflineMultiplayerPeer)


func _reset_peer() -> void:
	if multiplayer.multiplayer_peer != null:
		multiplayer.multiplayer_peer.close()
	multiplayer.multiplayer_peer = OfflineMultiplayerPeer.new()
	is_hosting = false
	is_joining = false
	_timeout_left = 0.0


func _fail_and_reset(reason: String) -> void:
	_reset_peer()
	status_changed.emit(reason)
	session_ended.emit(reason)


func _on_peer_connected(id: int) -> void:
	status_changed.emit("Пир подключился: %d" % id)


func _on_peer_disconnected(id: int) -> void:
	status_changed.emit("Пир отключился: %d" % id)


func _on_connected_to_server() -> void:
	is_joining = false
	_timeout_left = 0.0
	status_changed.emit("Подключились, id=%d" % multiplayer.get_unique_id())
	session_started.emit()


func _on_connection_failed() -> void:
	_fail_and_reset("Не удалось подключиться")


func _on_server_disconnected() -> void:
	_fail_and_reset("Сервер отключился")
