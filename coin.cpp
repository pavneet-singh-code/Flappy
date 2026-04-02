
/* Jenova C++ Node Base Script (Meteora) */

// Godot SDK
#include <Godot/godot.hpp>
#include <Godot/classes/node.hpp>
#include <Godot/classes/area2d.hpp>
#include <Godot/classes/animated_sprite2D.hpp>
#include <Godot/variant/variant.hpp>
#include <iostream>

// Namespaces
using namespace godot;
using namespace jenova::sdk;
using namespace std;

// Self Instance
Area2D *coin_area = nullptr;
AnimatedSprite2D *coin_sprite = nullptr;
bool picked = false;

// Jenova Script Block Start
JENOVA_SCRIPT_BEGIN

// Routines
void OnAwake(Caller *instance)
{
	// Called When Node Enters Scene Tree
	coin_area = GetSelf<Area2D>(instance);
	coin_sprite = coin_area->get_node<AnimatedSprite2D>("AnimatedSprite2D");

	if (coin_sprite)
	{
		coin_sprite->play("coinDrop");
	}
}

void OnBodyEntered(Node2D *body)
{
	cout << "Something touched me" << endl;

	if (picked || !body)
		return;

	if (body->get_name() == String("Player"))
	{
		picked = true;

		if (coin_sprite)
		{
			coin_sprite->play("coinPick");
		}
	}
}

void OnAnimationFinished()
{
	if (coin_sprite->get_animation() == String("coinPick"))
	{
		coin_area->queue_free();
	}
}

void OnDestroy(Caller *instance)
{
	// Called When Node Exits Scene Tree
	coin_area = nullptr;
	coin_sprite = nullptr;
}

void OnReady(Caller *instance)
{
	// Called When Node and All It's Children Entered Scene Tree
}

void OnProcess(Caller *instance, double _delta)
{
	// Called On Every Frame
}

// Jenova Script Block End
JENOVA_SCRIPT_END
