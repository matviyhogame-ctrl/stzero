extends Control

func _ready() -> void:
	_build_ui()

func _build_ui() -> void:
	var bg := ColorRect.new()
	bg.color = Color(0.025, 0.035, 0.065, 1.0)
	bg.set_anchors_and_offsets_preset(Control.PRESET_FULL_RECT)
	add_child(bg)

	var accent := ColorRect.new()
	accent.color = Color(0.0, 0.82, 0.95, 1.0)
	accent.position = Vector2(0, 0)
	accent.size = Vector2(8, 720)
	add_child(accent)

	var center := VBoxContainer.new()
	center.set_anchors_and_offsets_preset(Control.PRESET_CENTER)
	center.position = Vector2(-250, -170)
	center.size = Vector2(500, 340)
	center.add_theme_constant_override("separation", 22)
	add_child(center)

	var title := Label.new()
	title.text = "ZERO POINT"
	title.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	title.add_theme_font_size_override("font_size", 64)
	title.add_theme_color_override("font_color", Color(0.88, 0.96, 1.0))
	center.add_child(title)

	var subtitle := Label.new()
	subtitle.text = "TACTICAL ARENA  /  PROTOTYPE"
	subtitle.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	subtitle.add_theme_font_size_override("font_size", 16)
	subtitle.add_theme_color_override("font_color", Color(0.0, 0.82, 0.95))
	center.add_child(subtitle)

	var spacer := Control.new()
	spacer.custom_minimum_size.y = 25
	center.add_child(spacer)

	var play := Button.new()
	play.text = "ENTER ARENA"
	play.custom_minimum_size = Vector2(300, 58)
	play.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	play.add_theme_font_size_override("font_size", 20)
	play.pressed.connect(_start_game)
	center.add_child(play)

	var quit := Button.new()
	quit.text = "EXIT"
	quit.custom_minimum_size = Vector2(300, 48)
	quit.size_flags_horizontal = Control.SIZE_SHRINK_CENTER
	quit.pressed.connect(get_tree().quit)
	center.add_child(quit)

	var footer := Label.new()
	footer.text = "WASD  MOVE     SHIFT  SPRINT     SPACE  JUMP     MOUSE  LOOK"
	footer.set_anchors_and_offsets_preset(Control.PRESET_BOTTOM_WIDE)
	footer.position.y = -42
	footer.horizontal_alignment = HORIZONTAL_ALIGNMENT_CENTER
	footer.add_theme_color_override("font_color", Color(0.48, 0.58, 0.68))
	add_child(footer)

func _start_game() -> void:
	get_tree().change_scene_to_file("res://scenes/arena.tscn")
