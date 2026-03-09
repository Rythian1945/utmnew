extends Button
@export var linked_list: Node
@export var gmain: Node

# Called when the node enters the scene tree for the first time.
func _ready() -> void:
	pass # Replace with function body.

func _on_pressed() -> void:
	if linked_list == null or gmain == null:
		push_error("Missing node references!")
		return


	gmain.play(linked_list)
