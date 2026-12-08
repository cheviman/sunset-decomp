/**
 *    Name:        game_19.c
 *    Description: the game's functions, part 19 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the object's state bytes to 0xA5 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a5(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA5u);
	io_write8(object + 0xECu, 0xA5u);
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA6, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041078, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a6_ADDRESS:
		return_value = spawn_type_35_variant_a6(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets the object's state bytes to 0xA6 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a6(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA6u);
	io_write8(object + 0xECu, 0xA6u);
	return init_type_2_parts(object);
}

/* Dispatches the type 35 object's state, optionally spawning variant 0xA7, then checks the object
   against the group bounds. */
uint32_t dispatch_type_35_state_c(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410b0, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case return_zero_ADDRESS:
		return_zero();
		break;
	case return_zero_alt_ADDRESS:
		return_zero_alt();
		break;
	case spawn_type_35_variant_a7_ADDRESS:
		return_value = spawn_type_35_variant_a7(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Sets the object's state bytes to 0xA7 and initializes it from the type 2 parts table. */
uint32_t spawn_type_35_variant_a7(uint32_t object)
{
	io_write8(object + 0x6Cu, 0xA7u);
	io_write8(object + 0xECu, 0xA7u);
	return init_type_2_parts(object);
}

/* Dispatches a type 9 object's sub-state to spawn a type 9 object, reset its random timer, or return
   zero. */
uint32_t dispatch_type_9_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410e8, 0x8u + (uint32_t)(int16_t)sub_state);
	switch (jump_target)
	{
	case spawn_type_9_object_ADDRESS:
		return spawn_type_9_object(object);
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(sub_state, object);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	}
	unreachable();
}

/* Initializes a type 9 object from its parts table, increments its spawn counter, and plays sound 0x11. */
uint32_t spawn_type_9_object(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42D66u);
	a6 = type_9_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	sound_byte = 0x11u;
	queue_or_play_sound(sound_byte, a6);
	return d4;
}

/* When the object's random timer has expired, clears it, generates a new seed, and sets a random
   direction value. */
void reset_object_random_timer(uint32_t seed, uint32_t object)
{
	if (io_read8(object + 0x1Bu) != 0u)
	{
		io_write8(object + 0x1Bu, 0u);
		seed = generate_random_seed(seed);
		io_write8(object + 0x17u, (seed & 3u) + 1u);
	}
}

/* Returns zero without performing any action. */
void return_zero_check(void)
{
}

/* Dispatches the boss's current action by indexing a handler table, resetting the random timer,
   returning zero, or spawning a type 9 object. */
uint32_t dispatch_boss_action(uint32_t return_value, uint16_t action_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_04114e, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case reset_object_random_timer_ADDRESS:
		reset_object_random_timer(action_index, boss);
		return return_value;
	case return_zero_check_ADDRESS:
		return_zero_check();
		return return_value;
	case set_type_and_spawn_9_ADDRESS:
		return set_type_and_spawn_9(boss);
	}
	unreachable();
}

/* Sets the object's action byte to 0x3B and spawns a type 9 object from it. */
uint32_t set_type_and_spawn_9(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x3Bu);
	return spawn_type_9_object(object);
}

/* Dispatches a type 31 object's sub-state to spawn a type 31 object, trigger an explosion, update its
   delay timer, or decrement its timer. */
uint32_t dispatch_type_31_handler(uint32_t return_value, uint16_t sub_state, uint32_t object)
{
	switch ((uint32_t)(int16_t)sub_state)
	{
	case 0:
		return spawn_type_31_object(object);
	case 4:
		trigger_type_38_explosion(object);
		return return_value;
	case 8:
		update_object_delay_timer(sub_state, object);
		return return_value;
	case 12:
		type_31_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Loads type 31 parts from the ROM table into the object, sets its type to 2, and increments its
   counter. */
uint32_t spawn_type_31_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42E3Cu);
	data_pointer = type_31_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Increments the object's timer, sets its action byte to 0x48 and state to 1, then plays the explosion
   sound. */
void trigger_type_38_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if (unk_1060AD == 0u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 0x48u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements the object's delay counter; when it expires, increments the part counter, generates a new
   random delay, and resets state flags. */
void update_object_delay_timer(uint32_t seed, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		seed = generate_random_seed(seed);
		io_write8(object + 0x30u, (seed & 0x3Fu) + 0x40u);
		io_write8(object + 0x13u, 0u);
		io_write8(object + 0x16u, 0u);
	}
}

/* Decrements the object's timer byte at offset 0x30 and sets a flag at offset 0x31 when the timer
   reaches one. */
void type_31_tick_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x31u, 1u);
}

/* Initializes a spawned object by its type, spawning a type 35 object or setting up a scenery object. */
uint32_t init_spawned_object(uint32_t return_value, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 0:
		return spawn_type_35_object(object);
	case 4:
		init_scenery_object();
		return return_value;
	}
	unreachable();
}

/* Loads type 35 parts from the ROM table into the object, sets its type to 2 and a secondary field to 2,
   and increments its counter. */
uint32_t spawn_type_35_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42EB6u);
	data_pointer = type_35_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Initializes the scenery object's state fields, setting up its initial timers and flags before it
   begins moving. */
void init_scenery_object(void)
{
}

/* Spawns a type 38 object or updates a moving scenery object depending on the spawn type. */
void spawn_or_update_object(uint16_t spawn_type, uint32_t object, uint32_t *p_spawned_result, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 0:
		*p_spawned_result = spawn_type_38_object(object);
		break;
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	}
}

/* Loads type 38 parts from the ROM table into the object, sets its type to 0x80, configures direction
   based on game flags, and sets a position value. */
uint32_t spawn_type_38_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x42F2Au);
	data_pointer = type_38_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	if ((unk_106009 & 1u) != 0u)
		io_write8(object + 0x13u, 1u);
	if (unk_1040F8 == 0u)
	{
		io_write8(object + 0x13u, 2u);
		if ((unk_106009 & 2u) != 0u)
			io_write8(object + 0x13u, 0u);
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x32u, 0x1A0u);
	return d4;
}

/* Updates a moving scenery object, stepping its position along a scale table while it is active and not
   paused, and stopping when the object or its sub-timer expires. */
uint32_t update_moving_scenery(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	if (unk_104007 != 0u || unk_10432B != 0u || unk_1060AD != 0u || unk_104318 != 0u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read16(scenery + 0x32u);
	io_write16(scenery + 0x32u, t1 - 1u);
	if (t1 <= 1u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t2 = io_read8(scenery + 0x34u);
	io_write8(scenery + 0x34u, t2 - 1u);
	if (t2 <= 1u)
	{
		r84 = 0u;
		return_value = io_read8(scenery + 0x35u);
		r82 = return_value;
		d7 = scale_table[mem_read8(scale_step_table_04133c[io_read8(scenery + 0x30u)] + return_value)];
		io_write16(scenery + 0x10u, d7);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 1u);
	}
	return return_value;
}

/* On command 0 spawns the type 38 object as active; on command 4 it updates the moving scenery. */
void spawn_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = spawn_type_38_active(object);
		break;
	}
}

/* Marks the object as active by setting its flag byte to 1 and spawns it as a type 38 object. */
uint32_t spawn_type_38_active(uint32_t object)
{
	io_write8(object + 0x30u, 1u);
	return spawn_type_38_object(object);
}

/* On command 0 sets up the type 38 object; on command 4 it updates the moving scenery. */
void setup_or_update_type_38(uint16_t command, uint32_t object, uint32_t *p_return_value, uint32_t *p_scenery_state)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		*p_scenery_state = update_moving_scenery(*p_scenery_state, object);
		break;
	case 0:
		*p_return_value = setup_type_38_object(object);
		break;
	}
}

/* Sets the object's state byte to 2 and then configures it as a type 38 object. */
uint32_t setup_type_38_object(uint32_t object)
{
	io_write8(object + 0x30u, 2u);
	return spawn_type_38_object(object);
}

/* Dispatches a type 43 object's action by code, calling init, advance, aim or toggle, and merges the
   resulting direction and speed into the outputs. */
void dispatch_type_43_action(uint16_t action_code, uint32_t object, uint32_t *p_direction, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_aim_result)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;

	switch ((uint32_t)(int16_t)action_code)
	{
	case 0:
		init_type_43_object(object, p_count, &speed, p_aim_result);
		break;
	case 4:
		advance_scenery_direction(object);
		break;
	case 8:
		advance_scenery_phase(object);
		break;
	case 12:
		aim_turret_at_target(object, &direction, &speed, p_aim_result);
		break;
	case 16:
		aim_type_43_at_self(object, &direction, &speed, p_aim_result);
		break;
	}
	*p_direction = (*p_direction & 0xFFFFFF00u) | (direction & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Loads object data from the type 43 parts table and initialises the object's speed, direction, and
   animation fields. */
void init_type_43_object(uint32_t object, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_speed)
{
	uint32_t d5 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x42F9Au);
	data_pointer = type_43_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x32u, 0u);
	io_write8(object + 0x34u, unk_104170);
	io_write8(object + 0x30u, 0x30u);
	io_write8(object + 0x29u, 4u);
	io_write16(object + 0x76u, 0x340u);
	io_write8(object + 0x26u, 0x60u);
	set_sprite_direction_from_speed(object, &d5, p_speed);
	*p_direction = (*p_direction & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Decrements the scenery's direction counter and increments the sub-object index when the direction
   reaches one. */
void advance_scenery_direction(uint32_t scenery)
{
	uint8_t t1 = 0;

	t1 = io_read8(scenery + 0x30u);
	io_write8(scenery + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(scenery + 0x31u, io_read8(scenery + 0x31u) + 1u);
}

/* Advances the scenery through its animation phases by checking a bitmask for the current phase, setting
   the facing direction and advancing to the next phase or stopping at the end. */
void advance_scenery_phase(uint32_t scenery)
{
	uint8_t d7 = 0;

	do
	{
		d7 = io_read8(scenery + 0x32u);
		if (d7 >= 4u)
		{
			io_write8(scenery + 0x27u, 0x20u);
			io_write8(scenery + 0x31u, 4u);
			return;
		}
		io_write8(scenery + 0x32u, io_read8(scenery + 0x32u) + 1u);
	} while ((io_read8(scenery + 0x34u) & shl32(1u, (int)(d7 & 7u))) == 0u);
	io_write8(scenery + 0x12u, d7 + 1u);
	io_write8(scenery + 0x31u, io_read8(scenery + 0x31u) + 1u);
}

/* Looks up the turret's target table and, when the target is active, aims the turret at it and computes
   the direction and speed toward the player. */
void aim_turret_at_target(uint32_t turret, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint8_t direction = (uint8_t)*p_direction;
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t zero = 0;
	uint32_t a4 = 0, d3 = 0, d5 = 0, ignored = 0, lookup_result = 0;

	a4 = turret;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (unk_104162 != 0u || (mem_read8(lookup_result + 2u) & 1u) == 0u)
	{
		io_write8(turret + 0x31u, io_read8(turret + 0x31u) - 1u);
		return;
	}
	aim_turret_at_object(turret, a4, lookup_result);
	aim_type_43_at_player(turret, a4, &d3, &d5, p_return_value);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Reads the target's facing and speed, clamps the angle, sets the direction vector, and stores the
   resulting direction and speed. */
void aim_type_43_at_player(uint32_t object, uint32_t target, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_return_value)
{
	uint8_t direction_2 = 0, target_2 = 0;
	uint16_t d5 = 0;
	uint32_t d0 = 0, d3 = 0;

	d0 = io_read8(target + 0x26u);
	target_2 = io_read8(target + 0x27u);
	r70 = (r70 & ~0xFFu) | io_read8(target + 0x29u);
	clamp_sprite_position_zero_range(target_2, &d0, &d3);
	io_write8(target + 0x26u, d0);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	direction_2 = io_read8(target + 0x26u);
	d5 = io_read16(target + 0x76u);
	r79 = d5;
	*p_return_value = set_sprite_direction_vector(direction_2, d5, target);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Aims the object at itself using aim type 43, checks its group bounds, and merges the resulting
   direction and speed bytes into the outputs. */
void aim_type_43_at_self(uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_aim_result)
{
	uint32_t bounds = 0, d3 = 0, d5 = 0, target = 0;

	target = object;
	aim_type_43_at_player(object, target, &d3, &d5, p_aim_result);
	bounds = box_014486_ADDRESS;
	check_group_bounds(object, bounds);
	*p_direction = (*p_direction & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Dispatches a type 4 object's state: sets it up as a part record on state 0, or updates its scenery
   sound on state 4. */
void dispatch_type_4_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_sound_timer)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_type_four_part_object(object);
		break;
	case 4:
		*p_sound_timer = update_scenery_sound(*p_sound_timer, object);
		break;
	}
}

/* Loads part records from a fixed table into the object, sets its type to 4, positions it, and
   increments its counter. */
uint32_t spawn_type_four_part_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4302Cu);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Plays a sound effect from the scenery's sound table when the scenery's sound timer expires, advancing
   the sound index and resetting the timer. */
uint32_t update_scenery_sound(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	if (unk_1060AD == 0u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read8(scenery + 0x34u);
	io_write8(scenery + 0x34u, t1 - 1u);
	if (t1 <= 1u)
	{
		r84 = 0u;
		return_value = io_read8(scenery + 0x35u);
		r82 = return_value;
		d7 = scale_table[scale_steps_041348[return_value]];
		io_write16(scenery + 0x10u, 0x40u);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 2u);
	}
	return return_value;
}

/* Dispatches a type 17 object's state: sets it up on state 0, or updates its scenery position and sound
   timers on state 4. */
void dispatch_type_17_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_timer)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = setup_type_17_object(object);
		break;
	case 4:
		*p_timer = update_scenery_position_timer(*p_timer, object);
		break;
	}
}

/* Sets up a type 17 object by loading its parts from a ROM table, setting its sprite to 4 and its
   animation frame to 1. */
uint32_t setup_type_17_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4304Eu);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	data_pointer = part_records_041528_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 0x80u);
	return d4;
}

/* Decrements the scenery's position and sound timers, playing a sound and resetting the sound timer when
   it expires, and stopping the scenery when either timer reaches zero. */
uint32_t update_scenery_position_timer(uint32_t return_value, uint32_t scenery)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(scenery + 0x50u) < 0x80)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t1 = io_read8(scenery + 0x30u);
	io_write8(scenery + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(scenery + 2u, 0u);
		return return_value;
	}
	t2 = io_read8(scenery + 0x34u);
	io_write8(scenery + 0x34u, t2 - 1u);
	if (t2 <= 1u)
	{
		r84 = 0u;
		return_value = io_read8(scenery + 0x35u);
		r82 = return_value;
		d7 = scale_table[scale_steps_041348[return_value]];
		io_write16(scenery + 0x10u, 0x40u);
		io_write16(scenery + 0x14u, d7);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) + 1u);
		io_write8(scenery + 0x35u, io_read8(scenery + 0x35u) & 0x1Fu);
		io_write8(scenery + 0x34u, 2u);
	}
	return return_value;
}

/* Dispatches a type 18 object's state, then checks whether the object has moved outside the group
   bounds. */
uint32_t dispatch_type_18_handler(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041622, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_type_18_object_ADDRESS:
		result = setup_type_18_object(object);
		break;
	case skip_type_18_handler_ADDRESS:
		skip_type_18_handler();
		break;
	case skip_type_eighteen_handler_ADDRESS:
		skip_type_eighteen_handler();
		break;
	}
	bounds = box_014496_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets up a type 18 object by loading its parts from a ROM table and incrementing its animation frame. */
uint32_t setup_type_18_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x43070u);
	data_pointer = type_17_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_18_handler(void)
{
}

/* Does nothing; an empty handler that leaves the object untouched. */
void skip_type_eighteen_handler(void)
{
}

/* Dispatches on the object's state byte to update the hit effect or step the explosion object state,
   writing back the updated y position. */
void dispatch_hit_effect_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch (io_read8(object + 0x2Au))
	{
	case 0:
		update_hit_effect_object(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 1:
		step_object_state(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the hit effect by dispatching on its state to start stun, reset, tick timer, or update
   direction, then updates the child spawner and sets the hit-effect frame. */
void update_hit_effect_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		start_hit_stun(object);
		break;
	case 1:
		reset_object_and_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		tick_object_timer_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 3:
		update_stun_direction_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	update_child_spawner_object(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	set_hit_effect_frame(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Puts the object into a hit-stun animation, sets its position, increments its frame counter and
   activates it. */
void start_hit_stun(uint32_t object)
{
	io_write16(object + 0x78u, 0x380u);
	io_write16(object + 0xB0u, 0x33Au);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x206u, 8u);
}

/* When the object's position drops below a threshold, resets its timer and animation state, then spawns
   a child wave batch. */
void reset_object_and_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	if (io_read16(object + 0x50u) <= 0x160u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x78u, 0x400u);
		io_write8(object + 0x72u, 0x10u);
	}
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Looks up the hit-effect frame from the object's direction and stores it in the effect's frame fields. */
void set_hit_effect_frame(uint32_t object)
{
	uint8_t d6 = 0;

	d6 = mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(object + 0x30u) << 2)) + ((uint8_t)unk_104176 & 7u));
	io_write8(object + 0x5Du, d6);
	io_write8(object + 0x1DDu, d6);
	io_write8(object + 0x25Du, d6);
	io_write8(object + 0x2DDu, d6);
	r82 = d6;
}

/* Decrements the object's timer at offset 0x72, bumps a sub-counter when it reaches one, then spawns a
   child wave batch. */
void tick_object_timer_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the object's hit-stun timer, spawns a child wave batch, and toggles its facing direction. */
void update_stun_direction_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	update_hit_stun_timer(object);
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	toggle_object_direction(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the object's hit-stun timer and adjusts its animation position based on the timer and
   speed. */
void update_hit_stun_timer(uint32_t object)
{
	uint16_t t1 = 0;

	if (io_read16(object + 0xB0u) == 0u)
		return;
	t1 = io_read16(object + 0xB0u);
	io_write16(object + 0xB0u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x78u, 0x480u);
		return;
	}
	if (io_read16(object + 0x50u) < 0x168u)
	{
		io_write16(object + 0x78u, 0x430u);
		return;
	}
	if (io_read16(object + 0x50u) <= 0x1A8u)
		return;
	io_write16(object + 0x78u, 0x3D0u);
}

/* Unused: Sets the object's speed field to a small positive or large negative value depending on a
   threshold comparison. */
void unreached_0417c6(uint32_t object)
{
	if (mem_read16(object + 0x54u) < 0x30u)
	{
		mem_write16(object + 0x7Cu, 8u);
		return;
	}
	if (mem_read16(object + 0x54u) <= 0x38u)
		return;
	mem_write16(object + 0x7Cu, 0xFFF8u);
}

/* Reads a child script index from the object, initialises a wave batch from the corresponding table, and
   advances the index. */
void spawn_child_wave_from_index(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if (io_read16(object + 0xB0u) == 0u || unk_105CA1 != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(object + 0x32u);
	d7 = (uint16_t)((d7 & ~0xFFu) | TABLE8(data_041826, (uint32_t)(int16_t)d7));
	if ((uint8_t)d7 == 0xFFu)
		return;
	table_address = TABLE32(child_script_table_04182a, (uint32_t)(int16_t)((uint32_t)d7 << 2));
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write32(r50 + 0x40u, object);
	io_write8(object + 0x32u, io_read8(object + 0x32u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the object's direction counter and, when it reaches zero, flips the direction bit at offset
   0x402 to reverse the object's facing. */
void toggle_object_direction(uint32_t object)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(object + 0x402u, io_read8(object + 0x402u) ^ 0x80u);
	d7 = 0x80u;
	if ((io_read8(object + 0x402u) & 0x80u) == 0u)
		d7 = 0xF0u;
	io_write16(object + 0x34u, d7);
}

/* Steps the type 43 object through its state (explosion, wave spawn, reset, or spawner), then sets the
   hit-effect frame. */
void step_object_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		trigger_type_43_explosion(object);
		break;
	case 1:
		spawn_wave_on_timer_expiry(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		reset_object_on_timer(object);
		break;
	case 3:
		spawn_child_wave_on_position(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		update_wave_spawner_entity(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	set_hit_effect_frame(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the explosion timer, clears the upper bits of the frame counter, and plays the type 43
   explosion sound. */
void trigger_type_43_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 0x72u, 0x60u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x402u, io_read8(object + 0x402u) & 0x7Fu);
	sound_byte = 0x4Du;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements a countdown timer on the object and when it reaches one, spawns a wave batch, advances the
   step counter, and resets the timer. */
void spawn_wave_on_timer_expiry(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x382u, io_read8(object + 0x382u) & 0x77u);
	table_address = child_script_0419ee_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write16(r50 + 0x78u, io_read16(object + 0x78u));
	io_write8(object + 0x30u, io_read8(object + 0x30u) + 1u);
	io_write8(object + 0x72u, 0x20u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements a timer at offset 0x72 and when it hits one, resets the object's position, animation state,
   and flags, and sets sprite priority bytes at multiple offsets to 0x10. */
void reset_object_on_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x78u, 0x440u);
		io_write16(object + 0x7Cu, 0u);
		io_write16(object + 0x7Au, 0xFFFBu);
		io_write16(object + 0x7Eu, 0xFFF8u);
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
		io_write8(object + 0x186u, 0x10u);
		io_write8(object + 0x206u, 0x10u);
		io_write8(object + 0x286u, 0x10u);
		io_write8(object + 0x306u, 0x10u);
		io_write8(object + 0x386u, 0x10u);
	}
}

/* Checks whether the object's Y position has dropped below a threshold and if so spawns a child wave
   batch, resets its scroll offset, and clamps a global scroll value. */
void spawn_child_wave_on_position(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((int16_t)io_read16(object + 0x54u) <= -0x30)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0u);
		table_address = child_script_041966_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
		*p_return_value = r64 & 0xFFu;
		if ((int8_t)unk_10619D >= 0)
		{
			unk_10619D = 0x30u;
			unk_106184 = 1u;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Advances the wave spawner for an entity, passing its spawn data and wave data pointer through and
   writing back the low word of the spawn data. */
void update_wave_spawner_entity(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;

	advance_wave_spawner_direct(object, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Updates the child spawner entity and resets the object's handler type and state counter when its spawn
   flag is set. */
void update_child_spawner_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	update_child_spawner_entity(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	if (io_read8(object + 0x30u) == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the child spawner entity's timer and flags, and when its condition is met initialises a new
   wave batch from the child script table. */
void update_child_spawner_entity(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	a4 = object + 0x300u;
	io_write8(a4 + 0x5Du, 0u);
	if ((io_read8(a4 + 0x60u) & 1u) != 0u)
		io_write8(a4 + 0x5Du, 0xFCu);
	update_spawner_timer(a4);
	if ((io_read8(a4 + 2u) & 8u) == 0u)
		return;
	io_write8(object + 0x30u, io_read8(object + 0x30u) + 1u);
	io_write8(a4 + 2u, io_read8(a4 + 2u) & 0x77u);
	io_write8(a4 + 0x5Du, 0u);
	table_address = child_script_0419e4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write16(r50 + 0x78u, io_read16(object + 0x78u));
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches a type 19 object's state: sets it up on state 0, or assigns its colour from a table on
   state 4. */
uint32_t dispatch_type_19_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_type_19_object(object);
	case 4:
		set_object_color_from_table(object);
		return result;
	}
	unreachable();
}

/* Sets up a type 19 object by loading its parts, setting its sprite to 0x20, and initializing position
   offsets. */
uint32_t setup_type_19_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4342Cu);
	data_pointer = type_18_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Au, 0xFFF4u);
	io_write16(object + 0x7Eu, 0xFFFAu);
	return d4;
}

/* Looks up a color value from a table indexed by a global counter and stores it into the object's color
   field at offset 0x5D. */
void set_object_color_from_table(uint32_t object)
{
	uint8_t d6 = 0;

	d6 = data_04175e[(uint8_t)unk_104176 & 7u];
	io_write8(object + 0x5Du, d6);
	r82 = d6;
}

/* Dispatches a type 20 object's state: sets it up on state 0, clamps its position bounds on state 4, or
   does nothing on state 8. */
uint32_t dispatch_type_20_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_type_20_object(object);
	case 4:
		clamp_dispatch_vertical_bounds(object);
		return result;
	case 8:
		skip_type_20_handler();
		return result;
	}
	unreachable();
}

/* Sets up a type 20 object by loading its parts, setting its sprite to 8, and initializing position
   offsets. */
uint32_t setup_type_20_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4347Eu);
	data_pointer = type_21_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x380u);
	io_write16(object + 0x7Eu, 0xFFE0u);
	return d4;
}

/* Clamps the object's position fields to minimum bounds and sets flags when the object moves out of
   range, incrementing a counter at offset 0x31. */
void clamp_dispatch_vertical_bounds(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x54u) < 0x48)
	{
		io_write16(object + 0x54u, 0x48u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x10u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Empty function that performs no operations; likely a stub or placeholder for a state handler. */
void skip_type_20_handler(void)
{
}

/* Dispatches a type 21 variant A command: sets up the object's parts on command zero or updates its
   position on command four. */
void dispatch_type_21_variant_a(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		setup_type_21_object_a(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_type_21_object_position(object);
		break;
	}
}

/* Sets the object's part table to type 21 and then calls setup_type_21_object with four child positions. */
void setup_type_21_object_a(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	io_write32(object + 0x4Cu, 0x43660u);
	setup_type_21_object(object, p_count, p_child_result);
}

/* Sets up a type 21 object with four child positions, loads its parts, and updates child object
   positions. */
void setup_type_21_object(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	uint32_t data_pointer = 0, ignored = 0;

	data_pointer = part_records_041b40_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x106u, 1u);
	io_write8(object + 0x186u, 1u);
	io_write16(object + 0x58u, 0xFF40u);
	io_write16(object + 0xD8u, 0xFFC0u);
	io_write16(object + 0x158u, 0x40u);
	io_write16(object + 0x1D8u, 0xC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_child_result = update_child_object_positions(object);
}

/* Updates a type 21 object's position by adding a velocity offset, wrapping horizontally, and updating
   its children. */
uint32_t update_type_21_object_position(uint32_t object)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + unk_104112);
	d7 = unk_104110;
	t1 = io_read32(object + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 6));
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	io_write16(object + 0x50u, io_read16(object + 0x50u) & 0x1FFu);
	return update_child_object_positions(object);
}

/* Iterates over child objects starting at offset 0x21, setting each one's position to the parent's
   position plus a per-child offset, stepping by 0x80 bytes per child. */
uint32_t update_child_object_positions(uint32_t object)
{
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	a4 = object;
	r84 = 0u;
	count = io_read8(a4 + 0x21u);
	count = (uint16_t)(count - 1u);
	do
	{
		io_write16(a4 + 0xCu, (io_read16(object + 0x50u) + io_read16(a4 + 0x58u)) & 0x1FFu);
		io_write16(a4 + 8u, io_read16(object + 0x54u) + io_read16(a4 + 0x5Au));
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	r82 = count;
	return count;
}

/* Dispatches a type 21 variant B command: sets up the object's parts on command zero or updates its
   scroll offset on command four. */
void dispatch_type_21_variant_b(uint16_t command, uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		setup_type_21_object_b(object, p_count, p_child_result);
		break;
	case 4:
		*p_child_result = update_object_scroll_offset(object);
		break;
	}
}

/* Sets the object's part table to a different type 21 variant and then calls setup_type_21_object with
   four child positions. */
void setup_type_21_object_b(uint32_t object, uint32_t *p_count, uint32_t *p_child_result)
{
	io_write32(object + 0x4Cu, 0x43688u);
	setup_type_21_object(object, p_count, p_child_result);
}

/* Advances the object's scroll offset by the global delta and wraps its horizontal position, then
   updates child object positions. */
uint32_t update_object_scroll_offset(uint32_t object)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + unk_104116);
	d7 = unk_104114;
	t1 = io_read32(object + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 7));
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
	io_write16(object + 0x50u, io_read16(object + 0x50u) & 0x1FFu);
	return update_child_object_positions(object);
}

/* Loads type 22 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_22_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_22_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = box_0144a6_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 22 parts from the ROM table into the object, sets sprite priorities to 128, and advances
   the part counter. */
uint32_t load_type_22_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x434E4u);
	data_pointer = type_22_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x106u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFA00u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void no_op_handler(void)
{
}

/* Loads type 23 parts for the object when the part index is zero, then checks the object against the box
   bounds. */
uint32_t update_type_23_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_23_object_parts(object);
		break;
	case 4:
		no_op_handler();
		break;
	}
	bounds = box_0144a6_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 23 parts from the ROM table into the object, sets sprite priorities to 128, and advances
   the part counter. */
uint32_t load_type_23_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x434E4u);
	data_pointer = type_23_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFA00u);
	return d4;
}

/* Loads type 24 parts for the object when the part index is zero, then checks the object against a
   second box bounds table. */
uint32_t update_type_24_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		result = load_type_24_object_parts(object);
		break;
	case 4:
		blank_handler();
		break;
	}
	bounds = box_0144ae_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads type 24 parts from the ROM table, sets sprite priorities based on scroll position and game mode,
   and advances the part counter. */
uint32_t load_type_24_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4353Eu);
	io_write8(object + 0x18u, 1u);
	data_pointer = type_24_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	if (io_read16(object + 0x54u) <= 0x90u)
	{
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		if (unk_104300 == 4u)
		{
			io_write8(object + 6u, 0x40u);
			io_write8(object + 0x86u, 0x40u);
			io_write8(object + 0x106u, 0x40u);
			io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
		}
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void blank_handler(void)
{
}

/* Processes one phase of an enemy wave object, spawning parts and a child wave or advancing the wave
   spawner with its timer. */
void process_enemy_wave_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		spawn_parts_and_child_wave(object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		advance_wave_spawner_with_timer(object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Loads type-25 parts from a table into the object, sets the object's state, optionally clears a flag
   bit, advances the step counter, and initialises a child wave batch. */
void spawn_parts_and_child_wave(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write32(object + 0x4Cu, 0x43598u);
	data_pointer = type_25_parts_ADDRESS;
	load_object_data_from_table(object, p_speed_x, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	if (unk_104300 == 4u)
		io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	table_address = child_script_041dbc_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored_2, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_3, &ignored_4, p_wave_data, &extend);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Counts down the object's timer and plays a sound when it runs out, then advances the wave spawner for
   the object. */
void advance_wave_spawner_with_timer(uint32_t object, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	if (io_read8(object + 0x33u) < 2u)
	{
		t1 = io_read8(object + 0x32u);
		io_write8(object + 0x32u, t1 - 1u);
		if (t1 <= 1u)
		{
			io_write8(object + 0x33u, io_read8(object + 0x33u) + 1u);
			io_write8(object + 0x32u, 0x38u);
			sound_byte = 0xCu;
			queue_or_play_sound(sound_byte, 0u);
		}
	}
	advance_wave_spawner_direct(object, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Loads type 26 parts for the object when the part index is zero, otherwise falls through to a stub
   handler. */
uint32_t update_type_26_object(uint32_t result, uint16_t part_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)part_index)
	{
	case 0:
		return load_type_26_object_parts(object);
	case 4:
		stub_handler();
		return result;
	}
	unreachable();
}

/* Loads type 26 parts from the ROM table, sets sprite priority and a scroll flag that may be cleared in
   hard mode, and advances the part counter. */
uint32_t load_type_26_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x435A8u);
	data_pointer = type_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write16(object + 0x78u, 0xFE00u);
	if (unk_104300 == 4u)
	{
		io_write16(object + 0x78u, 0xFE00u);
		io_write8(object + 2u, io_read8(object + 2u) & 0xDFu);
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void stub_handler(void)
{
}

/* Dispatches on the state to load type 30 parts, update camera animation flags, handle rider dismount or
   mount, compute camera scroll, or idle. */
void dispatch_type_30_state(uint32_t flags, uint16_t state, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_extra_three = load_type_30_object_parts(*p_object);
		return;
	case 4:
		update_camera_clear_anim_flag(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 8:
		update_camera_rider_dismount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 12:
		update_camera_rider_mount(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 16:
		scroll_object_or_compute_camera(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	case 20:
		idle_handler();
		return;
	}
}

/* Loads type 30 parts from the ROM table into the object, sets sprite priorities to 8 across all eight
   sprite slots, and advances the part counter. */
uint32_t load_type_30_object_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x436C8u);
	io_write8(object + 0x18u, 1u);
	data_pointer = type_30_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 8u);
	io_write8(object + 0x106u, 8u);
	io_write8(object + 0x186u, 8u);
	io_write8(object + 0x206u, 8u);
	io_write8(object + 0x286u, 8u);
	io_write8(object + 0x306u, 8u);
	io_write8(object + 0x386u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* When the clear flag is set, increments the object's timer and clears bit 4 from several animation
   fields, then computes the camera scroll position. */
void update_camera_clear_anim_flag(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (unk_104318 == 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x296u, io_read8(object + 0x296u) & ~4u);
		io_write8(object + 0x316u, io_read8(object + 0x316u) & ~4u);
		io_write8(object + 0x396u, io_read8(object + 0x396u) & ~4u);
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the rider dismount flag is active, increments the object's timer, sets its facing and clears its
   animation, then computes the camera scroll position. */
void update_camera_rider_dismount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t object = *p_object;

	if (unk_104007 != 0u && io_read8(object + 0x1Au) == 0x48u && io_read8(object + 0x17u) == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
	}
	*p_object = object;
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* When the object's mount flag is set, increments its timer and sets its animation speed, then computes
   the camera scroll position. */
void update_camera_rider_mount(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	if ((io_read8(*p_object + 0x16u) & 4u) == 0u)
	{
		compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
		return;
	}
	io_write8(*p_object + 0x31u, io_read8(*p_object + 0x31u) + 1u);
	io_write16(*p_object + 0x7Cu, 0x80u);
	compute_camera_scroll_position(flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, p_y_position, p_object, p_extra_six);
}

/* Computes the camera scroll position for the object, incrementing a counter and clearing a word field
   when the object's field at 0x54 has reached 0x180. */
void scroll_object_or_compute_camera(uint32_t flags, uint32_t *p_scroll_x, uint32_t *p_scroll_extra, uint32_t *p_scroll_extra_two, uint32_t *p_scroll_extra_three, uint32_t *p_scroll_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra)
{
	if (io_read16(*p_object + 0x54u) < 0x180u)
	{
		compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
		return;
	}
	io_write8(*p_object + 0x31u, io_read8(*p_object + 0x31u) + 1u);
	io_write16(*p_object + 0x7Cu, 0u);
	compute_camera_scroll_position(flags, p_scroll_x, p_scroll_extra, p_scroll_extra_two, p_scroll_extra_three, p_scroll_extra_four, p_y_position, p_object, p_extra);
}

/* An empty function body, likely a placeholder or a handler that performs no action. */
void idle_handler(void)
{
}

/* Applies the object's frame data and computes the camera scroll position by combining the object's
   screen position with its scroll offset and zoom factor. */
void compute_camera_scroll_position(uint32_t flags, uint32_t *p_value, uint32_t *p_extra, uint32_t *p_extra_two, uint32_t *p_extra_three, uint32_t *p_extra_four, uint32_t *p_y_position, uint32_t *p_object, uint32_t *p_extra_six)
{
	uint32_t y_position = *p_y_position;
	uint32_t object = *p_object;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write32(object + 0x4Cu, 0x436C8u);
	apply_object_frame(&flags, p_value, p_extra, p_extra_two, p_extra_three, p_extra_four, &y_position, &object, &ignored, &ignored_2, p_extra_six, &ignored_3);
	y_position = (y_position & ~0xFFFFu) | io_read16(object + 0x50u);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + io_read16(object + 0x68u));
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + unk_104110);
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - io_read16(object + 0x3Cu));
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position << 8);
	io_write16(object + 0x40u, y_position);
	io_write16(object + 0x42u, (uint32_t)(io_read16(object + 0x54u) + io_read16(object + 0x6Au) - unk_104112 - io_read16(object + 0x3Eu)) << 8);
	io_write16(object + 0x4Eu, 0u);
	io_write16(object + 0x4Cu, 0u);
	r82 = y_position;
	*p_y_position = y_position;
	*p_object = object;
}

/* Processes one phase of a type-39 object, initialising parts, updating or wrapping the scroll, and
   spawning a child wave with scroll. */
void process_type_39_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_result, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		*p_result = init_type_39_parts(object);
		break;
	case 4:
		update_type_39_scroll(object);
		break;
	case 8:
		spawn_child_wave_and_scroll(object, &y_position, p_result, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 12:
		wrap_type_39_scroll(object);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Loads type 39 part definitions from a ROM table into the object, sets layer priorities, and updates
   scroll position. */
uint32_t init_type_39_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x43FACu);
	data_pointer = type_39_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x106u, 4u);
	io_write8(object + 0x186u, 4u);
	io_write8(object + 0x206u, 4u);
	io_write8(object + 0x286u, 0x40u);
	io_write8(object + 0x306u, 0x40u);
	io_write8(object + 0x386u, 0x40u);
	io_write8(object + 0x406u, 0x40u);
	io_write8(object + 0x486u, 0x40u);
	io_write8(object + 0x118u, 1u);
	io_write8(object + 0x318u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	update_scroll_from_offsets(object);
	return d4;
}

/* Updates the scroll position for the type 39 object. */
void update_type_39_scroll(uint32_t object)
{
	update_scroll_from_offsets(object);
}

/* Advances the object's step counter, sets a flag, initialises a child wave batch, optionally
   repositions the camera when the spawn succeeds, and updates the scroll position. */
void spawn_child_wave_and_scroll(uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Au, 0xFFFEu);
	table_address = child_script_0420f4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	if ((r64 & 0xFFu) != 0u)
	{
		io_write16(r50 + 0x50u, 0x100u);
		io_write16(r50 + 0x54u, 0xA0u);
	}
	update_scroll_from_offsets(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Wraps the type 39 object's scroll position back when it exceeds the threshold, then updates the
   scroll. */
void wrap_type_39_scroll(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x78u) >= -0x200)
	{
		update_scroll_from_offsets(object);
		return;
	}
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0xFE00u);
	update_scroll_from_offsets(object);
}

/* Updates the object's scroll position from accumulated offsets, resetting it when the scroll value
   drops below a threshold. */
void update_scroll_from_offsets(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x50u) <= -0x30)
		io_write16(object + 2u, 0u);
	io_write16(object + 0x40u, io_read16(object + 0x7Au) + io_read16(object + 0x78u));
	io_write16(object + 0x42u, io_read16(object + 0x7Eu) + io_read16(object + 0x7Cu));
}

/* Dispatches one script step for a type 40 object, running part init, scroll reset, frame tick, spawn,
   or collision based on the step value. */
void dispatch_type_40_script_step(uint32_t tile_number, uint16_t script_step, uint32_t object, uint32_t *p_result, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;

	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		*p_result = init_type_40_parts(object);
		break;
	case 4:
		reset_scroll_flag(object);
		break;
	case 8:
		tick_enemy_frame_timer(object);
		break;
	case 12:
		spawn_type_41_object_init(object);
		break;
	case 16:
		check_object_sprite_collision(tile_number, object, p_result, p_collision_tile, &y_distance, p_target_slot);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Loads type 40 part definitions from a ROM table into the object and sets its layer priorities and
   speed. */
uint32_t init_type_40_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_40_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x20u);
	io_write8(object + 0x86u, 0x20u);
	io_write32(object + 0x4Cu, 0x440D6u);
	io_write16(object + 0x34u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clears a scroll flag and increments a counter on the object while its scroll value is below a
   threshold. */
void reset_scroll_flag(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x50u) < 0x160)
	{
		io_write8(object + 2u, io_read8(object + 2u) & ~2u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Decrements the enemy's frame timer and advances its frame counter when the timer reaches one. */
void tick_enemy_frame_timer(uint32_t enemy)
{
	uint16_t t1 = 0;

	t1 = io_read16(enemy + 0x34u);
	io_write16(enemy + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}

/* Sets up a type 41 object's flags and counters, plays a sound, and starts a timed counter used by the
   game state. */
void spawn_type_41_object_init(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
	io_write32(object + 0x4Cu, 0x309CCu);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	unk_105801 = 0x20u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

/* Checks sprite collision for the object when its state flag is set, clears its motion fields, and
   returns the hit tile, position, and target slot. */
void check_object_sprite_collision(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t x_position = (uint16_t)*p_x_position;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d6 = 0u;
	r82 = 0u;
	y_position = 0xFFF6u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, &target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 == 0xCu && io_read8(target_slot + 0x31u) == 1u)
		io_write8(target_slot + 0x31u, io_read8(target_slot + 0x31u) + 1u);
	io_write16(object, 0u);
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object + 6u, 0u);
	io_write16(object + 0x22u, 0u);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Dispatches on the object's state to either load its type 41 parts or run the empty enemy handler stub. */
uint32_t init_or_update_type_41(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_41_parts(object);
	case 4:
		skip_enemy_update_step();
		return return_value;
	}
	unreachable();
}

/* Loads type 41 part definitions from a ROM table into the object, sets layer priorities and initial
   scroll offset. */
uint32_t init_type_41_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4412Au);
	data_pointer = type_41_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x18u, 2u);
	io_write16(object + 0x78u, 0xFE00u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void skip_enemy_update_step(void)
{
}

/* Dispatches a type 41 command: spawns the object on command zero or returns the speed unchanged on
   command four. */
uint32_t dispatch_type_41_command(uint32_t speed, uint16_t command, uint32_t object)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 4:
		skip_enemy_update_step();
		return speed;
	case 0:
		return spawn_type_41_object(object);
	}
	unreachable();
}

/* Sets the object's state byte to one and loads its type 41 parts to spawn it. */
uint32_t spawn_type_41_object(uint32_t object)
{
	io_write8(object + 0x13u, 1u);
	return init_type_41_parts(object);
}

/* Dispatches on the object's state to load its type 50 parts, advance its frame, tick its sub-frame
   timer, or reverse its frame. */
uint32_t init_or_update_type_50(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_50_parts(object);
	case 4:
		advance_enemy_frame(object);
		return return_value;
	case 8:
		tick_enemy_subframe_timer(object);
		return return_value;
	case 12:
		reverse_enemy_frame(object);
		return return_value;
	}
	unreachable();
}

/* Loads type 50 part definitions from a ROM table into the object and sets its layer priority and speed. */
uint32_t init_type_50_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x441D2u);
	data_pointer = type_50_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Increments the enemy's frame counter, sets its animation flag, and when the counter reaches 0x20
   advances the frame and resets the sub-frame counter. */
void advance_enemy_frame(uint32_t enemy)
{
	io_write8(enemy + 0xFu, io_read8(enemy + 0xFu) + 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) | 1u);
	if (io_read8(enemy + 0xFu) == 0x20u)
	{
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
		io_write8(enemy + 0x30u, 0x28u);
	}
}

/* Decrements the enemy's sub-frame counter and advances its frame counter when the counter reaches one. */
void tick_enemy_subframe_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x30u);
	io_write8(enemy + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
}
