/**
 *    Name:        game_12.c
 *    Description: the game's functions, part 12 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Runs the type 45 parts handler for the object's state: loads parts, decays its timer, or clamps its
   vertical speed. */
uint32_t type_45_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_45_parts(object);
	case 4:
		handle_object_timer_decay(object);
		return count;
	case 8:
		clamp_object_vertical_speed(object);
		return count;
	}
	unreachable();
}

/* Sets the object's state to 7, loads sprite and position data from the type 45 parts table, increments
   the parts counter, and sets initial horizontal and vertical speeds. */
uint32_t load_type_45_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0xFu, 0x30u);
	data_pointer = type_45_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0xFF00u);
	io_write16(object + 0x7Cu, 0xE0u);
	return d4;
}

/* Decrements a timer byte at offset 0x0F when a flag is set, and triggers a state transition by
   resetting position and velocity values when the timer expires. */
void handle_object_timer_decay(uint32_t object)
{
	if ((unk_104176 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		io_write8(object + 0xFu, io_read8(object + 0xFu) - 1u);
		if (io_read8(object + 0xFu) <= 0x20u)
		{
			io_write16(object + 0x7Au, 0xFFF8u);
			io_write16(object + 0x7Cu, 0x20u);
			io_write8(object + 6u, 8u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		}
	}
}

/* Clamps the object's vertical speed at offset 0x78 to a minimum threshold and resets its velocity at
   offset 0x7A when the limit is reached. */
void clamp_object_vertical_speed(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x78u) < -0x200)
	{
		io_write16(object + 0x78u, 0xFE00u);
		io_write16(object + 0x7Au, 0u);
	}
}

/* Runs the type 46 parts handler for the object's state: loads parts, checks the enemy's facing flip, or
   clamps its position bounds. */
uint32_t type_46_physics_update(uint32_t count, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_46_parts(object);
	case 4:
		check_enemy_facing_flip(object);
		return count;
	case 8:
		clamp_physics_vertical_bounds(object);
		return count;
	}
	unreachable();
}

/* Sets the object's state to 8, loads sprite and position data from the type 46 parts table, increments
   the parts counter, and sets the initial vertical speed. */
uint32_t load_type_46_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 8u);
	data_pointer = type_46_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	return d4;
}

/* Checks the enemy's facing and position; resets the facing and walk state when the enemy goes too far
   off screen or needs to turn around. */
void check_enemy_facing_flip(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x54u) < 0x10)
	{
		io_write8(enemy + 2u, io_read8(enemy + 2u) | 0x20u);
		clear_object_walk_flags(enemy);
		io_write16(enemy + 0x54u, 0x10u);
		io_write16(enemy + 0x7Cu, 0x300u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	}
}

/* Clamps the object's vertical position at offset 0x7C and resets its velocity when below a limit, and
   zeroes a value at offset 0x02 when the value at offset 0x54 becomes negative. */
void clamp_physics_vertical_bounds(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x54u) < 0)
		io_write16(object + 2u, 0u);
}

/* Configures a group spawn part by type, either loading its initial data from a table or aiming it at a
   target. */
void configure_group_spawn_part(uint16_t part_type, uint32_t part, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;

	switch ((uint32_t)(int16_t)part_type)
	{
	case 0:
		init_group_spawn_parts(part, p_count, &speed, p_direction);
		break;
	case 4:
		aim_group_part_at_target(part, &speed, p_direction);
		break;
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Loads the group spawn parts data from a ROM table, sets the object's sprite state, and computes its
   initial direction and speed. */
void init_group_spawn_parts(uint32_t object, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t data_pointer = 0, ignored = 0, speed = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 9u);
	data_pointer = type_47_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write16(object + 0x76u, 0x280u);
	set_sprite_direction_from_speed(object, &speed, p_direction);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Looks up the target object's sprite table, compares X and Y distances against thresholds, and aims the
   group part toward the target using the direction vector. */
void aim_group_part_at_target(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t zero = 0;
	uint8_t direction_2 = 0;
	uint16_t d4 = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (zero == 0u)
	{
		t1 = io_read16(object + 0x3Cu);
		t2 = mem_read16(lookup_result + 0x3Cu);
		d4 = (uint16_t)(t2 - t1);
		r76 = d4;
		if (t2 < t1)
		{
			d4 = (uint16_t)(0u - d4);
			r76 = d4;
		}
		if (io_read16(object + 0x64u) < d4)
		{
			aim_turret_at_object(object, a4, lookup_result);
			io_write8(object + 0x26u, io_read8(object + 0x27u));
			direction_2 = io_read8(a4 + 0x26u);
			speed = io_read16(a4 + 0x76u);
			r79 = speed;
			*p_direction = set_sprite_direction_vector(direction_2, speed, a4);
		}
		else
		{
			t3 = io_read16(object + 0x3Eu);
			t4 = mem_read16(lookup_result + 0x3Eu);
			speed = (uint16_t)(t4 - t3);
			r79 = speed;
			if (t4 < t3)
			{
				speed = (uint16_t)(0u - speed);
				r79 = speed;
			}
			if (io_read16(object + 0x66u) < speed)
			{
				aim_turret_at_object(object, a4, lookup_result);
				io_write8(object + 0x26u, io_read8(object + 0x27u));
				direction_2 = io_read8(a4 + 0x26u);
				speed = io_read16(a4 + 0x76u);
				r79 = speed;
				*p_direction = set_sprite_direction_vector(direction_2, speed, a4);
			}
			else
			{
				mem_write8(lookup_result + 0xD4u, 1u);
				io_write16(object + 2u, 0u);
			}
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Dispatches the spawn handler for the object's state, loading enemy data or doing nothing. */
uint32_t spawn_handler_dispatch(uint32_t count, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f2c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_object_data_ADDRESS:
		return load_object_data(object);
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return count;
	}
	unreachable();
}

/* Loads enemy data from a ROM table into the object array and increments the spawn counter, returning
   the number of enemies loaded. */
uint32_t load_object_data(uint32_t enemy)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x35284u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	data_pointer = part_records_022f56_ADDRESS;
	load_object_data_from_table(enemy, &d4, &ignored, &data_pointer);
	return d4;
}

/* Empty function that performs no operations. */
void skip_group_action_step(void)
{
}

/* Dispatches a group part's action through a jump table indexed by a signed byte, calling either an
   empty handler or setting the spawn parts state. */
uint32_t dispatch_group_part_action(uint32_t unused_value, uint16_t action_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f82, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return unused_value;
	case set_spawn_parts_state_ADDRESS:
		return set_spawn_parts_state(object);
	}
	unreachable();
}

/* Sets three state bytes of the object to nine and loads its enemy data. */
uint32_t set_spawn_parts_state(uint32_t object)
{
	io_write8(object + 0x6Cu, 9u);
	io_write8(object + 0xECu, 9u);
	io_write8(object + 0x16Cu, 9u);
	return load_object_data(object);
}

/* Dispatches the boss to its state handler (entry, spawn, or stub) based on the current state index. */
uint32_t dispatch_boss_state(uint32_t return_value, uint16_t state, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022fb2, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_paco_loco_boss_ADDRESS:
		return init_paco_loco_boss(boss);
	case tick_paco_loco_entry_ADDRESS:
		tick_paco_loco_entry(boss);
		return return_value;
	case clear_enemy_spawned_ADDRESS:
		clear_enemy_spawned(boss);
		return return_value;
	case skip_boss_state_step_ADDRESS:
		skip_boss_state_step();
		return return_value;
	}
	unreachable();
}

/* Loads Paco Loco's parts data, sets the boss's initial direction, increments its part counter, and
   starts its appearance sequence. */
uint32_t init_paco_loco_boss(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(boss + 0x4Cu, 0x36948u);
	a6 = paco_loco_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Ticks Paco Loco's boss entry timer, playing the stored sound when the countdown finishes. */
void tick_paco_loco_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x91u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Decrements the spawn counter, sets the enemy's state to active, and resets its position, velocity, and
   animation fields. */
void clear_enemy_spawned(uint32_t enemy)
{
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(enemy + 0x2Au, 2u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	skip_boss_state_step();
}

/* Empty function that performs no operations. */
void skip_boss_state_step(void)
{
}

/* Dispatches the enemy's combat action by its state byte to the shoot sequence, enemy action dispatch,
   or group part state machine handler. */
void dispatch_enemy_combat_action(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_sprite_flags)
{
	switch (io_read8(enemy + 0x2Au))
	{
	case 0:
		*p_speed = enemy_shoot_sequence(*p_speed, enemy);
		return;
	case 1:
		*p_target_slot = dispatch_enemy_action(*p_target_slot, enemy);
		return;
	case 2:
		run_group_part_state_machine(tile_number, enemy, p_collision_tile, p_speed, p_target_slot, p_sprite_flags);
		return;
	}
}

/* Runs the enemy's shooting state machine: starts a fade-in, updates the bullet timer, shot delay, and
   finishes the fade-in and transition. */
uint32_t enemy_shoot_sequence(uint32_t count, uint32_t enemy)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		start_object_fade_in(enemy);
		return count;
	case 1:
		update_enemy_bullet_timer(enemy);
		return count;
	case 2:
		return update_enemy_shot_delay(count, enemy);
	case 3:
		finish_object_fade_in(enemy);
		return count;
	case 4:
		check_fade_in_done(enemy);
		return count;
	case 5:
		finish_object_transition(enemy);
		return count;
	}
	unreachable();
}

/* Starts the object's fade-in by setting the fade counter, bumping the frame index, and putting the
   object into state 2. */
void start_object_fade_in(uint32_t object)
{
	io_write8(object + 0x72u, 0x80u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 6u, 2u);
}

/* Decrements a countdown timer; when it reaches zero, increments the shot counter, clears bullet active
   flags, and resets the timer. */
void update_enemy_bullet_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		clear_group_bullet_active(enemy);
		io_write8(enemy + 0x72u, 0x6Du);
	}
}

/* Decrements a countdown timer; when it reaches zero, increments the shot counter, resets the timer, and
   sets the sprite write position. */
uint32_t update_enemy_shot_delay(uint32_t sprite_position, uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x72u, 0x70u);
		io_write8(enemy + 0x13u, 1u);
		io_write8(enemy + 0x16u, 0u);
		sprite_position = set_sprite_write_position_max();
	}
	return sprite_position;
}

/* Counts down the fade-in timer and, when it expires, bumps the frame index, sets the object's animation
   speed bytes to a fixed value, and resets its state. */
void finish_object_fade_in(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x26u, 0xA0u);
		io_write8(object + 0xA6u, 0xA0u);
		io_write8(object + 0x126u, 0xA0u);
		io_write8(object + 0x1A6u, 0xA0u);
		io_write8(object + 0x226u, 0xA0u);
		io_write8(object + 0x2A6u, 0xA0u);
		io_write8(object + 0x326u, 0xA0u);
		io_write8(object + 0x3A6u, 0xA0u);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
	}
}

/* When the object's fade-in counter reaches zero and a condition flag is set, bumps the frame index,
   resets the fade counter, and clears a global flag. */
void check_fade_in_done(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x72u, 1u);
		unk_104318 = 0u;
	}
}

/* Counts down a timer and, when it expires, sets the object's state to 1, resets the frame index, and
   sets a speed or direction byte. */
void finish_object_transition(uint32_t object)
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

/* Dispatches the enemy's action by its state byte, forcing a dismount state when the enemy is riding. */
uint32_t dispatch_enemy_action(uint32_t seed, uint32_t enemy)
{
	if ((io_read8(enemy + 0x60u) & 2u) != 0u)
	{
		io_write8(enemy + 0x13u, 4u);
		io_write8(enemy + 0x16u, 0u);
	}
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		begin_object_fade_out(enemy);
		return seed;
	case 1:
		return load_enemy_sprite_frame(seed, enemy);
	case 2:
		handle_group_part_deactivate(enemy);
		return seed;
	case 3:
		reset_fade_out_frame(enemy);
		return seed;
	case 4:
		check_horse_dismount_state(enemy);
		return seed;
	}
	unreachable();
}

/* Writes a fixed 32-bit value to the object's position fields, clears a sub-state byte, and bumps the
   frame index to start the fade-out. */
void begin_object_fade_out(uint32_t object)
{
	io_write32(object + 0x48u, 0x158A8u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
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

/* Dispatches the group part's state for the fourth part type, spawning the part or advancing its hurt
   and countdown timers. */
void dispatch_group_part_four_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02358a, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_four_ADDRESS:
		spawn_group_part_four(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the fifth part type, spawning the part or advancing its hurt and
   countdown timers. */
void dispatch_group_part_five_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0235b6, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_five_ADDRESS:
		spawn_group_part_five(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part state, checks sprite collision, and when tile type ten is hit, offsets the
   object's sprite position. */
void update_group_part_sprite_collision(uint32_t tile_number, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0;

	dispatch_group_part_type_b_state(tile_number, object, p_collision_tile, p_y_distance, p_target_slot, &y_position, &ignored);
	r67 = 0xFFEFu;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_output_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 0xAu)
	{
		return;
	}
	io_write16(object + 0x50u, (uint16_t)(io_read16(*p_output_slot + 0x50u) + 0x18u) + ((uint32_t)(int16_t)io_read16(*p_output_slot + 0x40u) << 8));
	io_write16(object + 0x54u, (uint16_t)(io_read16(*p_output_slot + 0x54u) - 0x10u) + ((uint32_t)(int16_t)io_read16(*p_output_slot + 0x42u) << 8));
}

/* Dispatches the group part's state for the right-facing part type C, spawning the part or advancing its
   hurt and countdown timers. */
void dispatch_group_part_c_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023620, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_c_ADDRESS:
		spawn_group_part_type_c(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the left-facing part type D, spawning the part or advancing its
   hurt and countdown timers. */
void dispatch_group_part_d_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023656, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_d_ADDRESS:
		spawn_group_part_type_d(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the right-facing part type E, spawning the part or updating its
   hurt and countdown. */
void dispatch_group_part_e_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023682, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_ADDRESS:
		spawn_group_part_type_e(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type F handler table, spawning a left-facing part
   or updating its hurt and flash timers. */
void dispatch_group_part_type_f_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236ae, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_f_ADDRESS:
		spawn_group_part_type_f(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type E handler table, spawning a right-facing
   part or updating its hurt and flash timers. */
void dispatch_group_part_type_e_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236da, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_dir_ADDRESS:
		spawn_group_part_type_e_dir(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the directional handler table, spawning a
   direction-aware part or updating its hurt and flash timers. */
void dispatch_group_part_directional_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023706, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_directional_ADDRESS:
		spawn_group_part_directional(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type B handler table, spawning a left-facing part
   with sprite flags or advancing its hurt and countdown timers. */
void dispatch_group_part_type_b_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_return_value, uint32_t *p_target_slot)
{
	uint32_t return_value = *p_return_value;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023732, 0x10u + (uint32_t)(int16_t)return_value);
	switch (jump_target)
	{
	case spawn_group_part_type_b_ADDRESS:
		spawn_group_part_type_b(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &return_value, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		return_value = advance_hurt_or_clear_slot(return_value, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		return_value = decrement_countdown_or_clear_slot(return_value, object);
		break;
	}
	*p_return_value = return_value;
}

/* Sets the enemy's sprite type and tile, then spawns a group part from the shared part records table
   with collision. */
void spawn_group_part_four(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(enemy + 0x43u, 0xEu);
	io_write8(enemy + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Sets the enemy's sprite type and tile, then spawns a group part from the shared part records table
   with collision. */
void spawn_group_part_five(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(enemy + 0x43u, 0xFu);
	io_write8(enemy + 0x6Cu, 0x55u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the group part table with
   collision. */
void spawn_group_part_type_c(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xCu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the group part table with
   collision. */
void spawn_group_part_type_d(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xDu);
	io_write8(object + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the group part table with
   collision and sprite flags. */
void spawn_group_part_type_b(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xBu);
	io_write8(object + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the alternate group part
   table with collision. */
void spawn_group_part_type_e(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xEu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the alternate group part
   table with collision. */
void spawn_group_part_type_f(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xFu);
	io_write8(object + 0x6Cu, 0x53u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Loads a group part's data from its table, sets its sprite type, clears its counters, runs the map
   collision and animation update, and advances its animation frame. */
void spawn_group_part_with_collision(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t ignored = 0;

	io_write32(object + 0x4Cu, 0x37416u);
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	io_write8(object + 6u, 8u);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the alternate group part
   table with direction. */
void spawn_group_part_type_e_dir(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xEu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets the object's flags and loads its group part data from the direction table, then spawns the part
   with a directional update. */
void spawn_group_part_directional(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xFu);
	io_write8(object + 0x6Cu, 0x53u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads a group part's data from its table, sets its sprite type, runs the map collision and animation
   update with a fixed sprite flag, and advances its animation frame. */
void spawn_group_part_with_direction(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, sprite_flags = 0;

	io_write32(object + 0x4Cu, 0x3F67Cu);
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	io_write8(object + 6u, 8u);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation and
   delay countdown, merging the ground-contact result into the y position. */
void update_group_part_hurt(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = 0u;
	r67 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	advance_hurt_with_delay_check(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the hurt animation and counts down a delay counter; when it reaches one, sets a high flag
   bit, reloads the delay and steps the animation counter. */
void advance_hurt_with_delay_check(uint32_t object)
{
	uint16_t t1 = 0;

	advance_hurt_animation(object);
	if (io_read16(object + 0x32u) != 0u)
	{
		t1 = io_read16(object + 0x32u);
		io_write16(object + 0x32u, t1 - 1u);
		if (t1 != 1u)
		{
			empty_stub_three();
			return;
		}
	}
	io_write8(object + 3u, io_read8(object + 3u) | 0x80u);
	io_write16(object + 0x32u, 0x3Cu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	empty_stub_two();
}

/* Empty function that does nothing. */
void empty_stub_two(void)
{
}

/* Resets the object's word fields at offsets 0x7E and 0x7C to zero. */
void zero_object_word_fields(uint32_t object)
{
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	empty_stub_three();
}

/* Empty function that does nothing. */
void empty_stub_three(void)
{
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation or
   clears its slot when the delay expires, merging the ground result into the y position. */
void update_group_part_hurt_or_clear(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = 0u;
	r67 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	advance_hurt_or_clear_slot(0u, object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the hurt animation and decrements a delay counter; when the delay reaches zero or one, clears
   the enemy slot table. */
uint32_t advance_hurt_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint16_t t1 = 0;

	advance_hurt_animation(object);
	if (io_read16(object + 0x32u) == 0u)
		return clear_enemy_slot_table(object);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
	{
		empty_stub_three();
		return return_value;
	}
	return clear_enemy_slot_table(object);
}

/* Counts down a hurt delay and, when it reaches zero, advances the object's animation frame and sets its
   animation state. */
void advance_hurt_animation(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x72u) != 0u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x2Au, io_read8(object + 0x2Au) + 1u);
			io_write8(object + 0x72u, 2u);
			r49 = scale_steps_0238d2_ADDRESS;
			io_write8(object + 0xFu, scale_steps_0238d2[io_read8(object + 0x2Au) & 0xFu]);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		}
		return;
	}
	io_write8(object + 0x2Au, io_read8(object + 0x2Au) + 1u);
	io_write8(object + 0x72u, 2u);
	r49 = scale_steps_0238d2_ADDRESS;
	io_write8(object + 0xFu, scale_steps_0238d2[io_read8(object + 0x2Au) & 0xFu]);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
}

/* Checks the ground below the object, and when the contact is lost it sets a downward velocity and
   starts the fall counter, while contact clears both. */
void check_ground_contact(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	if (io_read8(object + 0x75u) != 0u)
	{
		clamp_object_y_position(object);
		d6 = 0u;
		r82 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x75u, 0u);
		}
	}
	else
	{
		d6 = 0u;
		r82 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			io_write16(object + 0x7Eu, 0xFFC0u);
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the object's animation frame and counts down a flash timer, decrementing a secondary counter
   when it expires. */
void tick_damage_flash(uint32_t object)
{
	uint8_t t1 = 0;

	io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x74u, 0x10u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements a countdown byte at offset 0x74 and, when it reaches one, clears the enemy slot table. */
uint32_t decrement_countdown_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		return clear_enemy_slot_table(object);
	return return_value;
}

/* Checks whether the enemy is ready to spawn; when its animation flag is eleven it resets the enemy
   state, otherwise it sets the spawn-ready flag and advances the animation frame. */
uint32_t enemy_spawn_check(uint32_t count, uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) >= 0 && (io_read8(enemy + 0x60u) & 1u) == 0u)
		return count;
	if ((io_read8(enemy + 0x6Fu) & 0xFu) == 0xBu)
	{
		io_write32(enemy + 0x4Cu, 0x37416u);
		io_write8(enemy + 0x13u, 0x1Au);
		io_write8(enemy + 0x2Bu, 0u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 2u);
		return init_enemy_object_state(count, enemy);
	}
	io_write8(enemy + 0x31u, 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	return count;
}

/* Steps the enemy's horse state, advancing its animation timer and resetting the frame and movement
   counters when the animation changes. */
void update_enemy_horse_state(uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) >= 0 && (io_read8(enemy + 0x60u) & 1u) == 0u)
		return;
	if ((io_read8(enemy + 0x6Fu) & 0xFu) != 0xBu)
	{
		io_write8(enemy + 0x31u, 1u);
		io_write8(enemy + 0x60u, 0u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
		return;
	}
	io_write8(enemy + 0x13u, 0x1Du);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 2u);
	io_write8(enemy + 0x31u, 0xFDu);
	io_write8(enemy + 0x8Fu, 8u);
	io_write8(enemy + 0x74u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0xECu, 0x3Fu);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x83u, io_read8(enemy + 0x83u) & 0x7Fu);
}

/* Unused: Clears the enemy slot table when the enemy's state byte is negative. */
void unreached_0239f6(uint32_t enemy)
{
	if ((int8_t)mem_read8(enemy + 0x31u) >= 0)
		return;
	clear_enemy_slot_table(enemy);
}

/* Clears a table of enemy slots to zero, storing the end pointer in a global register and returning the
   remaining count. */
uint32_t clear_enemy_slot_table(uint32_t table_base)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = table_base;
	count = io_read8(table_base + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write16(a1 + 0x60u, 0u);
		io_write16(a1 + 6u, 0u);
		io_write16(a1 + 0x22u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	r49 = a1;
	return count;
}

/* Sets the enemy's state byte to 0x1C, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1c(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x1Cu);
	return increment_enemy_counter_and_init(count, enemy);
}

/* Sets the enemy's state byte to 0x1B, then increments the enemy counter and initializes the enemy. */
uint32_t spawn_enemy_type_0x1b(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x1Bu);
	return increment_enemy_counter_and_init(count, enemy);
}

/* Increments the enemy's counter at offset 0x71 and resets the enemy's state through
   init_enemy_object_state. */
uint32_t increment_enemy_counter_and_init(uint32_t count, uint32_t enemy)
{
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	return init_enemy_object_state(count, enemy);
}
