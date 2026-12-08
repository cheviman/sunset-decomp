/**
 *    Name:        game_14.c
 *    Description: the game's functions, part 14 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Increments the enemy's timer byte when it has expired, and resets a related counter. */
void advance_enemy_timer(uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) < 0)
	{
		io_write8(enemy + 0x31u, 1u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
		io_write8(enemy + 0x60u, 0u);
	}
}

/* Sets bit 4 in the object's flags at offset 0x60, clears the bytes at offsets 0x13 and 0x16, and
   increments the counter at offset 0x71. */
void set_object_flag_and_step_timer(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x10u);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Dispatches the object's state to spawn a blood spray, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_blood_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_0249f8, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_blood_spray_ADDRESS:
		*p_collision_tile = spawn_blood_spray(object);
		break;
	case clear_object_data_a_ADDRESS:
		clear_object_data_a();
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a dust puff, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_dust_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a18, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_dust_puff_ADDRESS:
		*p_collision_tile = spawn_dust_puff(object);
		break;
	case clear_object_data_a_ADDRESS:
		clear_object_data_a();
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a debris burst, find a spawn target, set a timer, check a
   projectile hit, or enforce the floor. */
void dispatch_debris_effect_state(uint16_t state_index, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a38, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_debris_burst_ADDRESS:
		*p_collision_tile = spawn_debris_burst(object);
		break;
	case find_nearest_spawn_target_ADDRESS:
		find_nearest_spawn_target(object, p_tile_number, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(*p_tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Sets the object's animation and frame type, loads blood spray part data into it, and increments its
   part counter. */
uint32_t spawn_blood_spray(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 8u);
	data_pointer = part_records_024a9c_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's animation and frame type, loads part data for a dust puff effect, and increments its
   part counter. */
uint32_t spawn_dust_puff(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Au);
	data_pointer = part_records_024a9c_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's animation and frame type, loads part data for a debris burst effect, and increments
   its part counter. */
uint32_t spawn_debris_burst(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Eu);
	data_pointer = part_records_024aa4_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds the nearest active sprite to the object and either assigns it as the spawn target or resets the
   object's state if none is found. */
void find_nearest_spawn_target(uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t y_offset = 0;
	uint32_t a1 = 0, spawn_type = 0;

	spawn_type = 0u;
	y_offset = 0xFFEFu;
	find_nearest_active_sprite((uint16_t)spawn_type, y_offset, object, p_tile_number, &y_distance, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	if (carry)
	{
		io_write32(object + 0x40u, *p_target_slot);
		r82 = spawn_type;
		r84 = spawn_type;
		clear_object_data_a();
	}
	else
	{
		io_write8(object + 0x31u, 0xFFu);
		if (io_read32(object + 0x40u) != 0u)
		{
			a1 = io_read32(object + 0x40u);
			r49 = a1;
			spawn_type = io_read8(object + 0x61u);
			spawn_type = spawn_type & ~0xFu;
			io_write8(object + 0x61u, (mem_read8(a1 + 0x61u) & 0xFu) | spawn_type);
		}
		r82 = spawn_type;
		r84 = spawn_type;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_spawn_type = spawn_type;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_a(void)
{
}

/* Decrements the byte at offset 0x31, sets bit 7 in the flags at offset 0x60, resets the words at 0x62
   and 0xA, clears bit 2 at offset 0x16, and sets the timer at 0x7E and the byte at offset 6. */
void set_object_state_with_timer(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x80u);
	io_write16(object + 0x62u, 0xFFFFu);
	io_write16(object + 0xAu, io_read16(object + 0x62u));
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write16(object + 0x7Eu, 0xFFD0u);
	io_write8(object + 6u, 0x40u);
}

/* Checks the enemy for a hit, and on contact it adjusts the position, clears the velocities, decrements
   the hit counter, plays a pain sound and sets the knockdown state. */
void check_enemy_projectile_hit(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position = 0;

	clamp_object_y_position(enemy);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(enemy);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
		enemy_pain_sound(enemy);
		io_write8(enemy + 0x6Eu, 4u);
		collision_tile = (collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFFFu) | (uint16_t)(0u - ((collision_tile & ~0xFF00u) | (r76 & 0xFF00u)));
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x280u;
		r79 = y_distance;
		object = enemy;
		*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Clamps the object's vertical position to the floor value. */
void enforce_object_floor(uint32_t object)
{
	clamp_object_y_position(object);
}

/* Plays a heavy pain sound when the enemy's state is a specific value, otherwise plays a normal pain
   sound. */
void enemy_pain_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	if (io_read8(enemy + 0x20u) == 0xCEu)
	{
		sound_byte = 0x50u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	sound_byte = 0x23u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Dispatches a type-minus-62 object's state, loading its sprite parts for the first state or returning
   the value unchanged for the second. */
uint32_t dispatch_type_minus_62_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024b8e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_62_parts_ADDRESS:
		return load_type_minus_62_parts(object);
	case clear_object_data_b_ADDRESS:
		clear_object_data_b();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-62 table, and
   advances its animation frame. */
uint32_t load_type_minus_62_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Cu);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_62_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_b(void)
{
}

/* Dispatches a type-minus-46 object's state, loading its sprite parts for state zero or returning the
   value unchanged for state four. */
uint32_t dispatch_type_minus_46_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_minus_46_parts(object);
	case 4:
		clear_object_data_c();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-46 table, sets
   several sub-object fields, and stores the object as the current active entity. */
uint32_t load_type_minus_46_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x12u);
	data_pointer = type_minus_46_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x186u, 2u);
	io_write16(object + 0x50u, io_read16(object + 0x50u) - 6u);
	unk_10615C = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_c(void)
{
}

/* Dispatches a type-minus-67 object's state, loading its sprite parts, resetting its animation, or
   clearing its data depending on the state index. */
uint32_t dispatch_type_minus_67_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024c4e, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_minus_67_parts_ADDRESS:
		return load_type_minus_67_parts(object);
	case reset_object_parts_ADDRESS:
		reset_object_parts(object);
		return pass_through_value;
	case clear_object_data_d_ADDRESS:
		clear_object_data_d();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-67 table, and
   advances its animation frame. */
uint32_t load_type_minus_67_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x1Du);
	data_pointer = type_minus_67_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Steps the object's animation back one frame, clears specific animation and state flags, and clears the
   object's data. */
void reset_object_parts(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xDFu);
	clear_object_data_d();
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_d(void)
{
}

/* Dispatches a type-minus-73 object's state by looking up the handler table and calling the matching
   routine. */
uint32_t dispatch_type_minus_73_state(uint32_t return_value, uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024caa, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_type_minus_73_parts_ADDRESS:
		return load_type_minus_73_parts(object);
	case no_op_placeholder_ADDRESS:
		no_op_placeholder();
		return return_value;
	}
	unreachable();
}

/* Sets the object's state and animation, loads its sprite parts from the type-minus-73 table, and
   advances its animation frame. */
uint32_t load_type_minus_73_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x20u);
	data_pointer = type_minus_73_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function that does nothing. */
void no_op_placeholder(void)
{
}

/* Dispatches the object's state for a type 80 object to spawn it, update it, load the stage background,
   set walk or death states, check an explosion hit, or clear enemy slots. */
void dispatch_type_80_state(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_tile_offset, uint32_t *p_spawn_type, uint32_t *p_source_data_pointer)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024cf4, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_activation_ADDRESS:
		*p_collision_tile = spawn_type_80_with_activation(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_tile_number, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_tile_number, object, p_collision_tile, p_tile_offset, p_spawn_type, p_source_data_pointer);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a type-80 enemy's state to the matching handler, such as spawning, updating, walking left,
   or dying. */
void run_type_80_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d20, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_object_ADDRESS:
		*p_result = spawn_type_80_object(object);
		break;
	case update_type_80_object_ADDRESS:
		update_type_80_object(object);
		break;
	case set_state_0x25_decrement_counter_ADDRESS:
		set_state_0x25_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_left_state_ADDRESS:
		set_enemy_walk_left_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Dispatches a flagged type-80 enemy's state to the matching handler, such as spawning with a flag,
   walking right, or dying. */
void run_type_80_flagged_state_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024d4c, 0x18u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_type_80_with_flag_ADDRESS:
		*p_result = spawn_type_80_with_flag(object);
		break;
	case update_type_80_object_alt_ADDRESS:
		update_type_80_object_alt(object);
		break;
	case set_state_0x26_decrement_counter_ADDRESS:
		set_state_0x26_decrement_counter(object);
		break;
	case load_stage_background_ADDRESS:
		load_stage_background(object, p_column_count, p_row_count, p_copy_flags, p_tile_offset, p_source_data, p_target_slot);
		break;
	case set_enemy_walk_right_state_ADDRESS:
		set_enemy_walk_right_state(object);
		break;
	case set_enemy_death_state_ADDRESS:
		set_enemy_death_state(object);
		break;
	case check_explosion_hit_ADDRESS:
		check_explosion_hit(*p_copy_flags, object, p_result, p_tile_offset, p_source_data, p_target_slot);
		break;
	case clear_type_80_enemy_slots_ADDRESS:
		clear_type_80_enemy_slots(object);
		break;
	}
}

/* Sets the object's activation flag and initialises it as a type 80 object. */
uint32_t spawn_type_80_with_activation(uint32_t object)
{
	uint8_t object_type = 0;

	io_write8(object + 0x2Bu, 1u);
	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Initialises the object as a type 80 object without changing any flags. */
uint32_t spawn_type_80_object(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x23u;
	return init_type_80_object(object_type, object);
}

/* Sets a flag on the object and initialises it as a type 80 object. */
uint32_t spawn_type_80_with_flag(uint32_t object)
{
	uint8_t object_type = 0;

	object_type = 0x24u;
	io_write8(object + 0x18u, 1u);
	return init_type_80_object(object_type, object);
}

/* Initialises a type 80 object with the given type, loads its sprite parts from the parts table, sets
   the animation timer, and advances the object state. */
uint32_t init_type_80_object(uint8_t object_type, uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, object_type);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	data_pointer = type_minus_80_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x72u, 0xC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the flash flag and clears animation flags for a type 80 object, then checks if the active enemy
   is in state 1 and forces the object state to 0xFD. */
void update_type_80_object(uint32_t object)
{
	uint32_t a1 = 0;

	set_flash_flag_if_noise_active(object);
	clear_animation_flags_and_tick_timer(object);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(object + 0x31u, 0xFDu);
	}
}

/* Sets a byte at offset 0x60 of the object to a flash flag when the noise flag is active. */
void set_flash_flag_if_noise_active(uint32_t object)
{
	if (unk_1060AD != 0u)
		io_write8(object + 0x60u, 0x40u);
}

/* Sets the flash flag and clears the animation flag for a type 80 object, then checks if the active
   enemy is in state 1 and forces the object state to 0xFD. */
void update_type_80_object_alt(uint32_t object)
{
	uint32_t a1 = 0;

	set_flash_flag_if_noise_active(object);
	clear_anim_flag_and_tick_timer(object);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x41u) == 1u)
			io_write8(object + 0x31u, 0xFDu);
	}
}

/* Decrements a timer at offset 0x72 by 0x20, clearing animation-related flags at offsets 0x16 and 0x116
   when the timer reaches 0xC0. */
void clear_animation_flags_and_tick_timer(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read8(object + 0x72u);
	if (d0 < io_read16(object + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x72u, io_read8(object + 0x72u) - 0x20u);
}

/* Decrements a timer at offset 0x72 by 0x20, clearing the animation flag at offset 0x96 when the timer
   reaches 0xC0. */
void clear_anim_flag_and_tick_timer(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read8(object + 0x72u);
	if (d0 < io_read16(object + 0xAu))
		return;
	if (d0 == 0xC0u)
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x72u, io_read8(object + 0x72u) - 0x20u);
}

/* Sets the object's state byte at offset 0x13 to 0x25, clears offset 0x16, and decrements a counter at
   offset 0x31. */
void set_state_0x25_decrement_counter(uint32_t object)
{
	io_write8(object + 0x13u, 0x25u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* Sets the object's state byte at offset 0x13 to 0x26, clears offset 0x16, and decrements a counter at
   offset 0x31. */
void set_state_0x26_decrement_counter(uint32_t object)
{
	io_write8(object + 0x13u, 0x26u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* Loads three map blocks from fixed data tables for the stage background, sets the object's byte at 0x31
   to a stage marker, and returns the tile offset. */
void load_stage_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset = 0;

	mem_write8(unk_106158 + 0x41u, 1u);
	source_pointer = data_024eca_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0x20u;
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = data_024ed4_ADDRESS;
	tile_index = 0xC8u;
	tile_offset = 0xE0u;
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &tile_index, &tile_offset, &ignored_6);
	source_pointer = data_024ed4_ADDRESS;
	*p_tile_offset = 0x128u;
	tile_offset = 0xE0u;
	load_map_block_with_source(source_pointer, &ignored, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset, p_source_data_pointer);
	io_write8(object + 0x31u, 0xFAu);
}

/* Sets the enemy's animation to the left-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_left_state(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x27u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
}

/* Sets the enemy's animation to the right-walk frames, clears its action flag, and decrements its state
   timer. */
void set_enemy_walk_right_state(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x28u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
}

/* Decrements the enemy's state timer, sets its facing direction to face left, positions its sprite
   offsets, and sets its animation frame to the death pose. */
void set_enemy_death_state(uint32_t enemy)
{
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x80u);
	io_write16(enemy + 0x7Eu, 0xFFD0u);
	io_write8(enemy + 6u, 0x40u);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x106u, 0x40u);
	io_write8(enemy + 0x72u, 8u);
}

/* Checks the object for a hit, and on contact it adjusts the position, clears the velocities, decrements
   the hit counter and sets the knockdown state, after a countdown. */
void check_explosion_hit(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;
	uint8_t t1 = 0;

	clamp_object_y_position(object);
	if (io_read8(object + 0x72u) != 0u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			*p_y_position = 0u;
			r82 = 0u;
			r84 = 0u;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry && (r76 & 0x800u) == 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
				io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
				io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
				io_write8(object + 0x6Eu, 4u);
			}
		}
		return;
	}
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (r76 & 0x800u) == 0u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
		io_write8(object + 0x6Eu, 4u);
	}
}

/* Clears the enemy slot table for the object when its animation flag bit 2 is set. */
void clear_type_80_enemy_slots(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	clear_enemy_slot_table(object);
}

/* Dispatches the wave entity's current state to the matching handler, which initialises the object,
   finds a nearby sprite, spawns a batch of enemies, or scrolls the background. */
void dispatch_wave_state_handler(uint16_t state, uint32_t object, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024f8a, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_type_81_object_ADDRESS:
		*p_tile_index_2 = init_type_81_object(object);
		return;
	case find_sprite_in_window_if_close_ADDRESS:
		find_sprite_in_window_if_close(object, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case spawn_wave_batch_three_ADDRESS:
		spawn_wave_batch_three(object, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, p_source_data_2);
		return;
	case start_wave_scroll_sequence_ADDRESS:
		start_wave_scroll_sequence(object, p_result, p_flags, p_tile_index, p_tile_offset, p_source_data, p_source_data_2);
		return;
	}
}

/* Initialises a type 81 object with type 0x29, loads its sprite parts from the parts table, and advances
   the object state. */
uint32_t init_type_81_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x29u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	data_pointer = type_minus_81_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds a visible sprite in the object's window if the object is close enough to the screen edge, and
   copies the results back. */
void find_sprite_in_window_if_close(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint16_t y_range = (uint16_t)*p_y_range;
	uint32_t x_range = *p_x_range;
	uint32_t y_distance = *p_y_distance;
	uint32_t d3 = 0, window = 0;

	if (io_read16(object + 0x50u) >= 0x198u)
		return;
	window = object;
	find_visible_sprite_in_window(window, &d3, &x_range, &y_distance, p_sprite_slot);
	*p_y_range = (*p_y_range & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_x_range = (*p_x_range & 0xFFFF0000u) | (x_range & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the entity's state byte to twelve, flags the spawn, then spawns three enemy waves from child
   scripts and decrements the entity's wave counter. */
void spawn_wave_batch_three(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t extend = 0;
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write8(entity + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	table_address = child_script_02503e_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x25046u;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x2504Eu;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address, &extend);
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) - 1u);
	*p_wave_data = (*p_wave_data & 0xFFFF0000u) | (wave_data & 0xFFFFu);
}

/* Ticks the wave timer and, when it expires, scrolls the background, loads the map block, clears the
   enemy table, and flashes sprites. */
void start_wave_scroll_sequence(uint32_t wave, uint32_t *p_result, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_index_2, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t t1 = 0;

	t1 = io_read8(wave + 0x72u);
	io_write8(wave + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_0250c2_ADDRESS;
	tile_offset_out = 0u;
	tile_offset = 0x10u;
	scroll_map_block(tile_offset, wave, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = data_0250d0_ADDRESS;
	*p_tile_offset = 0x60u;
	tile_offset = 0xD0u;
	load_wave_map_block(tile_offset, wave, &ignored_5, &ignored_6, &ignored, p_tile_index, p_tile_index_2, p_tile_offset, p_source_data, &source_pointer);
	clear_enemy_slot_table(wave);
	unk_104317 = 0u;
	colour = 1u;
	r70 = 0x20u;
	*p_flags = 0x20u;
	*p_result = flash_three_sprites(colour, (uint8_t)*p_flags);
}

/* Writes a colour value to three sprite slots at fixed intervals in sprite RAM and ORs the given flags
   into the global flash state. */
uint32_t flash_three_sprites(uint8_t colour, uint8_t flags)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	count = 3u;
	a1 = SPRITE_RAM + 0x1C80u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
			io_write8(a1 + 0xFAu, colour);
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	unk_106118 |= flags;
	r49 = a1;
	r67 = count;
	return count;
}

/* Adds the object's horizontal and vertical scroll offsets to the tile position and loads a map block
   with source data for a scrolling background section. */
void scroll_map_block(uint32_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	uint32_t ignored = 0, ignored_2 = 0;

	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(object + 0x50u));
	tile_offset = (uint16_t)(tile_offset + io_read16(object + 0x54u));
	load_map_block_with_source(source_pointer, &ignored, &ignored_2, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, &tile_offset, p_source_data_pointer);
}

/* Dispatches a type 82 object's state through its handler table, calling init, sprite search, wave
   spawn, countdown, or slot clear. */
void dispatch_type_82_handler(uint16_t state_index, uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_y_range, uint32_t *p_spawn_result, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0250e0, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_type_82_object_ADDRESS:
		*p_spawn_result = init_type_82_object(object);
		return;
	case find_sprite_in_window_ADDRESS:
		find_sprite_in_window(object, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case spawn_wave_batch_two_ADDRESS:
		spawn_wave_batch_two(object, p_y_range, p_spawn_result, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case countdown_load_scroll_map_ADDRESS:
		countdown_load_scroll_map(object, p_flash_result, p_flash_flags, p_y_range, p_x_range, p_y_distance, p_sprite_slot);
		return;
	case clear_enemy_slots_if_flag_ADDRESS:
		clear_enemy_slots_if_flag(object);
		return;
	}
}

/* Initialises a type 82 object with type 0x2A, adjusts its x position by the scroll difference, stores
   it as the active enemy, loads its sprite parts, and advances the object state. */
uint32_t init_type_82_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((uint16_t)(unk_106186 >> 16u) - (uint16_t)(unk_106016 >> 16u)));
	unk_10615C = object;
	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Au);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	io_write8(object + 0x186u, 2u);
	data_pointer = type_minus_82_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds a visible sprite matching the object's window criteria and copies the y range, x range, y
   distance, and sprite slot back to the caller. */
void find_sprite_in_window(uint32_t object, uint32_t *p_y_range, uint32_t *p_x_range, uint32_t *p_y_distance, uint32_t *p_sprite_slot)
{
	uint32_t x_range = *p_x_range;
	uint32_t y_distance = *p_y_distance;
	uint32_t d3 = 0, window = 0;

	window = object;
	find_visible_sprite_in_window(window, &d3, &x_range, &y_distance, p_sprite_slot);
	*p_y_range = (*p_y_range & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_x_range = (*p_x_range & 0xFFFF0000u) | (x_range & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the entity's state byte to twelve, flags the spawn, then spawns two enemy waves from child
   scripts and decrements the entity's wave counter. */
void spawn_wave_batch_two(uint32_t entity, uint32_t *p_wave_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer)
{
	uint32_t wave_data = *p_wave_data;
	uint32_t extend = 0;
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	io_write8(entity + 0x72u, 0xCu);
	unk_104317 = 1u;
	unk_104318 = 1u;
	table_address = child_script_0251a4_ADDRESS;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, &ignored_4, &table_address, &extend);
	table_address = 0x251ACu;
	entity_2 = entity;
	spawn_wave_from_entity(entity_2, &ignored, &wave_data, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_object_pointer, &table_address, &extend);
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) - 1u);
	*p_wave_data = (*p_wave_data & 0xFFFF0000u) | (wave_data & 0xFFFFu);
}

/* Decrements the object's countdown byte, and when it reaches one clears flags, loads two scroll map
   blocks, resets the scroll trigger, and flashes sprites. */
void countdown_load_scroll_map(uint32_t object, uint32_t *p_flash_result, uint32_t *p_flash_flags, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint8_t colour = 0, tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, source_pointer = 0, tile_offset_out = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
	io_write8(object + 0x182u, io_read8(object + 0x182u) & 0x7Fu);
	source_pointer = data_02520a_ADDRESS;
	tile_offset_out = palettes_00ff70_ADDRESS;
	tile_offset = 0xC8u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, &ignored_2, &ignored_3, &tile_offset_out, &ignored_4);
	source_pointer = data_025216_ADDRESS;
	*p_tile_offset = 0x10u;
	tile_offset = 0x28u;
	scroll_map_block(tile_offset, object, source_pointer, &ignored, p_row_count, p_copy_flags, p_tile_offset, p_source_data);
	unk_104317 = 0u;
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	colour = 2u;
	r70 = (r70 & ~0xFFu) | 0x10u;
	*p_flash_flags = r70 & 0xFFu;
	*p_flash_result = flash_three_sprites(colour, (uint8_t)*p_flash_flags);
}

/* Clears the enemy slot table when a flag is not set, otherwise resets the slot counter. */
void clear_enemy_slots_if_flag(uint32_t table)
{
	if ((unk_106118 & 0x10u) == 0u)
	{
		unk_10615C = 0u;
		clear_enemy_slot_table(table);
	}
}

/* Dispatches an enemy object's state, spawning enemy type 44, updating its blink cycle, or spawning
   waves and loading map blocks. */
void dispatch_enemy_44_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025252, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_type_44_ADDRESS:
		*p_spawn_result = spawn_enemy_type_44(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Dispatches a flagged enemy object's state, spawning enemy type 44 with a flag set, updating its blink
   cycle, or spawning waves and loading map blocks. */
void dispatch_flagged_enemy_handler(uint16_t state_index, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_spawn_result, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02526a, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_enemy_44_with_flag_ADDRESS:
		*p_spawn_result = spawn_enemy_44_with_flag(object);
		break;
	case update_enemy_blink_cycle_ADDRESS:
		update_enemy_blink_cycle(object);
		break;
	case spawn_wave_and_load_map_ADDRESS:
		spawn_wave_and_load_map(object, p_column_count, p_row_count, p_copy_flags, p_spawn_result, p_speed_x, p_table_index, p_tile_offset);
		break;
	}
}

/* Sets the object's byte at offset 0x40 to 1 and then spawns enemy type 44. */
uint32_t spawn_enemy_44_with_flag(uint32_t object)
{
	io_write8(object + 0x40u, 1u);
	return spawn_enemy_type_44(object);
}

/* Sets up and loads parts for enemy type 44, then increments its animation counter. */
uint32_t spawn_enemy_type_44(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Cu);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	data_pointer = part_records_0252aa_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets the enemy's facing direction when near the left edge, advances its blink counter, and toggles
   its facing-direction bit every four frames. */
void update_enemy_blink_cycle(uint32_t enemy)
{
	if (io_read16(enemy + 0x50u) < 0x180u)
		io_write8(enemy + 0x60u, 0x40u);
	io_write8(enemy + 0x72u, io_read8(enemy + 0x72u) + 1u);
	if ((io_read8(enemy + 0x72u) & 7u) < 4u)
	{
		io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) & 0x7Fu);
		return;
	}
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 0x80u);
}

/* Spawns multiple enemy waves from entity tables and loads map blocks, with a conditional branch that
   skips some waves and loads a different map block set. */
void spawn_wave_and_load_map(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_speed_x, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint32_t extend = 0;
	uint8_t tile_offset = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, source_pointer = 0, table_address = 0, tile_offset_out = 0;

	unk_1061AA = io_read8(object + 0x61u) & 0xFu;
	table_address = child_script_0253da_ADDRESS;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253E2u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253EAu;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x253FAu;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x25402u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x2540Au;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x25412u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	if (io_read8(object + 0x40u) != 0u)
	{
		table_address = 0x25422u;
		entity = object;
		spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
		source_pointer = data_025444_ADDRESS;
		*p_tile_offset = 0xFFC0u;
		tile_offset = 0x88u;
		scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		clear_enemy_slot_table(object);
		return;
	}
	table_address = 0x253F2u;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	table_address = 0x2541Au;
	entity = object;
	spawn_wave_from_entity(entity, &ignored, &ignored_2, p_speed_x, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &table_address, &extend);
	source_pointer = data_02542a_ADDRESS;
	tile_offset_out = 0xFFC0u;
	tile_offset = 0x88u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, &ignored_8, &ignored_9, &ignored_2, &ignored_3, &tile_offset_out, &ignored_7);
	source_pointer = data_02543e_ADDRESS;
	*p_tile_offset = 0xFFE0u;
	tile_offset = 0x28u;
	scroll_map_block_no_base(tile_offset, object, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
	clear_enemy_slot_table(object);
}

/* Adds the object's scroll offsets to the tile offset and loads a map block without a base address for a
   scrolling background section. */
void scroll_map_block_no_base(uint8_t tile_offset, uint32_t object, uint32_t source_pointer, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset_out, uint32_t *p_source_data_pointer)
{
	*p_tile_offset_out = (uint16_t)(*p_tile_offset_out + io_read16(object + 0x50u));
	tile_offset += io_read16(object + 0x54u);
	load_map_block_no_base(tile_offset, source_pointer, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset_out, p_source_data_pointer);
}

/* Spawns enemy type 46 when the value is 0, or updates its phase when the value is 4. */
uint32_t spawn_or_update_type_46(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 0:
		return spawn_enemy_type_46(object);
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	}
	unreachable();
}

/* Spawns enemy type 46 with a downward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_46(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Eu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_86_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFE00u);
	io_write16(object + 0x7Cu, 0x600u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Steps enemy type 46's phase counter and advances its animation frame when the phase expires, then
   clamps its vertical position. */
void update_enemy_type_46_phase(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x32u);
	io_write8(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
		io_write8(object + 0x32u, 2u);
	}
	clamp_object_y_position(object);
}

/* Spawns enemy type 47 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_47(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_47(object);
	}
	unreachable();
}

/* Spawns enemy type 47 with a leftward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_47(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Fu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_87_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x200u);
	io_write16(object + 0x7Cu, 0x500u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns enemy type 48 when the value is 0, or updates the shared phase counter when the value is 4. */
uint32_t spawn_or_update_type_48(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_enemy_type_48(object);
	}
	unreachable();
}

/* Spawns enemy type 48 with a rightward movement vector and sets its phase counter to 2. */
uint32_t spawn_enemy_type_48(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x30u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_88_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0x600u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-89 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_89(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_89(object);
	}
	unreachable();
}

/* Spawns a type-minus-89 object by loading its parts from a table, setting its position and scroll
   values, and incrementing the object count. */
uint32_t spawn_type_minus_89(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x31u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_89_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x300u);
	io_write16(object + 0x7Cu, 0x400u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-90 object when the value is 0, or updates the shared phase counter when the value
   is 4. */
uint32_t spawn_or_update_type_minus_90(uint32_t result, uint16_t switch_value, uint32_t object)
{
	switch ((uint32_t)(int16_t)switch_value)
	{
	case 4:
		update_enemy_type_46_phase(object);
		return result;
	case 0:
		return spawn_type_minus_90(object);
	}
	unreachable();
}

/* Spawns a type-minus-90 object by loading its parts from a table, setting its position and scroll
   values, and incrementing the object count. */
uint32_t spawn_type_minus_90(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x32u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0xFu, 0x20u);
	data_pointer = type_minus_90_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0xFD00u);
	io_write16(object + 0x7Cu, 0x500u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x32u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Dispatches a scenery object step by type, spawning part records, loading the layer background, or
   counting down the object's timer. */
void scenery_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_layer_background(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Dispatches a stage object step by type, spawning part records, loading stage map blocks, or counting
   down the object's timer. */
void stage_step_handler(uint16_t step, uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_result, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		*p_result = spawn_scenery_part_object(object);
		break;
	case 4:
		load_stage_map_blocks(object, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, p_source_data);
		break;
	case 8:
		clear_enemy_slot_on_expiry(object);
		break;
	}
}

/* Spawns an object from a part record table, setting its scroll position, size, and animation state,
   then increments the object count. */
uint32_t spawn_scenery_part_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	io_write8(object + 0x13u, 0x2Du);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	data_pointer = part_records_0256be_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write16(object + 0x78u, 0x80u);
	io_write16(object + 0x7Cu, 0xFF40u);
	io_write8(object + 0x74u, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads four map blocks at fixed offsets from the object's scroll position to build a multi-layer
   background, then advances the stage counter and resets the timer. */
void load_layer_background(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_025746_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02574e_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025762_ADDRESS;
	tile_offset = 0x60u;
	tile_index = (uint16_t)(0x50u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025768_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x74u, 0x20u);
}

/* When the countdown reaches one, loads five map blocks from their tables at offsets from the scroll
   position, clears a flag, steps the object, and resets the countdown. */
void load_stage_map_blocks(uint32_t object, uint32_t *p_column_count, uint32_t *p_row_count, uint32_t *p_copy_flags, uint32_t *p_table_index, uint32_t *p_tile_offset, uint32_t *p_source_data_pointer)
{
	uint8_t tile_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, source_pointer = 0, tile_index = 0, tile_offset_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	source_pointer = data_025804_ADDRESS;
	tile_offset = 0xA0u;
	tile_index = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_02580c_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0xFFF0u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025814_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x10u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025822_ADDRESS;
	tile_offset = 0x80u;
	tile_index = (uint16_t)(0x50u + io_read16(object + 0x50u));
	load_map_block_no_base(tile_offset, source_pointer, &ignored, &ignored_2, &ignored_3, &ignored_4, &tile_index, &ignored_5);
	source_pointer = data_025826_ADDRESS;
	tile_offset_3 = 0x20u;
	*p_tile_offset = (uint16_t)(0xFFD0u + io_read16(object + 0x50u));
	load_map_block_with_source(source_pointer, &ignored_6, p_column_count, p_row_count, p_copy_flags, p_table_index, p_tile_offset, &tile_offset_3, p_source_data_pointer);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x74u, 0x20u);
}

/* Decrements the object's timer byte at offset 0x74 and clears its enemy slot table when the timer
   reaches zero. */
void clear_enemy_slot_on_expiry(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		clear_enemy_slot_table(object);
}

/* Dispatches a part scenery object step, loading part records or clearing hidden enemies, then checks
   the object against the group bounds. */
uint32_t part_scenery_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		result = load_part_records(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches a type-minus-97 scenery object step, loading its parts or clearing hidden enemies, then
   checks the object against the group bounds. */
uint32_t type_minus_97_step_handler(uint32_t result, uint16_t step, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)step)
	{
	case 0:
		result = spawn_type_minus_97_parts(object);
		break;
	case 4:
		clear_enemy_position_if_hidden(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the part records table into the object and marks the scenery wave complete. */
uint32_t load_part_records(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0258d2_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	spawn_scenery_wave_complete(object);
	return d4;
}

/* Loads object data from the type-minus-97 parts table, sets a flag from the global value, and marks the
   scenery wave complete. */
uint32_t spawn_type_minus_97_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_97_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x61u, io_read8(object + 0x61u) | unk_1061AA);
	spawn_scenery_wave_complete(object);
	return d4;
}

/* Sets the entity's state byte to twelve, increments its wave counter, plays sound three, and resets the
   wave timer if it has expired. */
void spawn_scenery_wave_complete(uint32_t entity)
{
	uint8_t sound_byte = 0;

	io_write32(entity + 0x4Cu, 0x309CCu);
	io_write8(entity + 6u, 0x40u);
	io_write8(entity + 0x86u, 0x40u);
	unk_105801 = 0x20u;
	io_write8(entity + 0x31u, io_read8(entity + 0x31u) + 1u);
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

/* Clears the enemy's position, speed, and related fields when its hidden flag is set, effectively
   removing it from play. */
void clear_enemy_position_if_hidden(uint32_t enemy)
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

/* Dispatches the scenery object's state to spawn_scenery_state_one or to an empty handler, returning the
   result. */
uint32_t scenery_state_handler_one(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02591a, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_one_ADDRESS:
		return spawn_scenery_state_one(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Looks up the state handler for the scenery object and spawns the type-minus-26 variant, then checks
   whether it has left the screen bounds. */
uint32_t handle_scenery_spawn_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025932, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_type_minus_26_part2_ADDRESS:
		result = spawn_type_minus_26_part2(object);
		break;
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		break;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		break;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		break;
	}
	bounds = box_025944_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Dispatches the scenery object's state to spawn_scenery_state_three or to an empty handler, returning
   the result. */
uint32_t scenery_state_handler_three(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025966, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_scenery_state_three_ADDRESS:
		return spawn_scenery_state_three(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return return_value;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return return_value;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return return_value;
	}
	unreachable();
}

/* Dispatches the scenery object to its state handler, spawning the type-minus-26 variant for the first
   state and returning the result. */
uint32_t dispatch_scenery_state(uint32_t result, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025982, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_animated_type_minus_26_ADDRESS:
		return spawn_animated_type_minus_26(object);
	case placeholder_empty_a_ADDRESS:
		placeholder_empty_a();
		return result;
	case placeholder_empty_b_ADDRESS:
		placeholder_empty_b();
		return result;
	case placeholder_empty_c_ADDRESS:
		placeholder_empty_c();
		return result;
	}
	unreachable();
}

/* Sets the scenery object's state field to one and spawns it as a type-minus-26 object. */
uint32_t spawn_scenery_state_one(uint32_t object)
{
	io_write8(object + 0x42u, 1u);
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object variant by loading its parts from a table, setting its animation and
   scroll values, and incrementing the object count. */
uint32_t spawn_type_minus_26_part2(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x42u, 2u);
	io_write8(object + 0x43u, 0x4Du);
	io_write8(object + 0x13u, 1u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_2_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Sets the scenery object's state field to three and spawns it as a type-minus-26 object. */
uint32_t spawn_scenery_state_three(uint32_t object)
{
	io_write8(object + 0x42u, 3u);
	return spawn_static_type_minus_26(object);
}

/* Spawns a type-minus-26 object by loading its parts from a table, setting its animation and scroll
   values, and incrementing the object count. */
uint32_t spawn_static_type_minus_26(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0x4Du);
	io_write8(object + 0x13u, 1u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Spawns a type-minus-26 enemy by loading its data from the parts table, sets its animation, and
   advances the object's state. */
uint32_t spawn_animated_type_minus_26(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0x4Cu);
	io_write8(object + 0x13u, 2u);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_26_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	return d4;
}

/* Empty function that does nothing. */
void placeholder_empty_a(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_b(void)
{
}

/* Empty function that does nothing. */
void placeholder_empty_c(void)
{
}

/* Copies the byte at offset 0x43 of the source object to offset 0x6C of the destination object. */
void stream_handler_025a44(uint32_t source_object, uint32_t destination_object)
{
	io_write8(destination_object + 0x6Cu, io_read8(source_object + 0x43u));
}

/* Plays sound twenty with the given data, then clears the object's spawn byte at offset 0x6C through
   stream_handler_025a5a. */
void stream_handler_025a4c(uint32_t object, uint32_t *p_data, uint32_t *p_sound_number)
{
	uint32_t sound_number = *p_sound_number;
	uint8_t sound_byte = 0;
	uint32_t a6 = 0;

	sound_byte = 0x14u;
	*p_data = sound_number;
	queue_or_play_sound(sound_byte, sound_number);
	a6 = *p_data;
	stream_handler_025a5a(object);
	*p_sound_number = a6;
}

/* Clears the byte at offset 0x6C of the destination object to zero. */
void stream_handler_025a5a(uint32_t destination_object)
{
	io_write8(destination_object + 0x6Cu, 0u);
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_b28_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_b28(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a scenery variant's state to the matching handler, such as spawning, checking train-car
   ground, or incrementing its timer. */
void run_scenery_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_scenery_variant_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Dispatches a type-minus-94 object's state to the matching handler, such as spawning, checking
   train-car ground, or incrementing its timer. */
void run_type_minus_94_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_result, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		*p_result = spawn_type_minus_94(object);
		break;
	case 4:
		check_train_car_ground(tile_number, object, p_result, p_tile_line, p_y_distance, p_target_slot);
		break;
	case 8:
		advance_b28_timer(object);
		break;
	case 12:
		clear_object_group_state();
		break;
	}
}

/* Spawns a type-minus-26 scenery variant using the part records table. */
uint32_t spawn_scenery_variant_b28(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = part_records_025b28_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Spawns a type-minus-26 scenery variant using the parts table for type minus 94. */
uint32_t spawn_scenery_variant_94(uint32_t object)
{
	uint32_t parts_table = 0;

	parts_table = type_minus_94_parts_ADDRESS;
	return spawn_type_minus_26_variant(object, parts_table);
}

/* Spawns a type-minus-26 enemy variant using the given parts table, sets its velocity and scroll offset,
   and advances the object's state. */
uint32_t spawn_type_minus_26_variant(uint32_t object, uint32_t parts_table)
{
	uint32_t d4 = 0, ignored = 0;

	load_object_data_from_table(object, &d4, &ignored, &parts_table);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x78u, 0xFF80u);
	io_write16(object + 0x7Cu, 0x300u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Spawns a type-minus-94 enemy by loading its data from the parts table, sets its velocity and scroll
   offset, and advances the object's state. */
uint32_t spawn_type_minus_94(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = type_minus_94_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x3AB8Au);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0x380u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clamps the object's y position, checks for ground or sprite collision, and when the edge condition is
   met resets the object's speed and flags and plays a sound. */
void check_train_car_ground(uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(object + 0x7Cu) == 0u)
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	clamp_object_y_position(object);
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry)
	{
		if ((io_read8(object + 3u) & 0x20u) == 0u)
		{
			t1 = r76 & 0x800u;
			r76 = t1;
			if (t1 == 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
				io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
				io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
		else
		{
			t2 = r76 & 0x800u;
			r76 = t2;
			if (t2 != 0u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
				io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
				io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
				sound_byte = 0x15u;
				queue_or_play_sound(sound_byte, 0u);
			}
		}
	}
}

/* Increments the byte at offset 0x31 of the object when bit 2 of the byte at offset 0x16 is set. */
void advance_b28_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Empty function; does nothing when called. */
void clear_object_group_state(void)
{
}

/* Dispatches the scenery object's state through the type 1 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_1_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bc6, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_1_ADDRESS:
		setup_scenery_type_1(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the scenery object's state through the type 2 handler table, setting up the scenery or
   clearing its slot when it scrolls off screen. */
void dispatch_scenery_type_2_state(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bde, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_2_ADDRESS:
		setup_scenery_type_2(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 3 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_3_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025bf6, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_3_ADDRESS:
		setup_scenery_type_3(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 4 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_4_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c0e, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_4_ADDRESS:
		setup_scenery_type_4(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}

/* Dispatches the object's state to set up scenery type 5 or to clear the slot table when the object is
   offscreen. */
void run_scenery_type_5_states(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c26, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case setup_scenery_type_5_ADDRESS:
		setup_scenery_type_5(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case clear_slot_table_if_offscreen_ADDRESS:
		clear_slot_table_if_offscreen(object);
		break;
	}
}
