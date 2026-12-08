/**
 *    Name:        game_22.c
 *    Description: the game's functions, part 22 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Advances the horse's wave-rider spawn timer and computes sprite speeds, resetting the state when the
   last rider's sprite is free. */
void update_horse_wave_rider_state(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if ((io_read8(horse + 0x16u) & 4u) != 0u)
	{
		if (unk_104317 != 0u)
		{
			io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
			compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
			{
				io_write8(horse + 0x75u, 6u);
				io_write8(horse + 0x13u, 0x1Cu);
				io_write8(horse + 0x16u, 0u);
			}
		}
		else
		{
			t1 = io_read8(horse + 0x74u);
			io_write8(horse + 0x74u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
				compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
				if (io_read8(sprite + 0x12u) == 0u)
				{
					io_write8(horse + 0x75u, 6u);
					io_write8(horse + 0x13u, 0x1Cu);
					io_write8(horse + 0x16u, 0u);
				}
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted crouching animation, clearing the shoot flag or incrementing the frame counter when
   outside the window. */
void mounted_crouch_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	check_group_in_window(enemy, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		io_write8(enemy + 0x13u, 0x1Cu);
		io_write8(enemy + 0x16u, 0u);
	}
	else
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		d7 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7);
		io_write8(enemy + 0xA6u, d7);
		io_write8(enemy + 0x126u, d7);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the mounted enemy's shooting animation timer while it remains in the mounted-shooting state. */
void update_mounted_shoot_state(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Handles the walk-up shooting release: if the shoot-hold bit is set, enters the walk-up dismount state;
   otherwise clears the shooting flag and advances the animation frame or enters the next state. */
void handle_walk_up_shoot_release(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		io_write8(object + 0x13u, 0x1Cu);
		io_write8(object + 0x16u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 7u);
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* If the enemy's state flag at offset 0x16 has bit 2 set, it switches to state 6, sets its animation
   frame, and clears the flag. */
void enemy_transition_to_next_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		io_write8(enemy + 0x13u, 0x1Cu);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* Resets the mounted-shoot timer and randomises the group spacing and offset when the shooting flag is
   set. */
void reset_mounted_shoot_timer(uint32_t object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t spacing = (uint16_t)*p_spacing;
	uint16_t offset = (uint16_t)*p_offset;
	uint16_t d6 = 0;
	uint32_t d5 = 0, d7 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	r82 = 0x60u;
	d7 = 0xF0u;
	d6 = 0x60u;
	randomise_group_spacing(d6, &d5, &d7);
	io_write8(object + 0x74u, d7);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | d6;
}

/* Decrements the horse's jump timer and computes sprite speeds, resetting the horse's state when the
   timer expires and the sprite is free. */
void update_horse_jump_timer(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse + 0x74u);
	io_write8(horse + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
		compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
		{
			io_write8(horse + 0x75u, 6u);
			io_write8(horse + 0x13u, 0x1Cu);
			io_write8(horse + 0x16u, 0u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted lean-back animation, switching between two facing states based on the shoot window. */
void mounted_lean_back_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	check_group_in_window(enemy, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		io_write8(enemy + 0x13u, 0x1Cu);
		io_write8(enemy + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7);
		io_write8(enemy + 0xA6u, d7);
		io_write8(enemy + 0x126u, d7);
		io_write8(enemy + 0x13u, 0x1Du);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x75u, 3u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the second mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, count down the shoot timer, or step the second state machine. */
void mounted_horse_update_second(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t y_distance = *p_y_distance;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			init_enemy_appearance(enemy);
			break;
		case 2:
			update_mounted_shoot_countdown(enemy);
			break;
		case 1:
			mounted_horse_state_step_second(enemy, p_x_position, p_y_position, p_tile_line, &adjusted_x, &y_distance);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Steps the mounted horse enemy through its second state machine, dispatching on the sub-state byte to
   shoot in the second window, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_second(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		update_horse_wave_rider_state(d7, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, &x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(d7, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, &x_position, &y_position);
		break;
	case 0:
		y_position = start_shoot_in_second_window(y_position, enemy);
		break;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the mounted-shoot animation when the object's position falls inside the second window region. */
uint32_t start_shoot_in_second_window(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;

	check_second_window_bounds(object, &x_position, &carry);
	if (carry)
	{
		set_mounted_shoot_animation(object);
		return x_position;
	}
	return x_position;
}

/* Updates a mounted enemy each frame, dispatching to its animation, shoot countdown, or sub-state
   handler, and writes back the updated angle fields. */
void mounted_enemy_update(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint32_t a1 = 0, left_caller = 0;

	a1 = io_read32(enemy + 0x40u);
	if (mem_read8(a1 + 0x2Au) == 1u)
	{
		io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0x3Fu);
		io_write8(enemy + 0x2Au, 0x28u);
		io_write8(enemy + 0x73u, 0u);
		io_write8(enemy + 0x75u, 0u);
		r49 = a1;
	}
	else
	{
		angle_y = set_enemy_position_and_direction(angle_y, enemy, a1);
		left_caller = 0u;
		left_caller = enter_state_20(enemy, left_caller);
		if (left_caller != 0u)
			r49 = a1;
		else
		{
			switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
			{
			case 2:
				r49 = a1;
				update_mounted_shoot_countdown(enemy);
				break;
			case 0:
				r49 = a1;
				enemy_start_animation_cycle(enemy);
				break;
			case 1:
				r49 = a1;
				mounted_enemy_state_handler(enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
				break;
			}
		}
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Reads position and direction from the source data, adjusts them with table offsets, and writes them to
   the enemy's position and facing fields. */
uint32_t set_enemy_position_and_direction(uint32_t coordinates, uint32_t enemy, uint32_t source_data)
{
	uint16_t d7 = 0;

	coordinates = (coordinates & ~0xFFFFu) | mem_read16(source_data + 0x50u);
	coordinates = (coordinates & ~0xFFFFu) | (uint16_t)(coordinates + data_047e52);
	d7 = (uint16_t)(mem_read16(source_data + 0x54u) + rom_047E54);
	io_write16(enemy + 0x50u, coordinates);
	io_write16(enemy + 0x54u, d7);
	coordinates = (coordinates & ~0xFFu) | mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source_data + 0x30u) << 2)) + ((uint8_t)unk_104176 & 7u));
	io_write8(enemy + 0x5Du, coordinates);
	io_write8(enemy + 0xDDu, coordinates);
	io_write8(enemy + 0x15Du, coordinates);
	r82 = coordinates;
	return coordinates;
}

/* Increments the enemy's animation counter, resets its sub-state, sets animation frames to 0x20, and
   clears the state flag. */
void enemy_start_animation_cycle(uint32_t enemy)
{
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x75u, 0u);
	io_write8(enemy + 0x19u, 0x20u);
	io_write8(enemy + 0x99u, 0x20u);
	io_write8(enemy + 0x119u, 0x20u);
	io_write8(enemy + 0x13u, 0x1Bu);
	io_write8(enemy + 0x16u, 0u);
}

/* Dispatches a mounted enemy's sub-state at offset 0x75 to the matching step routine and updates the
   angle fields. */
void mounted_enemy_state_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		update_horse_wave_rider_state(d7, enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
		break;
	case 8:
		mounted_crouch_step(enemy, &angle_x, &angle_y);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &angle_x, &angle_y);
		break;
	case 28:
		update_horse_jump_timer(d7, enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
		break;
	case 32:
		mounted_lean_back_step(enemy, &angle_x, &angle_y);
		break;
	case 0:
		angle_y = exit_shoot_window_state(angle_y, enemy);
		break;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Exits the shoot window state when the object is inside the window, selecting the animation table and
   clearing the shooting flag. */
uint32_t exit_shoot_window_state(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry)
	{
		io_write32(object + 0x48u, 0x157C8u);
		io_write8(object + 0x36u, 0u);
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
	return x_position;
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to face or hit the player,
   run its enemy state machine, or reset its state. */
void mounted_face_hit_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position_2 = (uint16_t)(r67 & 0xFFFFu);
			mounted_enemy_face_or_hit(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			y_position = run_enemy_state(y_position, enemy);
			break;
		case 2:
			enemy_reset_state(enemy);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks sprite collision for a mounted enemy; if hit, increments the hit counter, resets the sub-state,
   offsets the position and enters state 30, otherwise flips the enemy's facing direction. */
void mounted_enemy_face_or_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	r82 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x75u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0x1Eu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Runs the enemy's current state (stored at offset 0x75) by dispatching to the matching handler such as
   countdown, facing, reaction check or stun timer. */
uint32_t run_enemy_state(uint32_t speed_data, uint32_t enemy)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x75u))
	{
	case 0:
		return check_group_window_set_position(speed_data, enemy);
	case 1:
		enemy_countdown_timer(enemy);
		return speed_data;
	case 2:
		enemy_set_facing_direction(enemy);
		return speed_data;
	case 3:
		tick_mounted_shoot_timer(enemy);
		return speed_data;
	case 4:
		enemy_check_reactions(enemy);
		return speed_data;
	case 5:
		enemy_update_stun_timer(enemy);
		return speed_data;
	case 6:
		enemy_set_state_zero(enemy);
		return speed_data;
	case 7:
		enemy_countdown_and_advance(enemy);
		return speed_data;
	case 8:
		start_enemy_facing_action(enemy);
		return speed_data;
	}
	unreachable();
}

/* Resets the enemy's type, animation counter, sub-state, a timer value, and a flag to zero. */
void enemy_reset_state(uint32_t enemy)
{
	io_write8(enemy + 0x2Au, 0u);
	io_write8(enemy + 0x73u, 0u);
	io_write8(enemy + 0x75u, 0u);
	io_write32(enemy + 0x48u, 0x156CCu);
	io_write8(enemy + 0x36u, 0u);
}

/* Tests whether the group is inside a window region and, if so, sets its position to a fixed coordinate
   and starts a timer. */
uint32_t check_group_window_set_position(uint32_t x_position, uint32_t group_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &carry);
	if (carry)
	{
		io_write32(group_object + 0x48u, 0x15720u);
		io_write8(group_object + 0x36u, 0u);
		io_write8(group_object + 0x74u, 1u);
		io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	}
	return x_position;
}

/* Decrements the enemy's timer at offset 0x74 and increments the sub-state counter when the timer
   reaches 1. */
void enemy_countdown_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
}

/* Increments the enemy's sub-state counter and sets four direction or facing fields to 0xC0. */
void enemy_set_facing_direction(uint32_t enemy)
{
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	io_write8(enemy + 0x28u, 0xC0u);
	io_write8(enemy + 0x26u, 0xC0u);
	io_write8(enemy + 0xA6u, 0xC0u);
	io_write8(enemy + 0x126u, 0xC0u);
}

/* Advances the mounted enemy's shooting animation timer while it remains in the mounted-shooting state. */
void tick_mounted_shoot_timer(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Checks the enemy's reaction flags and enters state 6 when hit, or clears the facing bit and enters
   state 7 with a reaction value when hit from above. */
void enemy_check_reactions(uint32_t enemy)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(enemy + 0x75u, 6u);
		return;
	}
	t2 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	t3 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(enemy + 0x75u, 7u);
		io_write8(enemy + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	io_write8(enemy + 0x74u, 0x10u);
}

/* Decrements the enemy's stun timer each frame and returns it to state 6 when the timer reaches one. */
void enemy_update_stun_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		t1 = io_read8(enemy + 0x74u);
		io_write8(enemy + 0x74u, t1 - 1u);
		if (t1 == 1u)
			io_write8(enemy + 0x75u, 6u);
	}
}

/* Increments the enemy's counter at offset 0x73 and resets its state to 0. */
void enemy_set_state_zero(uint32_t enemy)
{
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x75u, 0u);
}

/* Decrements the enemy's timer at offset 0x74 and advances its state by one when the timer reaches one. */
void enemy_countdown_and_advance(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
}

/* Sets the enemy's animation state to 0x1E, clears its sub-state, and forces its facing direction to the
   right. */
void start_enemy_facing_action(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0x1Eu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x75u, 2u);
	enemy_set_facing_direction(enemy);
}

/* Fixes the enemy's y-position to a spawn offset then dispatches its sub-state to face or hit the
   player, run the horse spawn handler, or face the player and set state seventeen. */
void mounted_spawn_approach_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t y_position = *p_y_position;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	d1 = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	r74 = tile_number;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		r67 = d1;
	else
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		update_rider_map_animations((uint16_t)x_position, d1, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			r67 = d1;
			mounted_enemy_face_or_hit_b((uint16_t)x_position, d1, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			r67 = d1;
			horse_enemy_spawn_handler(enemy, &x_position, &tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			r67 = d1;
			enemy_face_or_set_state_seventeen((uint16_t)x_position, d1, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks sprite collision for a mounted enemy; if hit, increments the hit counter, resets the sub-state,
   offsets the position and enters state 43, otherwise faces the player's direction. */
void mounted_enemy_face_or_hit_b(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	r82 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		enemy_face_player_direction(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x75u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 0x2Bu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Handles a horse enemy's spawn sub-state: checks sprite collision and, if hit, dispatches the sub-state
   at offset 0x75 through spawn, mounting, dismounting, facing and delay steps. */
void horse_enemy_spawn_handler(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, y_position = 0;

	d6 = (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_y_position, horse, 0u, p_tile_line, p_angle_x, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		enemy_face_player_direction(horse);
	else
	{
		io_write16(horse + 0x54u, io_read16(horse + 0x54u) + ((*p_angle_x & ~0xFFu) | (r79 & 0xFFu)));
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(horse + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			enemy_set_spawn_animation(horse);
			break;
		case 4:
			advance_enemy_spawn_delay(d7, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &d6);
			break;
		case 8:
			update_enemy_facing_and_window(horse, p_angle_x, &d6);
			break;
		case 12:
			set_mount_state_mounting(horse);
			break;
		case 16:
			set_mount_state_dismounting(horse);
			break;
		case 20:
			set_mount_state_rider_dismount(horse);
			break;
		case 24:
			enemy_facing_update_if_flagged(d7, horse);
			break;
		case 28:
			tick_enemy_state_delay(d7, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &d6);
			break;
		case 32:
			enemy_window_check_and_shoot(horse, p_angle_x, &d6);
			break;
		}
	}
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks sprite collision for an enemy; if no collision or the tile is not 5, faces the player's
   direction, otherwise sets the enemy's state to 17. */
void enemy_face_or_set_state_seventeen(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	r82 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u || (uint8_t)r76 != 5u)
		enemy_face_player_direction(enemy);
	else
		set_object_state_seventeen(enemy);
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Sets the enemy to handler type 7, resets its counter, and flips the facing direction of the enemy and
   its shadow sprites to match the player's side. */
void enemy_face_player_direction(uint32_t enemy)
{
	uint8_t d7 = 0;

	io_write8(enemy + 0x2Au, 7u);
	io_write8(enemy + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(enemy + 0x26u) & 0x80u) + 0x40u);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
}

/* Sets the enemy's animation pointer based on its type, loads a reaction value from a difficulty table,
   and increments its state counter. */
void enemy_set_spawn_animation(uint32_t enemy)
{
	io_write32(enemy + 0x48u, 0x1573Cu);
	if (io_read8(enemy + 0x20u) != 6u)
		io_write32(enemy + 0x48u, 0x15758u);
	io_write8(enemy + 0x36u, 0u);
	io_write8(enemy + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(enemy + 0x74u, 1u);
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
}

/* Decrements the enemy's spawn delay timer and, when it reaches zero and the sprite is free, updates
   facing and spawns the enemy. */
void advance_enemy_spawn_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			update_enemy_facing_and_spawn(speed_z, enemy);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing angle toward the player, then either updates its facing and spawn delay
   or, if the enemy is inside a window region, advances its state and sets its animation. */
void update_enemy_facing_and_window(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &d7);
	check_group_in_window(enemy, &d6, &d7, &carry);
	if (carry == 0u)
		update_enemy_facing_and_spawn(d7, enemy);
	else
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		d7_2 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7_2);
		io_write8(enemy + 0xA6u, d7_2);
		io_write8(enemy + 0x126u, d7_2);
		io_write8(enemy + 0x13u, 0x2Bu);
		io_write8(enemy + 0x16u, 0u);
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_speed_component = (*p_speed_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* When the mount is mounting, advances the animation frame and sets the mount flag. */
void set_mount_state_mounting(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Steps the mount through dismounting: clears movement flags, and when the mount flag is set, sets the
   final dismount state and picks a facing direction. */
void set_mount_state_dismounting(uint32_t object)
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
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 7u);
		io_write8(object + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* When the mount is mounting, sets the rider's animation state to the dismount frame. */
void set_mount_state_rider_dismount(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x75u, 6u);
}

/* Updates the enemy's facing direction and spawn delay only when the enemy's flag byte has bit 2 set. */
void enemy_facing_update_if_flagged(uint16_t flags, uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	update_enemy_facing_and_spawn(flags, enemy);
}

/* Updates the enemy's facing direction byte, advances its animation, generates a random seed, and sets
   its spawn delay counter. */
void update_enemy_facing_and_spawn(uint32_t flags, uint32_t enemy)
{
	flags = (flags & ~0xFFu) | io_read8(enemy + 0x26u);
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	io_write8(enemy + 0x26u, flags);
	io_write8(enemy + 0xA6u, flags);
	io_write8(enemy + 0x126u, flags);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x75u, 0u);
	flags = generate_random_seed(flags);
	io_write8(enemy + 0x72u, ((uint8_t)flags >> 2) + 0x20u);
}

/* Decrements the enemy's state timer and, when it reaches zero and the sprite is free, resets the
   enemy's state byte to its initial value. */
void tick_enemy_state_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			io_write8(enemy + 0x75u, 6u);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing toward the player; if outside a window it resets the enemy's state,
   otherwise it copies the facing byte and enters the mounted-shooting state. */
void enemy_window_check_and_shoot(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	check_group_in_window(enemy, &d6, &ignored, &carry);
	if (carry == 0u)
		io_write8(enemy + 0x75u, 6u);
	else
	{
		d7 = io_read8(enemy + 0x28u);
		io_write8(enemy + 0x26u, d7);
		io_write8(enemy + 0xA6u, d7);
		io_write8(enemy + 0x126u, d7);
		io_write8(enemy + 0x13u, 0x2Bu);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x75u, 3u);
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_speed_component = (*p_speed_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* If the object has not left, dispatches its state to the mounted rider sprite check or the mounted
   horse draw. */
void mounted_rider_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t x_position = *p_x_position;
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			mounted_rider_sprite_check((uint16_t)x_position, y_position, *p_tile_number, object, p_tile_line, p_y_distance, &updated_x_position, p_mount);
			break;
		case 1:
			mounted_horse_draw(object, &x_position, p_tile_number, p_tile_line, p_y_distance, &updated_x_position, p_mount);
			break;
		}
	}
	*p_x_position = x_position;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted rider's position, flips the rider on a miss, or attaches
   the rider to the mount and sets its state on a hit. */
void mounted_rider_sprite_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a5 = 0, d6 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	refresh_sprite_visibility(rider);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &ignored, &ignored_2);
	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, &d6, &y_position_2, &a5, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(rider);
	else if ((uint8_t)r76 != 0xFu)
		mounted_check_sprite_collision(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &d6, &a5);
	else
	{
		io_write32(rider + 0x40u, a5);
		io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xCFu);
		io_write8(a5 + 0x31u, 2u);
		io_write8(a5 + 0x34u, 0u);
		d7 = io_read8(a5 + 0x26u);
		io_write8(rider + 0x26u, d7);
		io_write8(rider + 0xA6u, d7);
		io_write8(rider + 0x126u, d7);
		io_write8(rider + 0x13u, 0x12u);
		io_write8(rider + 0x16u, 0u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x75u, 0u);
		compute_rider_mount_offset(rider, p_y_distance, &d6, &a5);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_mount = a5;
}

/* Computes the rider's position on the mount from the mount's facing and movement, stores the result,
   and returns the facing index, x position, and mount object. */
void compute_rider_mount_offset(uint32_t object, uint32_t *p_facing_index, uint32_t *p_rider_x, uint32_t *p_mount)
{
	uint16_t d5 = 0, d7 = 0, rider_x = 0;
	uint32_t facing_index = 0, mount = 0;

	mount = io_read32(object + 0x40u);
	mem_write32(mount + 0x40u, object);
	d5 = (uint16_t)((uint32_t)((uint8_t)(io_read8(object + 0x26u) + 8u) >> 4) << 1);
	rider_x = (uint16_t)((int8_t)data_0483b4[d5] + mem_read16(mount + 0x50u));
	d7 = (uint16_t)((int8_t)rom_0483B5[d5] + mem_read16(mount + 0x54u));
	io_write16(object + 0x50u, rider_x);
	io_write16(object + 0x54u, d7);
	facing_index = io_read8(object + 0x26u);
	facing_index = facing_index >> 4;
	io_write8(object + 6u, data_0483d4[facing_index]);
	r79 = facing_index;
	r82 = rider_x;
	*p_facing_index = facing_index;
	*p_rider_x = (*p_rider_x & 0xFFFF0000u) | rider_x;
	*p_mount = mount;
}

/* Draws a mounted horse by dispatching its state to the horse update routine and computing the rider's
   offset position on the mount, writing back the resulting facing index and y position. */
void mounted_horse_draw(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_mount)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint16_t speed_y = (uint16_t)*p_speed_y;
	uint32_t d5 = 0, d6 = 0;

	dispatch_horse_state(speed_x, speed_y, horse, p_x_position, p_y_position, p_tile_line);
	compute_rider_mount_offset(horse, &d5, &d6, p_mount);
	*p_speed_x = d5;
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Reads the horse's state byte and dispatches to the window-clear check, the jump update, or the
   mounted-enemy sprite update. */
void dispatch_horse_state(uint16_t speed_x, uint16_t speed_y, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(horse + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		check_group_window_clear_state(horse);
		return;
	case 4:
		update_horse_jump_state(speed_x, speed_y, d7, horse, p_x_position, p_y_position, p_speed_flag);
		return;
	case 8:
		update_mounted_enemy_sprite(horse);
		return;
	}
}

/* Tests whether the group is inside a window region and, if so, clears its state byte at offset 0x72 and
   advances a timer. */
void check_group_window_clear_state(uint32_t group_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	check_group_in_window(group_object, &ignored, &ignored_2, &carry);
	if (carry)
	{
		io_write8(group_object + 0x72u, 0u);
		io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	}
}

/* Ticks a hold timer on the horse; each frame computes sprite speeds and advances the state byte when
   the sprite is not yet free. */
void update_horse_jump_state(uint32_t speed_x, uint32_t speed_y, uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(horse + 0x72u) != 0u)
	{
		t1 = io_read8(horse + 0x72u);
		io_write8(horse + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
			if (io_read8(sprite + 0x12u) != 0u)
				io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
		}
		return;
	}
	compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
	if (io_read8(sprite + 0x12u) != 0u)
		io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
}

/* Steps the mounted enemy's sprite frame, copies the facing to linked sprites, checks window proximity
   to adjust the animation, and decrements the state counter. */
void update_mounted_enemy_sprite(uint32_t enemy)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0, frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &ignored_2, &ignored_3, &frame_index);
	io_write8(a4 + 0x27u, io_read8(a4 + 0x28u));
	io_write8(a4 + 0x29u, 0x10u);
	frame_index = step_group_sprite_frame(frame_index, a4);
	io_write8(enemy + 0x26u, frame_index);
	io_write8(enemy + 0xA6u, frame_index);
	io_write8(enemy + 0x126u, frame_index);
	io_write8(enemy + 0x13u, 0x12u);
	io_write8(enemy + 0x16u, 0u);
	a5 = io_read32(enemy + 0x40u);
	mem_write8(a5 + 0x26u, frame_index);
	mem_write8(a5 + 0xA6u, frame_index);
	mem_write8(a5 + 0x126u, frame_index);
	mem_write8(a5 + 0x13u, 0u);
	mem_write8(a5 + 0x16u, 0u);
	if (mem_read8(a5 + 0x31u) == 2u)
	{
		check_group_in_window(enemy, &ignored_3, &ignored, &carry);
		if (carry == 0u)
		{
			io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) - 1u);
			io_write8(enemy + 0x72u, 8u);
			return;
		}
		t1 = io_read8(enemy + 0x27u) - io_read8(enemy + 0x26u);
		d7 = t1;
		if ((int8_t)t1 < 0)
			d7 = (uint8_t)(0u - d7);
		if (d7 <= 0x20u)
		{
			io_write8(enemy + 0x13u, 0x13u);
			io_write8(enemy + 0x16u, 0u);
			mem_write8(io_read32(enemy + 0x40u) + 0x31u, 3u);
		}
	}
	io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) - 1u);
	io_write8(enemy + 0x72u, 8u);
}

/* Checks for a sprite collision at the dismounting rider's position and transitions the rider to
   landing, falling, or a direction-based state on a hit. */
void dismount_rider_sprite_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, &ignored);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
		r76 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(rider + 0x13u, 1u);
		io_write8(rider + 0x16u, 0u);
		io_write8(rider + 6u, 0x20u);
		io_write8(rider + 0x86u, 0x20u);
		io_write8(rider + 0x106u, 0x20u);
		io_write8(rider + 3u, io_read8(rider + 3u) | 0x30u);
		*p_tile_line = (*p_tile_line & ~0xFFu) | 0x40u;
		io_write8(rider + 0x26u, *p_tile_line);
		io_write8(rider + 0xA6u, *p_tile_line);
		io_write8(rider + 0x126u, *p_tile_line);
		*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(*p_mount + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - io_read16(rider + 0x76u));
		r79 = *p_y_distance;
		object = rider;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_tile_line, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		set_object_state_six(rider);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_high = (uint16_t)(r67 & 0xFFFFu);
		y_low = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, p_mount);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		reset_object_script_state(rider);
		return;
	}
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 3:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_from_direction((uint16_t)*p_tile_line, rider);
		return;
	case 1:
		set_object_state_facing_right(rider);
		return;
	case 2:
		set_object_state_facing_left(rider);
		return;
	case 4:
		set_object_state_two(rider);
		return;
	case 5:
		set_object_state_seventeen(rider);
		return;
	case 6:
		clear_object_data();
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
		set_object_state_one(rider);
		return;
	case 8:
		reset_mount_rider_data();
		return;
	}
}

/* Clears the mount's rider-related data fields to zero. */
void reset_mount_rider_data(void)
{
}

/* Reads the object's state byte and dispatches to the matching rider handler for movement, knockback,
   collision or ground snapping. */
void rider_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(object + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		handle_rider_movement(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		handle_rider_knockback(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_sprite_movement_collision(x_position, tile_number, object, extend, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_ground_and_snap_object(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		rider_flip_and_timer((uint8_t)x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks the rider's map and sprite collisions each frame and changes the rider's movement state,
   playing a sound and bouncing it off obstacles when it hits something. */
void handle_rider_movement(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_offset = *p_y_offset;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0, sound_byte = 0;
	uint16_t d7 = 0;
	uint32_t d7_3 = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	d7 = io_read16(object + 0x22u);
	if (d7 == 0x15u || d7 == 0x16u)
	{
		io_write8(object + 0x2Au, 0x28u);
		io_write8(object + 0x73u, 0u);
	}
	else if (unk_104300 == 4u || (io_read8(object + 2u) & 0x20u) == 0u)
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
		y_offset = (uint16_t)x_position;
		r82 = y_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_offset, &y_position_2, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		y_offset = (y_offset & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r82, 1u, extend, 8);
		d7_2 = io_read8(object + 0x6Fu) & 0xFu;
		if (d7_2 == 3u)
		{
			io_write8(object + 0x2Au, 0x22u);
			io_write8(object + 0x73u, 0u);
			r82 = y_offset;
		}
		else if ((uint8_t)y_offset == 0u || d7_2 != 4u)
		{
			if (d7_2 == 5u)
			{
				io_write8(object + 0x2Au, 0x24u);
				io_write8(object + 0x73u, 0u);
				r82 = y_offset;
			}
			else
			{
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write8(object + 2u, io_read8(object + 2u) & ~8u);
				io_write8(object + 0x2Bu, 0u);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				d7_2 = 0x40u;
				if ((io_read8(object + 0x6Fu) & 0x80u) == 0u)
					d7_2 = (uint8_t)(0u - d7_2);
				io_write8(object + 0x26u, d7_2);
				io_write8(object + 0xA6u, d7_2);
				io_write8(object + 0x126u, d7_2);
				io_write8(object + 0x75u, 0u);
				y_offset = (uint16_t)x_position;
				r82 = y_offset;
				d7_3 = y_position;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_offset, &d7_3, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry)
				{
					d7_3 = generate_random_seed(d7_3);
					if ((uint8_t)d7_3 >= 0x60u)
					{
						collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
						collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
						r76 = collision_tile;
						io_write8(object + 0x75u, collision_tile);
						d7 = io_read16(object + 0x54u);
						carry = d7 < 0x18u;
						extend = carry;
						io_write8(object + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7 - 0x18u), 4u, extend, 16));
					}
				}
				sound_byte = 0x67u;
				queue_or_play_sound(sound_byte, 0u);
				io_write8(object + 0x13u, 0x20u);
				io_write8(object + 0x16u, 0u);
			}
		}
		else
		{
			io_write8(object + 0x2Au, 0x23u);
			io_write8(object + 0x73u, 0u);
			r82 = y_offset;
		}
	}
	else
	{
		io_write8(object + 0x2Au, 0x2Au);
		io_write8(object + 0x73u, 0u);
	}
	*p_collision_tile = collision_tile;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | (y_offset & 0xFFFFu);
}

/* Checks the rider's map collision and, when the knockback flag is set, launches the rider upward or
   forward at a fixed angle and speed. */
void handle_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_result_speed, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		if ((io_read8(object + 0x6Fu) & 0xFu) == 5u)
		{
			io_write8(object + 0x75u, 0u);
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
			object_2 = object;
			*p_result_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			r79 = y_distance;
			object_2 = object;
			*p_result_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's movement by checking map and sprite collisions, updating direction and speed,
   and stopping movement when blocked. */
void resolve_sprite_movement_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_direction, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t speed = *p_speed;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		*p_speed = speed;
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_direction, p_speed, p_frame_counter, p_target_slot);
		return;
	}
	if (io_read8(object + 0x75u) != 0u && io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, object);
		*p_speed = speed;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_direction, &speed, p_frame_counter, p_target_slot);
	if (unk_104300 == 4u && (int16_t)io_read16(object + 0x54u) < 0x10)
	{
		io_write16(object + 0x54u, 0x10u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		r79 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_direction, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_direction;
	if (carry == 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
	{
		if ((uint8_t)r76 == 4u)
		{
			io_write8(object + 0x13u, 0x21u);
			io_write8(object + 0x16u, 0u);
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		r79 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 >= 8u || (uint8_t)r76 == 5u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
	{
		io_write16(object + 0x78u, 0u);
		saved_r76 = r76;
		stack = (speed & ~0xFFu) | (r79 & 0xFFu);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = *p_frame_counter;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_direction, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_direction == 3u || (uint8_t)*p_collision_direction == 6u))
		{
			*p_collision_direction = (int16_t)saved_r76;
			r76 = *p_collision_direction;
			speed = (int16_t)stack;
			r79 = speed;
			*p_speed = speed;
			return;
		}
		*p_collision_direction = (int16_t)saved_r76;
		r76 = *p_collision_direction;
		speed = (int16_t)stack;
		r79 = speed;
		if ((uint8_t)r76 == 4u)
		{
			io_write8(object + 0x13u, 0x21u);
			io_write8(object + 0x16u, 0u);
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		r79 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if (io_read8(object + 0x75u) != 0u && (r76 & 0x400u) != 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 == 4u)
	{
		io_write8(object + 0x13u, 0x21u);
		io_write8(object + 0x16u, 0u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_collision_direction &= ~0xFFu;
	speed = (speed & ~0xFFFFu) | 0x240u;
	r79 = speed;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
	*p_speed = speed;
}

/* Checks for a map collision below the object and snaps it onto the ground, resetting its vertical
   state, when it is falling or close enough to the surface. */
void check_ground_and_snap_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint16_t sprite_flags = 0;
	uint32_t count = 0, y_position = 0;
	uint16_t stack = 0;

	count = (uint16_t)x_position;
	r82 = count;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &y_distance, &count, p_target_slot);
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		if (unk_104300 != 4u || (int16_t)io_read16(object + 0x54u) >= 0x10)
		{
			count = (uint16_t)x_position;
			r82 = count;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &count, &y_position, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(object + 0x7Au, 0u);
					io_write16(object + 0x78u, 0u);
					io_write16(object + 0x7Eu, 0u);
					io_write16(object + 0x7Cu, 0u);
					io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
					io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x74u, 0x3Fu);
				}
				else if ((uint8_t)r76 < 8u && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
					{
						stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
						count = (uint16_t)x_position;
						r82 = count;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &count, &y_position, p_target_slot, &carry, &extend);
						r76 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)r76 != 3u && (uint8_t)r76 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
							io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
							io_write16(object + 0x7Au, 0u);
							io_write16(object + 0x78u, 0u);
							io_write16(object + 0x7Eu, 0u);
							io_write16(object + 0x7Cu, 0u);
							io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
							io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
							io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
							io_write16(object + 0x74u, 0x3Fu);
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
						}
					}
					else
					{
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						io_write16(object + 0x7Au, 0u);
						io_write16(object + 0x78u, 0u);
						io_write16(object + 0x7Eu, 0u);
						io_write16(object + 0x7Cu, 0u);
						io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
						io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						io_write16(object + 0x74u, 0x3Fu);
					}
				}
			}
		}
		else
		{
			io_write16(object + 0x54u, 0x10u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x74u, 0x3Fu);
		}
	}
	*p_y_distance = y_distance;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Updates the rider's map collision animation flags and then checks for a sprite collision to flip the
   rider's facing direction and decrement its timer. */
void rider_flip_and_timer(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t d6 = 0, ignored = 0, sprite_flags = 0;

	d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &d6, &sprite_flags, &ignored);
	*p_tile_flags = r84 & ~0xFFFFu;
	r67 = palettes_00fff0_ADDRESS;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Checks for a sprite collision at the object's position, updates the facing-direction bit from the
   collision result, and decrements the object's timer at offset 0x74, resetting it when it reaches zero. */
void update_object_flip_and_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t tile_flags = *p_tile_flags;
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &tile_flags, p_target_slot);
	tile_flags = LINKED(tile_flags, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)tile_flags;
	tile_flags = LINKED(tile_flags, (uint16_t)tile_flags >> 4);
	tile_flags = LINKED(tile_flags, (uint16_t)(tile_flags << 1));
	tile_flags = LINKED(tile_flags, bit_masks_0489b2[(uint16_t)tile_flags / 2u]);
	if ((tile_flags & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(object + 0x74u);
	io_write16(object + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object, 0u);
		io_write16(object + 6u, 0u);
	}
	r82 = tile_flags;
	*p_tile_flags = (*p_tile_flags & 0xFFFF0000u) | (tile_flags & 0xFFFFu);
}

/* Reads the object's state byte and dispatches to the matching rider handler for direction, facing,
   shooting, flag or flip-timer updates. */
void rider_direction_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_direction_collision(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_facing_clamp(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		rider_shoot_and_collide(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_check_flag_collide(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_update_flip_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction from a map check, then checks for a sprite collision and applies
   a positional offset and wave command when one is found. */
void update_rider_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	d7 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		if ((uint8_t)r76 != 0xBu)
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 2u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		push_wave_command(d7, object);
	}
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		push_wave_command(d7, object);
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's facing direction from a map check, clamps a negative offset at 0x7C, and checks
   for a sprite collision when moving backward. */
void update_rider_facing_clamp(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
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
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations, sets its state, plays a sound command, then checks for a sprite
   collision and applies a positional offset. */
void rider_shoot_and_collide(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	io_write8(object + 0x13u, 0x22u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's animations, resets a timer when a flag bit is set at offset 0x16, then checks for
   a sprite collision and applies an offset. */
void rider_check_flag_collide(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x74u, 0x3Fu);
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's animations and then updates the facing-direction flip bit and decrements the
   object's timer at offset 0x74. */
void rider_update_flip_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_tile_flags = r84 & ~0xFFFFu;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the mount object's sub-state to update rider facing, enter dismount, or mount the rider. */
void dispatch_rider_mount_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_direction_collision_update(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		rider_facing_clamp_update(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		rider_enter_dismount_state(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		set_mount_state_mounting_rider(object);
		return;
	case 4:
		update_object_direction_and_timer(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction from a map check, then checks for a sprite collision and applies
   an offset. */
void rider_direction_collision_update(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_direction_collision(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's facing direction from a map check, clamps a negative offset, and checks for a
   sprite collision when moving backward. */
void rider_facing_clamp_update(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_facing_clamp(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's animations, sets the sprite mode to 0x23, resets movement flags, and marks the
   object's state fields for a dismount transition. */
void rider_enter_dismount_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	io_write8(object + 0x13u, 0x23u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	io_write8(object + 0x106u, 2u);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* When the mount is mounting, advances the rider's animation frame and sets the rider's facing to a
   fixed value. */
void set_mount_state_mounting_rider(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x74u, 0x3Fu);
	}
}

/* Sets the tile flags to the upper half of the global position register and updates the object's facing
   direction and timer. */
void update_object_direction_and_timer(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	*p_tile_flags = r84 & ~0xFFFFu;
	update_object_flip_and_timer(direction, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the rider object's spawn-phase sub-state to spawn the horse, resolve landing, or check
   ground. */
void dispatch_rider_spawn_phase(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;

	d7 = (uint16_t)(int8_t)io_read8(object + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		spawn_horse_rider(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		update_rider_direction_and_dismount(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_enemy_platform_landing(x_position, tile_number, object, extend, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 12:
		check_ground_and_update_flags(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 16:
		rider_collision_state_update((uint8_t)x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Resets the horse's state and facing, checks for a sprite collision, plays a sound, enqueues a wave
   command, and optionally sets a rider animation state on the horse. */
void spawn_horse_rider(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
	io_write8(horse + 2u, io_read8(horse + 2u) & ~8u);
	io_write8(horse + 0x2Bu, 0u);
	io_write16(horse + 0x7Au, 0u);
	io_write16(horse + 0x78u, 0u);
	io_write16(horse + 0x7Eu, 0u);
	io_write16(horse + 0x7Cu, 0u);
	d7 = 0x40u;
	if ((io_read8(horse + 0x6Fu) & 0x80u) == 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(horse + 0x26u, d7);
	io_write8(horse + 0xA6u, d7);
	io_write8(horse + 0x126u, d7);
	io_write8(horse + 0x75u, 0u);
	d6 = (uint16_t)x_position;
	r82 = d6;
	d7_2 = y_position;
	check_sprite_collision(tile_number, horse, 0u, &tile_result, p_y_distance, &d6, &d7_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry)
	{
		d7_2 = generate_random_seed(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			tile_result = (tile_result & ~0xFFFFu) | (r76 & 0x400u);
			tile_result = (tile_result & ~0xFFFFu) | ((uint16_t)tile_result >> 8);
			r76 = tile_result;
			io_write8(horse + 0x75u, tile_result);
			d7_3 = io_read16(horse + 0x54u);
			carry = d7_3 < 0x18u;
			extend = carry;
			io_write8(horse + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
		}
	}
	d7_2 = 6u;
	queue_or_play_sound((uint8_t)d7_2, 0u);
	io_write8(horse + 0x13u, 0x24u);
	io_write8(horse + 0x16u, 0u);
	push_wave_command(d7_2, horse);
	*p_tile_result = tile_result;
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's facing direction from the map, and when the dismount flag is set, clears the rider
   state and launches the object as a projectile. */
void update_rider_direction_and_dismount(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_tile_flags, p_target_slot);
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
		*p_tile_flags = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves an enemy's landing on a platform or map tile, resetting its fall state and bouncing it upward
   when it hits a solid surface. */
void resolve_enemy_platform_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t collision_distance = *p_collision_distance;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(enemy + 0x7Cu) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		*p_collision_distance = collision_distance;
		update_map_collision_direction(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (io_read8(enemy + 0x75u) != 0u && io_read8(enemy + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(enemy + 0x54u), 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, enemy);
		*p_collision_distance = collision_distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, enemy, p_collision_tile, &collision_distance, p_frame_counter, &ignored);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &collision_distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
	{
		if ((uint8_t)r76 != 4u)
			io_write8(enemy + 0x13u, 0x25u);
		else
			io_write8(enemy + 0x13u, 0x21u);
		io_write8(enemy + 0x16u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
		r79 = collision_distance;
		object = enemy;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)r76 >= 8u || (uint8_t)r76 == 5u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)r76 == 3u || (uint8_t)r76 == 6u)
	{
		io_write16(enemy + 0x78u, 0u);
		saved_r76 = r76;
		stack = (collision_distance & ~0xFFu) | (r79 & 0xFFu);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = *p_frame_counter;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &collision_distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
		{
			*p_collision_tile = (int16_t)saved_r76;
			r76 = *p_collision_tile;
			collision_distance = (int16_t)stack;
			r79 = collision_distance;
			*p_collision_distance = collision_distance;
			return;
		}
		*p_collision_tile = (int16_t)saved_r76;
		r76 = *p_collision_tile;
		collision_distance = (int16_t)stack;
		r79 = collision_distance;
		if ((uint8_t)r76 != 4u)
			io_write8(enemy + 0x13u, 0x25u);
		else
			io_write8(enemy + 0x13u, 0x21u);
		io_write8(enemy + 0x16u, 0u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
		r79 = collision_distance;
		object = enemy;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
		*p_collision_distance = collision_distance;
		return;
	}
	if (io_read8(enemy + 0x75u) != 0u && (r76 & 0x400u) != 0u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)r76 != 4u)
		io_write8(enemy + 0x13u, 0x25u);
	else
		io_write8(enemy + 0x13u, 0x21u);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	*p_collision_tile &= ~0xFFu;
	collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
	r79 = collision_distance;
	object = enemy;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
	*p_collision_distance = collision_distance;
}

/* Checks for ground below the object and snaps it onto the surface, updating the lower half of the tile
   flags with the result. */
void check_ground_and_update_flags(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_ground_and_snap_object(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_tile_flags = (*p_tile_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's map collision animation flags and then checks for a sprite collision to flip
   facing and decrement the timer. */
void rider_collision_state_update(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	rider_flip_and_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the horse's mounted movement state to dismount, jump physics, landing check, or vertical
   speed clear. */
uint32_t horse_mounted_movement_handler(uint32_t speed_data, uint32_t horse)
{
	switch ((uint32_t)(int8_t)io_read8(horse + 0x73u))
	{
	case 0:
		return enemy_dismount_player(speed_data, horse);
	case 1:
		return handle_enemy_jump_physics(speed_data, horse);
	case 2:
		horse_landing_check(horse);
		return speed_data;
	case 3:
		horse_clear_vertical_speed(horse);
		return speed_data;
	}
	unreachable();
}

/* Reads the enemy's position and direction from its linked sprite, resets the facing to right, sets the
   dismount animation, and plays the dismount sound. */
uint32_t enemy_dismount_player(uint32_t speed_data, uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint32_t source_data = 0;

	r49 = io_read32(enemy + 0x40u);
	source_data = r49;
	speed_data = set_enemy_position_and_direction(speed_data, enemy, source_data);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	io_write8(enemy + 0x2Bu, 0u);
	io_write8(enemy + 0x26u, 0xC0u);
	io_write8(enemy + 0xA6u, 0xC0u);
	io_write8(enemy + 0x126u, 0xC0u);
	io_write8(enemy + 0x13u, 0x28u);
	io_write8(enemy + 0x16u, 0u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	return speed_data;
}

/* Sets the enemy's position and direction, and if the jump flag is set, reverses its facing, adjusts its
   velocity for a jump arc, and clears the jump flag. */
uint32_t handle_enemy_jump_physics(uint32_t coordinates, uint32_t enemy)
{
	uint8_t d7 = 0;
	uint32_t source_data = 0;

	r49 = io_read32(enemy + 0x40u);
	source_data = r49;
	coordinates = set_enemy_position_and_direction(coordinates, enemy, source_data);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x50u, io_read16(enemy + 0x50u) - 0x10u);
		io_write8(enemy + 0x5Du, 0u);
		io_write8(enemy + 0xDDu, 0u);
		io_write8(enemy + 0x15Du, 0u);
		io_write8(enemy + 6u, 0x10u);
		io_write8(enemy + 0x86u, 0x10u);
		io_write8(enemy + 0x106u, 0x10u);
		d7 = (uint8_t)(uint16_t)(0u - io_read8(enemy + 0x26u));
		io_write8(enemy + 0x26u, d7);
		io_write8(enemy + 0xA6u, d7);
		io_write8(enemy + 0x126u, d7);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write16(enemy + 0x78u, 0x300u);
		io_write16(enemy + 0x7Cu, 0x200u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
	}
	return coordinates;
}

/* Clamps the horse's vertical position and, when it has landed, stops the jump and advances the
   animation state. */
void horse_landing_check(uint32_t horse)
{
	if ((int16_t)io_read16(horse + 0x7Cu) < -0x700)
	{
		io_write16(horse + 0x7Cu, 0xF900u);
		io_write16(horse + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(horse + 0x7Cu) < 0 && (int16_t)io_read16(horse + 0x54u) <= 0x40)
	{
		io_write16(horse + 0x54u, 0x40u);
		io_write16(horse + 0x7Au, 0xFFE0u);
		io_write16(horse + 0x7Eu, 0u);
		io_write16(horse + 0x7Cu, 0u);
		io_write8(horse + 0x16u, io_read8(horse + 0x16u) & ~4u);
		io_write8(horse + 0x96u, io_read8(horse + 0x96u) & ~4u);
		io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
	}
}

/* Clears the horse's vertical speed and position when the vertical speed goes negative. */
void horse_clear_vertical_speed(uint32_t horse)
{
	if ((int16_t)io_read16(horse + 0x78u) < 0)
	{
		io_write16(horse + 0x7Au, 0u);
		io_write16(horse + 0x78u, 0u);
	}
}

/* Updates the horse each frame: if its rider is in state one it forces a dismount, otherwise it sets the
   rider's position, checks for a dismount trigger, and dispatches the horse's walk or wave action. */
void update_mounted_horse(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t a1 = 0, left_caller = 0;

	a1 = io_read32(horse + 0x40u);
	if (mem_read8(a1 + 0x2Au) == 1u)
	{
		io_write8(horse + 0x60u, io_read8(horse + 0x60u) & 0x3Fu);
		io_write8(horse + 0x2Au, 0x28u);
		io_write8(horse + 0x73u, 0u);
		io_write8(horse + 0x75u, 0u);
		r49 = a1;
	}
	else
	{
		*p_new_y_position = set_enemy_position_and_direction(*p_new_y_position, horse, a1);
		left_caller = 0u;
		left_caller = enter_state_20(horse, left_caller);
		if (left_caller != 0u)
			r49 = a1;
		else
		{
			switch ((uint32_t)(int8_t)io_read8(horse + 0x73u))
			{
			case 0:
				r49 = a1;
				horse_enter_walk_state(horse);
				break;
			case 1:
				r49 = a1;
				dispatch_horse_wave_action(horse, p_x_position, &y_position, p_speed_flag, p_y_distance, p_new_y_position, p_target_slot);
				break;
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the horse's movement timers and speeds and sets the animation state to walk. */
void horse_enter_walk_state(uint32_t horse)
{
	io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
	io_write8(horse + 0x72u, 0u);
	io_write8(horse + 0x75u, 0u);
	io_write8(horse + 0x19u, 0x20u);
	io_write8(horse + 0x99u, 0x20u);
	io_write8(horse + 0x119u, 0x20u);
	io_write8(horse + 0x13u, 0x29u);
	io_write8(horse + 0x16u, 0u);
}

/* Dispatches a horse action by its state byte: checks window animation or timer, spawns wave riders, or
   clears the jump timer. */
void dispatch_horse_wave_action(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t speed_y = *p_speed_y;

	switch ((uint32_t)(int8_t)io_read8(horse + 0x75u))
	{
	case 0:
		speed_y = check_group_window_set_animation(speed_y, horse);
		break;
	case 1:
		speed_y = check_group_window_decrement_timer(speed_y, horse);
		break;
	case 2:
		horse_spawn_wave_rider(horse, p_x_position, &y_position, p_speed_flag, p_speed_x, &speed_y, p_wave_data);
		break;
	case 3:
		horse_clear_jump_timer(horse);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_speed_y = speed_y;
}

/* Tests whether the group is inside a window region and, if so, sets its animation frame from a table
   and advances a timer. */
uint32_t check_group_window_set_animation(uint32_t x_position, uint32_t group_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &carry);
	if (carry)
	{
		io_write8(group_object + 0x74u, TABLE8(data_01597c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	}
	return x_position;
}

/* Tests whether the group is inside a window region and, if so, decrements a counter; when it reaches 1
   the group's active flag is cleared and a timer advances. */
uint32_t check_group_window_decrement_timer(uint32_t x_position, uint32_t group_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(group_object, &x_position, &ignored, &carry);
	if (carry)
	{
		t1 = io_read8(group_object + 0x74u);
		io_write8(group_object + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(group_object + 0x16u, io_read8(group_object + 0x16u) & ~4u);
			io_write8(group_object + 0x96u, io_read8(group_object + 0x96u) & ~4u);
			io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
		}
	}
	return x_position;
}

/* Spawns a wave of riders on the horse by initialising a batch from the rider script table and advancing
   the spawn index. */
void horse_spawn_wave_rider(uint32_t horse, uint32_t *p_spawn_flags, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((io_read8(horse + 0x16u) & 4u) == 0u)
		return;
	io_write8(horse + 0x16u, io_read8(horse + 0x16u) & ~4u);
	io_write8(horse + 0x96u, io_read8(horse + 0x96u) & ~4u);
	d7 = (uint16_t)(int8_t)io_read8(horse + 0x72u);
	table_address = TABLE32(child_script_table_048f72, (uint32_t)(int16_t)(((d7 & ~0xFFu) | TABLE8(data_048f6a, (uint32_t)(int16_t)d7)) << 2));
	initialise_wave_batch(horse, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_spawn_flags = r64 & 0xFFu;
	io_write8(horse + 0x72u, io_read8(horse + 0x72u) + 1u);
	io_write8(horse + 0x72u, io_read8(horse + 0x72u) & 7u);
	io_write8(horse + 0x75u, io_read8(horse + 0x75u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Clears the horse's jump timer while the horse is in the jumping or rearing animation state. */
void horse_clear_jump_timer(uint32_t horse)
{
	if ((io_read8(horse + 0x16u) & 4u) != 0u)
		io_write8(horse + 0x75u, 0u);
}

/* Dispatches the horse's mounted action state to reset facing, launch projectile, rear up, rear down, or
   do nothing. */
void horse_mounted_action_handler(uint32_t horse, uint32_t *p_speed_data, uint32_t *p_direction)
{
	uint32_t speed_data = *p_speed_data;

	switch ((uint32_t)(int8_t)io_read8(horse + 0x73u))
	{
	case 0:
		reset_object_and_face_direction(horse);
		break;
	case 1:
		launch_enemy_projectile(horse, &speed_data, p_direction);
		break;
	case 2:
		horse_rear_up_check(horse);
		break;
	case 3:
		horse_rear_down_check(horse);
		break;
	case 4:
		skip_mounted_action_step();
		break;
	}
	*p_speed_data = (*p_speed_data & 0xFFFF0000u) | (speed_data & 0xFFFFu);
}

/* Resets an object's timers and speed fields, sets its facing direction from a flag byte, and plays a
   sound. */
void reset_object_and_face_direction(uint32_t object)
{
	uint8_t d7 = 0, sound_byte = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	io_write8(object + 0x2Bu, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	d7 = 0x40u;
	if ((io_read8(object + 0x6Fu) & 0x80u) == 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(object + 0x13u, 0x20u);
	io_write8(object + 0x16u, 0u);
}

/* Launches a projectile from the enemy in the direction it faces when its active flag is set, clearing
   the flag and resetting animation states. */
void launch_enemy_projectile(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t d4 = 0;
	uint32_t object = 0;

	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
		return;
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 6u, 2u);
	io_write8(enemy + 0x86u, 2u);
	io_write8(enemy + 0x106u, 2u);
	d4 = 0xF0u;
	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		d4 = (uint8_t)(0u - d4);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	speed = 0x300u;
	r79 = 0x300u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(d4, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the horse's vertical position and, when it has stopped rising, starts the rearing animation
   with upward speed. */
void horse_rear_up_check(uint32_t horse)
{
	if ((int16_t)io_read16(horse + 0x7Cu) < -0x700)
	{
		io_write16(horse + 0x7Cu, 0xF900u);
		io_write16(horse + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(horse + 0x7Cu) < 0 && (int16_t)(io_read16(horse + 0x54u) - 0x10u) <= 0x68)
	{
		io_write16(horse + 0x54u, 0x78u);
		io_write8(horse + 2u, io_read8(horse + 2u) & 0xDFu);
		io_write8(horse + 0x16u, io_read8(horse + 0x16u) & ~4u);
		io_write8(horse + 0x96u, io_read8(horse + 0x96u) & ~4u);
		io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
		io_write16(horse + 0x7Au, 0u);
		io_write16(horse + 0x78u, 0u);
		io_write16(horse + 0x7Cu, 0x180u);
		io_write16(horse + 0x7Eu, 0xFFC0u);
	}
}

/* Clamps the horse's vertical position and, when it has stopped rising, stops the rearing and returns
   the horse to standing. */
void horse_rear_down_check(uint32_t horse)
{
	if ((int16_t)io_read16(horse + 0x7Cu) < -0x700)
	{
		io_write16(horse + 0x7Cu, 0xF900u);
		io_write16(horse + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(horse + 0x7Cu) < 0 && (int16_t)(io_read16(horse + 0x54u) - 0x10u) <= 0x68)
	{
		io_write16(horse + 0x54u, 0x78u);
		io_write16(horse + 0x7Au, 0u);
		io_write16(horse + 0x78u, 0u);
		io_write16(horse + 0x7Eu, 0u);
		io_write16(horse + 0x7Cu, 0u);
		io_write8(horse + 0x16u, io_read8(horse + 0x16u) & ~4u);
		io_write8(horse + 0x96u, io_read8(horse + 0x96u) & ~4u);
		io_write8(horse + 0x73u, io_read8(horse + 0x73u) + 1u);
	}
}

/* An empty function that does nothing. */
void skip_mounted_action_step(void)
{
}

/* Sets the map lookup base from a table, then dispatches the rider's collision check by the state at
   offset 0x2A and copies the rider's hitbox offsets when it has a hitbox pointer. */
void route_rider_collision_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t d2 = 0, d7_2 = 0;
	uint32_t a6 = 0, d7 = 0;
	uint32_t t1 = 0;

	x_position = (x_position & ~0xFFFFu) | box_04912e;
	r65 = x_position;
	r67 = rom_049130;
	d2 = rom_049132;
	r70 = d2;
	y_position = (y_position & ~0xFFFFu) | rom_049134;
	r74 = y_position;
	if ((int8_t)io_read8(rider + 0x26u) < 0)
		r70 = (uint16_t)(0u - d2);
	switch (io_read8(rider + 0x2Au))
	{
	case 0:
	case 10:
	case 11:
	case 12:
	case 13:
	case 17:
	case 18:
	case 20:
	case 21:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		rider_collision_route((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 1:
		check_rider_mount_landing((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 2:
		check_rider_ground_and_collisions((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 3:
		rider_jump_fall_collision((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 4:
		horse_jump_collision_check((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 5:
		shot_environment_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 6:
		check_heavy_explosion_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 7:
		check_enemy_directional_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 8:
		dispatch_enemy_collision_phase((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 9:
		dispatch_ground_collision_phase((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 14:
		rider_state14_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 15:
		rider_state15_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_combat_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 19:
		dispatch_rider_motion_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 22:
		check_light_explosion_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 23:
		dispatch_enemy_drift_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 24:
	case 26:
		rider_collision_dispatch_state_0(rider, &x_position, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 25:
		rider_check_shot_collision_state_10((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		dispatch_rider_map_fall((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 34:
		dispatch_rider_step_update((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 35:
		dispatch_rider_position_update((uint8_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_map_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 38:
		rider_check_ground_collision((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	}
	t1 = io_read32(rider + 0x40u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = d7;
		updated_y_position = (updated_y_position & ~0xFFFFu) | io_read16(rider + 0x50u);
		r82 = updated_y_position;
		d7_2 = (uint16_t)(io_read16(rider + 0x54u) - 0x20u);
		mem_write16(a6 + 0x50u, updated_y_position);
		mem_write16(a6 + 0x54u, d7_2);
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_updated_y_position = updated_y_position;
}

/* Checks for sprite and map collisions around a rider, updates its animation and speed, and transitions
   it to the appropriate walking, landing, or idle state based on the collision result. */
void rider_collision_route(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t landing_y = *p_landing_y;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position_2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, rider, &collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		if (io_read8(rider + 0x73u) != 0u)
		{
			landing_y = (uint16_t)r70;
			r82 = landing_y;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry == 0u)
			{
				io_write8(rider + 0x2Au, 6u);
				io_write8(rider + 0x73u, 0u);
				io_write16(rider + 0x7Au, 0u);
				io_write16(rider + 0x78u, 0u);
				io_write16(rider + 0x7Eu, 0u);
				io_write16(rider + 0x7Cu, 0u);
			}
			else if ((uint8_t)r76 != 3u)
			{
				landing_y = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = landing_y;
				y_position_3 = (uint16_t)r67;
				check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &carry, &extend);
				r76 = collision_tile;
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
					switch ((uint32_t)(int8_t)r76)
					{
					case 3:
						x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
						y_position_2 = (uint16_t)(r67 & 0xFFFFu);
						speed_x = (uint16_t)(r70 & 0xFFFFu);
						y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
						check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, &collision_tile, p_y_distance, &landing_y, p_target_slot);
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
			}
			else
			{
				io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
				y_position_2 = (uint16_t)(r67 & 0xFFFFu);
				speed_x = (uint16_t)(r70 & 0xFFFFu);
				y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
				check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, &collision_tile, p_y_distance, &landing_y, p_target_slot);
			}
		}
		else
		{
			landing_y = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = landing_y;
			d7 = (uint16_t)r67;
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &d7, p_target_slot, &carry, &extend);
			r76 = collision_tile;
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
				io_write8(rider + 0x13u, 0u);
				io_write8(rider + 0x16u, 0u);
				d7 = generate_random_seed(d7);
				io_write8(rider + 0x72u, ((uint8_t)d7 >> 4) + 1u);
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_landing_y = (*p_landing_y & 0xFFFF0000u) | (landing_y & 0xFFFFu);
}

/* Checks for a valid landing tile beneath the horse; if none is found it resets the horse to state five,
   otherwise it re-checks and flips the horse's direction when the landing is still blocked. */
void check_horse_landing(uint16_t x_position, uint16_t y_position, uint16_t speed_x, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t new_y_position = 0, y_position_2 = 0;

	new_y_position = speed_x;
	r82 = new_y_position;
	y_position_2 = (uint16_t)(tile_number + 0x48u);
	r74 = tile_number;
	check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u || (uint8_t)r76 != 3u)
	{
		io_write8(horse + 0x2Au, 5u);
		io_write8(horse + 0x73u, 0u);
		io_write16(horse + 0x7Au, 0u);
		io_write16(horse + 0x78u, 0u);
		io_write16(horse + 0x7Eu, 0u);
		io_write16(horse + 0x7Cu, 0u);
	}
	else
	{
		new_y_position = (uint16_t)x_position;
		r82 = new_y_position;
		y_position_2 = y_position;
		r74 = tile_number;
		check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_result;
		if (carry == 0u)
		{
			io_write8(horse + 0x2Au, 7u);
			io_write8(horse + 0x73u, 0u);
			io_write16(horse + 0x7Au, 0u);
			io_write16(horse + 0x78u, 0u);
			io_write16(horse + 0x7Eu, 0u);
			io_write16(horse + 0x7Cu, 0u);
		}
		else
			flip_object_direction(horse);
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Negates the object's facing direction and velocity, sets its state to 1, and clears its timers. */
void flip_object_direction(uint32_t object)
{
	io_write8(object + 0x26u, 0u - io_read8(object + 0x26u));
	io_write8(object + 0xA6u, 0u - io_read8(object + 0xA6u));
	io_write8(object + 0x126u, 0u - io_read8(object + 0x126u));
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Unused: Resets the object to state 5 or jumps to an alternate state based on the flag bits, clearing
   its speed and timer fields. */
void unreached_0492fa(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		unreached_04931a(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		unreached_04932e(object);
		return;
	}
	mem_write8(object + 0x2Au, 5u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 8 and clears its timers and speed fields. */
void unreached_04931a(uint32_t object)
{
	mem_write8(object + 0x2Au, 8u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 9 and clears its timers and speed fields. */
void unreached_04932e(uint32_t object)
{
	mem_write8(object + 0x2Au, 9u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Flips the object's facing direction and velocity, setting its state to 1 and clearing its timers. */
void flip_object_direction_wrapper(uint32_t object)
{
	flip_object_direction(object);
}

/* Sets the object to walk right (state 4) or walk left (state 3) depending on the sign of its facing
   direction, and clears its timers. */
void face_right_walk_state(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 4u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object to walk left (state 3) or walk right (state 4) depending on the sign of its facing
   direction, and clears its timers. */
void face_left_walk_state(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 3u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 4u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the enemy to state 2 and clears its speed and direction fields. */
void enemy_set_walk_state(uint32_t enemy)
{
	io_write8(enemy + 0x2Au, 2u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_a(void)
{
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_b(void)
{
}

/* Sets the enemy to state 1 and clears its speed and direction fields. */
void enemy_set_idle_state(uint32_t enemy)
{
	io_write8(enemy + 0x2Au, 1u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
}

/* Sets the enemy to state 38 and clears its speed and direction fields. */
void enemy_set_special_state(uint32_t enemy)
{
	io_write8(enemy + 0x2Au, 0x26u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
}

/* Checks for a valid platform landing beneath the rider and sets its state accordingly, resetting
   velocity fields when no landing surface is found. */
void check_rider_mount_landing(uint16_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	tile_number = (uint16_t)((tile_number & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(tile_number, y_position, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((tile_number & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_new_y_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_result;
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
		*p_tile_result = (*p_tile_result & ~0xFFu) | io_read8(rider + 0x26u);
		a4 = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_new_y_position = set_sprite_direction_vector((uint8_t)*p_tile_result, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_new_y_position;
	y_position_2 = (uint16_t)((*p_collision_tile & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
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
		tile_number = (uint16_t)((tile_number & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		speed_x = (uint16_t)(r70 & 0xFFFFu);
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r74 & 0xFF00u);
		check_horse_landing(tile_number, y_position, speed_x, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((tile_number & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_new_y_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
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
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 0:
		aim_at_sprite_from_window_wrapper((uint8_t)tile_number, rider, p_collision_tile, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_wrapper(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Unused: Decides between aiming at a sprite, jumping, or falling based on a random roll and state
   flags. */
void unreached_04947a(uint8_t aim_angle, uint32_t found_flags, uint16_t state_flags, uint32_t random_seed, uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	random_seed = (random_seed & ~0xFFu) | mem_read8(object + 0x51u);
	random_seed = random_seed & ~0xE0u;
	if ((uint8_t)random_seed < 0x1Eu)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	random_seed = generate_random_seed(random_seed);
	if ((uint8_t)random_seed >= 0x40u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)random_seed >= 0x20u)
	{
		if ((state_flags & 0x200u) != 0u)
		{
			unreached_04931a(object);
			return;
		}
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((state_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_04932e(object);
}

/* Checks whether the enemy is in a window, transitions to state 0x18 if not, then searches for the
   closest sprite to aim at. */
void aim_at_sprite_from_window(uint16_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(enemy, &target_y, &ignored, &carry);
	if (carry == 0u || io_read32(enemy + 0x40u) == 0u)
	{
		aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (r65 & 0xFF00u));
		check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	}
	else if (io_read8(enemy + 0x72u) == 0u)
	{
		io_write8(enemy + 0x2Au, 0x18u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (r65 & 0xFF00u));
		check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	}
	else
	{
		t1 = io_read8(enemy + 0x72u);
		io_write8(enemy + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(enemy + 0x2Au, 0x18u);
			io_write8(enemy + 0x73u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
			aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (r65 & 0xFF00u));
			check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Checks a rider's ground contact and sprite collisions, setting the rider's state to idle, walk, aim or
   flip facing based on what was found. */
void check_rider_ground_and_collisions(uint16_t direction, uint32_t rider, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	direction = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(direction, y_position, *p_tile_number, rider, p_collision_tile, p_collision_distance, p_collision_y, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_collision_y;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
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
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(rider + 0x13u, 2u);
		io_write8(rider + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(rider + 0x26u);
		a4 = rider;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_collision_distance;
		*p_collision_y = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, a4);
		return;
	}
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_collision_y;
	y_position_2 = (uint16_t)((*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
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
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_collision_y;
		y_position_2 = (uint16_t)(((*p_tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 == 3u)
		{
			*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_collision_y;
			y_position_2 = (uint16_t)r67;
			check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry)
			{
				enemy_flip_facing_walk(rider);
				return;
			}
			io_write8(rider + 0x2Au, 7u);
			io_write8(rider + 0x73u, 0u);
			io_write16(rider + 0x7Au, 0u);
			io_write16(rider + 0x78u, 0u);
			io_write16(rider + 0x7Eu, 0u);
			io_write16(rider + 0x7Cu, 0u);
			return;
		}
		io_write8(rider + 0x2Au, 0x16u);
		io_write8(rider + 0x73u, 0u);
		io_write16(rider + 0x7Au, 0u);
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		return;
	}
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_collision_y;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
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
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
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
		enemy_set_special_state(rider);
		return;
	case 3:
		enemy_flip_facing_walk_wrapper(rider);
		return;
	case 4:
		horse_aim_at_sprite((uint8_t)direction, rider, p_tile_number, p_collision_distance, p_collision_y, p_target_slot);
		return;
	}
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk(uint32_t enemy)
{
	io_write8(enemy + 0x26u, 0u - io_read8(enemy + 0x26u));
	io_write8(enemy + 0xA6u, 0u - io_read8(enemy + 0xA6u));
	io_write8(enemy + 0x126u, 0u - io_read8(enemy + 0x126u));
	io_write8(enemy + 0x2Au, 2u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
}

/* Unused: Resets the object to state 0x16 or jumps to an alternate state based on the flag bits,
   clearing its speed and timer fields. */
void unreached_0495f2(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		unreached_049612(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		unreached_049626(object);
		return;
	}
	mem_write8(object + 0x2Au, 0x16u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's type byte to 0x17 and clears its animation and movement fields. */
void unreached_049612(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x17u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}
