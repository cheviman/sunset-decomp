/**
 *    Name:        game_23.c
 *    Description: the game's functions, part 23 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the object's type byte to 9 and clears its animation and movement fields. */
void unreached_049626(uint32_t object)
{
	mem_write8(object + 0x2Au, 9u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk_wrapper(uint32_t enemy)
{
	enemy_flip_facing_walk(enemy);
}

/* Aims the horse at a target sprite from its window position and merges the distance and target Y into
   the output pointers. */
void horse_aim_at_sprite(uint8_t aim_angle, uint32_t horse, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window_merge(aim_angle, horse, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Unused: Picks a spawn type for the enemy from the seed and spawn flags, aiming at a sprite or setting
   the enemy's type byte. */
void unreached_04963e(uint8_t aim_angle, uint32_t found_flags, uint16_t spawn_flags, uint32_t seed, uint32_t enemy)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	seed = (seed & ~0xFFu) | mem_read8(enemy + 0x51u);
	seed = seed & ~0xE0u;
	if ((uint8_t)seed < 0x1Eu)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	seed = generate_random_seed(seed);
	if ((uint8_t)seed >= 0x40u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)seed >= 0x20u)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			unreached_049612(enemy);
			return;
		}
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_049626(enemy);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_merge(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Handles the horse's jump arc, checks map and sprite collisions each frame, resets the horse to state 7
   when no ground is found, or switches to a landing or idle/aim state based on the collision tile. */
void rider_jump_fall_collision(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_result, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, speed_x = 0, y_position_2 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, &ignored_2, &ignored);
	if (io_read8(horse + 0x73u) == 0u)
	{
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_offset;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_result;
		if (carry == 0u)
		{
			io_write8(horse + 0x2Au, 7u);
			io_write8(horse + 0x73u, 0u);
			io_write16(horse + 0x7Au, 0u);
			io_write16(horse + 0x78u, 0u);
			io_write16(horse + 0x7Eu, 0u);
			io_write16(horse + 0x7Cu, 0u);
			return;
		}
		io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
		io_write16(horse + 0x54u, io_read16(horse + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(horse + 0x13u, 3u);
		io_write8(horse + 0x16u, 0u);
		*p_collision_result = (*p_collision_result & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(horse + 0x26u) < 0)
			*p_collision_result = (*p_collision_result & ~0xFFu) | (uint8_t)(0u - *p_collision_result);
		a4 = horse;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_offset = set_sprite_direction_vector((uint8_t)*p_collision_result, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_offset;
	y_position_3 = (uint16_t)((*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_result == 3u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		speed_x = (uint16_t)(r70 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_offset;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_result;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_offset;
		y_position_3 = d1;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_result;
		if (carry == 0u)
		{
			io_write8(horse + 0x2Au, 7u);
			io_write8(horse + 0x73u, 0u);
			io_write16(horse + 0x7Au, 0u);
			io_write16(horse + 0x78u, 0u);
			io_write16(horse + 0x7Eu, 0u);
			io_write16(horse + 0x7Cu, 0u);
			return;
		}
		io_write16(horse + 0x54u, io_read16(horse + 0x54u) - 8u);
	}
	io_write16(horse + 0x54u, io_read16(horse + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		flip_object_direction_wrapper(horse);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_if_facing_right((uint8_t)y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	case 2:
		aim_or_reset_if_facing_left((uint8_t)y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces right, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_right(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)io_read8(enemy + 0x26u) >= 0)
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		io_write8(enemy + 0x2Au, 4u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_call(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_left(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		io_write8(enemy + 0x2Au, 4u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Moves the horse through its jump arc, checks sprite and map collisions at each step, calls
   check_horse_landing when it lands, and falls through to the enemy state handler. */
void horse_jump_collision_check(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, speed_x = 0, y_position_2 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, &ignored_2, &ignored);
	if (io_read8(horse + 0x73u) == 0u)
	{
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_new_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			io_write8(horse + 0x2Au, 7u);
			io_write8(horse + 0x73u, 0u);
			io_write16(horse + 0x7Au, 0u);
			io_write16(horse + 0x78u, 0u);
			io_write16(horse + 0x7Eu, 0u);
			io_write16(horse + 0x7Cu, 0u);
			return;
		}
		io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
		io_write16(horse + 0x54u, io_read16(horse + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(horse + 0x13u, 4u);
		io_write8(horse + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(horse + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = horse;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_collision_distance;
		*p_new_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, a4);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_new_y_position;
	y_position_3 = (uint16_t)((*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		speed_x = (uint16_t)(r70 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_new_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_new_y_position;
		y_position_3 = d1;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			io_write8(horse + 0x2Au, 7u);
			io_write8(horse + 0x73u, 0u);
			io_write16(horse + 0x7Au, 0u);
			io_write16(horse + 0x78u, 0u);
			io_write16(horse + 0x7Eu, 0u);
			io_write16(horse + 0x7Cu, 0u);
			return;
		}
		io_write16(horse + 0x54u, io_read16(horse + 0x54u) - 8u);
	}
	io_write16(horse + 0x54u, io_read16(horse + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		speed_x = (uint16_t)(r70 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_state_three((uint8_t)y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		reset_state_three_or_aim((uint8_t)y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state to 3 and
   clears its timers. */
void aim_or_reset_state_three(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		io_write8(enemy + 0x2Au, 3u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Resets the enemy's state to 3 and clears its timers when facing left, otherwise aims at a sprite from
   a window. */
void reset_state_three_or_aim(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)io_read8(enemy + 0x26u) < 0)
	{
		io_write8(enemy + 0x2Au, 3u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_invoke(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Dispatches the shot's environment collision by its sub-state: ground hit, platform collision, or
   explosion hit on an enemy. */
void shot_environment_collision_check(uint16_t y_position, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, vertical_speed = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(shot, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(shot + 0x73u))
	{
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		check_shot_ground_hit(y_position, speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 1:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		vertical_speed = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_shot_platform_collision(y_position, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		check_explosion_hit_enemy(y_position, y_position_2, tile_number, shot, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Checks if the shot hits the ground and resets its velocity or bounces it upward using
   set_sprite_direction_vector. */
void check_shot_ground_hit(uint16_t direction, uint16_t speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	y_position = (y_position & ~0xFFFFu) | (uint16_t)direction;
	r82 = y_position;
	y_position_2 = speed;
	check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u)
	{
		io_write8(shot + 0x2Au, 7u);
		io_write8(shot + 0x73u, 0u);
		io_write16(shot + 0x7Au, 0u);
		io_write16(shot + 0x78u, 0u);
		io_write16(shot + 0x7Eu, 0u);
		io_write16(shot + 0x7Cu, 0u);
	}
	else
	{
		io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
		io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(shot + 0x13u, 5u);
		io_write8(shot + 0x16u, 0u);
		tile_result = (tile_result & ~0xFFu) | 8u;
		if ((int8_t)io_read8(shot + 0x26u) < 0)
			tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
		io_write16(shot + 0x7Au, 0u);
		io_write16(shot + 0x7Eu, 0xFFC0u);
		distance = (distance & ~0xFFFFu) | 0x640u;
		r79 = distance;
		object = shot;
		y_position = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance, object);
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = y_position;
}

/* Checks if the shot collides with a platform or solid tile and adjusts its velocity or bounces it
   upward. */
void check_shot_platform_collision(uint16_t direction, uint16_t speed, uint16_t vertical_speed, uint32_t tile_number, uint32_t shot, uint32_t *p_tile_result, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance = *p_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(shot + 0x7Cu) < -0x700)
	{
		io_write16(shot + 0x7Cu, 0xF900u);
		io_write16(shot + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(shot + 0x7Cu) < 0)
	{
		d6 = vertical_speed;
		r82 = d6;
		y_position_2 = (uint16_t)tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &d6, &y_position_2, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile_result == 3u)
			io_write16(shot + 0x78u, 0u);
		y_position = (uint16_t)direction;
		r82 = y_position;
		y_position_2 = speed;
		r74 = tile_number;
		check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = tile_result;
		if (carry)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(shot + 0x7Au, 0u);
				io_write16(shot + 0x78u, 0u);
				io_write16(shot + 0x7Eu, 0u);
				io_write16(shot + 0x7Cu, 0u);
				io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
				io_write8(shot + 0x102u, io_read8(shot + 0x102u) | 0x40u);
			}
			else
			{
				stack = (distance & ~0xFFu) | (r79 & 0xFFu);
				y_position = (uint16_t)direction;
				r82 = y_position;
				y_position_2 = (uint16_t)(speed - 8u);
				r74 = tile_number;
				check_sprite_collision(tile_number, shot, 0u, &tile_result, &distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
				r76 = tile_result;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
					io_write16(shot + 0x54u, io_read16(shot + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(shot + 0x7Au, 0u);
					io_write16(shot + 0x78u, 0u);
					io_write16(shot + 0x7Eu, 0u);
					io_write16(shot + 0x7Cu, 0u);
					io_write8(shot + 0x73u, io_read8(shot + 0x73u) + 1u);
					io_write8(shot + 0x102u, io_read8(shot + 0x102u) | 0x40u);
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
				}
			}
		}
	}
	*p_tile_result = tile_result;
	*p_distance = distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision against the enemy, sets its type to ten or fifteen on a hit, or resets
   its animation fields on a miss. */
void check_explosion_hit_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_y_position = 0, y_position_2 = 0;

	result_y_position = (uint16_t)x_position;
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (result_y_position & 0xFFFFu);
}

/* Sets the object's type byte to 10 and clears its animation and movement fields. */
void set_enemy_type_ten(uint32_t object)
{
	io_write8(object + 0x2Au, 0xEu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's type byte to 15 and clears its animation and movement fields. */
void set_enemy_type_fifteen(uint32_t object)
{
	io_write8(object + 0x2Au, 0xFu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks for a light explosion's map collision then dispatches to the light hit, platform drift, or
   damage check based on the enemy's hit phase. */
void check_light_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_explosion_hit_enemy_light(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		check_shot_platform_drift(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		check_explosion_damage(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x640 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_light(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t result_y_position = *p_result_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	result_y_position = (result_y_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0x16u);
		io_write8(enemy + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		collision_distance = (collision_distance & ~0xFFFFu) | 0x640u;
		r79 = collision_distance;
		object = enemy;
		result_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_result_y_position = result_y_position;
}

/* Applies enemy drift then checks whether the shot collides with a platform or solid tile and adjusts
   its position accordingly. */
void check_shot_platform_drift(uint16_t direction, uint32_t tile_number, uint32_t shot, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t speed = 0, vertical_speed = 0;

	update_enemy_drift(shot);
	direction = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	speed = (uint16_t)(r67 & 0xFFFFu);
	vertical_speed = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	check_shot_platform_collision(direction, speed, vertical_speed, tile_number, shot, p_collision_tile, p_collision_distance, &y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Moves the enemy's position by a direction-dependent drift speed, unless a flag at offset 0x102 blocks
   it. */
void update_enemy_drift(uint32_t object)
{
	if ((io_read8(object + 0x102u) & 0x40u) != 0u)
		return;
	if ((io_read8(object + 3u) & 0x20u) == 0u)
	{
		io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104112);
		io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104110));
		return;
	}
	io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104116);
	io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104114));
}

/* Checks whether an explosion at the given position hits an enemy, updating the enemy's hit state or
   resetting its animation fields. */
void check_explosion_damage(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_explosion_hit_enemy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_result_y_position = (*p_result_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a heavy explosion's map collision then dispatches to the heavy hit, foot ground, or body
   hit check based on the enemy's hit phase. */
void check_heavy_explosion_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint16_t new_y = 0, old_x = 0, y = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_explosion_hit_enemy_heavy(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		new_y = (uint16_t)(r67 & 0xFFFFu);
		old_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_foot_ground(x_position, new_y, old_x, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y = (uint16_t)(r67 & 0xFFFFu);
		check_enemy_body_hit(x_position, y, tile_number, enemy, p_collision_tile, p_collision_distance, p_result_y_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision and on a hit launches the enemy upward at speed 0x480 in a direction
   derived from the collision tile, facing left or right. */
void check_explosion_hit_enemy_heavy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_result_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t result_y_position = *p_result_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position_2 = 0;

	result_y_position = (result_y_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = result_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &result_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 6u);
		io_write8(enemy + 0x16u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 0xCu;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		collision_distance = (collision_distance & ~0xFFFFu) | 0x480u;
		r79 = collision_distance;
		object = enemy;
		result_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_result_y_position = result_y_position;
}

/* Checks the enemy's foot position for ground, adjusts it when no floor is found, and returns the tile
   and distance. */
void check_enemy_foot_ground(uint16_t new_x, uint16_t new_y, uint16_t old_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t tile = *p_tile;
	uint32_t distance = *p_distance;
	uint32_t final_y = *p_final_y;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, y_position = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		d6 = old_x;
		r82 = d6;
		y_position = (uint16_t)tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &d6, &y_position, &ignored, &carry, &extend);
		if (carry && (uint8_t)tile == 3u)
			io_write16(enemy + 0x78u, 0u);
		final_y = (uint16_t)new_x;
		r82 = final_y;
		y_position = new_y;
		r74 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
		r76 = tile;
		if (carry)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(enemy + 0x7Au, 0u);
				io_write16(enemy + 0x78u, 0u);
				io_write16(enemy + 0x7Eu, 0u);
				io_write16(enemy + 0x7Cu, 0u);
				io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			}
			else
			{
				stack = (distance & ~0xFFu) | (r79 & 0xFFu);
				final_y = (uint16_t)new_x;
				r82 = final_y;
				y_position = (uint16_t)(new_y - 8u);
				r74 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, &tile, &distance, &final_y, &y_position, p_target_slot, &carry, &extend);
				r76 = tile;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(enemy + 0x7Au, 0u);
					io_write16(enemy + 0x78u, 0u);
					io_write16(enemy + 0x7Eu, 0u);
					io_write16(enemy + 0x7Cu, 0u);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				}
				else
				{
					distance = (distance & ~0xFFFFu) | stack;
					r79 = distance;
				}
			}
		}
	}
	*p_tile = tile;
	*p_distance = distance;
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Checks the enemy's body for a surface hit, resets its state when no hit is found, or changes its type
   based on the tile. */
void check_enemy_body_hit(uint16_t x, uint16_t y, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile, uint32_t *p_distance, uint32_t *p_final_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t final_y = 0, y_position = 0;

	final_y = (uint16_t)x;
	r82 = final_y;
	y_position = y;
	check_sprite_collision(tile_number, enemy, 0u, p_tile, p_distance, &final_y, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Checks for a map collision then dispatches to the forward, upward, or downward enemy hit check based
   on the enemy's hit phase, preserving the speed in the upper half. */
void check_enemy_directional_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t x_speed = *p_x_speed;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &x_speed, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_enemy_forward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &x_speed, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_enemy_upward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &x_speed, p_target_slot);
			break;
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_enemy_downward_hit(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &x_speed, p_target_slot);
			break;
		}
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Checks for a collision ahead of an enemy and transforms it into a different enemy type on a hit, or
   resets its motion and advances its hit counter on a miss. */
void check_enemy_forward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_speed = 0, y_position_2 = 0;

	x_speed = (uint16_t)x_position;
	r82 = x_speed;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_hit_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 7u);
		io_write8(enemy + 0x16u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Clamps the enemy's upward speed and checks for a collision above it, resetting its motion and
   advancing its hit counter when one is found. */
void check_enemy_upward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t x_speed = *p_x_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_speed = (uint16_t)x_position;
		r82 = x_speed;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_hit_tile;
		if (carry)
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		}
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Checks for a collision below an enemy and transforms it into a different enemy type on a hit, or
   resets its motion fields on a miss. */
void check_enemy_downward_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_speed = 0, y_position_2 = 0;

	x_speed = (uint16_t)x_position;
	r82 = x_speed;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_hit_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Tries enter_state_20 on the enemy, then dispatches a collision check or phase update based on the
   enemy's phase byte. */
void dispatch_enemy_collision_phase(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_enemy_sprite_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_enemy_explosion_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		rider_check_rider_collision(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		*p_updated_position = update_facing_sprite_frame(*p_updated_position, enemy);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_enemy_side_hit(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 5:
		launch_enemy_upward(enemy, p_collision_distance, p_updated_position);
		return;
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_rider_contact(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_rider_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the enemy's position and on a hit advances its phase and applies
   damage, or on a miss resets it to state 7. */
void check_enemy_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 8u);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 6u, 0x10u);
		io_write8(enemy + 0x86u, 0x10u);
		io_write8(enemy + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the enemy's position and on a hit applies damage and possibly
   launches it upward, or on a miss resets it to state 7. */
void check_enemy_explosion_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		*p_collision_tile &= ~0xFFu;
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | 0x480u;
		r79 = *p_collision_distance;
		object = enemy;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, object);
		return;
	}
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
	io_write8(enemy + 0x2Au, 7u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
}

/* Checks map and sprite collisions for a rider and, on a hit, increments the rider's hit counter and
   sets a leftward speed. */
void rider_check_rider_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write16(rider + 0x7Eu, 0xFFC0u);
		}
	}
	else
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x7Eu, 0xFFC0u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Counts down the sprite frame and increments the frame byte while the object's direction is negative,
   clearing the animation bit. */
uint32_t update_facing_sprite_frame(uint32_t count, uint32_t object)
{
	count = update_sprite_frame_counter(count, object);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	}
	return count;
}

/* Checks for a collision at a fixed offset to the side of an enemy and resets its motion and clears a
   flag byte when one is found. */
void check_enemy_side_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_speed = 0, y_position = 0;

	x_speed = (uint16_t)x_position;
	r82 = x_speed;
	y_position = 0x18u;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_hit_tile;
	if (carry)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Launches the enemy upward at speed 0x4C0 when the launch flag is set, resetting its position and
   velocity. */
void launch_enemy_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	direction = 0u;
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	speed = 0x4C0u;
	r79 = 0x4C0u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Checks sprite collision for a rider; on a hit it stops the rider's motion and increments the hit
   counter, or updates the frame counter when moving right. */
void rider_check_rider_contact(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if ((int16_t)io_read16(rider + 0x7Cu) < -0x700)
	{
		io_write16(rider + 0x7Cu, 0xF900u);
		io_write16(rider + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(rider + 0x7Cu) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		io_write8(rider + 6u, 8u);
		io_write8(rider + 0x86u, 8u);
		io_write8(rider + 0x106u, 8u);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x78u, 0u);
			io_write16(rider + 0x7Eu, 0u);
			io_write16(rider + 0x7Cu, 0u);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
			io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks sprite collision for a rider and, on a hit with the rider's state flag set, resets motion or
   changes the rider's state based on the collision tile type. */
void rider_check_rider_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(rider + 0x2Au, 7u);
		io_write8(rider + 0x73u, 0u);
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
	}
	else if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 3:
			flip_object_direction_wrapper(rider);
			break;
		case 1:
			face_right_walk_state(rider);
			break;
		case 2:
			face_left_walk_state(rider);
			break;
		case 4:
			enemy_set_walk_state(rider);
			break;
		case 5:
			enemy_state_noop_a();
			break;
		case 6:
			enemy_state_noop_b();
			break;
		case 0:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			enemy_set_idle_state(rider);
			break;
		case 8:
			enemy_set_special_state(rider);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the enemy's state flag then dispatches to the appropriate drift, collision, or animation
   handler based on its state byte. */
void dispatch_enemy_drift_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_rider_contact(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_rider_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_rider_dismount(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		drift_and_check_explosion(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		drift_and_check_rider(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		*p_updated_position = drift_and_animate_facing(*p_updated_position, enemy);
		return;
	case 4:
		enemy_drift_side_check(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 5:
		enemy_drift_and_launch(enemy, p_collision_distance, p_updated_position);
		return;
	}
}

/* Checks sprite collision for a rider and, on a hit, increments the hit counter, resets motion, and sets
   the rider's animation fields for a dismount or state change. */
void rider_check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(rider + 0x2Au, 7u);
		io_write8(rider + 0x73u, 0u);
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
	}
	else
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(rider + 0x13u, 0x17u);
		io_write8(rider + 0x16u, 0u);
		io_write8(rider + 6u, 0x10u);
		io_write8(rider + 0x86u, 0x10u);
		io_write8(rider + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the enemy's drift movement and then checks for an explosion collision. */
void drift_and_check_explosion(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_enemy_drift(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_enemy_explosion_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Applies the enemy's drift movement and then checks for a rider collision, preserving the upper half of
   the position result. */
void drift_and_check_rider(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_enemy_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	rider_check_rider_collision(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Applies the enemy's drift movement and counts down its facing sprite animation frame. */
uint32_t drift_and_animate_facing(uint32_t count, uint32_t enemy)
{
	update_enemy_drift(enemy);
	return update_facing_sprite_frame(count, enemy);
}

/* Applies the enemy's drift and then checks for a side collision, storing the hit tile, distance and
   slot. */
void enemy_drift_side_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_enemy_drift(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_enemy_side_hit(x_position, tile_number, enemy, p_hit_tile, p_hit_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the enemy's drift and tries to launch it upward, passing back the updated speed and direction. */
void enemy_drift_and_launch(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;

	update_enemy_drift(enemy);
	launch_enemy_upward(enemy, &speed, p_direction);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Tries enter_state_20 on the rider, then dispatches a ground-collision check based on the rider's phase
   byte. */
void dispatch_ground_collision_phase(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_ground_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_ground_hit_bounce(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_ground_hit_slide(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_ground_hit_transform(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Checks the map and sprites for a surface under the rider; on a hit the object enters the hit state,
   otherwise it resets to state seven. */
void rider_check_ground_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
	}
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 9u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a surface under the rider and bounces the object upward with a new direction vector when a
   bounce flag is set. */
void rider_check_ground_hit_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if ((io_read8(object + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		d7 = io_read16(object + 0x54u);
		carry = d7 < 0x10u;
		extend = carry;
		io_write8(object + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7 - 0x10u), 4u, extend, 16));
		*p_collision_tile &= ~0xFFu;
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		r79 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks for ground under the rider while sliding, clamping the fall speed and advancing the frame
   counter or triggering a hit. */
void rider_check_ground_hit_slide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 6u, 0x20u);
			io_write8(object + 0x86u, 0x20u);
			io_write8(object + 0x106u, 0x20u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for ground under the rider and on a hit changes the object's type or state based on the
   collision direction. */
void rider_check_ground_hit_transform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 7u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
	}
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(object);
			break;
		case 4:
			set_enemy_type_fifteen(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates map animations for the rider, then checks collision for state 14 or resolves the upper hitbox
   for state 15 depending on the enemy's collision phase. */
void rider_state14_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_check_collision_state_14(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_upper_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 14. */
void enemy_check_collision_state_14(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0xEu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the enemy's upper hitbox, resetting it to state seven on a miss or
   moving it and picking a new state on a hit. */
void enemy_upper_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		new_y_position = (uint16_t)x_position;
		r82 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_hit_tile;
		if (carry == 0u)
		{
			io_write8(enemy + 0x2Au, 7u);
			io_write8(enemy + 0x73u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
		}
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 3:
				speed_x = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
				break;
			case 1:
				face_right_walk_state(enemy);
				break;
			case 2:
				face_left_walk_state(enemy);
				break;
			case 4:
				enemy_set_walk_state(enemy);
				break;
			case 5:
				enemy_state_noop_a();
				break;
			case 6:
				enemy_state_noop_b();
				break;
			case 0:
			case 7:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				enemy_set_idle_state(enemy);
				break;
			case 8:
				enemy_set_special_state(enemy);
				break;
			}
		}
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Updates map animations for the rider, then checks collision for state 15 or resolves the lower hitbox
   depending on the enemy's collision phase. */
void rider_state15_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_check_collision_state_15(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_lower_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 15. */
void enemy_check_collision_state_15(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0xFu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the enemy's lower hitbox, resetting it to state seven on a miss or
   moving it and picking a new state on a hit. */
void enemy_lower_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((io_read8(enemy + 0x116u) & 4u) != 0u)
	{
		new_y_position = (uint16_t)x_position;
		r82 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_hit_tile;
		if (carry == 0u)
		{
			io_write8(enemy + 0x2Au, 7u);
			io_write8(enemy + 0x73u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
		}
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_hit_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 3:
				speed_x = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
				break;
			case 1:
				face_right_walk_state(enemy);
				break;
			case 2:
				face_left_walk_state(enemy);
				break;
			case 4:
				enemy_set_walk_state(enemy);
				break;
			case 5:
				enemy_state_noop_a();
				break;
			case 6:
				enemy_state_noop_b();
				break;
			case 0:
			case 7:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				enemy_set_idle_state(enemy);
				break;
			case 8:
				enemy_set_special_state(enemy);
				break;
			}
		}
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Checks the rider's state flag then dispatches to the action handler for randomize, launch, landing, or
   full collision based on the state byte. */
void dispatch_rider_combat_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		randomize_direction_and_check((uint8_t)x_position, tile_number, d7, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		rider_launch_upward_check(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Generates a random seed, writes a random direction byte to the rider, and resets its facing direction
   with a collision check. */
void randomize_direction_and_check(uint8_t x_position, uint32_t tile_number, uint32_t seed_value, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	seed_value = generate_random_seed(seed_value);
	io_write8(rider + 0x74u, (uint16_t)((seed_value & 0x70u) + 0xC0u) >> 4);
	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions, advances the collision phase, and resets
   speed and animation fields to their initial values. */
void rider_update_direction_reset(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x13u, 0x10u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 6u, 4u);
	io_write8(enemy + 0x86u, 4u);
	io_write8(enemy + 0x106u, 4u);
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions, then launches the enemy upward at high speed
   when the launch condition is met. */
void rider_launch_upward_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
	if (io_read8(enemy + 0x74u) == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_y_position);
	else if ((uint8_t)(io_read16(enemy + 0x50u) >> 4) == io_read8(enemy + 0x74u))
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_y_position);
}

/* Resets the enemy's facing flags, clears animation bits, and launches it upward at a faster speed. */
void enemy_launch_fast_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;
	uint8_t d7 = 0;

	io_write8(enemy + 0x74u, 0u);
	d7 = 0xC0u;
	if (io_read16(enemy + 0x50u) < 0x100u)
		d7 = 0x40u;
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	launch_faster_upward_projectile(enemy, &speed, p_direction);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Launches the enemy upward at speed 0x640 and clears the launch and facing flags when the launch flag
   is set. */
void launch_faster_upward_projectile(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	direction = 0u;
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	speed = 0x640u;
	r79 = 0x640u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the vertical velocity, updates facing direction, and checks for a ground collision when
   falling, resetting the enemy's state and animation on landing. */
void rider_landing_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	if ((int8_t)io_read8(enemy + 0x7Cu) < 0 && io_read16(enemy + 0x54u) <= 0xD0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			io_write8(enemy + 6u, 8u);
			io_write8(enemy + 0x86u, 8u);
			io_write8(enemy + 0x106u, 8u);
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the rider's map and sprite collision, and on a hit dispatches to the type or state handler
   based on the collision tile value. */
void check_rider_full_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(enemy + 0x2Au, 7u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the rider's state flag then dispatches to the motion handler for direction reset, upward
   launch, landing, or full collision based on the state byte. */
void dispatch_rider_motion_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 0:
		check_direction_and_reset((uint8_t)x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		launch_rider_upward_projectile(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Resets the rider's facing direction from map collisions and preserves the upper half of the position
   result. */
void check_direction_and_reset(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the rider's map collision and launches it upward, choosing the launch speed based on a flag in
   the enemy object. */
void launch_rider_upward_projectile(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	if (io_read8(enemy + 0x74u) == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_x_position);
	else
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_x_position);
}

/* Checks the rider's map collision and dispatches to the appropriate state handler based on the enemy's
   collision sub-state. */
void rider_collision_dispatch_state_0(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction((uint16_t)x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_check_collision_state_0((uint16_t)x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
			break;
		case 1:
			enemy_collision_dispatch(enemy, &x_position, &tile_number, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_sprite_collision_and_state((uint16_t)x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
}

/* Checks sprite collision and on a hit advances the counter, clears a sub-field, moves the enemy, and
   sets state 0. */
void enemy_check_collision_state_0(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x75u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0u);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks sprite collision for the enemy and dispatches to the appropriate animation or state handler
   based on a sub-field value. */
void enemy_collision_dispatch(uint32_t enemy, uint32_t *p_position_data, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t y_position = 0;

	*p_x_position = (*p_x_position & ~0xFFFFu) | (uint16_t)((*p_position_data & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_x_position;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_collision_tile, p_collision_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_enemy_flip_direction(enemy);
		return;
	}
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		set_object_animation_frame(enemy);
		return;
	case 4:
		tick_entity_sprite_frame(d7, enemy, p_position_data, p_tile_number, p_collision_tile, p_collision_distance, p_x_position);
		return;
	case 8:
		enemy_face_and_window_check(enemy, p_collision_distance, p_x_position);
		return;
	case 12:
		mount_object_on_rider(enemy, p_collision_distance, p_x_position);
		return;
	case 16:
		enemy_set_animation_state_20(enemy);
		return;
	case 20:
		enemy_set_animation_state_21(enemy);
		return;
	case 24:
		enemy_set_animation_state_80(enemy);
		return;
	case 28:
		*p_x_position = update_enemy_aim_timer(*p_x_position, enemy);
		return;
	case 32:
		flip_facing_if_flagged(enemy);
		return;
	}
}

/* Checks for a sprite collision at the enemy's position and sets its state accordingly, or flips its
   direction when no collision is found. */
void check_sprite_collision_and_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		switch ((uint32_t)(int8_t)r76)
		{
		case 3:
			speed_x = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
			break;
		case 1:
			face_right_walk_state(enemy);
			break;
		case 2:
			face_left_walk_state(enemy);
			break;
		case 4:
			enemy_set_walk_state(enemy);
			break;
		case 5:
			enemy_state_noop_a();
			break;
		case 6:
			enemy_state_noop_b();
			break;
		case 0:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			enemy_set_idle_state(enemy);
			break;
		case 8:
			enemy_set_special_state(enemy);
			break;
		}
	}
	*p_new_x_position = (*p_new_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the object's type byte to 7, clears its animation, and sets the facing-direction bit based on the
   current facing flag. */
void set_enemy_flip_direction(uint32_t object)
{
	uint8_t d7 = 0;

	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(object + 0x26u) & 0x80u) + 0x40u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
}

/* Sets the object's animation state to 2 and advances its animation frame counter. */
void set_object_animation_frame(uint32_t object)
{
	io_write8(object + 0x74u, 2u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Counts down the entity's frame timer and, when it expires, advances the sprite frame and recomputes
   the entity's sprite speeds. */
void tick_entity_sprite_frame(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(entity + 0x74u);
	io_write8(entity + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
		compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			io_write8(entity + 0x75u, 0u);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Looks up the enemy's sprite table, computes its facing angle, and flips direction if it is not in a
   window region. */
void enemy_face_and_window_check(uint32_t enemy, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(enemy + 0x28u);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	check_group_in_window(enemy, &d6, &ignored, &carry);
	if (carry == 0u)
		enemy_flip_facing_direction(enemy);
	else
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		io_write8(enemy + 0x13u, 0x18u);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Mounts the object onto a rider, copying its facing direction and setting its velocity and position
   relative to the rider. */
void mount_object_on_rider(uint32_t object, uint32_t *p_speed, uint32_t *p_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t vector = *p_vector;
	uint8_t d4 = 0, d7_2 = 0;
	uint32_t a2 = 0, d7 = 0, ignored = 0, y_component = 0;
	uint32_t t1 = 0;

	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		t1 = io_read32(object + 0x40u);
		d7 = t1;
		if (t1 == 0u)
			enemy_flip_facing_direction(object);
		else
		{
			a2 = d7;
			r50 = a2;
			if (mem_read8(a2 + 0x31u) >= 5u)
				enemy_flip_facing_direction(object);
			else
			{
				mem_write8(a2 + 0x31u, 3u);
				d7_2 = io_read8(object + 0x26u);
				mem_write8(a2 + 0x26u, d7_2);
				mem_write8(a2 + 0xA6u, d7_2);
				d4 = 0x24u;
				r79 = 0x3C0u;
				if ((int8_t)d7_2 < 0)
					d4 = (uint8_t)(0u - d4);
				speed = (uint16_t)(0x300u | (r79 & 0xFFu));
				compute_direction_vector(d4, speed, &vector, &y_component, &ignored);
				r82 = vector;
				r84 = vector;
				mem_write16(a2 + 0x78u, (vector & ~0xFFu) | (r82 & 0xFFu));
				mem_write16(a2 + 0x7Cu, y_component);
				mem_write16(a2 + 0x7Eu, 0xFFC0u);
				mem_write16(a2 + 0x50u, io_read16(object + 0x50u));
				mem_write16(a2 + 0x54u, io_read16(object + 0x54u) + 0x20u);
				mem_write8(a2 + 0x61u, mem_read8(a2 + 0x61u) & ~0xFu);
				io_write16(object + 0x42u, 0u);
				io_write16(object + 0x40u, 0u);
				io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
				io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
				io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
				io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
			}
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
	*p_vector = vector;
}

/* When the object's animation flag bit is set, sets its animation state to 20, clears the flag, and
   advances the frame counter. */
void enemy_set_animation_state_20(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x13u, 0x14u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
}

/* When the object's animation flag bit is set, sets its animation state to 21, clears the flag, and
   advances the frame counter. */
void enemy_set_animation_state_21(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x13u, 0x15u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
}

/* When the object's animation flag bit is set, sets its animation state to 10, clears the flag, advances
   the frame counter, and sets its facing direction to 128. */
void enemy_set_animation_state_80(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x74u, 0x80u);
	}
}

/* Counts down the enemy's aim timer, checks sprite proximity, and clears the facing-flip flag when the
   timer expires. */
uint32_t update_enemy_aim_timer(uint32_t distance, uint32_t enemy)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if (io_read8(enemy + 0x74u) != 0u)
	{
		face_nearby_sprite(enemy, &distance, &carry);
		if (carry == 0u)
		{
			t1 = io_read8(enemy + 0x74u);
			io_write8(enemy + 0x74u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(enemy + 0x74u, 0u);
				if ((io_read8(enemy + 0x16u) & 4u) != 0u)
				{
					io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
					io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
					io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
					io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
				}
			}
			return distance;
		}
	}
	io_write8(enemy + 0x74u, 0u);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	}
	return distance;
}

/* Flips the enemy's facing direction if the facing-flip flag is set in its state byte. */
void flip_facing_if_flagged(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	enemy_flip_facing_direction(enemy);
}

/* Advances the object's timer, resets the frame counter, and flips its facing direction by toggling the
   high bit on the object and its two sprite slots. */
void enemy_flip_facing_direction(uint32_t object)
{
	uint8_t d7 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	d7 = (uint8_t)((io_read8(object + 0x26u) & 0x80u) + 0x40u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
}

/* Scans sprite slots for one near the object's x position; when found, flips the object's facing
   direction toward it and sets the carry flag. */
void face_nearby_sprite(uint32_t object, uint32_t *p_distance, uint32_t *p_carry)
{
	uint16_t distance = (uint16_t)*p_distance;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint16_t d4 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = SPRITE_RAM + 0x900u;
	d4 = io_read16(object + 0x50u);
	for (;;)
	{
		if ((io_read8(a6 + 0x60u) & 0x10u) != 0u)
		{
			t1 = io_read16(a6 + 0x50u);
			t2 = d4;
			distance = (uint16_t)(t2 - t1);
			r82 = distance;
			if (t2 < t1)
			{
				distance = (uint16_t)(0u - distance);
				r82 = distance;
			}
			if (distance <= 0x60u)
			{
				d7 = 0x40u;
				if (io_read16(a6 + 0x50u) <= d4)
					d7 = (uint8_t)(0u - d7);
				io_write8(object + 0x26u, d7);
				io_write8(object + 0xA6u, d7);
				io_write8(object + 0x126u, d7);
				carry = 1u;
				r76 = d4;
				break;
			}
		}
		a6 += 0x80u;
		if (a6 >= SPRITE_RAM + 0xC00u)
		{
			carry = 0u;
			r76 = d4;
			break;
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | distance;
	*p_carry = carry;
}

/* Searches for the closest sprite to the enemy's position and sets the enemy's action state if it finds
   a specific sprite type. */
void check_sprite_type_for_aim(uint16_t x_position, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint16_t y_position = (uint16_t)*p_y_position;
	uint32_t carry = 0;
	uint16_t target_y = 0;

	if (io_read32(enemy + 0x40u) == 0u)
	{
		y_position = (uint16_t)x_position;
		r82 = y_position;
		target_y = (uint16_t)r67;
		y_position = (uint16_t)((y_position & ~0xFFu) | (r82 & 0xFFu));
		find_closest_sprite_to_point(y_position, target_y, enemy, p_found_flags, &distance, p_sprite_slot, &carry);
		if (carry && (uint8_t)*p_found_flags == 9u)
		{
			io_write8(enemy + 0x2Au, 0x19u);
			io_write8(enemy + 0x73u, 0u);
			io_write8(enemy + 0x75u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
}

/* Checks the rider's map collision and dispatches to a shot collision check or state update based on the
   enemy's collision sub-state. */
void rider_check_shot_collision_state_10(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			enemy_check_collision_state_10(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			enemy_check_shot_collision(x_position, enemy, p_tile_number, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			set_object_state(enemy);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 10. */
void enemy_check_collision_state_10(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0xAu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks a sprite collision for the enemy and, when hit, adjusts its speed and flags a nearby enemy of
   type nine. */
void enemy_check_shot_collision(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t target_y = 0;
	uint32_t a5 = 0, x_position_out = 0, y_position = 0;

	x_position_out = (uint16_t)x_position;
	r82 = x_position_out;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position, &a5, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position_out = (uint16_t)x_position;
		r82 = x_position_out;
		target_y = (uint16_t)r67;
		x_position_out = (x_position_out & ~0xFFu) | (r82 & 0xFFu);
		find_closest_sprite_to_point((uint16_t)x_position_out, target_y, enemy, p_tile_number, p_y_distance, &a5, &carry);
		if (carry && (uint8_t)*p_tile_number == 9u)
		{
			io_write8(a5 + 0x31u, 2u);
			io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xEFu);
			io_write8(a5 + 2u, io_read8(a5 + 2u) & 0x7Fu);
			io_write8(a5 + 0x82u, io_read8(a5 + 0x82u) & 0x7Fu);
			io_write32(enemy + 0x40u, a5);
		}
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
	*p_target_slot = a5;
}

/* Sets the object's state byte based on whether its timer has expired and a flag is set. */
void set_object_state(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	if (io_read32(object + 0x40u) == 0u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		io_write8(object + 0x75u, 0u);
		return;
	}
	io_write8(object + 0x2Au, 0x18u);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x75u, 0u);
}

/* Checks the rider's ground collision beneath it and the map, landing on a valid tile or falling, and
   sets the rider's state accordingly. */
void rider_check_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			io_write8(rider + 0x2Au, 7u);
			io_write8(rider + 0x73u, 0u);
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x78u, 0u);
			io_write16(rider + 0x7Eu, 0u);
			io_write16(rider + 0x7Cu, 0u);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(rider + 0x13u, 1u);
		io_write8(rider + 0x16u, 0u);
		io_write8(rider + 6u, 0x20u);
		io_write8(rider + 0x86u, 0x20u);
		io_write8(rider + 0x106u, 0x20u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		io_write8(rider + 0x26u, *p_collision_tile);
		io_write8(rider + 0xA6u, *p_collision_tile);
		io_write8(rider + 0x126u, *p_collision_tile);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - io_read16(rider + 0x76u));
		r79 = *p_y_distance;
		object = rider;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(rider + 0x2Au, 6u);
		io_write8(rider + 0x73u, 0u);
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		speed_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_horse_landing(x_position, y_position, speed_x, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(rider + 0x2Au, 7u);
		io_write8(rider + 0x73u, 0u);
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		flip_object_direction_wrapper(rider);
		return;
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 4:
		enemy_set_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 8:
		dummy_stub();
		return;
	}
}

/* Empty function placeholder with no operations. */
void dummy_stub(void)
{
}

/* Dispatches a rider's map and fall collision check by the state at offset 0x73, calling the matching
   rider handler. */
void dispatch_rider_map_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		handle_rider_fall_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_map_movement(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_map_collision_and_fall(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_map_collision_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 16:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		*p_y_position = r84 & ~0xFFFFu;
		check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions for a rider and handles the landing or falling state, including a
   horse dismount, a sound, and a possible drop item. */
void handle_rider_fall_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0, sound_byte = 0;
	uint16_t d7_3 = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, updated_y_position = 0, y_position_2 = 0;
	uint32_t t1 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, p_y_distance, &ignored, &ignored_2);
	t1 = io_read32(rider + 0x40u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = d7;
		if (mem_read8(a6 + 0x31u) < 8u)
		{
			mem_write8(a6 + 0x31u, 3u);
			mem_write16(a6 + 0x7Eu, 0xFFC0u);
		}
		io_write16(rider + 0x42u, 0u);
		io_write16(rider + 0x40u, 0u);
	}
	updated_y_position = (uint16_t)x_position;
	r82 = updated_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	updated_y_position = (updated_y_position & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r82, 1u, extend, 8);
	d7_2 = io_read8(rider + 0x6Fu) & 0xFu;
	if (d7_2 == 3u)
	{
		io_write8(rider + 0x2Au, 0x22u);
		io_write8(rider + 0x73u, 0u);
		r82 = updated_y_position;
	}
	else if ((uint8_t)updated_y_position == 0u || d7_2 != 4u)
	{
		if (d7_2 == 5u)
		{
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, a6);
			io_write8(rider + 0x2Au, 0x24u);
			io_write8(rider + 0x73u, 0u);
			r82 = updated_y_position;
		}
		else
		{
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 2u, io_read8(rider + 2u) & ~8u);
			io_write8(rider + 0x2Bu, 0u);
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x78u, 0u);
			io_write16(rider + 0x7Eu, 0u);
			io_write16(rider + 0x7Cu, 0u);
			d7_2 = 0x40u;
			if ((io_read8(rider + 0x6Fu) & 0x80u) == 0u)
				d7_2 = (uint8_t)(0u - d7_2);
			io_write8(rider + 0x26u, d7_2);
			io_write8(rider + 0xA6u, d7_2);
			io_write8(rider + 0x126u, d7_2);
			io_write8(rider + 0x75u, 0u);
			updated_y_position = (uint16_t)x_position;
			r82 = updated_y_position;
			d7 = y_position;
			check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_y_position, &d7, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry)
			{
				d7 = generate_random_seed(d7);
				if ((uint8_t)d7 >= 0x60u)
				{
					collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
					collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
					r76 = collision_tile;
					io_write8(rider + 0x75u, collision_tile);
					d7_3 = io_read16(rider + 0x54u);
					carry = d7_3 < 0x18u;
					extend = carry;
					io_write8(rider + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
				}
			}
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, a6);
			io_write8(rider + 0x13u, 0x20u);
			io_write8(rider + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(rider + 0x2Au, 0x23u);
		io_write8(rider + 0x73u, 0u);
		r82 = updated_y_position;
	}
	*p_collision_tile = collision_tile;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks map collision for a rider and handles the horse jump-off state by setting the rider's direction
   vector and clearing the jump flag. */
void update_rider_map_movement(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, &y_distance, p_y_position, p_target_slot);
	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		if ((io_read8(rider + 0x6Fu) & 0xFu) == 5u)
		{
			io_write8(rider + 0x75u, 0u);
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if ((int8_t)io_read8(rider + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
			object = rider;
			*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if ((int8_t)io_read8(rider + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			r79 = y_distance;
			object = rider;
			*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Checks for a map collision beneath the enemy and handles falling off ledges, adjusting its state and
   position when the ground disappears. */
void check_map_collision_and_fall(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0, ignored = 0, new_x_position = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(enemy + 0x7Cu) >= 0)
	{
		new_x_position = (uint16_t)x_position;
		r82 = new_x_position;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &y_distance, &new_x_position, p_target_slot);
	}
	else if (io_read8(enemy + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(enemy + 0x54u), 4u, extend, 16) < io_read8(enemy + 0x74u))
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &y_distance, &d6, &ignored);
		new_x_position = (uint16_t)x_position;
		r82 = new_x_position;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &new_x_position, &y_position, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 == 3u)
			{
				io_write16(enemy + 0x78u, 0u);
				saved_r76 = r76;
				stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
				new_x_position = (uint16_t)x_position;
				r82 = new_x_position;
				y_position = 0xFFE0u;
				check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &new_x_position, &y_position, p_target_slot, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					y_distance = (int16_t)stack;
					r79 = y_distance;
					if ((uint8_t)r76 == 4u)
					{
						io_write8(enemy + 0x13u, 0x21u);
						io_write8(enemy + 0x16u, 0u);
					}
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(enemy + 0x7Au, 0u);
					io_write16(enemy + 0x78u, 0u);
					io_write16(enemy + 0x7Eu, 0u);
					io_write16(enemy + 0x7Cu, 0u);
					io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
					io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				}
				else
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					y_distance = (int16_t)stack;
					r79 = y_distance;
				}
			}
			else if (io_read8(enemy + 0x75u) == 0u || (r76 & 0x400u) == 0u)
			{
				if ((uint8_t)r76 == 4u)
				{
					io_write8(enemy + 0x13u, 0x21u);
					io_write8(enemy + 0x16u, 0u);
				}
				io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(enemy + 0x7Au, 0u);
				io_write16(enemy + 0x78u, 0u);
				io_write16(enemy + 0x7Eu, 0u);
				io_write16(enemy + 0x7Cu, 0u);
				io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
				io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
				io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			}
		}
	}
	else
		new_x_position = update_sprite_frame_counter(new_x_position, enemy);
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_new_x_position = (*p_new_x_position & 0xFFFF0000u) | (new_x_position & 0xFFFFu);
}

/* Updates the map collision animation flags and, when the object is on a surface, advances its surface
   timer. */
void check_map_collision_landing(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t sprite_flags = 0, tile_line = 0;

	tile_line = (uint16_t)tile_number;
	r82 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	if ((io_read8(self_object + 0x16u) & 4u) != 0u)
	{
		io_write8(self_object + 0x73u, io_read8(self_object + 0x73u) + 1u);
		io_write16(self_object + 0x74u, 0x3Fu);
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Updates map collision flags, toggles a bit on the object's state bytes from the collision data, and
   decrements the object's surface timer, resetting its position when it reaches zero. */
void check_map_collision_on_surface(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint8_t d7 = 0;
	uint32_t sprite_flags = 0;
	uint16_t t1 = 0;

	tile_line |= (uint16_t)tile_number;
	r82 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	tile_line = LINKED(tile_line, io_read16(self_object + 0x74u));
	d7 = (uint8_t)(uint16_t)tile_line;
	tile_line = LINKED(tile_line, (uint16_t)tile_line >> 4);
	tile_line = LINKED(tile_line, (uint16_t)(tile_line << 1));
	tile_line = LINKED(tile_line, data_04ac88[(uint16_t)tile_line / 2u]);
	if ((tile_line & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(self_object + 2u, io_read8(self_object + 2u) | 0x80u);
		io_write8(self_object + 0x82u, io_read8(self_object + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(self_object + 2u, io_read8(self_object + 2u) & 0x7Fu);
		io_write8(self_object + 0x82u, io_read8(self_object + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(self_object + 0x74u);
	io_write16(self_object + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(self_object + 2u, 0u);
		io_write16(self_object + 0x60u, 0u);
		io_write16(self_object, 0u);
		io_write16(self_object + 6u, 0u);
	}
	r82 = tile_line;
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Dispatches a rider's per-frame step update by the state at offset 0x73, calling the matching rider
   step handler. */
void dispatch_rider_step_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		update_rider_dismount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		update_rider_idle_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_surface_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing and checks for a sprite collision, resetting vertical speed and advancing
   the step counter on a hit or nudging the rider upward on a miss. */
void update_rider_running_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	io_write8(rider + 2u, io_read8(rider + 2u) & ~8u);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	d7 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 2u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		push_wave_command(d7, rider);
	}
	else
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x7Eu, 0xFFC0u);
		push_wave_command(d7, rider);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Clamps the rider's vertical speed when falling too fast, then checks for a sprite collision to land
   and advance the step counter. */
void update_rider_falling_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((int16_t)io_read16(rider + 0x7Cu) < -0x700)
	{
		io_write16(rider + 0x7Cu, 0xF900u);
		io_write16(rider + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(rider + 0x7Cu) < 0)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x78u, 0u);
			io_write16(rider + 0x7Eu, 0u);
			io_write16(rider + 0x7Cu, 0u);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations, resets the sprite and animation state, advances the step counter, and
   plays a sound. */
void update_rider_dismount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	io_write8(rider + 0x13u, 0x22u);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations and, when a flag bit is set, advances the step counter and sets the
   animation frame to a fixed value. */
void update_rider_idle_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x74u, 0x3Fu);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Merges the saved x position and delegates to a surface map collision check that updates the rider's
   surface state and timers. */
void update_rider_surface_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	*p_updated_x_position = r84 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Dispatches to the appropriate position or animation update for the rider based on its step state byte. */
void dispatch_rider_position_update(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		update_rider_running_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		update_rider_falling_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		update_rider_mount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		check_rider_map_animations(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		check_rider_surface_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Runs the rider's running step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_running_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Runs the rider's falling step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_falling_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's animations, sets the sprite animation state, and advances the step counter. */
void update_rider_mount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	io_write8(rider + 0x13u, 0x23u);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map collision for the rider's animation and, when the object is riding a cart, increments its
   timer and resets its surface timer. */
void check_rider_map_animations(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x74u, 0x3Fu);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map collision on a surface for the rider and updates the collision flags and surface timer. */
void check_rider_surface_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	*p_tile_line = r84 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_line, p_target_slot);
}

/* Dispatches a rider's spawn, direction, surface, and landing checks by the state at offset 0x73. */
void dispatch_rider_spawn_map_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		enemy_set_spawn_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		check_rider_map_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_object_surface_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		check_rider_map_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 16:
		check_rider_landing_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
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
