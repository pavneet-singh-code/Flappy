
/* Jenova C++ Node Base Script (Meteora) */

// Godot SDK
#include <Godot/godot.hpp>
#include <Godot/classes/node.hpp>
#include <Godot/classes/animated_sprite2D.hpp>
#include <Godot/classes/character_body2d.hpp>
#include <Godot/classes/input.hpp>
#include <Godot/variant/utility_functions.hpp>
#include <Godot/variant/variant.hpp>

#include <iostream>

// Namespaces
using namespace godot;
using namespace jenova::sdk;
using namespace std;

// Self Instance
CharacterBody2D *self = nullptr;
AnimatedSprite2D *sprite = nullptr;

// Jenova Script Block Start
JENOVA_SCRIPT_BEGIN

// Routines
void OnAwake(Caller *instance) {
	// Called When Node Enters Scene Tree
	self = GetSelf<CharacterBody2D>(instance);
	sprite = self->get_node<AnimatedSprite2D>("AnimatedSprite2D");
	cout << "Jenova Script running\n";
}
void OnDestroy(Caller *instance) {
	// Called When Node Exits Scene Tree
	self = nullptr;
	sprite = nullptr;
}
void OnReady(Caller *instance) {
	// Called When Node and All It's Children Entered Scene Tree
}
void OnProcess(Caller *instance, double _delta) {
	// Called On Every Frame

	if (!self || !sprite)
		return;

	// 1. Reset velocity to zero every frame
	Vector2 velocity = self->get_velocity();
	
	float gravity = 1200.0f;
	float flap_force = 450.0f;
	float dash_force = 200.0f;
	float max_fall_speed = 600.0f;

	// 2. Capture Input
	Input *input = Input::get_singleton();
	
	velocity.x = 0;

	if (input->is_action_just_pressed("ui_up")) {
		velocity.y = -flap_force;
		sprite->play("up"); 

	} else if (input->is_action_just_pressed("ui_right") || input->is_action_just_pressed("ui_left")) {
		velocity.y = -dash_force;
		sprite->play("dash");
	} else {
		velocity.y += gravity * _delta;
		
		if (velocity.y > max_fall_speed) velocity.y = max_fall_speed;
		
		String curr_animation = sprite->get_animation();
		if (!((curr_animation == "dash" || curr_animation == "up") && sprite->is_playing())) {
			sprite->play("idle");
		}
	}

	// 4. Apply to CharacterBody2D
	self->set_velocity(velocity);
	self->move_and_slide();
	
}

// Jenova Script Block End
JENOVA_SCRIPT_END
