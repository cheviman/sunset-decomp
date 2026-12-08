/**
 *    Name:        enemies/collisions.c
 *    Description: the outlaws against the cowboys' shots, the ground and the map
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Checks the rider's map collision and animation, then dispatches a bounce, entity-state switch, or
   sprite collision reaction based on the object's sub-state. */
void update_rider_collision(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t direction = *p_direction;
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_bounce_collision((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 4:
			collide_and_switch_entity_state(object, &x_position, &tile_number, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 8:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_sprite_collision_react((uint16_t)x_position, y_position, tile_number, d7, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks for a sprite collision; if none is found, flips the object's direction, otherwise applies the
   surface offset, advances the bounce counter, and resets the state. */
void check_bounce_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t direction = 0, y_position_2 = 0;

	direction = (uint16_t)x_position;
	r82 = direction;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, p_y_distance, &direction, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x75u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, io_read8(object + 0x26u));
		io_write8(object + 0x13u, 0x18u);
		io_write8(object + 0x16u, 0u);
	}
	*p_tile_line = tile_line;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks sprite collision for the object, flips direction on miss, and dispatches a state-dependent
   handler on hit. */
void collide_and_switch_entity_state(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, y_position = 0;

	d6 = (uint16_t)((*p_direction & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, object, 0u, &collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			init_explosion_object(object);
			break;
		case 4:
			tick_entity_delayed_sprite(d7, object, p_direction, p_tile_number, &collision_tile, p_y_distance, &d6);
			break;
		case 8:
			update_window_group(object, p_y_distance, &d6);
			break;
		case 12:
			advance_explosion_frame(object);
			break;
		case 16:
			start_explosion_state(object);
			break;
		case 20:
			force_explosion_final_frame(object);
			break;
		case 24:
			start_explosion_cleanup(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision, applies any offset, and sets the enemy's new state based on the
   collision result. */
void check_sprite_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t direction, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_direction, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	direction = (direction & ~0xFFu) | io_read8(object + 0x26u);
	direction = direction & ~0x7Fu;
	direction = (direction & ~0xFFu) | (uint8_t)(direction + 0x40u);
	io_write8(object + 0x26u, direction);
	io_write8(object + 0xA6u, direction);
	io_write8(object + 0x126u, direction);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, direction);
	direction = generate_random_seed(direction);
	io_write8(object + 0x72u, ((uint8_t)direction >> 2) + 0x20u);
	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		switch ((uint32_t)(int8_t)r76)
		{
		case 3:
			initial_angle = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, object, &collision_tile, p_y_distance, &d6, p_target_slot);
			break;
		case 6:
			enemy_set_state_five(object);
			break;
		case 1:
			enemy_set_state_by_direction(object);
			break;
		case 2:
			enemy_set_state_by_direction_reversed(object);
			break;
		case 4:
			enemy_set_state_two(object);
			break;
		case 5:
			start_walk_left_state(object);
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
			start_walk_right_state(object);
			break;
		case 8:
			start_idle_state(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_new_direction = (*p_new_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the object's state to seven, resets its sub-state, and flips the facing direction bit while
   preserving the other direction flags. */
void set_state_seven_flip_direction(uint32_t object)
{
	uint8_t d7 = 0;

	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(object + 0x26u) & 0x80u) + 0x40u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
}
