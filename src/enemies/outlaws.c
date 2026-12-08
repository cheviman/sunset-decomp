/**
 *    Name:        enemies/outlaws.c
 *    Description: the outlaws: their actions, aim, shots and states
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches an enemy's step through a table of handler addresses, running spawn, reset, facing,
   explosion collision, or speed clamp as indexed. */
void enemy_step_dispatch(uint32_t tile_number, uint16_t sub_index, uint32_t enemy, uint32_t *p_result_value, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021548, 0xCu + (uint32_t)(int16_t)sub_index);
	switch (jump_target)
	{
	case spawn_type_8_object_ADDRESS:
		*p_result_value = spawn_type_8_object(enemy);
		break;
	case reset_object_fields_ADDRESS:
		reset_object_fields();
		break;
	case set_enemy_facing_direction_ADDRESS:
		set_enemy_facing_direction(enemy);
		break;
	case boss_explosion_hit_check_ADDRESS:
		boss_explosion_hit_check(tile_number, enemy, p_result_value, p_collision_distance, p_y_distance, p_target_slot);
		break;
	case clamp_enemy_horizontal_speed_ADDRESS:
		clamp_enemy_horizontal_speed(enemy);
		break;
	}
}

/* Loads an object from the type-8 parts table, sets its initial direction from the table entry, and
   configures its sprite type and part index. */
uint32_t spawn_type_8_object(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x302DEu);
	a6 = type_8_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets specific fields of the object at the current address. */
void reset_object_fields(void)
{
}

/* Sets the enemy's facing direction based on the horizontal offset to the player and clears the movement
   flag. */
void set_enemy_facing_direction(uint32_t enemy)
{
	uint8_t d7 = 0;

	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x80u);
	d7 = 0x40u;
	if (io_read16(enemy + 0x50u) < 0x108u)
		d7 = (uint8_t)(0u - d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 6u, 0x40u);
	io_write16(enemy + 0x7Eu, 0xFFD0u);
}

/* Checks for a collision below the boss during an explosion, and on hit plays explosion sounds and sets
   a launch direction vector. */
void boss_explosion_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < -0x700)
	{
		io_write16(boss + 0x7Cu, 0xF900u);
		io_write16(boss + 0x7Eu, 0u);
	}
	*p_y_distance = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, boss, 0u, &collision_tile, &collision_distance, p_y_distance, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) - 1u);
		io_write8(boss + 0x6Eu, 4u);
		sound_byte = 0x23u;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 0x24u;
		queue_or_play_sound(sound_byte, ignored);
		collision_tile = (collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)io_read8(boss + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFFFu) | (uint16_t)(0u - ((collision_tile & ~0xFF00u) | (r76 & 0xFF00u)));
		io_write16(boss + 0x7Eu, 0xFFC0u);
		collision_distance = (collision_distance & ~0xFFFFu) | 0x280u;
		r79 = collision_distance;
		object = boss;
		*p_y_distance = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
}

/* Clamps the enemy's horizontal speed to a minimum value when it drops below a threshold. */
void clamp_enemy_horizontal_speed(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
}

/* Dispatches the Dark Horse boss's step through a switch, running type-13 object load, wall collision
   check, or a no-op as indexed. */
void dark_horse_step_dispatch(uint32_t tile_number, uint16_t sub_index, uint32_t boss, uint32_t *p_result_value, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)sub_index)
	{
	case 0:
		*p_result_value = load_type_13_object(boss);
		break;
	case 4:
		check_dark_horse_wall_collision(tile_number, boss, p_result_value, p_collision_distance, p_y_distance, p_target_slot);
		break;
	case 8:
		skip_dark_horse_action();
		break;
	}
}

/* Loads object data from the type 13 parts table, sets the object's animation speed and position, and
   advances its part counter. */
uint32_t load_type_13_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x303B6u);
	data_pointer = type_13_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xC0u);
	io_write16(object + 0x7Eu, 0xFFD0u);
	return d4;
}

/* Clamps the boss's vertical speed, checks for a wall collision, and either bounces the boss back or
   stops it and plays a thud sound. */
void check_dark_horse_wall_collision(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < -0x700)
	{
		io_write16(boss + 0x7Cu, 0xF900u);
		io_write16(boss + 0x7Eu, 0u);
	}
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFF4u;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read16(boss + 0x78u) != 0u)
		{
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Cu, (int16_t)(0u - io_read16(boss + 0x7Cu)) >> 2);
			io_write16(boss + 0x7Eu, 0xFFC0u);
			io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
			sound_byte = 0x41u;
			queue_or_play_sound(sound_byte, 0u);
			return;
		}
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
		io_write8(boss + 6u, 4u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	}
}

/* An empty function body that performs no operation. */
void skip_dark_horse_action(void)
{
}

/* Plays explosion sounds and decrements the object's state counter when it reaches its final state,
   triggering a global explosion event. */
void trigger_object_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	if (io_read8(object + 0x31u) == 0xFFu)
	{
		io_write8(object + 0x13u, 0xCu);
		io_write8(object + 0x16u, 0u);
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 9u;
		queue_or_play_sound(sound_byte, ignored);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
		unk_104317 = 1u;
		unk_104308 = 1u;
		unk_104007++;
	}
}

/* Checks the enemy's facing direction; if it faces left, sets its state to 5 and resets a counter,
   returning 1, otherwise returns the caller's value. */
uint32_t check_enemy_face_direction(uint32_t enemy, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((int8_t)io_read8(enemy + 0x31u) >= 0)
		return left_caller;
	io_write8(enemy + 0x2Au, 5u);
	io_write8(enemy + 0x73u, 0u);
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Dispatches the object's script step by its state byte to the script command, death check, death
   dispatch, Dark Horse phase, action dispatch, or explosion state handler. */
void dispatch_object_script_step(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_wave_data)
{
	switch (io_read8(*p_object + 0x2Au))
	{
	case 0:
		execute_object_script_command(*p_object, p_frame_flags, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_wave_data);
		return;
	case 1:
		check_boss_death_or_switch(*p_object);
		return;
	case 2:
		enemy_death_dispatch(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_wave_data);
		return;
	case 3:
		dark_horse_phase_handler(*p_object, p_frame_flags, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five);
		return;
	case 4:
		enemy_action_dispatch(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_wave_data);
		return;
	case 5:
		*p_frame_extra_four = step_explosion_state(*p_frame_extra_four, *p_object);
		return;
	}
}

/* Dispatches the object's script command from its state byte, running one of seven actions such as frame
   counter updates, wave spawning, or timer ticks. */
void execute_object_script_command(uint32_t object, uint32_t *p_spawned_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		enemy_increment_frame_counter(object);
		break;
	case 1:
		enemy_decrement_frame_counter(object);
		break;
	case 2:
		enemy_check_speed_threshold(object);
		break;
	case 3:
		spawn_wave_batch(object, p_spawned_count, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		*p_speed_y = decrement_object_frame_timer(*p_speed_y, object);
		break;
	case 5:
		enemy_step_down_from_timer(object);
		break;
	case 6:
		tick_object_timer(object);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the enemy's frame counter to a high value and increments its animation frame counter. */
void enemy_increment_frame_counter(uint32_t enemy)
{
	io_write8(enemy + 0x72u, 0x80u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Decrements the enemy's frame counter; when it reaches 1, increments the animation frame, sets a flag,
   and reverses the enemy's horizontal speed. */
void enemy_decrement_frame_counter(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 1u);
		io_write8(enemy + 0x16u, 0u);
		io_write16(enemy + 0x78u, 0u - io_read16(enemy + 0x76u));
	}
}

/* When the enemy's horizontal speed is below a threshold, increments its animation frame counter and
   sets a timer value. */
void enemy_check_speed_threshold(uint32_t enemy)
{
	if (io_read16(enemy + 0x50u) <= 0x160u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x7Au, 0x40u);
	}
}

/* Resets the object's wave counters and spawns a batch of enemies from the child script, storing the
   spawned count and wave data pointer for the caller. */
void spawn_wave_batch(uint32_t object, uint32_t *p_spawned_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((int16_t)io_read16(object + 0x78u) >= 0)
	{
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 4u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x72u, 0xBEu);
		table_address = child_script_021b48_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
		*p_spawned_count = r64 & 0xFFu;
		if (*p_spawned_count == 0xFu)
			io_write32(r50 + 0x40u, object);
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the object's frame timer at offset 0x72 and when it reaches 1, advances the part counter,
   resets the animation state, and reloads the timer. */
uint32_t decrement_object_frame_timer(uint32_t value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x72u, 0x40u);
		unk_104318 = 0u;
		value = set_sprite_write_position_max();
	}
	return value;
}

/* Decrements the enemy's step timer and, when it reaches one, increments the animation frame, sets the
   walk state to eleven, clears the walk flags, resets the timer, and plays a sound. */
void enemy_step_down_from_timer(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x72u, 0x48u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's timer and, when it reaches one, switches its state to one and resets a
   counter. */
void tick_object_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
	}
}

/* Checks the object's script command and then triggers its explosion or switches its state based on the
   sprite slot flags. */
void check_boss_death_or_switch(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		break;
	}
	die_face_check_or_switch(object);
}

/* Triggers the object's explosion, returns early if it faces left, otherwise switches its state between
   two values based on sprite slot flags. */
void die_face_check_or_switch(uint32_t object)
{
	uint32_t d7 = 0, left_caller = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(object, left_caller);
	if (left_caller != 0u)
		return;
	d7 = read_sprite_slot_flags();
	if (d7 == 0u)
	{
		io_write8(object + 0x2Au, 4u);
		io_write16(object + 0x72u, 0u);
		return;
	}
	io_write8(object + 0x2Au, 2u);
	io_write16(object + 0x72u, 0u);
}

/* Dispatches an enemy's death animation step through its state byte, running face-check, fall, launch,
   settle, or the Dark Horse death sequence. */
void enemy_death_dispatch(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_frame_extra_six)
{
	switch ((uint32_t)(int8_t)io_read8(*p_object + 0x73u))
	{
	case 0:
		die_face_check_or_increment(*p_object);
		return;
	case 1:
		die_face_check_or_reset(*p_object);
		return;
	case 2:
		enemy_death_fall(*p_object);
		return;
	case 3:
		enemy_death_launch(*p_object);
		return;
	case 4:
		dark_horse_death_sequence(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	case 5:
		enemy_death_launch_no_face_check(*p_object);
		return;
	case 6:
		dark_horse_defeat_transition(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	case 7:
		enemy_death_settle(*p_object);
		return;
	}
}

/* Triggers the object's explosion and returns early if it faces left, otherwise increments its wave
   counter. */
void die_face_check_or_increment(uint32_t object)
{
	uint32_t left_caller = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(object, left_caller);
	if (left_caller != 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Triggers the object's explosion, returns early if it faces left, otherwise resets the object's
   animation and speed fields and plays a sound. */
void die_face_check_or_reset(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(object);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(object, left_caller);
	if (left_caller != 0u)
		return;
	io_write8(object + 0x13u, 5u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x72u, 0x38u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Triggers the enemy's explosion, then on the last frame sets its animation to the death-fall state and
   resets its movement flags. */
void enemy_death_fall(uint32_t enemy)
{
	uint32_t left_caller = 0;
	uint8_t t1 = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(enemy, left_caller);
	if (left_caller != 0u)
		return;
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 0xBu);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* Triggers the enemy's explosion and, unless it faces left or is already launching, sets its animation
   to the launch state and assigns a horizontal velocity from its stored speed. */
void enemy_death_launch(uint32_t enemy)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(enemy, left_caller);
	if (left_caller != 0u)
		return;
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 1u);
	io_write8(enemy + 0x16u, 0u);
	d7 = io_read16(enemy + 0x76u);
	if (io_read8(enemy + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(enemy + 0x78u, d7);
}

/* Plays the Dark Horse boss explosion, clears its movement, toggles a flag, and applies a death frame
   when facing the other way. */
void dark_horse_death_sequence(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_boss, uint32_t *p_frame_extra_six)
{
	uint32_t boss = *p_boss;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	trigger_object_explosion(boss);
	if (io_read16(boss + 0x50u) >= 8u && io_read16(boss + 0x50u) < 0x1F8u)
		return;
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write8(boss + 0x2Bu, io_read8(boss + 0x2Bu) ^ 1u);
	io_write8(boss + 0x13u, 1u);
	io_write8(boss + 0x16u, 0u);
	if ((int8_t)io_read8(boss + 0x31u) < 0)
	{
		apply_object_frame(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, &boss, &ignored, &ignored_2, p_frame_extra_six, &ignored_3);
		io_write8(boss + 0x13u, 0xCu);
		io_write8(boss + 0x16u, 0u);
	}
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	io_write8(boss + 0x72u, 0x10u);
	*p_boss = boss;
}

/* Triggers the enemy's explosion and on the last frame assigns a horizontal velocity from its stored
   speed, without checking the facing direction. */
void enemy_death_launch_no_face_check(uint32_t enemy)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	trigger_object_explosion(enemy);
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	d7 = io_read16(enemy + 0x76u);
	if (io_read8(enemy + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(enemy + 0x78u, d7);
}

/* Plays the Dark Horse boss explosion and either applies a death frame or initialises a wave batch to
   spawn replacement enemies. */
void dark_horse_defeat_transition(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_boss, uint32_t *p_frame_extra_six)
{
	uint32_t boss = *p_boss;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;
	uint8_t t1 = 0;

	trigger_object_explosion(boss);
	if (io_read16(boss + 0x50u) >= 0xC0u && io_read16(boss + 0x50u) < 0x140u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		t1 = io_read8(boss + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(boss + 0x73u, t1 + 1u);
		io_write8(boss + 0x72u, 1u);
		io_write8(boss + 0x13u, 3u);
		io_write8(boss + 0x16u, 0u);
		if ((int8_t)io_read8(boss + 0x31u) < 0)
		{
			apply_object_frame(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, &boss, &ignored_2, &ignored_3, p_frame_extra_six, &ignored_4);
			io_write8(boss + 0x13u, 0xCu);
			io_write8(boss + 0x16u, 0u);
		}
		else
		{
			table_address = child_script_021b48_ADDRESS;
			initialise_wave_batch(boss, table_address, &ignored, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, &ignored_2, &ignored_3, p_frame_extra_six, &extend);
			*p_frame_flags = r64 & 0xFFu;
			if (*p_frame_flags == 0xFu)
				io_write32(r50 + 0x40u, boss);
		}
	}
	*p_boss = boss;
}

/* Triggers the enemy's explosion and on the last frame sets its animation to the settle state and resets
   its frame counter. */
void enemy_death_settle(uint32_t enemy)
{
	uint32_t left_caller = 0;
	uint8_t t1 = 0;

	trigger_object_explosion(enemy);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(enemy, left_caller);
	if (left_caller != 0u)
		return;
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x2Au, 3u);
		io_write8(enemy + 0x73u, 0u);
	}
}

/* Checks the boss facing direction and runs the appropriate phase of its movement state machine, from
   timer start through aiming to wave spawner countdown. */
void dark_horse_phase_handler(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_flag, uint32_t *p_speed_z)
{
	uint32_t speed_flag = *p_speed_flag;
	uint32_t speed_z = *p_speed_z;
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	trigger_object_explosion(boss);
	left_caller = 0u;
	left_caller = check_enemy_face_direction(boss, left_caller);
	if (left_caller == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			start_object_timer(boss);
			break;
		case 4:
			advance_script_state_from_sprites(d7, boss, p_sprite_index, p_speed_x, p_speed_y, &speed_flag, &speed_z);
			break;
		case 8:
			enemy_aim_and_step(boss, &speed_flag, &speed_z);
			break;
		case 12:
			enemy_step_down_transition(boss);
			break;
		case 16:
			set_counter_on_flag(boss);
			break;
		case 20:
			reset_object_on_flag(boss);
			break;
		case 24:
			tick_wave_spawner_countdown(d7, boss, p_sprite_index, p_speed_x, p_speed_y, &speed_flag, &speed_z);
			break;
		case 28:
			enemy_aim_and_set_state(boss, &speed_flag, &speed_z);
			break;
		}
	}
	*p_speed_flag = (*p_speed_flag & 0xFFFF0000u) | (speed_flag & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Sets the object's timer to a large value, increments a counter, and loads a delay from a table indexed
   by a global. */
void start_object_timer(uint32_t object)
{
	io_write32(object + 0x48u, 0x157E4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x72u, TABLE8(data_0159fc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

/* Computes entity sprite speeds and positions, then either clears the object's timer and sets its state
   to one when the sprite slot is empty, or advances the script state byte. */
void advance_script_state_from_sprites(uint32_t speed_z, uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_y, uint32_t *p_speed_z_output)
{
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z_output = *p_speed_z_output;
	uint32_t sprite = 0;

	compute_entity_sprite_speeds(object, p_x_position, p_y_position, p_speed_flag, &speed_y, &speed_z_output, &speed_z, &sprite);
	if (io_read8(sprite + 0x12u) == 0u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write16(object + 0x72u, 0u);
	}
	else
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z_output = (*p_speed_z_output & 0xFFFF0000u) | (speed_z_output & 0xFFFFu);
}

/* Computes the facing angle and direction vector toward the player, clamps the facing to a valid range,
   decrements the step timer and updates the animation frame and walk state accordingly. */
void enemy_aim_and_step(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = (uint8_t)(io_read8(enemy + 0x28u) - 0x80u);
	if (d7 < 0x20u)
		d7 = 0x20u;
	if (d7 > 0xE0u)
		d7 = 0xE0u;
	d7 -= 0x80u;
	io_write8(enemy + 0x28u, d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0x3A6u, d7);
	io_write8(enemy + 0x426u, d7);
	io_write8(enemy + 0x4A6u, d7);
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x39u, io_read8(enemy + 0x39u) | 0x10u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) - 1u);
		io_write8(enemy + 0x13u, 7u);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clears movement flags and plays a step-down sound, then transitions the enemy to the next animation
   state, or to state six with a new timer when a specific flag is set. */
void enemy_step_down_transition(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(enemy + 0x73u, 5u);
		return;
	}
	t2 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x396u, io_read8(enemy + 0x396u) & ~4u);
	io_write8(enemy + 0x416u, io_read8(enemy + 0x416u) & ~4u);
	io_write8(enemy + 0x496u, io_read8(enemy + 0x496u) & ~4u);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	t3 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(enemy + 0x73u, 6u);
		io_write8(enemy + 0x72u, TABLE8(data_0159fc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Sets the object's counter to five when a specific flag in its state byte is set. */
void set_counter_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x73u, 5u);
}

/* Resets the object's timer and switches its state to one when a specific flag in its state byte is set. */
void reset_object_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write16(object + 0x72u, 0u);
	}
}

/* Counts the spawner's timer down each frame and, when it expires, increments the wave counter and
   recomputes sprite speeds, resetting the counter to five if the sprite is unused. */
void tick_wave_spawner_countdown(uint32_t speed_z, uint32_t spawner, uint32_t *p_sprite_index, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z_low)
{
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z_low = *p_speed_z_low;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(spawner + 0x72u);
	io_write8(spawner + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(spawner + 0x73u, io_read8(spawner + 0x73u) + 1u);
		compute_entity_sprite_speeds(spawner, p_sprite_index, p_speed_flag, p_speed_x, &speed_y, &speed_z_low, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			io_write8(spawner + 0x73u, 5u);
	}
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z_low = (*p_speed_z_low & 0xFFFF0000u) | (speed_z_low & 0xFFFFu);
}

/* Computes the facing angle and direction vector toward the player, clamps the facing, sets the walk
   state to seven, resets the timer, and sets a flag for a follow-up transition. */
void enemy_aim_and_set_state(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = (uint8_t)(io_read8(enemy + 0x28u) - 0x80u);
	if (d7 < 0x20u)
		d7 = 0x20u;
	if (d7 > 0xE0u)
		d7 = 0xE0u;
	d7 -= 0x80u;
	io_write8(enemy + 0x28u, d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0x3A6u, d7);
	io_write8(enemy + 0x426u, d7);
	io_write8(enemy + 0x4A6u, d7);
	io_write8(enemy + 0x13u, 7u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, 3u);
	io_write8(enemy + 0x39u, io_read8(enemy + 0x39u) | 0x10u);
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches an enemy's action step through its state byte, running action set, jump start, death end
   flag, or explosion state reset. */
void enemy_action_dispatch(uint32_t *p_frame_flags, uint32_t *p_frame_value, uint32_t *p_frame_extra, uint32_t *p_frame_extra_two, uint32_t *p_frame_extra_three, uint32_t *p_frame_extra_four, uint32_t *p_frame_extra_five, uint32_t *p_object, uint32_t *p_frame_extra_six)
{
	switch ((uint32_t)(int8_t)io_read8(*p_object + 0x73u))
	{
	case 0:
		set_object_action_three(*p_object);
		return;
	case 1:
		enemy_start_jump(*p_object);
		return;
	case 2:
		enemy_death_end_flag(*p_object);
		return;
	case 3:
		reset_explosion_object_state(p_frame_flags, p_frame_value, p_frame_extra, p_frame_extra_two, p_frame_extra_three, p_frame_extra_four, p_frame_extra_five, p_object, p_frame_extra_six);
		return;
	}
}

/* Sets the object's action to three, clears its state byte, and increments its counter. */
void set_object_action_three(uint32_t object)
{
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Sets the walk state to six, increments the animation frame, sets upward velocity based on the facing
   direction, and plays a jump sound. */
void enemy_start_jump(uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint16_t d7 = 0;

	io_write8(enemy + 0x13u, 6u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x72u, 0x60u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Cu, 0x500u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	d7 = 0x200u;
	if (io_read8(enemy + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(enemy + 0x78u, d7);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Triggers the enemy's explosion and when the object's signed timer goes negative, clears bit 4 of seven
   animation flags and advances the frame counter. */
void enemy_death_end_flag(uint32_t enemy)
{
	trigger_object_explosion(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
		io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
		io_write8(enemy + 0x216u, io_read8(enemy + 0x216u) & ~4u);
		io_write8(enemy + 0x296u, io_read8(enemy + 0x296u) & ~4u);
		io_write8(enemy + 0x316u, io_read8(enemy + 0x316u) & ~4u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Triggers the object's explosion, resets its speeds and timers when it has nearly stopped, and
   re-checks its facing direction. */
void reset_explosion_object_state(uint32_t *p_frame_param_one, uint32_t *p_frame_param_two, uint32_t *p_frame_param_three, uint32_t *p_frame_param_four, uint32_t *p_frame_param_five, uint32_t *p_frame_param_six, uint32_t *p_frame_param_seven, uint32_t *p_object, uint32_t *p_frame_data)
{
	uint32_t object = *p_object;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	trigger_object_explosion(object);
	if ((int16_t)io_read16(object + 0x7Cu) <= -0x800)
		io_write16(object + 0x7Eu, 0u);
	if (io_read16(object + 0x54u) <= 0x40u)
	{
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write16(object + 0x54u, 0x40u);
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		if ((int8_t)io_read8(object + 0x31u) < 0)
		{
			apply_object_frame(p_frame_param_one, p_frame_param_two, p_frame_param_three, p_frame_param_four, p_frame_param_five, p_frame_param_six, p_frame_param_seven, &object, &ignored, &ignored_2, p_frame_data, &ignored_3);
			io_write8(object + 0x13u, 0xCu);
			io_write8(object + 0x16u, 0u);
		}
		if (io_read16(object + 0x50u) < 0xB0u || io_read16(object + 0x50u) >= 0x150u)
		{
			left_caller = 0u;
			left_caller = check_enemy_face_direction(object, left_caller);
			if (left_caller == 0u)
			{
				io_write8(object + 0x2Au, 2u);
				io_write16(object + 0x72u, 0u);
			}
		}
		else
		{
			left_caller = 0u;
			left_caller = check_enemy_face_direction(object, left_caller);
			if (left_caller == 0u)
			{
				io_write8(object + 0x2Au, 3u);
				io_write16(object + 0x72u, 0u);
			}
		}
	}
	*p_object = object;
}

/* Steps the explosion object through its state machine, dispatching to the handler for each explosion
   phase. */
uint32_t step_explosion_state(uint32_t return_value, uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_object_action_eight(object);
		return return_value;
	case 1:
		return update_object_phase_and_advance(return_value, object);
	case 2:
		start_explosion(object);
		return return_value;
	case 3:
		check_explosion_bounds(object);
		return return_value;
	case 4:
		clear_explosion_state();
		return return_value;
	}
	unreachable();
}

/* Sets the object's action to eight, resets its timer and state, and increments its counter. */
void set_object_action_eight(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x72u, 0xC8u);
	io_write8(object + 0x13u, 8u);
	io_write8(object + 0x16u, 0u);
}

/* Decrements the object's phase timer and, when it reaches zero, resets the walk flags and advances the
   object's step counter to the next phase. */
uint32_t update_object_phase_and_advance(uint32_t return_value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		return_value = set_sprite_write_position_max();
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 9u);
		io_write8(object + 0x16u, 0u);
	}
	return return_value;
}

/* Dispatches the enemy's per-frame step by its state byte to the spawner, pursuit, walk, run, animation
   direction, fall, walk state, or boss wave state handler. */
void dispatch_enemy_step_state(uint32_t enemy, uint32_t *p_spawn_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data, uint32_t *p_tile_pointer)
{
	switch (io_read8(enemy + 0x2Au))
	{
	case 0:
		run_spawner_state_machine(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 1:
		enemy_pursuit_handler(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 2:
		step_walk_state(enemy);
		return;
	case 3:
		step_run_state(enemy);
		return;
	case 4:
		step_object_animation_direction_2(enemy);
		return;
	case 5:
		step_object_animation_direction_3(enemy);
		return;
	case 6:
		run_enemy_fall_state_handler(enemy, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 7:
		run_enemy_walk_state_handler(enemy, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	case 8:
		run_boss_wave_state_handler(enemy, p_spawn_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data, p_tile_pointer);
		return;
	}
}

/* Runs the spawner's state machine, dispatching to the appropriate countdown, wave advance, or phase
   handler based on its current state byte. */
void run_spawner_state_machine(uint32_t spawner, uint32_t *p_spawn_result, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t speed_flag = *p_speed_flag;

	switch ((uint32_t)(int8_t)io_read8(spawner + 0x73u))
	{
	case 0:
		start_frame_countdown(spawner);
		break;
	case 1:
		tick_frame_countdown(spawner);
		break;
	case 2:
		*p_speed_y = update_object_phase_and_set_state(*p_speed_y, spawner);
		break;
	case 3:
		advance_boss_wave_spawner(spawner, p_spawn_result, &speed_flag, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		tick_frame_countdown_type2(spawner);
		break;
	case 5:
		start_single_frame_countdown(spawner);
		break;
	case 6:
		tick_single_frame_countdown(spawner);
		break;
	}
	*p_speed_flag = (*p_speed_flag & 0xFFFF0000u) | (speed_flag & 0xFFFFu);
}

/* Sets the object's frame counter to its initial value and advances the animation frame. */
void start_frame_countdown(uint32_t object)
{
	io_write8(object + 0x72u, 0x80u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Counts the object's frame timer down, and when it expires advances the animation frame, clears a flag
   bit, and resets the timer to a new value. */
void tick_frame_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x416u, io_read8(object + 0x416u) & ~4u);
		io_write8(object + 0x72u, 0x56u);
	}
}

/* Decrements the object's phase timer and, when it reaches zero, sets the object's state to 1 and
   advances its step counter. */
uint32_t update_object_phase_and_set_state(uint32_t return_value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		return_value = set_sprite_write_position_max();
	}
	return return_value;
}

/* Increments the boss's wave counter and initialises the next wave batch, storing the spawn result. */
void advance_boss_wave_spawner(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t sub_state = *p_sub_state;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((io_read8(boss + 0x316u) & 4u) == 0u)
		return;
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	unk_104318 = 0u;
	io_write8(boss + 0x72u, 0x20u);
	table_address = child_script_02237e_ADDRESS;
	initialise_wave_batch(boss, table_address, &ignored, &sub_state, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_result_flag = r64 & 0xFFu;
	*p_sub_state = (*p_sub_state & 0xFFFF0000u) | (sub_state & 0xFFFFu);
}

/* Counts the object's frame timer down, and when it expires advances the animation frame and sets the
   object's state and a related field. */
void tick_frame_countdown_type2(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
	}
}

/* Sets the object's frame counter to one and advances the animation frame. */
void start_single_frame_countdown(uint32_t object)
{
	io_write8(object + 0x72u, 1u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Counts the object's frame timer down, and when it expires sets the object's state, resets the
   animation frame to zero, and sets a position or speed field. */
void tick_single_frame_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		io_write8(object + 0x32u, 0x40u);
	}
}

/* Checks the enemy's state byte and then sets its pursuit state toward the nearest target. */
void enemy_pursuit_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_x_offset, uint32_t *p_y_position, uint32_t *p_y_offset, uint32_t *p_facing_direction, uint32_t *p_sprite_end)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		break;
	}
	set_enemy_pursuit_state(enemy, p_x_position, p_x_offset, p_y_position, p_y_offset, p_facing_direction, p_sprite_end);
}

/* Finds the nearest target and sets the enemy's facing direction and movement state to pursue it, using
   screen limits and distance to choose between walking and running. */
void set_enemy_pursuit_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_x_offset, uint32_t *p_y_position, uint32_t *p_y_offset, uint32_t *p_facing_direction, uint32_t *p_sprite_end)
{
	uint32_t facing_direction = *p_facing_direction;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, lookup_result = 0, sprite = 0, x_offset = 0, y_position = 0;
	uint8_t t1 = 0;

	find_nearest_sprite_target(enemy, &y_position, &x_offset, p_x_offset, p_y_offset, &facing_direction, &d7, p_sprite_end);
	r67 = y_position;
	r70 = x_offset;
	if ((int16_t)io_read16(enemy + 0x40u) >= 0)
	{
		facing_direction = (facing_direction & ~0xFFu) | io_read8(enemy + 0x42u);
		facing_direction = (facing_direction & ~0xFFu) | ((uint8_t)facing_direction >> 7);
		facing_direction = facing_direction ^ 1u;
		r82 = facing_direction;
		d7 = (uint16_t)(io_read16(enemy + 0x54u) + 0xBu - io_read16(enemy + 0xC0u));
		if (d7 > 0x10u)
		{
			if (io_read8(enemy + 0x30u) == 0u || (uint8_t)facing_direction != io_read8(enemy + 0x2Bu))
			{
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 5u);
				io_write8(enemy + 0x73u, 0u);
				*p_facing_direction = facing_direction;
				return;
			}
		}
		else if (io_read8(enemy + 0x30u) != 0u || (uint8_t)facing_direction != io_read8(enemy + 0x2Bu))
		{
			io_write8(enemy + 0x2Bu, facing_direction);
			io_write8(enemy + 0x2Au, 4u);
			io_write8(enemy + 0x73u, 0u);
			*p_facing_direction = facing_direction;
			return;
		}
	}
	if (io_read8(enemy + 0x32u) != 0u)
	{
		t1 = io_read8(enemy + 0x32u);
		io_write8(enemy + 0x32u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_facing_direction = facing_direction;
			return;
		}
	}
	compute_entity_sprite_speeds(enemy, p_x_position, p_x_offset, p_y_position, p_y_offset, &facing_direction, &d7, &sprite);
	if (io_read8(sprite + 0x12u) == 0u)
	{
		*p_facing_direction = facing_direction;
		return;
	}
	lookup_sprite_table(sprite, &ignored, &lookup_result, &zero);
	if ((uint16_t)r67 < 0x60u)
	{
		r84 = 0u;
		carry = mem_read16(lookup_result + 0x50u) < io_read16(enemy + 0x50u);
		extend = carry;
		facing_direction = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		r82 = facing_direction;
		carry = mem_read16(lookup_result + 0x54u) < io_read16(enemy + 0x54u);
		extend = carry;
		*p_y_offset = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		r79 = *p_y_offset;
		if (io_read8(enemy + 0x30u) != 0u)
		{
			if (*p_y_offset == 0u)
			{
				if ((uint16_t)r70 >= 0x22u)
				{
					facing_direction = r82;
					carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
					if (carry == 0u)
					{
						io_write8(enemy + 0x2Bu, facing_direction);
						io_write8(enemy + 0x2Au, 6u);
						io_write8(enemy + 0x73u, 0u);
						io_write8(enemy + 0x32u, 4u);
						*p_facing_direction = facing_direction;
						return;
					}
				}
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 2u);
				io_write8(enemy + 0x73u, 0u);
				*p_facing_direction = facing_direction;
				return;
			}
			if ((uint16_t)r70 >= 0x32u || ((uint16_t)r67 >= 0x20u && (uint16_t)r67 < 0x30u))
			{
				facing_direction = r82;
				carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
				if (carry == 0u)
				{
					io_write8(enemy + 0x2Bu, facing_direction);
					io_write8(enemy + 0x2Au, 7u);
					io_write8(enemy + 0x73u, 0u);
					io_write8(enemy + 0x32u, 4u);
					*p_facing_direction = facing_direction;
					return;
				}
			}
			io_write8(enemy + 0x2Bu, facing_direction);
			io_write8(enemy + 0x2Au, 3u);
			io_write8(enemy + 0x73u, 0u);
			*p_facing_direction = facing_direction;
			return;
		}
		if ((uint16_t)r70 < 0x22u)
		{
			io_write8(enemy + 0x2Bu, facing_direction);
			io_write8(enemy + 0x2Au, 2u);
			io_write8(enemy + 0x73u, 0u);
			*p_facing_direction = facing_direction;
			return;
		}
		if (*p_y_offset == 0u)
		{
			facing_direction = r82;
			carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
			if (carry)
			{
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 2u);
				io_write8(enemy + 0x73u, 0u);
			}
			else
			{
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 6u);
				io_write8(enemy + 0x73u, 0u);
				io_write8(enemy + 0x32u, 4u);
			}
			*p_facing_direction = facing_direction;
			return;
		}
		if ((uint16_t)r70 >= 0x32u)
		{
			facing_direction = r82;
			carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
			if (carry)
			{
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 3u);
				io_write8(enemy + 0x73u, 0u);
			}
			else
			{
				io_write8(enemy + 0x2Bu, facing_direction);
				io_write8(enemy + 0x2Au, 7u);
				io_write8(enemy + 0x73u, 0u);
				io_write8(enemy + 0x32u, 4u);
			}
			*p_facing_direction = facing_direction;
			return;
		}
		io_write8(enemy + 0x2Bu, facing_direction);
		io_write8(enemy + 0x2Au, 3u);
		io_write8(enemy + 0x73u, 0u);
		*p_facing_direction = facing_direction;
		return;
	}
	r84 = 0u;
	carry = mem_read16(lookup_result + 0x50u) < io_read16(enemy + 0x50u);
	extend = carry;
	d6 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	r82 = d6;
	if (mem_read16(lookup_result + 0x54u) < io_read16(enemy + 0x54u))
	{
		facing_direction = r82;
		carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
		if (carry)
		{
			io_write8(enemy + 0x2Bu, facing_direction);
			io_write8(enemy + 0x2Au, 3u);
			io_write8(enemy + 0x73u, 0u);
		}
		else
		{
			io_write8(enemy + 0x2Bu, facing_direction);
			io_write8(enemy + 0x2Au, 7u);
			io_write8(enemy + 0x73u, 0u);
			io_write8(enemy + 0x32u, 4u);
		}
		*p_facing_direction = facing_direction;
		return;
	}
	facing_direction = r82;
	carry = check_object_screen_limit((uint8_t)facing_direction, enemy);
	if (carry)
	{
		io_write8(enemy + 0x2Bu, facing_direction);
		io_write8(enemy + 0x2Au, 2u);
		io_write8(enemy + 0x73u, 0u);
	}
	else
	{
		io_write8(enemy + 0x2Bu, facing_direction);
		io_write8(enemy + 0x2Au, 6u);
		io_write8(enemy + 0x73u, 0u);
		io_write8(enemy + 0x32u, 4u);
	}
	*p_facing_direction = facing_direction;
}

/* Scans the sprite RAM for the nearest visible sprite within a horizontal and vertical range, records
   the closest one's distance and colour, and updates the object's target position. */
void find_nearest_sprite_target(uint32_t object, uint32_t *p_y_position, uint32_t *p_x_offset, uint32_t *p_y_offset, uint32_t *p_vertical_range, uint32_t *p_horizontal_range, uint32_t *p_vertical_distance, uint32_t *p_sprite_end)
{
	uint16_t vertical_range = (uint16_t)*p_vertical_range;
	uint16_t horizontal_range = (uint16_t)*p_horizontal_range;
	uint16_t d0 = 0, d4 = 0, x_offset = 0, y_offset = 0, y_position = 0;
	uint32_t sprite_end = 0, vertical_distance = 0;
	uint16_t t1 = 0, t2 = 0;

	io_write16(object + 0x40u, 0xFFFFu);
	vertical_distance = io_read8(object + 0x30u);
	vertical_distance = (uint16_t)(vertical_distance << 3);
	d0 = (uint16_t)(io_read16(object + 0x50u) + data_0225a0[vertical_distance / 2u]);
	y_position = (uint16_t)(io_read16(object + 0x54u) + rom_0225A2[vertical_distance / 2u]);
	x_offset = rom_0225A4[vertical_distance / 2u];
	y_offset = rom_0225A6[vertical_distance / 2u];
	sprite_end = SPRITE_RAM + 0x2880u;
	do
	{
		if ((io_read8(sprite_end + 0x60u) & 0x80u) != 0u)
		{
			horizontal_range = (uint16_t)(io_read16(sprite_end + 0x64u) + x_offset);
			r82 = horizontal_range;
			t1 = io_read16(sprite_end + 0x50u);
			d4 = (uint16_t)(t1 - d0);
			r76 = d4;
			if (t1 < d0)
			{
				d4 = (uint16_t)(0u - d4);
				r76 = d4;
			}
			if (d4 <= horizontal_range)
			{
				vertical_distance = io_read16(sprite_end + 0x66u);
				vertical_distance = (uint16_t)(vertical_distance + y_offset);
				t2 = io_read16(sprite_end + 0x54u);
				vertical_range = (uint16_t)(t2 - y_position);
				r79 = vertical_range;
				if (t2 < y_position)
				{
					vertical_range = (uint16_t)(0u - vertical_range);
					r79 = vertical_range;
				}
				if (vertical_range <= vertical_distance && d4 <= io_read16(object + 0x40u))
				{
					io_write16(object + 0x40u, d4);
					io_write8(object + 0x42u, io_read8(sprite_end + 0x26u));
					io_write16(object + 0xC0u, io_read16(sprite_end + 0x54u));
				}
			}
		}
		sprite_end += 0x80u;
	} while (sprite_end != SPRITE_RAM + 0x3880u);
	r65 = d0;
	r74 = y_offset;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_x_offset = (*p_x_offset & 0xFFFF0000u) | x_offset;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
	*p_vertical_range = (*p_vertical_range & 0xFFFF0000u) | vertical_range;
	*p_horizontal_range = (*p_horizontal_range & 0xFFFF0000u) | horizontal_range;
	*p_vertical_distance = vertical_distance;
	*p_sprite_end = sprite_end;
}

/* Returns whether the object's horizontal position has reached the screen boundary for its direction. */
uint32_t check_object_screen_limit(uint8_t direction, uint32_t object)
{
	uint32_t carry = 0;

	if (direction != 0u)
	{
		if (io_read16(object + 0x50u) >= 0x90u)
		{
			carry = 0u;
			return carry;
		}
		carry = 1u;
		return carry;
	}
	if (io_read16(object + 0x50u) >= 0x170u)
	{
		carry = 1u;
		return carry;
	}
	carry = 0u;
	return carry;
}

/* Steps the object's walk state machine through its phases, starting or advancing the walk animation. */
void step_walk_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_walk_state_from_dispatch(object);
		return;
	case 1:
		update_object_phase_and_clear_walk(object);
		return;
	case 2:
		advance_object_walk_timer(object);
		return;
	case 3:
		update_object_walk_frame(object);
		return;
	}
}

/* Sets the object to walking state by writing state 2, resetting its timer, and enabling its walk
   animation flag. */
void set_walk_state_from_dispatch(uint32_t object)
{
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x30u, 0u);
	io_write8(object + 0x72u, 1u);
}

/* Decrements the object's phase timer and, when it reaches zero, clears the walk flags and advances the
   object's step counter. */
void update_object_phase_and_clear_walk(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		clear_object_walk_flags(object);
	}
}

/* Clears bit 4 from the walk flag field at offset 0x16 and from every enemy slot's flag field at
   0x80-byte intervals. */
void clear_object_walk_flags(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
	io_write8(object + 0x296u, io_read8(object + 0x296u) & ~4u);
	io_write8(object + 0x316u, io_read8(object + 0x316u) & ~4u);
	io_write8(object + 0x396u, io_read8(object + 0x396u) & ~4u);
	io_write8(object + 0x416u, io_read8(object + 0x416u) & ~4u);
	io_write8(object + 0x496u, io_read8(object + 0x496u) & ~4u);
	io_write8(object + 0x516u, io_read8(object + 0x516u) & ~4u);
}

/* Increments the object's walk animation timer and sets its walk animation flag when the walk flag at
   offset 0x96 is set. */
void advance_object_walk_timer(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x72u, 1u);
	}
}

/* Decrements the object's walk frame counter and, when it expires, resets the walk state, timer, and
   sets the object's action byte. */
void update_object_walk_frame(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		io_write8(object + 0x32u, data_02269e[unk_104310]);
	}
}

/* Steps the object's run state machine through its phases, starting or advancing the run animation. */
void step_run_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 1:
		update_object_phase_and_clear_walk(object);
		return;
	case 2:
		advance_object_walk_timer(object);
		return;
	case 3:
		update_object_walk_frame(object);
		return;
	case 0:
		start_object_run_state(object);
		return;
	}
}

/* Sets the object to running state by writing state 3, resetting its timer, and enabling its run
   animation flag. */
void start_object_run_state(uint32_t object)
{
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x72u, 1u);
	io_write8(object + 0x30u, 1u);
}

/* Starts or steps the object's animation in direction 2 depending on its current step counter. */
void step_object_animation_direction_2(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_directional_animation(object);
		return;
	case 1:
		step_directional_animation(object);
		return;
	}
}

/* Sets the object's animation direction to 2 and starts its animation frame at 1. */
void set_directional_animation(uint32_t object)
{
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x72u, 1u);
	io_write8(object + 0x30u, 0u);
}

/* Decrements the animation frame counter and when it reaches 1, sets the object's state to 1 and resets
   the frame counter to 0. */
void step_directional_animation(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
	}
}

/* Starts or steps the object's animation in direction 3 depending on its current step counter. */
void step_object_animation_direction_3(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 1:
		step_directional_animation(object);
		return;
	case 0:
		set_directional_animation_3(object);
		return;
	}
}

/* Sets the object's animation direction to 3 and starts its animation frame at 1. */
void set_directional_animation_3(uint32_t object)
{
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x72u, 1u);
	io_write8(object + 0x30u, 1u);
}

/* Runs the enemy's state handler for falling, dispatching to fall movement, vertical speed,
   ahead-collision, or dynamite-hit based on the state byte. */
void run_enemy_fall_state_handler(uint32_t enemy, uint32_t *p_y_position, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t y_result = *p_y_result;
	uint16_t d0 = 0, d2 = 0, forward_y = 0;

	d0 = data_02279a;
	r65 = d0;
	r67 = rom_02279C;
	d2 = rom_02279E;
	y_position = (y_position & ~0xFFFFu) | rom_0227A0;
	r74 = y_position;
	if (io_read8(enemy + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		r70 = d2;
		set_directional_animation_4(enemy);
		break;
	case 1:
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		enemy_fall_movement_handler(d2, y_position, enemy, p_tile_result, p_vertical_speed, &y_result, p_target_slot);
		break;
	case 2:
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		enemy_vertical_speed_handler(d2, y_position, enemy, p_tile_result, p_vertical_speed, &y_result, p_target_slot);
		break;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r65 & 0xFF00u));
		forward_y = (uint16_t)r67;
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		check_object_ahead_collisions(d0, forward_y, d2, y_position, enemy, p_tile_result, p_vertical_speed, &y_result, p_target_slot);
		break;
	case 4:
		r70 = d2;
		check_object_hit_by_dynamite(enemy);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_y_result = (*p_y_result & 0xFFFF0000u) | (y_result & 0xFFFFu);
}

/* Increments the object's animation frame counter and sets the animation direction to 4. */
void set_directional_animation_4(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 4u);
	io_write8(object + 0x16u, 0u);
}

/* When the enemy's fall flag is set, advances its state, sets its fall speed, checks for a sprite
   collision below, and adjusts its vertical speed. */
void enemy_fall_movement_handler(uint16_t x_position, uint32_t y_position, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t x_position_out = *p_x_position_out;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t y_position_2 = 0;

	if ((io_read8(enemy + 0x316u) & 4u) != 0u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		clear_object_walk_flags(enemy);
		d7 = 0x200u;
		if (io_read8(enemy + 0x2Bu) != 0u)
			d7 = (uint16_t)(0u - d7);
		io_write16(enemy + 0x78u, d7);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFB0u);
		x_position_out = x_position;
		r82 = x_position_out;
		y_position_2 = (uint16_t)(y_position + 0x48u);
		r74 = y_position;
		check_sprite_collision(y_position, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry)
		{
			io_write16(enemy + 0x7Cu, 0x880u);
			check_object_vertical_speed(enemy);
		}
		else
		{
			io_write16(enemy + 0x7Cu, 0x780u);
			check_object_vertical_speed(enemy);
		}
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks a sprite collision for the enemy, sets its horizontal speed based on the result, and adjusts
   its vertical speed depending on whether it is falling. */
void enemy_vertical_speed_handler(uint16_t x_position, uint32_t y_position, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = x_position;
	r82 = x_position_out;
	y_position_2 = (uint16_t)y_position;
	r74 = y_position;
	check_sprite_collision(y_position, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		d7 = 0x200u;
		if (io_read8(enemy + 0x2Bu) != 0u)
			d7 = (uint16_t)(0u - d7);
		io_write16(enemy + 0x78u, d7);
	}
	else
		io_write16(enemy + 0x78u, 0u);
	if ((int16_t)io_read16(enemy + 0x7Cu) >= 0)
		check_object_vertical_speed(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		clear_object_walk_flags(enemy);
		check_object_vertical_speed(enemy);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Stops the object's vertical movement when its speed exceeds a threshold, using a lower limit if the
   object is in a special state. */
void check_object_vertical_speed(uint32_t object)
{
	if (io_read8(object + 0x2Bu) != 0u)
	{
		if (io_read16(object + 0x50u) >= 0x90u)
			return;
		io_write16(object + 0x78u, 0u);
		return;
	}
	if (io_read16(object + 0x50u) >= 0x170u)
	{
		io_write16(object + 0x78u, 0u);
		return;
	}
}

/* Checks for obstacles above, ahead and below an object, resetting its jump and slide when it hits a
   surface, and nudging it forward past a tile it overlaps. */
void check_object_ahead_collisions(uint16_t forward_x, uint16_t forward_y, uint16_t upper_y, uint32_t base_y, uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	d6 = upper_y;
	r82 = d6;
	y_position_2 = (uint16_t)base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry)
		io_write16(object + 0x78u, 0u);
	y_position = forward_x;
	r82 = y_position;
	y_position_2 = forward_y;
	r74 = base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_number;
	if (carry == 0u)
		check_object_vertical_speed(object);
	else if ((uint8_t)r76 != 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		clear_object_walk_flags(object);
		check_object_vertical_speed(object);
	}
	else
	{
		stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
		y_position = forward_x;
		r82 = y_position;
		y_position_2 = (uint16_t)(forward_y - 8u);
		r74 = base_y;
		check_sprite_collision(base_y, object, 0u, p_tile_number, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_number;
		if (carry == 0u || (uint8_t)r76 != 3u)
		{
			y_distance = (y_distance & ~0xFFFFu) | stack;
			r79 = y_distance;
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			clear_object_walk_flags(object);
			check_object_vertical_speed(object);
		}
		else
		{
			y_distance = (y_distance & ~0xFFFFu) | stack;
			r79 = y_distance;
		}
	}
	*p_y_distance = y_distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* When the object is hit by dynamite, sets its state to 4, resets its animation frame, and reads a new
   value from a data table. */
void check_object_hit_by_dynamite(uint32_t object)
{
	if ((io_read8(object + 0x316u) & 4u) != 0u)
	{
		io_write8(object + 0x2Au, 4u);
		io_write8(object + 0x73u, 0u);
		io_write8(object + 0x32u, mem_read8(data_022900[unk_104310] + unk_1041A1));
	}
}

/* Runs the enemy's state handler for walking, dispatching to walk cycle, vertical speed,
   ahead-collision, or dynamite-hit based on the state byte. */
void run_enemy_walk_state_handler(uint32_t enemy, uint32_t *p_y_position, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t y_result = *p_y_result;
	uint16_t d0 = 0, d2 = 0, forward_y = 0;

	d0 = data_02279a;
	r65 = d0;
	r67 = rom_02279C;
	d2 = rom_02279E;
	y_position = (y_position & ~0xFFFFu) | rom_0227A0;
	r74 = y_position;
	if (io_read8(enemy + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		r70 = d2;
		set_directional_animation_4(enemy);
		break;
	case 2:
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		enemy_vertical_speed_handler(d2, y_position, enemy, p_tile_result, p_vertical_speed, &y_result, p_target_slot);
		break;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r65 & 0xFF00u));
		forward_y = (uint16_t)r67;
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		check_object_ahead_collisions(d0, forward_y, d2, y_position, enemy, p_tile_result, p_vertical_speed, &y_result, p_target_slot);
		break;
	case 4:
		r70 = d2;
		check_object_hit_by_dynamite(enemy);
		break;
	case 1:
		r70 = d2;
		start_walk_cycle(enemy);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_y_result = (*p_y_result & 0xFFFF0000u) | (y_result & 0xFFFFu);
}

/* When the object's walk bit is set, increments the animation frame counter, clears the walk flags, and
   sets the horizontal speed to 512 in the facing direction. */
void start_walk_cycle(uint32_t object)
{
	uint16_t d7 = 0;

	if ((io_read8(object + 0x316u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	clear_object_walk_flags(object);
	d7 = 0x200u;
	if (io_read8(object + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(object + 0x78u, d7);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFB0u);
	io_write16(object + 0x7Cu, 0x500u);
	check_object_vertical_speed(object);
}

/* Runs the boss's state handler, dispatching across wave spawning, below-collision, ground landing,
   sprite layer, walk speed, fall, and position clamping based on the state byte. */
void run_boss_wave_state_handler(uint32_t boss, uint32_t *p_spawn_flag, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t spawn_flag = *p_spawn_flag;
	uint32_t y_position = *p_y_position;
	uint16_t d2 = 0, y_position_2 = 0;

	spawn_flag = (spawn_flag & ~0xFFFFu) | data_022a62;
	r65 = spawn_flag;
	r67 = rom_022A64;
	d2 = rom_022A66;
	y_position = (y_position & ~0xFFFFu) | rom_022A68;
	r74 = y_position;
	if (io_read8(boss + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(boss + 0x73u))
	{
	case 0:
		r70 = d2;
		spawn_boss_wave_set(boss, &spawn_flag, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 1:
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		check_object_below_collision(d2, y_position, boss, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		spawn_flag = (spawn_flag & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)r67;
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		r70 = d2;
		check_object_ground_landing((uint16_t)spawn_flag, y_position_2, d2, y_position, boss, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 3:
		r70 = d2;
		*p_speed_y = set_sprite_layer_from_others(*p_speed_y, boss);
		break;
	case 4:
		r70 = d2;
		continue_boss_wave_spawning(boss, &spawn_flag, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 5:
		r70 = d2;
		set_walk_speed_all_slots(boss);
		break;
	case 6:
		r70 = d2;
		enemy_trigger_fall(boss);
		break;
	case 7:
		r70 = d2;
		check_walk_speed_limits(boss);
		break;
	case 8:
		r70 = d2;
		clamp_object_x_position(boss);
		break;
	}
	*p_spawn_flag = spawn_flag;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Increments the boss's wave counter, computes a spawn direction, initialises the wave batch, and plays
   the spawn sound effects. */
void spawn_boss_wave_set(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t sub_state = *p_sub_state;
	uint32_t speed_z = *p_speed_z;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x73u);
	carry = (uint8_t)(t1 + 1u) < t1;
	extend = carry;
	io_write8(boss + 0x73u, t1 + 1u);
	io_write8(boss + 0x13u, 5u);
	io_write8(boss + 0x16u, 0u);
	speed_z = (speed_z & ~0xFFu) | io_read8(boss + 0x6Fu);
	speed_z = (speed_z & ~0xFFu) | m68k_shift(M68K_ROL, (uint8_t)speed_z, 1u, extend, 8);
	speed_z = speed_z & ~0xFEu;
	speed_z = speed_z ^ 1u;
	r82 = speed_z;
	io_write8(boss + 0x2Bu, speed_z);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write16(boss + 0x7Cu, 0x300u);
	a6 = child_script_022acc_ADDRESS;
	initialise_wave_batch(boss, a6, &ignored, &sub_state, p_speed_x, p_speed_y, &speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_result_flag = r64 & 0xFFu;
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, a6);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, a6);
	check_object_vertical_speed(boss);
	*p_sub_state = (*p_sub_state & 0xFFFF0000u) | (sub_state & 0xFFFFu);
	*p_speed_z = speed_z;
}

/* Checks for a surface below the object, sets its horizontal direction and increments its slide counter
   when it lands or is already moving downward. */
void check_object_below_collision(uint16_t below_y, uint32_t base_y, uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, y_position = 0;

	d6 = (uint16_t)(0u - below_y);
	r82 = d6;
	y_position = (uint16_t)base_y;
	r74 = base_y;
	check_sprite_collision(base_y, object, 0u, p_tile_number, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_number;
	if (carry)
	{
		io_write16(object + 0x78u, 0u);
		if ((int16_t)io_read16(object + 0x7Cu) < 0)
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		check_object_vertical_speed(object);
		*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
		return;
	}
	d7 = 0x100u;
	if (io_read8(object + 0x2Bu) == 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(object + 0x78u, d7);
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	check_object_vertical_speed(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the object's vertical speed, checks collisions at several offsets, and adjusts position or
   state when it lands on ground. */
void check_object_ground_landing(uint16_t x_position, uint16_t y_position, uint16_t scan_offset, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position_2 = 0, y_result = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	d6 = scan_offset;
	r82 = d6;
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, &vertical_speed, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry)
		io_write16(object + 0x78u, 0u);
	y_result = (uint16_t)x_position;
	r82 = y_result;
	y_position_2 = y_position;
	r74 = tile_number;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, &vertical_speed, &y_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u)
		check_object_vertical_speed(object);
	else if ((uint8_t)r76 != 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((vertical_speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		clear_object_walk_flags(object);
		io_write8(object + 0x72u, 0x85u);
		check_object_vertical_speed(object);
	}
	else
	{
		stack = (vertical_speed & ~0xFFu) | (r79 & 0xFFu);
		y_result = (uint16_t)x_position;
		r82 = y_result;
		y_position_2 = (uint16_t)(y_position - 8u);
		r74 = tile_number;
		check_sprite_collision(tile_number, object, 0u, p_tile_result, &vertical_speed, &y_result, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_result;
		if (carry == 0u || (uint8_t)r76 != 3u)
		{
			vertical_speed = (vertical_speed & ~0xFFFFu) | stack;
			r79 = vertical_speed;
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((vertical_speed & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			clear_object_walk_flags(object);
			io_write8(object + 0x72u, 0x85u);
			check_object_vertical_speed(object);
		}
		else
		{
			vertical_speed = (vertical_speed & ~0xFFFFu) | stack;
			r79 = vertical_speed;
		}
	}
	*p_vertical_speed = vertical_speed;
	*p_y_result = (*p_y_result & 0xFFFF0000u) | (y_result & 0xFFFFu);
}

/* Counts down a timer and when it expires picks the object's sprite layer from four other objects, then
   loads its sprite table and facing direction. */
uint32_t set_sprite_layer_from_others(uint32_t sprite_write_position, uint32_t object)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0, lookup_result = 0, object_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return sprite_write_position;
	io_write8(object + 0x13u, 6u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	sprite_write_position = set_sprite_write_position_max();
	d7 = 4u;
	if (unk_1041A7 != 3u || (io_read8(SPRITES_1825E0) & 0x80u) == 0u)
	{
		d7 = 3u;
		if (unk_1041A6 != 3u || (io_read8(SPRITES_1822E0) & 0x80u) == 0u)
		{
			d7 = 2u;
			if (unk_1041A5 != 3u || (io_read8(SPRITES_181FE0) & 0x80u) == 0u)
			{
				d7 = 1u;
				if (unk_1041A4 != 3u || (io_read8(SPRITES_181CE0) & 0x80u) == 0u)
					d7 = 0u;
			}
		}
	}
	io_write8(object + 0x12u, d7);
	object_2 = object;
	lookup_sprite_table(object_2, &ignored, &lookup_result, &zero);
	if (zero == 0u)
	{
		io_write8(object + 0x2Bu, 0u);
		if (mem_read16(lookup_result + 0x50u) < io_read16(object + 0x50u))
			io_write8(object + 0x2Bu, 1u);
	}
	return sprite_write_position;
}

/* Continues the boss's wave spawning when the spawn flag is set, clearing walk flags, initialising the
   batch, and copying the boss's facing to the spawn target. */
void continue_boss_wave_spawning(uint32_t boss, uint32_t *p_result_flag, uint32_t *p_sub_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t sub_state = *p_sub_state;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	if ((io_read8(boss + 0x316u) & 4u) != 0u)
	{
		clear_object_walk_flags(boss);
		t1 = io_read8(boss + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(boss + 0x73u, t1 + 1u);
		table_address = child_script_022c4c_ADDRESS;
		initialise_wave_batch(boss, table_address, &ignored, &sub_state, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
		*p_result_flag = r64 & 0xFFu;
		if (*p_result_flag != 0u)
		{
			io_write8(r50 + 0x12u, io_read8(boss + 0x12u));
			io_write8(r50 + 0x26u, m68k_shift(M68K_ROR, io_read8(boss + 0x2Bu), 1u, extend, 8) + 0x40u);
		}
	}
	*p_sub_state = (*p_sub_state & 0xFFFF0000u) | (sub_state & 0xFFFFu);
}

/* When the object's walk bit is set, clears walk flags, sets vertical speed, increments the animation
   frame counter, and writes a speed value into the speed field of every enemy slot. */
void set_walk_speed_all_slots(uint32_t object)
{
	if ((io_read8(object + 0x316u) & 4u) != 0u)
	{
		clear_object_walk_flags(object);
		io_write16(object + 0x7Eu, 0xFFC0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 6u, 0x80u);
		io_write8(object + 0x86u, 0x80u);
		io_write8(object + 0x106u, 0x80u);
		io_write8(object + 0x186u, 0x80u);
		io_write8(object + 0x206u, 0x80u);
		io_write8(object + 0x286u, 0x80u);
		io_write8(object + 0x306u, 0x80u);
		io_write8(object + 0x386u, 0x80u);
		io_write8(object + 0x406u, 0x80u);
		io_write8(object + 0x486u, 0x80u);
		io_write8(object + 0x506u, 0x80u);
	}
}

/* Clamps the horizontal position, then if the fall counter is zero, sets a flag, clears walk flags, sets
   a fall timer, gives upward velocity, increments the animation frame, and plays a fall sound. */
void enemy_trigger_fall(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x54u) >= 0x10)
		return;
	io_write8(enemy + 2u, io_read8(enemy + 2u) | 0x20u);
	clear_object_walk_flags(enemy);
	io_write16(enemy + 0x54u, 0x10u);
	io_write16(enemy + 0x7Cu, 0x280u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	unk_105830 = 1u;
	sound_byte = 0x4Eu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Clamps the object's speeds to their limits, and when the vertical speed is too small it clears the
   walk flags and restarts the animation. */
void check_walk_speed_limits(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x54u) < 0x10)
	{
		clear_object_walk_flags(object);
		io_write16(object + 0x54u, 0x10u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Clamps the object's horizontal position to a maximum limit, advancing a counter and resetting the
   value when the position exceeds the threshold. */
void clamp_object_x_position(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x50u) < 0x48)
	{
		unk_104007++;
		io_write16(object + 2u, 0u);
	}
}

/* Picks a random sprite frame variant, loads the sprite data from a ROM table, sets the animation
   direction on the enemy and all its group members, and advances the frame counter. */
uint32_t load_enemy_sprite_frame(uint32_t tile_data, uint32_t enemy)
{
	uint8_t d7_2 = 0;
	uint32_t a6 = 0, d7 = 0;
	uint16_t t1 = 0;

	d7 = io_read8(enemy + 0x74u);
	tile_data = IN_PAGE(tile_data, io_read8(enemy + 0x75u));
	if ((tile_data & 0x1Fu) == 0u)
	{
		d7 = generate_random_seed(d7);
		d7 = d7 & 3u;
		io_write8(enemy + 0x74u, d7);
	}
	tile_data = IN_PAGE(tile_data, io_read8(enemy + 0x75u));
	tile_data = LINKED(tile_data, tile_data & 0x1Fu);
	tile_data = LINKED(tile_data, (uint16_t)tile_data >> 3);
	tile_data = (tile_data & ~0xFFu) | mem_read8(data_023282[d7 & 0x3FFFu] + (uint16_t)tile_data);
	tile_data = LINKED(tile_data, (uint16_t)(tile_data << 2));
	a6 = data_0232a2[(uint16_t)tile_data / 4u];
	tile_data = IN_PAGE(tile_data, io_read8(enemy + 0x75u));
	tile_data = LINKED(tile_data, tile_data & 7u);
	d7_2 = data_0232de[mem_read8(a6 + (uint16_t)tile_data)];
	io_write8(enemy + 0x28u, d7_2);
	io_write8(enemy + 0x26u, d7_2);
	io_write8(enemy + 0xA6u, d7_2);
	io_write8(enemy + 0x126u, d7_2);
	io_write8(enemy + 0x1A6u, d7_2);
	io_write8(enemy + 0x226u, d7_2);
	io_write8(enemy + 0x2A6u, d7_2);
	io_write8(enemy + 0x326u, d7_2);
	io_write8(enemy + 0x3A6u, d7_2);
	io_write8(enemy + 0x13u, 3u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x216u, io_read8(enemy + 0x216u) | 1u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	tile_data = IN_PAGE(tile_data, io_read8(enemy + 0x75u));
	t1 = tile_data & 7u;
	tile_data = LINKED(tile_data, t1);
	r82 = tile_data;
	if (t1 == 0u)
		io_write8(enemy + 0x37u, TABLE8(data_015a9c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	io_write8(enemy + 0x39u, io_read8(enemy + 0x39u) | 0x10u);
	return tile_data;
}

/* Clears the group part's active flags and bullet-active bits, plays a sound, and advances its timer by
   one or two depending on a flag. */
void handle_group_part_deactivate(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x73u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	clear_group_bullet_active(object);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Resets the object's frame index to zero when a condition flag is set, stopping the fade-out animation. */
void reset_fade_out_frame(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
		io_write8(object + 0x73u, 0u);
}

/* When the object's flag at offset 0x96 has bit 2 set, sets its state to 2 and raises the bit at offset
   0x39. */
void check_horse_dismount_state(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, 2u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Dispatches the group part's per-frame behaviour by stepping through its state byte, from transition
   and attack through collision checks and explosion to spawn and hurt timers. */
void run_group_part_state_machine(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	switch (io_read8(object + 0x73u))
	{
	case 0:
		trigger_group_part_transition(object);
		return;
	case 1:
		check_enemy_attack_state(object);
		return;
	case 2:
		check_projectile_wall_hit(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		check_projectile_floor_hit(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		check_explosion_timer(object);
		return;
	case 5:
		*p_y_distance = decrement_frame_countdown(*p_y_distance, object);
		return;
	case 6:
		init_enemy_from_pattern(object);
		return;
	case 7:
		handle_group_part_explode(object);
		return;
	case 8:
		check_spawn_flag_advance(object);
		return;
	case 9:
		check_spawn_flag_reset(object);
		return;
	case 10:
		check_hurt_damage_timer(object);
		return;
	case 11:
		decrement_frame_countdown_with_global(object);
		return;
	case 12:
		skip_group_part_step();
		return;
	}
}

/* Sets the object's state to five, clears a counter, advances its timer, and plays two sound commands. */
void trigger_group_part_transition(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(object + 0x13u, 5u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
}

/* When the object's flag at offset 0x16 has bit 2 set, sets its action to 8, adjusts two sprite offsets,
   and advances its state. */
void check_enemy_attack_state(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 6u, 8u);
		io_write16(object + 0x7Eu, 0xFFE0u);
		io_write16(object + 0x78u, 0xFEC0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Checks for a wall collision and on a non-floor hit adjusts position, clears bullet flags, sets a
   bounce vector, and plays a sound. */
void check_projectile_wall_hit(uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t object_2 = 0, y_position = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	*p_y_result = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFDCu;
	check_sprite_collision(tile_number, object, 0u, &tile_result, &vertical_speed, p_y_result, &y_position, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry && (uint8_t)r76 != 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((vertical_speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		clear_group_bullet_active(object);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		tile_result &= ~0xFFu;
		vertical_speed = (vertical_speed & ~0xFFFFu) | 0x480u;
		r79 = vertical_speed;
		object_2 = object;
		*p_y_result = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)vertical_speed, object_2);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_tile_result = tile_result;
	*p_vertical_speed = vertical_speed;
}

/* Checks for a floor collision only when the object is falling, and on a hit adjusts position, clears
   bullet flags, and increments state. */
void check_projectile_floor_hit(uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_vertical_speed, uint32_t *p_y_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		return;
	*p_y_result = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFDCu;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_vertical_speed, p_y_result, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u)
	{
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_vertical_speed & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	clear_group_bullet_active(object);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* When the object's byte at offset 0x1B is nonzero, sets a timer byte to 0x78 and advances the state. */
void check_explosion_timer(uint32_t object)
{
	if (io_read8(object + 0x1Bu) != 0u)
	{
		io_write8(object + 0x72u, 0x78u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, advances a counter at
   offset 0x73, resets several fields, and sets the sprite write position to its maximum. */
uint32_t decrement_frame_countdown(uint32_t return_value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write32(object + 0x48u, 0x158C4u);
		io_write8(object + 0x36u, 0u);
		io_write8(object + 0x75u, 0u);
		return_value = set_sprite_write_position_max();
	}
	return return_value;
}

/* Reads a pattern byte from a lookup table indexed by the object's counter, writes it to nine offsets
   across the object, resets action and state, advances the state and counter, and raises a flag. */
void init_enemy_from_pattern(uint32_t object)
{
	uint8_t d7 = 0;

	d7 = data_0234ee[io_read8(object + 0x75u) & 7u];
	io_write8(object + 0x28u, d7);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	io_write8(object + 0x1A6u, d7);
	io_write8(object + 0x226u, d7);
	io_write8(object + 0x2A6u, d7);
	io_write8(object + 0x326u, d7);
	io_write8(object + 0x3A6u, d7);
	io_write8(object + 0x13u, 6u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Clears the group part's active flags and bullet-active bits, plays a sound, and advances its timer by
   one or two depending on a flag, switching to state seven when the first flag is set. */
void handle_group_part_explode(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		io_write8(object + 0x13u, 7u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	clear_group_bullet_active(object);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* When the object's flag at offset 0x196 has bit 2 set, advances the state by two, sets action to 7, and
   clears the action byte at offset 0x16. */
void check_spawn_flag_advance(uint32_t object)
{
	if ((io_read8(object + 0x196u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		io_write8(object + 0x13u, 7u);
		io_write8(object + 0x16u, 0u);
	}
}

/* When the object's flag at offset 0x196 has bit 2 set, resets the state byte at offset 0x73 to 6. */
void check_spawn_flag_reset(uint32_t object)
{
	if ((io_read8(object + 0x196u) & 4u) != 0u)
		io_write8(object + 0x73u, 6u);
}

/* Starts a damage timer and a hurt flash on the object when its state flag bit 4 is set. */
void check_hurt_damage_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x72u, 0x80u);
		unk_105830 = 1u;
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, advances a counter at
   offset 0x73 and increments a global counter. */
void decrement_frame_countdown_with_global(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		skip_group_part_step();
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	unk_104007++;
	skip_group_part_step();
}

/* Empty function that does nothing. */
void skip_group_part_step(void)
{
}

/* Checks two condition flags at offset 0x39, advancing the frame counter and clearing the flags when
   either is set, and signals a sound effect when the second flag is active. */
void check_flags_advance_frame(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 2u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
	}
	else if ((io_read8(object + 0x39u + (int16_t)d7) & 1u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & 0xECu);
		unk_105804 |= 1u;
		return;
	}
}

/* Reads a value and a count of word offsets from the parameter data, writes the value to three bytes at
   each offset within the object, advances the frame counter, and returns the remaining count. */
uint32_t set_offsets_to_value(uint32_t object)
{
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a2 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	d0 = mem_read8(r50);
	count = mem_read8(a2);
	count = (uint8_t)(count - 1u);
	a2++;
	do
	{
		d7 = mem_read16(a2);
		io_write8(object + 0x27u + (int16_t)d7, d0);
		io_write8(object + 0x28u + (int16_t)d7, d0);
		io_write8(object + 0x26u + (int16_t)d7, d0);
		t1 = count - 1u;
		count = t1;
		a2 += 2u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r50 = a2;
	r67 = count;
	return count;
}

/* Applies the object's scroll speed, then dispatches its state to spawn parts, fall, or the common
   handler. */
void dispatch_scroll_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(state_handlers_0243f0, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_part_records_ADDRESS:
		spawn_part_records(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_fall_state_ADDRESS:
		enemy_fall_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Applies the object's scroll speed, then dispatches its state to spawn type-minus-27 parts, enter hit
   state, or the common handler. */
void dispatch_hit_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	apply_scroll_speed_normal(object);
	jump_target = TABLE32(state_handlers_024410, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_27_parts_ADDRESS:
		spawn_type_minus_27_parts(object, p_result, p_count_out);
		break;
	case empty_body_stub_ADDRESS:
		empty_body_stub();
		break;
	case enemy_hit_state_ADDRESS:
		enemy_hit_state(object);
		break;
	case common_hit_handler_ADDRESS:
		common_hit_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Writes the object's tile and palette addresses, loads part records from a table, sets their frame
   flags, and increments the object's sub-type. */
void spawn_part_records(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x152ACu);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_02444e_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	count = set_enemy_frame_flags(count, object);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Loads type-minus-27 part records, sets flags at offsets 6, 0x86, and 0x106, counts sprite frames, and
   increments the object's sub-type. */
void spawn_type_minus_27_parts(uint32_t object, uint32_t *p_count, uint32_t *p_count_2)
{
	uint32_t count = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x15338u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_27_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x106u, 1u);
	count = update_sprite_frame_counter(count, object);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* A function with an empty body that performs no operations. */
void empty_body_stub(void)
{
}

/* Enqueues a wave command, sets the enemy's state to fall, decrements its animation counter, and plays a
   sound. */
void enemy_fall_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	io_write8(enemy + 0x2Au, 4u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~4u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Sets the enemy's state to hit, decrements its animation counter, and plays a sound. */
void enemy_hit_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, 7u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Forwards the object and its parameters to the common spawn handler for hit-state objects. */
void common_hit_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;

	run_rider_collision_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Dispatches an object's state to spawn type-minus-8 parts, enter stumble state, or fall through to the
   common handler. */
void dispatch_stumble_enemy_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024500, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_8_parts_ADDRESS:
		*p_result = spawn_type_minus_8_parts(object);
		break;
	case empty_body_placeholder_ADDRESS:
		empty_body_placeholder();
		break;
	case enemy_stumble_state_ADDRESS:
		enemy_stumble_state(object);
		break;
	case run_rider_state_wrapper_ADDRESS:
		run_rider_state_wrapper(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Selects a tile address based on two global flags, loads type-minus-8 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_8_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x148u, 0x152ACu);
	if (unk_10430B == 0u && unk_104300 == 0u)
		io_write32(object + 0x148u, 0x15354u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = type_minus_8_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A function with an empty body that performs no operations. */
void empty_body_placeholder(void)
{
}

/* Enqueues a wave command, sets the enemy's state to stumble, decrements its animation counter, and
   plays a sound. */
void enemy_stumble_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	enqueue_wave_command_if_active(0u, enemy);
	io_write8(enemy + 0x2Au, 5u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_wrapper(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the rider's state through a jump table to spawn parts, a no-op, die, or the common rider
   state handler. */
void dispatch_rider_state_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0245a6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_70_parts_ADDRESS:
		*p_collision_tile = spawn_type_minus_70_parts(object);
		break;
	case empty_body_noop_ADDRESS:
		empty_body_noop();
		break;
	case enemy_die_state_ADDRESS:
		enemy_die_state(object);
		break;
	case run_rider_state_common_ADDRESS:
		run_rider_state_common(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Sets the object's tile and palette addresses, loads type-minus-70 part records, and increments the
   object's sub-type. */
uint32_t spawn_type_minus_70_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x29u);
	data_pointer = type_minus_70_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A function with an empty body that performs no operations. */
void empty_body_noop(void)
{
}

/* Sets the enemy's state to die, decrements its animation counter, and plays a sound. */
void enemy_die_state(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, 8u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common rider state handler and merges the updated tile number back into the result. */
void run_rider_state_common(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Stores the object as the current scroll target and applies its scroll speed to the scroll position. */
void apply_scroll_speed_normal(uint32_t object)
{
	uint32_t scroll_position = 0;

	r49 = object;
	scroll_position = r49;
	apply_scroll_speed(object, scroll_position);
}

/* Stores the object offset by 0x80 as the current scroll target and applies its scroll speed to the
   scroll position. */
void apply_scroll_speed_upper(uint32_t object)
{
	uint32_t scroll_position = 0;

	r49 = object + 0x80u;
	scroll_position = r49;
	apply_scroll_speed(object, scroll_position);
}

/* Adds the object's scroll speed to the scroll position, using a different speed when the object's flag
   at offset 2 is set. */
void apply_scroll_speed(uint32_t object, uint32_t scroll_position)
{
	uint16_t d1 = 0;

	if ((io_read8(object + 2u) & 0x20u) != 0u)
	{
		io_write16(scroll_position + 8u, io_read16(scroll_position + 8u) + unk_104116);
		d1 = (uint16_t)(0u - unk_104114);
		io_write16(scroll_position + 0xCu, io_read16(scroll_position + 0xCu) + d1);
		r67 = d1;
		return;
	}
	io_write16(scroll_position + 8u, io_read16(scroll_position + 8u) + unk_104112);
	d1 = (uint16_t)(0u - unk_104110);
	io_write16(scroll_position + 0xCu, io_read16(scroll_position + 0xCu) + d1);
	r67 = d1;
}

/* Reads a word from a table pointed to by a counter, checks a flag in the object's data at that offset,
   and if set increments the object's state at offset 0x71 and sets offsets 0x74 and 0x73. */
void check_collision_flag(uint32_t object)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x16u + (int16_t)d7) & 4u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x74u, 0xCu);
		io_write8(object + 0x73u, 0u);
	}
}

/* Checks whether the object's current position is within the scroll range defined at offsets 0xC0 and
   0xC2, and if so clears a flag and increments the state at offset 0x71. */
void check_scroll_range(uint32_t object, uint32_t *p_current_position, uint32_t *p_scroll_start)
{
	uint16_t current_position = 0, d7 = 0, scroll_start = 0;
	uint16_t t1 = 0;

	scroll_start = io_read16(object + 0xC0u);
	d7 = io_read16(object + 0xC2u);
	t1 = io_read16(object + 0x50u);
	current_position = (uint16_t)(t1 - scroll_start);
	if (scroll_start <= t1 && current_position < (uint16_t)(d7 - scroll_start + 1u))
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	}
	r79 = current_position;
	r82 = scroll_start;
	*p_current_position = (*p_current_position & 0xFFFF0000u) | current_position;
	*p_scroll_start = (*p_scroll_start & 0xFFFF0000u) | scroll_start;
}

/* Picks a random projectile type from a table using the seed, writes its data into the object at offsets
   0xC0 and 0xC2, and bumps the object's spawn counter. */
uint32_t spawn_random_projectile(uint32_t base_data, uint32_t seed, uint32_t object)
{
	uint16_t d7 = 0;

	seed = generate_random_seed(seed);
	seed = ((uint16_t)seed >> 1) & 0xEu;
	base_data = (base_data & ~0xFFFFu) | data_0246c8[seed / 2u];
	d7 = rom_0246CA[seed / 2u];
	io_write16(object + 0xC0u, base_data);
	io_write16(object + 0xC2u, d7);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r82 = base_data;
	return base_data;
}

/* Ticks the wave's facing timer, updates the facing sprite and speeds, and advances the wave step when
   the timer expires. */
void tick_wave_facing(uint32_t wave, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint16_t d0 = 0, d7 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	a2 = r50 + 2u;
	d7 = mem_read16(r50);
	d0 = mem_read16(a2);
	r65 = d0;
	a2 += 2u;
	if (io_read8(wave + 0x73u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)unk_104310 << 1);
		io_write8(wave + 0x72u, mem_read8(mem_read32(a2) + d7));
		io_write8(wave + 0x73u, io_read8(wave + 0x73u) + 1u);
		a2 += 4u;
	}
	aim_facing_sprite((uint8_t)d0, d7, wave, p_speed_y, p_speed_z, &angle_x, &angle_y);
	t1 = io_read8(wave + 0x72u);
	io_write8(wave + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(wave + 0x71u, io_read8(wave + 0x71u) + 1u);
		io_write16(wave + 0x72u, 0u);
	}
	r50 = a2;
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* When the entity's timer is one, updates sprite speeds, looks up the sprite table, and computes the
   facing angle from the offset, storing the facing direction and resetting the timer to eight. */
void aim_facing_sprite(uint8_t facing_direction, uint32_t sprite_offset, uint32_t entity, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint32_t zero = 0;
	uint8_t d0 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_r65 = 0;
	uint8_t t1 = 0;

	saved_r65 = r65;
	t1 = io_read8(entity + 0x74u);
	io_write8(entity + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a4 = entity + (int16_t)sprite_offset;
		stack = facing_direction;
		update_entity_sprite_speeds(entity, a4, &ignored, p_speed_y, p_speed_z, &angle_x, &angle_y, &sprite_offset);
		io_write8(entity + 0x74u, io_read8(entity + 0x74u) + 1u);
		lookup_sprite_table(a4, &ignored_2, &a6, &zero);
		d0 = (uint8_t)stack;
		if (zero == 0u)
		{
			stack = d0;
			compute_sprite_facing_from_offset(entity, a4, a6, &angle_x, &angle_y, &ignored_2);
			io_write8(a4 + 0x26u, io_read8(a4 + 0x28u));
			io_write8(entity + 0x13u, stack);
			io_write8(entity + 0x16u, 0u);
			io_write8(entity + 0x74u, 8u);
		}
	}
	r65 = saved_r65;
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Writes a frame number and sets per-enemy animation flags in a block of enemy records, looping through
   each one. */
uint32_t set_enemy_frame_flags(uint32_t count, uint32_t enemies)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (count & ~0xFFu) | io_read8(enemies + 0x21u);
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	a6 = enemies;
	do
	{
		d7 = io_read8(a6 + 0x19u) & 0x9Fu;
		if (unk_104300 != 2u)
			d7 |= 0x20u;
		else
			d7 |= 0x40u;
		io_write8(a6 + 0x19u, d7);
		a6 += 0x80u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Calls initialise_wave_batch with a wave data table to spawn the next batch of enemies from a stream,
   returning the result byte and updated y position. */
void stream_handler_0247fa(uint32_t entity, uint32_t *p_result_byte, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_entity_out, uint32_t *p_wave_data_pointer)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, table_address = 0;

	table_address = child_script_024810_ADDRESS;
	initialise_wave_batch(entity, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_entity_out, p_wave_data_pointer, &extend);
	*p_result_byte = r64 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches to load enemy parts, resolve a fall, or clear enemy position based on the action index from
   a handler table. */
void dispatch_enemy_group_action(uint32_t tile_number, uint16_t action_index, uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024822, 0x4u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case load_enemy_parts_ADDRESS:
		load_enemy_parts(enemy, p_count, p_x_position, p_y_offset);
		break;
	case resolve_object_fall_ADDRESS:
		resolve_object_fall(tile_number, enemy, p_count, p_x_position, p_y_offset, p_target_slot);
		break;
	case clear_enemy_position_ADDRESS:
		clear_enemy_position(enemy);
		break;
	}
}

/* Loads enemy data from a ROM table, sets its sprite position, and initialises its animation and speed
   fields. */
void load_enemy_parts(uint32_t enemy, uint32_t *p_count, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint32_t x_position = *p_x_position;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x3D4AAu);
	data_pointer = type_minus_71_parts_ADDRESS;
	load_object_data_from_table(enemy, p_count, &ignored, &data_pointer);
	set_object_sprite_position(enemy, &x_position, p_y_offset);
	r82 = *p_y_offset;
	io_write16(enemy + 0x78u, (*p_y_offset & ~0xFFu) | (r82 & 0xFFu));
	io_write8(enemy + 0x13u, 6u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks the enemy for a ground collision, and if it falls, clamps its position, plays a sound, and
   increments its state. */
void resolve_object_fall(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint16_t sprite_flags = 0;
	uint32_t y_position = 0;

	*p_spawn_type = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFF8u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		*p_spawn_type = 0u;
		r82 = 0u;
		r84 = 0u;
		y_position = 0xFFF8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_spawn_type, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
			sound_byte = 3u;
			queue_or_play_sound(sound_byte, 0u);
			io_write32(object + 0x4Cu, 0x305FAu);
			io_write8(object + 0x13u, 0u);
			io_write8(object + 0x16u, 0u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
			unk_105801 = 0x20u;
			if ((int8_t)unk_10619D >= 0)
			{
				unk_10619D = 0x30u;
				unk_106184 = 1u;
			}
		}
	}
}

/* Clears the enemy's position and velocity fields to zero when a movement flag is set. */
void clear_enemy_position(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write16(enemy, 0u);
		io_write16(enemy + 2u, 0u);
		io_write16(enemy + 0x60u, 0u);
		io_write16(enemy + 6u, 0u);
		io_write16(enemy + 0x22u, 0u);
	}
}

/* Sets the object's sprite position, choosing a random offset when no sprite slot is free or computing
   the horizontal offset and direction flag from the distance to the reference object. */
void set_object_sprite_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_offset)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t carry = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, y_offset = 0;
	uint16_t t3 = 0;
	uint32_t t1 = 0, t2 = 0;

	select_next_sprite_slot(&ignored, &d7, &carry);
	if (carry == 0u)
	{
		d7 = generate_random_seed(d7);
		y_offset = (uint16_t)d7;
		io_write16(object + 0x7Cu, ((d7 & 7u) + 1u) << 7);
		io_write16(object + 0x7Eu, 0xFFC0u);
		y_offset = y_offset >> 8;
		y_offset = y_offset & 7u;
		y_offset = (uint16_t)(y_offset << 6);
		y_offset = (uint16_t)(y_offset + 0x100u);
		y_offset = (uint16_t)(0u - y_offset);
	}
	else
	{
		io_write32(object + 0x40u, r49);
		io_write8(object + 0xC0u, 0u);
		t1 = io_read32(object + 0x50u);
		t2 = io_read32(r49 + 0x50u);
		y_offset = t2 - t1;
		if (t2 < t1)
		{
			y_offset = 0u - y_offset;
			io_write8(object + 0xC0u, 1u);
		}
		d7_2 = 0x200u;
		y_offset = y_offset >> 8;
		y_offset = 0x33u == 0u ? y_offset : y_offset / 0x33u;
		r84 = y_offset;
		if (0x33u == 0u)
			halt_forever();
		y_offset = y_offset & ~0x3Fu;
		t3 = y_offset;
		x_position = (uint16_t)(t3 - 0x600u);
		if (t3 >= 0x600u)
		{
			x_position &= 0x1C0u;
			d7_2 += x_position;
			y_offset = (y_offset & ~0xFFFFu) | 0x600u;
		}
		io_write16(object + 0x7Cu, d7_2);
		io_write16(object + 0x7Eu, 0xFFC0u);
		if (io_read8(object + 0xC0u) != 0u)
			y_offset = (y_offset & ~0xFFFFu) | (uint16_t)(0u - y_offset);
		r79 = x_position;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_offset = y_offset;
}

/* Sets the Smith brothers' sprite scroll position and spacing by computing offsets and loading a tile
   from a data table. */
void set_brother_sprite_scroll(uint32_t brother, uint32_t *p_spacing, uint32_t *p_scroll_tile)
{
	uint32_t d6 = 0, d7 = 0, spacing = 0;

	set_brother_spawn_offsets(brother, &d6, &d7);
	randomise_group_spacing((uint16_t)d6, &spacing, &d7);
	d6 = IN_PAGE(d6, unk_104310);
	d6 = LINKED(d6, d6 & 0xFu);
	d6 = (d6 & ~0xFFu) | data_02895e[(uint16_t)d6];
	io_write8(brother + 0x72u, d7 - d6);
	io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	r49 = data_02895e_ADDRESS;
	r82 = d6;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_scroll_tile = d6;
}

/* Sets the x and y offsets for the Smith brothers' spawn position based on facing direction and whether
   a sprite slot is available. */
void set_brother_spawn_offsets(uint32_t object, uint32_t *p_x_offset, uint32_t *p_y_offset)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, x_offset = 0, y_offset = 0;

	if (io_read8(object + 0x43u) != 0u)
	{
		x_offset = 0xFFFFFF80u;
		r84 = 0xFFFFFF80u;
		y_offset = 0xFFFFFF90u;
		if (unk_106185 == 0u)
		{
			find_available_sprite_slot(&ignored, &carry);
			if (carry == 0u)
			{
				x_offset = 0xFFFFFF98u;
				r84 = 0xFFFFFF98u;
				y_offset = 0xFFFFFFB0u;
			}
		}
	}
	else
	{
		x_offset = 0x50u;
		r84 = 0x50u;
		y_offset = 0x68u;
		if (unk_106185 == 0u)
		{
			find_available_sprite_slot(&ignored, &carry);
			if (carry == 0u)
			{
				x_offset = 0x58u;
				r84 = 0x58u;
				y_offset = 0x68u;
			}
		}
	}
	*p_x_offset = x_offset;
	*p_y_offset = y_offset;
}

/* Counts down a timer on the object, and when it reaches one checks four sprite slots for a facing and
   flag condition, advancing the object's action state and clearing a bit flag if a match is found. */
void check_sprite_slots_and_advance(uint32_t object)
{
	uint32_t carry = 0;
	uint32_t enemy = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	r49 = SPRITE_RAM + 0x1C80u;
	enemy = SPRITE_RAM + 0x1C80u;
	carry = check_facing_and_bit_flag(enemy);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		enemy = SPRITE_RAM + 0x1F80u;
		carry = check_facing_and_bit_flag(enemy);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			enemy = SPRITE_RAM + 0x2280u;
			carry = check_facing_and_bit_flag(enemy);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				enemy = SPRITE_RAM + 0x2580u;
				carry = check_facing_and_bit_flag(enemy);
				if (carry == 0u)
				{
					io_write8(object + 0x72u, io_read8(object + 0x72u) + 1u);
					return;
				}
			}
		}
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
}

/* Returns whether the enemy has a nonzero byte at offset 2 and the high bit of its animation flags at
   offset 0x60 is set. */
uint32_t check_facing_and_bit_flag(uint32_t enemy)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(enemy + 2u) != 0u && (io_read8(enemy + 0x60u) & 0x80u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Spawns a batch of enemies for the Smith brothers when the wave flag is set, advances the sub-state,
   and clears the flag from all four wave slots. */
void spawn_brother_wave_on_flag(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	if ((io_read8(brother + 0x16u) & 4u) == 0u)
		return;
	spawn_rider_wave_batch(brother, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
	io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	io_write8(brother + 0x16u, io_read8(brother + 0x16u) & ~4u);
	io_write8(brother + 0x96u, io_read8(brother + 0x96u) & ~4u);
	io_write8(brother + 0x116u, io_read8(brother + 0x116u) & ~4u);
	io_write8(brother + 0x196u, io_read8(brother + 0x196u) & ~4u);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Clears the enemy's frame counter at offset 0x73 when its action flag at offset 0x16 is set. */
void clear_frame_counter_on_action(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x73u, 0u);
}

/* Dispatches the Smith brothers' sub-state through its state machine, running explosion, delay, frame,
   wave, timer, and countdown steps. */
void step_brother_state_machine(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	switch ((uint32_t)(int8_t)io_read8(brother + 0x73u))
	{
	case 0:
		trigger_brother_explosion(brother);
		break;
	case 1:
		tick_explosion_delay(brother);
		break;
	case 9:
		leave_state_unchanged();
		break;
	case 2:
		update_entity_frame_timer(brother);
		break;
	case 3:
		check_entity_animation_flag(brother);
		break;
	case 4:
		initialise_rider_wave_entry(brother, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
		break;
	case 5:
		update_brother_wave_motion(brother, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_speed_y, p_wave_data);
		break;
	case 6:
		reset_entity_long_timer(brother);
		break;
	case 7:
		advance_brother_state_timer(brother);
		break;
	case 8:
		reset_entity_action_state();
		break;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Triggers the Smith brothers' explosion sequence, playing sound effects and setting the object's
   animation and timer fields. */
void trigger_brother_explosion(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(brother + 0x2Bu, 0u);
	if (unk_106185 != 0u)
	{
		io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 2u);
		io_write8(brother + 0x13u, 5u);
		io_write8(brother + 0x16u, 0u);
		sound_byte = 0x2Fu;
		queue_or_play_sound(sound_byte, 0u);
		sound_byte = 0xFEu;
		queue_or_play_sound(sound_byte, ignored);
		io_write8(brother + 0x72u, 0x60u);
		return;
	}
	unk_106185++;
	io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	io_write8(brother + 0x13u, 4u);
	io_write8(brother + 0x16u, 0u);
	sound_byte = 0x2Eu;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(brother + 0x72u, 0x4Eu);
}

/* Decrements the object's delay counter at offset 0x72 and sets offset 0x73 to 9 when the counter
   reaches 1. */
void tick_explosion_delay(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		leave_state_unchanged();
		return;
	}
	io_write8(object + 0x73u, 9u);
	leave_state_unchanged();
}

/* An empty handler that changes nothing in the game's state when it is called. */
void leave_state_unchanged(void)
{
}

/* Counts down the entity's frame timer and, when it reaches one, increments its animation frame and
   resets two state bytes. */
void update_entity_frame_timer(uint32_t entity)
{
	uint8_t t1 = 0;

	t1 = io_read8(entity + 0x72u);
	io_write8(entity + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(entity + 0x73u, io_read8(entity + 0x73u) + 1u);
		io_write8(entity + 0x13u, 9u);
		io_write8(entity + 0x16u, 0u);
	}
}

/* When bit 2 of the entity's state byte at offset 0x16 is set, sets a position to a negative value and
   increments the animation frame counter. */
void check_entity_animation_flag(uint32_t entity)
{
	if ((io_read8(entity + 0x16u) & 4u) != 0u)
	{
		io_write16(entity + 0x7Eu, 0xFFC0u);
		io_write8(entity + 0x73u, io_read8(entity + 0x73u) + 1u);
	}
}

/* Computes the approach speed and frame offset for an object moving toward the screen edge, adjusting
   for position and using random spacing when near. */
void calculate_object_approach(uint32_t object, uint32_t *p_speed, uint32_t *p_frame_offset, uint32_t *p_target_position, uint32_t *p_object_x, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t speed = *p_speed;
	uint32_t spacing = *p_spacing;
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint16_t d2 = 0, d4 = 0;
	uint32_t d1 = 0, d7 = 0, frame_offset = 0, lookup_result = 0, object_2 = 0, object_x = 0, target_position = 0;
	uint32_t t1 = 0;

	if (io_read16(object + 0x54u) >= 0x58u)
	{
		io_write16(object + 0xFCu, 0x4C0u);
		d2 = 0x38u;
		object_2 = object;
		lookup_sprite_table(object_2, &d7, &lookup_result, &zero);
		if (zero)
		{
			r82 = 0x28u;
			d7 = 0x58u;
			group_offset = 0x28u;
			randomise_group_spacing(group_offset, &spacing, &d7);
			if (io_read16(object + 0x50u) >= 0x11Au)
				d7 = (uint16_t)(0u - d7);
			d7 &= 0xFFFFu;
			d1 = io_read32(object + 0x50u) + ((d7 << 16) | (d7 >> 16));
		}
		else
		{
			d7 = generate_random_seed(d7);
			if ((d7 & 8u) == 0u)
			{
				r82 = 0x28u;
				d7 = 0x58u;
				group_offset = 0x28u;
				randomise_group_spacing(group_offset, &spacing, &d7);
				if (io_read16(object + 0x50u) >= 0x11Au)
					d7 = (uint16_t)(0u - d7);
				d7 &= 0xFFFFu;
				d1 = io_read32(object + 0x50u) + ((d7 << 16) | (d7 >> 16));
			}
			else
				d1 = mem_read32(lookup_result + 0x50u);
		}
		speed = (speed & ~0xFFFFu) | 0x35u;
		r65 = speed;
		if (io_read16(object + 0x54u) < 0xC0u)
		{
			speed = (speed & ~0xFFFFu) | 0x30u;
			r65 = speed;
		}
	}
	else
	{
		io_write16(object + 0xFCu, 0x840u);
		speed = (speed & ~0xFFFFu) | 0x2Cu;
		r65 = speed;
		d1 = 0x11A0000u;
		d2 = 0xACu;
		d4 = io_read16(object + 0x50u);
		if (d4 >= 0xEAu)
		{
			d1 = 0xBA0000u;
			if (d4 >= 0x11Au)
			{
				d1 = 0x11A0000u;
				if (d4 < 0x14Au)
				{
					d1 = 0x17A0000u;
					d2 = 0x8Cu;
					speed = (speed & ~0xFFFFu) | 0x35u;
					r65 = speed;
				}
			}
		}
	}
	io_write16(object + 0xF2u, d2);
	d7_2 = 0u;
	target_position = 0x80000u;
	object_x = io_read32(object + 0x50u);
	t1 = d1;
	frame_offset = t1 - object_x;
	if (t1 < object_x)
	{
		d7_2++;
		target_position += 0x100000u;
	}
	frame_offset = (int32_t)(frame_offset - target_position) >> 8;
	frame_offset = (uint16_t)speed == 0u ? frame_offset : m68k_divs(frame_offset, (uint16_t)speed);
	if ((uint16_t)speed == 0u)
		halt_forever();
	io_write16(object + 0xF8u, frame_offset);
	io_write16(object + 0xFEu, 0xFFC0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 5u);
	io_write8(object + 0x16u, 0u);
	r67 = d7_2;
	frame_offset = (frame_offset & ~0xFFu) | r67;
	set_sprite_frame_offset((uint8_t)frame_offset, object, &speed, &carry);
	r67 = (r67 & ~0xFF00u) | (frame_offset & 0xFF00u);
	r70 = d2;
	r74 = target_position;
	r76 = object_x;
	*p_speed = speed;
	*p_frame_offset = frame_offset;
	*p_target_position = target_position;
	*p_object_x = object_x;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | group_offset;
}

/* Saves the player's current position into the slide position fields and increments the slide counter
   when the slide flag is set. */
void player_slide_save_position(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write16(player + 0x78u, io_read16(player + 0xF8u));
		io_write16(player + 0x7Cu, io_read16(player + 0xFCu));
		io_write16(player + 0x7Eu, io_read16(player + 0xFEu));
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	}
}

/* Checks if the player's vertical position is below a threshold during a slide and advances to the next
   slide phase if so. */
void check_slide_height(uint32_t player)
{
	clamp_object_y_position(player);
	if (io_read16(player + 0x7Cu) < 0x200u)
	{
		io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
		io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
		io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
		io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xBFu);
		io_write8(player + 0x75u, 0u);
		io_write8(player + 0x74u, 8u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	}
}

/* Runs the enemy's aim sub-state, clamps the vertical position, and when the enemy has fallen past the
   screen bottom, clears its velocities and sets its state to a despawn flag. */
void update_enemy_aim_and_clamp_y(uint32_t enemy, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint16_t d0 = 0;

	run_enemy_aim_state(enemy, &angle, &facing_offset);
	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		d0 = io_read16(enemy + 0xF2u);
		r65 = d0;
		if (io_read16(enemy + 0x54u) <= d0)
		{
			io_write16(enemy + 0x54u, d0);
			clear_object_velocities(enemy);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			io_write8(enemy + 0x13u, 0xDu);
			io_write8(enemy + 0x16u, 0u);
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* When the enemy's flag bit is set, puts it into the jumping state and clears its animation timer. */
void enemy_enter_jump_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	io_write8(enemy + 0x2Au, 1u);
	io_write8(enemy + 0x73u, 0u);
	io_write8(enemy + 0x13u, 2u);
	io_write8(enemy + 0x16u, 0u);
}

/* Runs the enemy's aim sub-state, dispatching on its aim state byte to aim at the player, update the
   slide speed, or do nothing, and writes back the updated angle and facing offset. */
void run_enemy_aim_state(uint32_t enemy, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;

	switch ((uint32_t)(int8_t)io_read8(enemy + 0x75u))
	{
	case 0:
		aim_object_at_player(enemy, &angle, &facing_offset);
		break;
	case 1:
		update_slide_speed(enemy);
		break;
	case 2:
		enemy_state_noop();
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Looks up the player sprite table, computes the angle and direction vector from the object to the
   player, clamps the facing, and stores the result for the object to aim at the player. */
void aim_object_at_player(uint32_t object, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint16_t angle = (uint16_t)*p_angle;
	uint16_t facing_offset = (uint16_t)*p_facing_offset;
	uint32_t zero = 0;
	uint8_t d6 = 0;
	uint32_t a4 = 0, d5 = 0, d6_2 = 0, ignored = 0, lookup_result = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (zero || (mem_read8(lookup_result + 0x60u) & 0x40u) == 0u)
	{
		io_write8(object + 0x75u, 2u);
		return;
	}
	d6 = (uint8_t)(((unk_104310 & 0xCu) >> 2) + 2u);
	if (d6 < 3u)
		d6 = 3u;
	io_write8(object + 0x43u, d6);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	compute_sprite_facing_from_offset(object, a4, lookup_result, &d5, &d6_2, &ignored);
	d6_2 = (d6_2 & ~0xFFu) | unk_104310;
	if ((uint8_t)d6_2 >= 8u)
		d6_2 = (d6_2 & ~0xFFu) | 7u;
	d6_2 = d6_2 & ~0xF9u;
	d6_2 = (d6_2 & ~0xFFu) | (uint8_t)(d6_2 - 0x12u);
	d6_2 = (d6_2 & ~0xFFu) | (uint8_t)(0u - d6_2);
	io_write8(object + 0x28u, io_read8(object + 0x28u) + d6_2);
	io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	r82 = d6_2;
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

/* Decrements a timer and adjusts the player's horizontal speed based on a value from memory, setting a
   flag when done. */
void update_slide_speed(uint32_t player)
{
	uint8_t d6 = 0;
	uint8_t t1 = 0;

	if ((io_read8(player + 0x39u) & 0x10u) != 0u)
	{
		enemy_state_noop();
		return;
	}
	t1 = io_read8(player + 0x43u);
	io_write8(player + 0x43u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(player + 0x75u, io_read8(player + 0x75u) + 1u);
		enemy_state_noop();
		return;
	}
	d6 = unk_104310;
	if (d6 >= 8u)
		d6 = 7u;
	d6 = (uint8_t)(0u - ((d6 & 6u) - 0x12u));
	io_write8(player + 0x28u, io_read8(player + 0x28u) - d6);
	io_write8(player + 0x39u, io_read8(player + 0x39u) | 0x10u);
	r82 = d6;
}

/* Does nothing, leaving the enemy's state unchanged. */
void enemy_state_noop(void)
{
}

/* Dispatches on the enemy's jump state byte to run the corresponding jump or fall sub-state, such as
   setting jump speeds, updating the jump timer, or ticking the object delay, and hands back the angle. */
uint32_t run_enemy_jump_state(uint32_t angle, uint32_t enemy)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		return enemy_set_jump_speeds(enemy);
	case 1:
		update_slide_fall(enemy);
		return angle;
	case 2:
		trigger_object_jump(enemy);
		return angle;
	case 3:
		enemy_update_jump_timer(enemy);
		return angle;
	case 4:
		enemy_set_jump_speed(enemy);
		return angle;
	case 5:
		tick_jump_delay_counter(enemy);
		return angle;
	case 6:
		enemy_state_noop_two();
		return angle;
	}
	unreachable();
}

/* Clears the enemy's animation flags, sets its jump speed and direction based on position, and hands
   back the direction. */
uint32_t enemy_set_jump_speeds(uint32_t enemy)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0xBFu);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 7u);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	d0 = 0x100u;
	d1 = 1u;
	if (io_read16(enemy + 0x50u) >= 0x120u || (io_read16(enemy + 0x50u) >= 0xE0u && (int8_t)io_read8(enemy + 0x6Fu) < 0))
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x2Bu, d1);
	io_write16(enemy + 0x7Cu, 0x400u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	r65 = d0;
	r67 = d1;
	return d1;
}

/* Checks if the player is falling during a slide and stops the slide if they have not reached the target
   height. */
void update_slide_fall(uint32_t player)
{
	clamp_object_y_position(player);
	if ((int16_t)io_read16(player + 0x7Cu) < 0 && io_read16(player + 0x54u) < 0x39u)
	{
		io_write16(player + 0x54u, 0x38u);
		clear_object_velocities(player);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x13u, 0xEu);
		io_write8(player + 0x16u, 0u);
	}
}

/* Makes the object jump by setting its facing to 8, clearing the slide state, playing a sound, and
   advancing the group counter, but only when the object is not already in a jump state. */
void trigger_object_jump(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		io_write8(object + 0x13u, 8u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x2Bu, 1u);
		sound_byte = 0x33u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(object + 0x72u, 0x66u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the enemy's jump timer each frame and advances to the next state when the timer reaches
   one. */
void enemy_update_jump_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 9u);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* When the enemy's flag bit is set, sets its horizontal speed to a fixed value and advances its
   animation frame. */
void enemy_set_jump_speed(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write16(enemy + 0x34u, 0x30u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Decrements the object's delay counter and, when it reaches one, increments its animation frame counter
   and a global frame index. */
void tick_jump_delay_counter(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		enemy_state_noop_two();
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	unk_104007++;
	enemy_state_noop_two();
}

/* Does nothing, leaving the enemy's state unchanged. */
void enemy_state_noop_two(void)
{
}

/* Generates a random seed and uses it to pick one of four player actions: idle, a speed change with
   state four, set facing, or state five with cleared velocities. */
void pick_random_player_action(uint32_t seed, uint32_t player)
{
	seed = generate_random_seed(seed);
	seed = seed & ~0xF8u;
	if ((uint8_t)seed < 2u)
	{
		io_write8(player + 0x73u, 2u);
		return;
	}
	if ((uint8_t)seed < 4u)
	{
		generate_random_object_speed(seed, player);
		io_write8(player + 0x2Au, 4u);
		clear_player_state_and_velocities(player);
		return;
	}
	if ((uint8_t)seed < 6u)
	{
		set_object_facing(player);
		return;
	}
	io_write8(player + 0x2Au, 5u);
	clear_player_state_and_velocities(player);
}

/* Checks whether the boss is near a screen position; if so picks a random player action, otherwise sets
   the boss's direction, facing flag, state, and clears its velocities to begin its screen entry. */
uint32_t boss_enter_screen(uint32_t result, uint16_t seed, uint32_t boss)
{
	uint32_t carry = 0;
	uint32_t d0 = 0;

	carry = check_screen_proximity_four(boss);
	if (carry)
	{
		pick_random_player_action(seed, boss);
		return result;
	}
	d0 = 0u;
	r65 = 0u;
	if (io_read16(boss + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	set_object_direction((uint8_t)d0, boss);
	d0 = 0u;
	if ((int16_t)io_read16(boss + 0x50u) >= 0 && io_read16(boss + 0x50u) >= 0x100u)
		d0 = 1u;
	io_write8(boss + 0x2Bu, d0);
	io_write8(boss + 0x2Au, 0xBu);
	clear_player_state_and_velocities(boss);
	return d0;
}

/* Unused: Increments a counter byte at offset 0x73 when a condition at 0x40 and 0x74 is met, otherwise
   sets the object's state to 3 and clears velocities. */
void unreached_02a0fc(uint32_t object)
{
	if (mem_read8(object + 0x40u) == 0u || mem_read8(object + 0x74u) != 0u)
	{
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		return;
	}
	mem_write8(object + 0x2Au, 3u);
	clear_player_state_and_velocities(object);
}

/* Computes the bullet's speed and carry from the object, then sets the object's state byte to 8 or 14
   depending on the carry result. */
uint32_t compute_bullet_direction(uint32_t speed, uint32_t object)
{
	uint32_t carry = 0;

	compute_bullet_speed(object, &speed, &carry);
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 0xEu);
		clear_player_state_and_velocities(object);
		return speed;
	}
	io_write8(object + 0x2Bu, 0u);
	io_write8(object + 0x2Au, 8u);
	clear_player_state_and_velocities(object);
	return speed;
}

/* Reads the object's speed word and maps it through four ranges to produce a carry flag and a speed
   byte. */
void compute_bullet_speed(uint32_t object, uint32_t *p_speed_low, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t speed_low = 0;

	speed_low = io_read16(object + 0x50u);
	carry = speed_low < 0xA0u;
	if (speed_low < 0xA0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		r82 = speed_low;
	}
	else if (speed_low < 0xF0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r82 = speed_low;
	}
	else
	{
		carry = speed_low < 0x118u;
		if (speed_low < 0x118u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r82 = speed_low;
		}
		else
		{
			carry = speed_low < 0x150u;
			if (speed_low < 0x150u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
				r82 = speed_low;
			}
			else
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r82 = speed_low;
			}
		}
	}
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | speed_low;
	*p_carry = carry;
}

/* Updates the rider's map direction, then dispatches on the object's state to reset the bullet timer,
   handle the boss facing timer, clear landing flags, advance or cycle the facing animation. */
void handle_rider_map_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if (io_read8(object + 0x41u) != 2u)
		io_write8(object + 0x386u, 0x20u);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		reset_bullet_timer(object);
		break;
	case 1:
		boss_handle_facing_timer(object, p_y_distance, &d6);
		break;
	case 2:
		clear_bullet_landing_flags(object);
		break;
	case 3:
		advance_facing_timer(object);
		break;
	case 4:
		cycle_facing_animation(object);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resets the bullet timer to zero when it has expired, or computes the animation speed bytes from the
   remaining timer value. */
void reset_bullet_timer(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x50u);
	d0 = (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		r65 = d0;
		return;
	}
	d0 -= 0x20u;
	if (d0 >= 0x100u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		r65 = d0;
		return;
	}
	io_write32(object + 0x48u, 0x15300u);
	io_write8(object + 0x12u, 1u);
	d0 = (uint16_t)((d0 & ~0xFFu) | unk_104310);
	d0 = (uint16_t)(d0 & ~0xF0u);
	d1 = (uint8_t)d0;
	d0 = (uint16_t)((d0 & ~0xFFu) | ((uint8_t)d0 >> 1));
	d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(0u - d0));
	d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 0xBu));
	io_write8(object + 0x74u, (uint8_t)d0);
	d1 = (uint8_t)((d1 >> 2) + 6u);
	io_write8(object + 0x75u, d1);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x39u, 0u);
	r65 = d0;
	r67 = d1;
}

/* Sets the enemy's facing from its screen position, decrements the state timer, and when it reaches one
   clears the enemy's state flags and increments the state counter. */
void decrement_enemy_state_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	set_enemy_facing_from_screen_x(enemy);
	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x13u, 0xCu);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Copies the player's x position from offset 0x50 to offset 0x18C and sets a related field at offset
   0x188 to a fixed value. */
void copy_player_position(uint32_t player)
{
	io_write16(player + 0x18Cu, io_read16(player + 0x50u));
	io_write16(player + 0x188u, 0x18u);
}

/* Sets the enemy's facing direction and screen position from its current screen X, storing the direction
   byte and speed. */
void set_enemy_facing_from_screen_x(uint32_t enemy)
{
	uint16_t d0 = 0, d1 = 0;

	d0 = io_read16(enemy + 0x50u);
	d1 = 0xFFE0u;
	if (io_read8(enemy + 0x2Bu) == 0u)
		d1 = (uint16_t)(0u - d1);
	d0 += d1;
	io_write16(enemy + 0x18Cu, d0);
	io_write16(enemy + 0x188u, 0x20u);
	r65 = d0;
	r67 = d1;
}

/* Starts a facing move when the move-pending flag is set, resets the object's speed to zero, generates a
   random speed, and sets the object's facing direction. */
void start_facing_move_random_reset_speed(uint32_t seed, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	io_write16(object + 0x78u, 0u);
	generate_random_object_speed(seed, object);
	set_object_facing(object);
}

/* Updates the rider enemy's map direction and dispatches to a state handler based on the enemy's state
   byte at offset 0x73. */
void update_rider_enemy_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_walk_speed, uint32_t *p_speed_flag, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	*p_x_position |= r65 & 0xFF00u;
	*p_walk_speed = (*p_walk_speed & ~0xFFFFu) | (r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_x_position, (uint16_t)*p_walk_speed, *p_tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_enemy_facing_away(object, p_x_position, p_walk_speed, p_count);
		return;
	case 1:
		init_rider_wave(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_count, p_target_slot);
		return;
	case 2:
		fill_tile_ram_pattern(object);
		return;
	case 3:
		spawn_wave_with_palette(object, p_x_position, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 4:
		update_type_minus_77_timer(object);
		return;
	case 5:
		update_rider_group(object, p_x_position, p_walk_speed, p_speed_flag, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 6:
		enable_rider_group(object, p_x_position, p_walk_speed, p_tile_number, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 7:
		decrement_enemy_timer(object);
		return;
	case 8:
		skip_rider_state_step();
		return;
	}
}

/* Sets the enemy to face away from the player by choosing the horizontal speed and facing direction from
   the player's position, clears velocities, and clears a palette bank. */
void set_enemy_facing_away(uint32_t enemy, uint32_t *p_colour, uint32_t *p_direction, uint32_t *p_text_colour)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	unk_105805 = 1u;
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0x3Fu);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0xAu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	d1 = 1u;
	d0 = 0x180u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(enemy + 0x78u, d0);
	io_write8(enemy + 0x2Bu, d1);
	io_write16(enemy + 0x7Cu, 0x680u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	io_write8(enemy + 0x32u, 0x18u);
	r67 = d1;
	clear_palette_bank(p_colour, p_text_colour);
	*p_direction = d1;
}

/* Clears a bank of palette entries by writing a fixed colour value repeatedly, and returns the count and
   colour. */
void clear_palette_bank(uint32_t *p_count, uint32_t *p_colour)
{
	uint32_t a4 = 0, colour = 0, count = 0;
	uint16_t t1 = 0;

	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	colour = 0x7FFF7FFFu;
	do
	{
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		a4 += 4u;
		io_write32(a4, colour);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	r65 = count;
	r82 = colour;
	r84 = colour;
	*p_count = count;
	*p_colour = colour;
}

/* Resets the enemy's action timers and speed, checks a sprite collision, and enqueues a wave command to
   spawn it. */
void enemy_set_spawn_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	io_write8(enemy + 0x2Bu, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	d7 = 0x40u;
	if ((io_read8(enemy + 0x6Fu) & 0x80u) == 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	io_write8(enemy + 0x75u, 0u);
	d6 = (uint16_t)x_position;
	r82 = d6;
	d7_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &tile_line, p_y_distance, &d6, &d7_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry)
	{
		d7_2 = generate_random_seed(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			tile_line = (tile_line & ~0xFFFFu) | (r76 & 0x400u);
			tile_line = (tile_line & ~0xFFFFu) | ((uint16_t)tile_line >> 8);
			r76 = tile_line;
			io_write8(enemy + 0x75u, tile_line);
			d7_2 = io_read16(enemy + 0x54u);
			carry = d7_2 < 0x18u;
			extend = carry;
			io_write8(enemy + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_2 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(enemy + 0x13u, 0x24u);
	io_write8(enemy + 0x16u, 0u);
	push_wave_command(d7_2, enemy);
	*p_tile_line = tile_line;
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks map collision for the rider's facing direction and, when riding a cart, resets the cart state
   and sets the sprite direction vector. */
void check_rider_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_updated_x_position, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x75u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Checks map and sprite collisions for an object, resetting its surface state and position when it lands
   on valid ground, or counting its frame when on a surface. */
void check_object_surface_collision(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0, ignored = 0, tile_line = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	if ((int16_t)io_read16(self_object + 0x7Cu) < -0x700)
	{
		io_write16(self_object + 0x7Cu, 0xF900u);
		io_write16(self_object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(self_object + 0x7Cu) >= 0)
	{
		tile_line = (uint16_t)tile_number;
		r82 = tile_line;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(target_object, sprite_flags, self_object, &collision_tile, &y_distance, &tile_line, p_target_slot);
	}
	else if (io_read8(self_object + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(self_object + 0x54u), 4u, extend, 16) < io_read8(self_object + 0x74u))
	{
		d6 = (uint16_t)tile_number;
		r82 = d6;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(target_object, sprite_flags, self_object, &collision_tile, &y_distance, &d6, &ignored);
		tile_line = (uint16_t)tile_number;
		r82 = tile_line;
		y_position = 0xFFE8u;
		check_sprite_collision(target_object, self_object, 0u, &collision_tile, &y_distance, &tile_line, &y_position, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 == 3u)
			{
				io_write16(self_object + 0x78u, 0u);
				saved_r76 = r76;
				stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
				tile_line = (uint16_t)tile_number;
				r82 = tile_line;
				y_position = 0xFFE0u;
				check_sprite_collision(target_object, self_object, 0u, &collision_tile, &y_distance, &tile_line, &y_position, p_target_slot, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					y_distance = (int16_t)stack;
					r79 = y_distance;
					if ((uint8_t)r76 != 4u)
						io_write8(self_object + 0x13u, 0x25u);
					else
						io_write8(self_object + 0x13u, 0x21u);
					io_write8(self_object + 0x16u, 0u);
					io_write16(self_object + 0x54u, io_read16(self_object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(self_object + 0x7Au, 0u);
					io_write16(self_object + 0x78u, 0u);
					io_write16(self_object + 0x7Eu, 0u);
					io_write16(self_object + 0x7Cu, 0u);
					io_write8(self_object + 0x73u, io_read8(self_object + 0x73u) + 1u);
				}
				else
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					y_distance = (int16_t)stack;
					r79 = y_distance;
				}
			}
			else if (io_read8(self_object + 0x75u) == 0u || (r76 & 0x400u) == 0u)
			{
				if ((uint8_t)r76 != 4u)
					io_write8(self_object + 0x13u, 0x25u);
				else
					io_write8(self_object + 0x13u, 0x21u);
				io_write8(self_object + 0x16u, 0u);
				io_write16(self_object + 0x54u, io_read16(self_object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(self_object + 0x7Au, 0u);
				io_write16(self_object + 0x78u, 0u);
				io_write16(self_object + 0x7Eu, 0u);
				io_write16(self_object + 0x7Cu, 0u);
				io_write8(self_object + 0x73u, io_read8(self_object + 0x73u) + 1u);
			}
		}
	}
	else
		tile_line = update_sprite_frame_counter(tile_line, self_object);
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Checks map collision for the rider's landing and advances the surface timer when the object is on a
   surface. */
void check_rider_map_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_map_collision_landing(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks map collision on a surface for the rider's landing and updates the collision flags and surface
   timer. */
void check_rider_landing_on_surface(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	*p_tile_line = r84 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_line, p_target_slot);
}

/* Loads the enemy's speed and facing from the facing direction and calls the handler for its action
   state (ground, airborne, cart-riding, hit response, cart arrival, or rider spawn). */
void dispatch_enemy_action_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_target_slot)
{
	uint16_t d2 = 0;
	uint32_t left_caller = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | data_04afbe;
	r65 = *p_x_position;
	r67 = rom_04AFC0;
	d2 = rom_04AFC2;
	r70 = d2;
	*p_y_position = (*p_y_position & ~0xFFFFu) | rom_04AFC4;
	r74 = *p_y_position;
	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		r70 = (uint16_t)(0u - d2);
	left_caller = 0u;
	switch (io_read8(enemy + 0x2Au))
	{
	case 0:
	case 11:
	case 13:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		skip_enemy_action_state();
		break;
	case 1:
		step_enemy_action_ground(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 2:
		step_enemy_ground_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 3:
		step_enemy_action_airborne(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 4:
		step_airborne_enemy_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 5:
		skip_enemy_action_step();
		break;
	case 6:
		skip_enemy_action_tail();
		break;
	case 7:
		skip_enemy_action_handler();
		break;
	case 8:
	case 9:
	case 14:
	case 15:
	case 23:
		set_object_direction_flags(enemy);
		break;
	case 10:
		start_enemy_cart_riding(enemy, p_speed, p_y_speed, &left_caller);
		break;
	case 12:
		step_cart_riding_action(enemy, p_x_position, p_y_position, p_direction, p_speed, p_y_speed, &left_caller);
		break;
	case 22:
		skip_enemy_state_step();
		break;
	case 32:
	case 33:
		enemy_hit_response(enemy);
		break;
	case 34:
	case 35:
		dispatch_cart_arrival_state(enemy);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_direction((uint16_t)*p_x_position, *p_y_position, enemy, p_direction, p_speed, p_y_speed, p_target_slot, &left_caller);
		break;
	}
	if (left_caller != 0u)
	{
		return;
	}
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_state(void)
{
}

/* Starts the enemy's cart-riding state, setting its animation and finding the nearest cart to face. */
void start_enemy_cart_riding(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;
	uint8_t d7 = 0, direction = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else
	{
		d7 = 1u;
		if (io_read16(enemy + 0x76u) >= 0x400u)
			d7 = 3u;
		io_write8(enemy + 0x2Au, d7);
		io_write8(enemy + 0x73u, 0u);
		find_nearest_cart(enemy, &ignored, &ignored_2);
		set_riding_directions(enemy);
		io_write8(enemy + 0x13u, 0xAu);
		io_write8(enemy + 0x16u, 0u);
		direction = io_read8(enemy + 0x26u);
		a4 = enemy;
		speed = io_read16(a4 + 0x76u);
		r79 = speed;
		*p_direction = set_sprite_direction_vector(direction, (uint16_t)speed, a4);
	}
	*p_speed = speed;
	*p_left_caller = left_caller;
}

/* Steps an enemy's action state machine on the ground, trying cart-riding first and otherwise advancing
   the action timer or setting the facing direction and speed. */
void step_enemy_action_ground(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(enemy + 0x73u) != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, &direction, &speed, p_y_speed);
		io_write8(enemy + 0x73u, 1u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 1u);
		io_write8(enemy + 0x16u, 0u);
		direction = (direction & ~0xFFu) | io_read8(enemy + 0x26u);
		a4 = enemy;
		speed = io_read16(a4 + 0x76u);
		r79 = speed;
		*p_y_speed = set_sprite_direction_vector((uint8_t)direction, (uint16_t)speed, a4);
	}
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_left_caller = left_caller;
}

/* Unused: Transitions the enemy to state 0x18 and resets its motion when it is inside the window bounds,
   with a countdown timer variant. */
void unreached_04b0d0(uint32_t enemy)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_window_bounds(enemy, &ignored, &carry);
	if (carry == 0u)
		return;
	if (mem_read8(enemy + 0x72u) != 0u)
	{
		t1 = mem_read8(enemy + 0x72u);
		mem_write8(enemy + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(enemy + 0x2Au, 0x18u);
			mem_write8(enemy + 0x73u, 0u);
			mem_write16(enemy + 0x7Au, 0u);
			mem_write16(enemy + 0x78u, 0u);
			mem_write16(enemy + 0x7Eu, 0u);
			mem_write16(enemy + 0x7Cu, 0u);
		}
		return;
	}
	mem_write8(enemy + 0x2Au, 0x18u);
	mem_write8(enemy + 0x73u, 0u);
	mem_write16(enemy + 0x7Au, 0u);
	mem_write16(enemy + 0x78u, 0u);
	mem_write16(enemy + 0x7Eu, 0u);
	mem_write16(enemy + 0x7Cu, 0u);
}

/* Steps the enemy's ground action state machine, trying cart-riding first and otherwise advancing the
   action timer or setting facing direction and speed. */
void step_enemy_ground_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;

	step_enemy_action_ground(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed, p_left_caller);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Steps an enemy's action state machine in the air, trying cart-riding first and resetting the enemy to
   a ground state once it has fallen far enough. */
void step_enemy_action_airborne(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(enemy + 0x73u) != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, &direction, &speed, p_y_speed);
		io_write8(enemy + 0x73u, 1u);
		if (io_read16(enemy + 0x50u) >= 0x160u)
		{
			io_write16(enemy + 0x76u, 0x300u);
			io_write8(enemy + 0x2Au, 1u);
			io_write8(enemy + 0x73u, 0u);
		}
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 3u);
		io_write8(enemy + 0x16u, 0u);
		direction = (direction & ~0xFFu) | io_read8(enemy + 0x26u);
		a4 = enemy;
		speed = io_read16(a4 + 0x76u);
		r79 = speed;
		*p_y_speed = set_sprite_direction_vector((uint8_t)direction, (uint16_t)speed, a4);
	}
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_left_caller = left_caller;
}

/* Steps the airborne enemy's action state machine, saving the low word of the speed across the call. */
void step_airborne_enemy_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;

	step_enemy_action_airborne(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed, p_left_caller);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_state_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_tail(void)
{
}

/* An empty function that does nothing when called. */
void skip_enemy_action_handler(void)
{
}

/* Copies the direction-related flags from the object's byte at 0x26 into three other offset fields. */
void set_object_direction_flags(uint32_t object)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)((io_read8(object + 0x26u) & 0x80u) + 0x40u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
}

/* Steps the enemy's action state machine by its state byte and updates its speed and position through
   the matching handler. */
void enemy_step_action_with_speed(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		speed_y = check_cart_position_limit(speed_y, enemy);
		break;
	case 4:
		tick_entity_action_state(d7, enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y);
		break;
	case 8:
		enemy_step_down_check_bounds(enemy, &speed_x, &speed_y);
		break;
	case 12:
		update_object_action_timer(enemy);
		break;
	case 16:
		handle_object_action_state(enemy);
		break;
	case 20:
		force_object_action_complete(enemy);
		break;
	case 24:
		reset_object_action_state(enemy);
		break;
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Checks the cart's position against the window bounds and returns the x position, resetting its speed
   and advancing its frame when it reaches the limit. */
uint32_t check_cart_position_limit(uint32_t x_position, uint32_t cart)
{
	uint32_t carry = 0;

	check_window_bounds(cart, &x_position, &carry);
	if (carry)
	{
		io_write32(cart + 0x48u, 0x15790u);
		io_write8(cart + 0x36u, 0u);
		io_write8(cart + 0x74u, TABLE8(data_01599c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(cart + 0x72u, 0u);
		io_write8(cart + 0x75u, io_read8(cart + 0x75u) + 1u);
	}
	return x_position;
}

/* Counts down the entity's action delay and, when it expires, decrements the sprite frame timer and
   recomputes sprite speeds, resetting the action state or advancing the frame counter. */
void tick_entity_action_state(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(entity + 0x72u) == 0u)
	{
		io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
		compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			reset_object_action_state(entity);
		else
			io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(entity + 0x72u);
		io_write8(entity + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
			compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				reset_object_action_state(entity);
			else
				io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing angle, decrements its step counter, and checks window bounds to reset or
   advance. */
void enemy_step_down_check_bounds(uint32_t enemy, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(enemy + 0x28u);
	io_write8(enemy + 0x1A6u, d7);
	io_write8(enemy + 0x226u, d7);
	io_write8(enemy + 0x13u, 0xCu);
	io_write8(enemy + 0x16u, 0u);
	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) - 1u);
	else
	{
		check_window_bounds(enemy, &d6, &carry);
		if (carry == 0u)
			reset_object_action_state(enemy);
		else
			io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Increments the object's timer at offset 0x75 and sets a flag bit when the action bit at 0x216 is
   active. */
void update_object_action_timer(uint32_t object)
{
	if ((io_read8(object + 0x216u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Steps the object's action state, clearing movement flags and advancing the timer, or setting a jump
   frame and animation when the action bit is set. */
void handle_object_action_state(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_01599c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Forces the object's action timer to its final value when the action bit is set. */
void force_object_action_complete(uint32_t object)
{
	if ((io_read8(object + 0x216u) & 4u) != 0u)
		io_write8(object + 0x75u, 6u);
}

/* Resets the object's action state by clearing the action offset, incrementing a counter, and zeroing
   the timer. */
void reset_object_action_state(uint32_t object)
{
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
}

/* Steps a cart-riding enemy's action state by its state byte, starting the ride if it has not begun, or
   finding the nearest cart. */
void step_cart_riding_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_nearest_offset, uint32_t *p_cart_count, uint32_t *p_left_caller)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			set_cart_riding_direction(enemy);
			break;
		case 4:
			set_enemy_state_3(enemy);
			break;
		case 8:
			reset_enemy_action_state(d7, enemy);
			break;
		case 12:
			check_enemy_reached_position(enemy);
			break;
		case 16:
			step_enemy_action_no_speed((uint16_t)*p_nearest_offset, (uint16_t)*p_cart_count, enemy, p_x_position, p_y_position, p_speed_flag);
			break;
		case 20:
			set_enemy_state_11(enemy);
			break;
		case 24:
			enemy_state_handler_stub();
			break;
		}
		find_nearest_cart(enemy, p_nearest_offset, p_cart_count);
	}
	*p_left_caller = left_caller;
}

/* Advances the cart's frame counter, sets riding directions on all riders, and updates the sprite
   direction vector from the cart's facing and speed. */
void set_cart_riding_direction(uint32_t cart)
{
	uint8_t direction = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
	set_riding_directions(cart);
	io_write8(cart + 0x13u, 0xAu);
	io_write8(cart + 0x16u, 0u);
	direction = io_read8(cart + 0x26u);
	a4 = cart;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	set_sprite_direction_vector(direction, d5, a4);
}

/* Sets the enemy's state byte to 3, clears the field at offset 0x16, and advances the enemy's step
   counter. */
void set_enemy_state_3(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 3u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Resets the enemy's action type and flags, increments its action counter, and generates a new random
   aim delay. */
void reset_enemy_action_state(uint32_t random_seed, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	random_seed = generate_random_seed(random_seed);
	io_write16(enemy + 0x74u, (random_seed & 0x20u) + 0x60u);
}

/* Checks if the enemy has reached its target position; if so, resets the timer and advances the step
   counter, or transitions to state 13 when a threshold at offset 0x54 is met. */
void check_enemy_reached_position(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x74u) <= (int16_t)io_read16(enemy + 0x50u))
	{
		io_write16(enemy + 0x7Cu, 0x180u);
		if ((int16_t)io_read16(enemy + 0x54u) >= 0x36)
		{
			io_write16(enemy + 0x7Cu, 0u);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			io_write8(enemy + 0x75u, 0u);
			io_write8(enemy + 0x13u, 0xDu);
			io_write8(enemy + 0x16u, 0u);
		}
	}
}

/* Steps the enemy's action state machine by its state byte, passing the speed and position pointers
   through without modifying them. */
void step_enemy_action_no_speed(uint16_t speed_x, uint16_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	enemy_step_action_no_speed(speed_x, speed_y, enemy, p_x_position, p_y_position, p_speed_flag);
}

/* Steps the enemy's action state machine by its state byte without updating the speed or position
   outputs. */
void enemy_step_action_no_speed(uint32_t speed_x, uint32_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		tick_entity_action_state(d7, enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y);
		return;
	case 8:
		enemy_step_down_check_bounds(enemy, &ignored, &ignored_2);
		return;
	case 12:
		update_object_action_timer(enemy);
		return;
	case 16:
		handle_object_action_state(enemy);
		return;
	case 20:
		force_object_action_complete(enemy);
		return;
	case 24:
		reset_object_action_state(enemy);
		return;
	case 0:
		check_cart_position_limit_alt(enemy);
		return;
	}
}

/* Checks the cart's position against the window bounds and resets its speed and advances its frame when
   it reaches the limit, using a different data table. */
void check_cart_position_limit_alt(uint32_t cart)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_window_bounds(cart, &ignored, &carry);
	if (carry)
	{
		io_write32(cart + 0x48u, 0x157ACu);
		io_write8(cart + 0x36u, 0u);
		io_write8(cart + 0x74u, TABLE8(data_0159bc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(cart + 0x72u, 0u);
		io_write8(cart + 0x75u, io_read8(cart + 0x75u) + 1u);
	}
}

/* Sets the enemy's state byte to 11, clears the field at offset 0x16, advances the step counter, and
   sets two motion-related values at offsets 0x7C and 0x7A. */
void set_enemy_state_11(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Cu, 0xFF40u);
	io_write16(enemy + 0x7Au, 0xFFF5u);
}

/* Empty handler function for an enemy state that performs no actions. */
void enemy_state_handler_stub(void)
{
}

/* Plays a hit sound, spawns an explosion, or resets the enemy's timer depending on its hit response
   counter. */
void enemy_hit_response(uint32_t enemy)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		enemy_play_hit_sound(enemy);
		return;
	case 1:
		enemy_spawn_explosion_child(enemy);
		return;
	case 2:
		reset_enemy_if_timer_low(enemy);
		return;
	}
}

/* Increments the enemy's hit counter, clears a movement flag, and plays a hit sound. */
void enemy_play_hit_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Unused: Sets the enemy's type byte to 0x24 and resets the step counter at offset 0x73 to zero. */
void unreached_04b432(uint32_t enemy)
{
	mem_write8(enemy + 0x2Au, 0x24u);
	mem_write8(enemy + 0x73u, 0u);
}
