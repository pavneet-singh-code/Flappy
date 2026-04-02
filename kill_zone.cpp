
/* Jenova C++ Node Base Script (Meteora) */

// Godot SDK
#include <Godot/godot.hpp>
#include <Godot/classes/node.hpp>
#include <Godot/classes/area2d.hpp>
#include <Godot/variant/variant.hpp>
#include <Godot/variant/utility_functions.hpp>
#include <Godot/classes/timer.hpp>
#include <Godot/classes/engine.hpp>
#include <Godot/classes/scene_tree.hpp>
#include <iostream>

// Namespaces
using namespace godot;
using namespace jenova::sdk;
using namespace std;

// Self Instance
Area2D *self = nullptr;
Timer *my_timer = nullptr;

// Jenova Script Block Start
JENOVA_SCRIPT_BEGIN

// Routines
void OnAwake(Caller *instance)
{
	// Called When Node Enters Scene Tree
	self = GetSelf<Area2D>(instance);

	my_timer = self->get_node<Timer>("Timer");
}
void OnDestroy(Caller *instance)
{
	// Called When Node Exits Scene Tree
	self = nullptr;
}
void OnReady(Caller *instance)
{
	// Called When Node and All It's Children Entered Scene Tree
}
void OnProcess(Caller *instance, double _delta)
{
	// Called On Every Frame
}

void OnBodyEntered(Node2D *body)
{
	if (!body)
		return;

	if (body->get_name() == String("Player"))
	{
		UtilityFunctions::print("You died");

		Engine::get_singleton()->set_time_scale(0.5);

		if (my_timer)
		{
			my_timer->start();
		}
	}
}

void OnTimerTimeout()
{
	Engine::get_singleton()->set_time_scale(1.0);

	if (self)
	{
		SceneTree *tree = self->get_tree();
		if (tree)
		{
			UtilityFunctions::print("Reloading Scene now!");
			tree->reload_current_scene();
		}
	}
}
// Jenova Script Block End
JENOVA_SCRIPT_END
