extends SceneTree

func _init() -> void:
	var code := _build()
	quit(code)

func _build() -> int:
	var tex: Texture2D = load("res://art/tiles.png")
	if tex == null:
		push_error("tiles.png is not imported")
		return 1

	var tileset := TileSet.new()
	tileset.tile_size = Vector2i(32, 32)
	tileset.add_physics_layer()
	tileset.set_physics_layer_collision_layer(0, 1)
	tileset.set_physics_layer_collision_mask(0, 7)

	tileset.add_terrain_set()
	tileset.set_terrain_set_mode(0, TileSet.TERRAIN_MODE_MATCH_SIDES)
	tileset.add_terrain(0)
	tileset.set_terrain_name(0, 0, "Ground")
	tileset.set_terrain_color(0, 0, Color(0.45, 0.72, 0.28))

	var src := TileSetAtlasSource.new()
	src.texture = tex
	src.texture_region_size = Vector2i(32, 32)
	tileset.add_source(src, 0)

	for i in 16:
		var coords := Vector2i(i % 4, int(i / 4.0))
		src.create_tile(coords)
		var data := src.get_tile_data(coords, 0)
		data.terrain_set = 0
		data.terrain = 0
		data.set_terrain_peering_bit(TileSet.CELL_NEIGHBOR_RIGHT_SIDE, 0 if (i & 1) != 0 else -1)
		data.set_terrain_peering_bit(TileSet.CELL_NEIGHBOR_BOTTOM_SIDE, 0 if (i & 2) != 0 else -1)
		data.set_terrain_peering_bit(TileSet.CELL_NEIGHBOR_LEFT_SIDE, 0 if (i & 4) != 0 else -1)
		data.set_terrain_peering_bit(TileSet.CELL_NEIGHBOR_TOP_SIDE, 0 if (i & 8) != 0 else -1)
		data.add_collision_polygon(0)
		data.set_collision_polygon_points(0, 0, PackedVector2Array([
			Vector2(-16, -16), Vector2(16, -16), Vector2(16, 16), Vector2(-16, 16)
		]))

	var save_err := ResourceSaver.save(tileset, "res://tileset.tres")
	print("tileset save ", save_err)
	tileset = load("res://tileset.tres")

	var layer := TileMapLayer.new()
	layer.name = "TileMapLayer"
	layer.tile_set = tileset
	layer.texture_filter = CanvasItem.TEXTURE_FILTER_NEAREST
	root.add_child(layer)

	var cells: Array[Vector2i] = []
	# Старт слева свободен: первая платформа начинается с x=8, лягушка стоит на x≈80.
	_add_rect(cells, 0, 14, 45, 16)
	_add_rect(cells, 0, 4, 0, 13)
	_add_rect(cells, 45, 4, 45, 13)
	_add_rect(cells, 8, 11, 13, 11)
	_add_rect(cells, 16, 8, 21, 8)
	_add_rect(cells, 22, 5, 27, 5)
	_add_rect(cells, 24, 11, 30, 11)
	_add_rect(cells, 32, 8, 38, 8)
	_add_rect(cells, 40, 11, 43, 11)
	_add_rect(cells, 14, 12, 14, 13)
	_add_rect(cells, 31, 12, 31, 13)

	layer.set_cells_terrain_connect(cells, 0, 0, true)

	var painted := 0
	for cell in cells:
		if layer.get_cell_source_id(cell) != -1:
			painted += 1
	print("terrain painted ", painted, " / ", cells.size())
	print("corner ", layer.get_cell_atlas_coords(Vector2i(0, 4)), " inner ", layer.get_cell_atlas_coords(Vector2i(20, 15)))

	if painted < cells.size() / 2:
		print("terrain brush missed, painting connected tiles by the same bitmask")
		_paint_manual(layer, cells)

	var packed := PackedScene.new()
	var pack_err := packed.pack(layer)
	print("pack ", pack_err)
	var scene_err := ResourceSaver.save(packed, "res://level.tscn")
	print("level save ", scene_err)
	return 0 if scene_err == OK else 1

func _add_rect(cells: Array[Vector2i], x0: int, y0: int, x1: int, y1: int) -> void:
	for y in range(y0, y1 + 1):
		for x in range(x0, x1 + 1):
			var cell := Vector2i(x, y)
			if not cells.has(cell):
				cells.append(cell)

func _paint_manual(layer: TileMapLayer, cells: Array[Vector2i]) -> void:
	var filled := {}
	for cell in cells:
		filled[cell] = true
	for cell in cells:
		var bits := 0
		if filled.has(cell + Vector2i.RIGHT):
			bits |= 1
		if filled.has(cell + Vector2i.DOWN):
			bits |= 2
		if filled.has(cell + Vector2i.LEFT):
			bits |= 4
		if filled.has(cell + Vector2i.UP):
			bits |= 8
		layer.set_cell(cell, 0, Vector2i(bits % 4, int(bits / 4.0)))
