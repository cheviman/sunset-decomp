/**
 *    Name:        game_25.c
 *    Description: the game's functions, part 25 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Sets up an explosion object with its graphic, animation speed, and initial frame. */
void init_explosion_object(uint32_t object)
{
	io_write32(object + 0x48u, 0x15800u);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write32(object + 0x48u, 0x15854u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Counts down the entity's delay timer and, when it expires and a flag bit is set, decrements the sprite
   frame timer and recomputes sprite speeds, advancing the frame counter. */
void tick_entity_delayed_sprite(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(entity + 0x72u) == 0u)
	{
		if ((io_read8(entity + 0x16u) & 4u) != 0u)
		{
			io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
			compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
			if (io_read8(sprite + 0x12u) != 0u)
				io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
		}
	}
	else
	{
		t1 = io_read8(entity + 0x72u);
		io_write8(entity + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((io_read8(entity + 0x16u) & 4u) != 0u)
			{
				io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
				compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
				if (io_read8(sprite + 0x12u) != 0u)
					io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates the window group's facing, decrements its timers, checks if it is still in the window, and
   returns the computed angle and direction components. */
void update_window_group(uint32_t group_object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = group_object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(group_object, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(group_object + 0x28u);
	if (d7 != io_read8(group_object + 0x26u))
	{
		io_write8(group_object + 0x26u, d7);
		io_write8(group_object + 0xA6u, d7);
		io_write8(group_object + 0x126u, d7);
		if (io_read8(group_object + 0x20u) == 0x31u)
			io_write8(group_object + 0x1A6u, d7);
		io_write8(group_object + 0x13u, 0x19u);
		io_write8(group_object + 0x16u, 0u);
	}
	t1 = io_read8(group_object + 0x74u);
	io_write8(group_object + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) - 1u);
	else
	{
		check_group_in_window(group_object, &d6, &ignored, &carry);
		if (carry == 0u)
			start_explosion_cleanup(group_object);
		else
			io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the explosion's animation frame and sets its active flag when the object is active. */
void advance_explosion_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Starts an explosion on an object, checking for an active explosion first, then setting the state and
   animation frame. */
void start_explosion_state(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x13u, 0x1Au);
	io_write8(object + 0x16u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Forces the explosion to its final animation frame when the object is active. */
void force_explosion_final_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x75u, 6u);
}

/* Advances the explosion's cleanup timer and resets its animation frame counter. */
void start_explosion_cleanup(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
}

/* Checks the explosion object's map collision and animation, then dispatches cleanup, state handling, or
   direction restoration based on its sub-state. */
void update_explosion_entity(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t direction = *p_direction;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			finish_explosion_cleanup(object);
			break;
		case 1:
			dispatch_entity_state_handler(object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &direction);
			break;
		case 2:
			restore_explosion_direction(object);
			break;
		}
	}
	*p_x_position = x_position;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Finishes the explosion cleanup by advancing its timer, resetting its animation frame, and clearing its
   state flags. */
void finish_explosion_cleanup(uint32_t object)
{
	uint8_t d7 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x27u, io_read8(object + 0x26u));
	d7 = 0x70u;
	io_write8(object + 0x26u, 0x70u);
	io_write8(object + 0xA6u, 0x70u);
	io_write8(object + 0x126u, 0x70u);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, d7);
	io_write8(object + 0x13u, 0x1Bu);
	io_write8(object + 0x16u, 0u);
}

/* Reads the object's state byte and dispatches the matching handler for delayed sprite, explosion, or
   enemy direction updates. */
void dispatch_entity_state_handler(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_speed, uint32_t *p_y_direction)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t y_direction = *p_y_direction;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		tick_entity_delayed_sprite(d7, object, p_direction, p_tile_number, p_collision_tile, &y_speed, &y_direction);
		break;
	case 12:
		advance_explosion_frame(object);
		break;
	case 20:
		force_explosion_final_frame(object);
		break;
	case 24:
		start_explosion_cleanup(object);
		break;
	case 0:
		init_boss_wanted_object(object);
		break;
	case 8:
		update_enemy_sprite_direction(object, &y_speed, &y_direction);
		break;
	case 16:
		start_explosion_variant(object);
		break;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (y_speed & 0xFFFFu);
	*p_y_direction = (*p_y_direction & 0xFFFF0000u) | (y_direction & 0xFFFFu);
}

/* Restores the explosion's direction and updates its sprite type based on whether it has a saved
   direction. */
void restore_explosion_direction(uint32_t object)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	io_write8(object + 0x2Au, 0xCu);
	t1 = io_read8(object + 0x27u);
	d7 = t1;
	if (t1 != 0u)
		io_write8(object + 0x2Au, 0xDu);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, d7);
}

/* Sets up a wanted-poster or boss object by writing its animation table, picking a default speed value,
   clearing its direction and animation index, and incrementing its animation frame counter. */
void init_boss_wanted_object(uint32_t object)
{
	io_write32(object + 0x48u, 0x1581Cu);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write32(object + 0x48u, 0x15870u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Updates the enemy's facing and explosion timers, checks the window region, and returns the computed
   angle and direction components. */
void update_enemy_sprite_direction(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(object, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(object + 0x28u);
	if (d7 != io_read8(object + 0x26u))
	{
		io_write8(object + 0x26u, d7);
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x126u, d7);
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, d7);
		io_write8(object + 0x13u, 0x1Cu);
		io_write8(object + 0x16u, 0u);
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(object + 0x75u, io_read8(object + 0x75u) - 1u);
	else
	{
		check_group_in_window(object, &d6, &ignored, &carry);
		if (carry == 0u)
			start_explosion_cleanup(object);
		else
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Starts an explosion on an object using a different state value, with the same explosion-cleanup check
   and animation setup. */
void start_explosion_variant(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x13u, 0x1Du);
	io_write8(object + 0x16u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Checks the rider's map collision and animation, then dispatches a hit explosion, enemy state machine,
   or boss animation start based on its sub-state. */
void process_rider_collision_substate(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint16_t y_position = 0, y_speed = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_speed = (uint16_t)(r67 & 0xFFFFu);
			collide_hit_set_explosion(x_position, y_speed, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 1:
			direction = run_enemy_state_machine(direction, object);
			break;
		case 2:
			start_boss_object_animation(object);
			break;
		}
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks sprite collision for the object, flips direction on miss, and on hit increments the hit counter
   and resets the explosion state. */
void collide_hit_set_explosion(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_component = 0, y_position = 0;

	y_component = (uint16_t)direction;
	r82 = y_component;
	y_position = y_speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_component, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x75u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
	}
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Dispatches the enemy's state by reading its state byte, running the matching explosion, speed,
   animation, or window check routine. */
uint32_t run_enemy_state_machine(uint32_t unused_data, uint32_t object)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 12:
		advance_explosion_frame(object);
		return unused_data;
	case 20:
		force_explosion_final_frame(object);
		return unused_data;
	case 24:
		start_explosion_cleanup(object);
		return unused_data;
	case 0:
		return init_window_group(unused_data, object);
	case 4:
		set_object_speed(d7, object);
		return unused_data;
	case 8:
		advance_boss_animation_frame(object);
		return unused_data;
	case 16:
		start_explosion_large(object);
		return unused_data;
	case 28:
		check_boss_reached_player(object);
		return unused_data;
	}
	unreachable();
}

/* Activates the boss object's animation by setting its active flag and resetting its animation frame
   counter to zero. */
void start_boss_object_animation(uint32_t object)
{
	io_write8(object + 0x73u, 1u);
	io_write8(object + 0x75u, 0u);
}

/* Sets up a group object's state, reads its tile from a table indexed by a global, and checks whether
   its position falls inside a window region. */
uint32_t init_window_group(uint32_t camera_x, uint32_t group)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write32(group + 0x48u, 0x15838u);
	if (io_read8(group + 0x20u) == 0x31u)
		io_write32(group + 0x48u, 0x1588Cu);
	io_write8(group + 0x36u, 0u);
	io_write8(group + 0x74u, TABLE8(data_015a1c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	check_group_in_window(group, &camera_x, &ignored, &carry);
	if (carry == 0u)
		io_write8(group + 0x74u, 1u);
	io_write8(group + 0x72u, 0u);
	io_write8(group + 0x75u, io_read8(group + 0x75u) + 1u);
	io_write8(group + 0x13u, 0x1Eu);
	io_write8(group + 0x16u, 0u);
	return camera_x;
}

/* Picks a random direction from a table and sets it on the object's speed fields, respecting the facing
   direction and a countdown timer. */
void set_object_speed(uint32_t seed, uint32_t object)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	if (io_read8(object + 0x72u) == 0u)
	{
		if ((io_read8(object + 0x16u) & 4u) == 0u)
			return;
		seed = generate_random_seed(seed);
		d7 = data_04d296[seed & 7u];
		if ((io_read8(object + 0x26u) & 0x80u) != 0u)
			d7 = (uint8_t)(0u - d7);
		io_write8(object + 0x28u, d7);
		io_write8(object + 0x26u, d7);
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x126u, d7);
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, d7);
		io_write8(object + 0x13u, 0x1Fu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((io_read8(object + 0x16u) & 4u) == 0u)
				return;
			seed = generate_random_seed(seed);
			d7 = data_04d296[seed & 7u];
			if ((io_read8(object + 0x26u) & 0x80u) != 0u)
				d7 = (uint8_t)(0u - d7);
			io_write8(object + 0x28u, d7);
			io_write8(object + 0x26u, d7);
			io_write8(object + 0xA6u, d7);
			io_write8(object + 0x126u, d7);
			if (io_read8(object + 0x20u) == 0x31u)
				io_write8(object + 0x1A6u, d7);
			io_write8(object + 0x13u, 0x1Fu);
			io_write8(object + 0x16u, 0u);
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
			return;
		}
	}
}

/* Decrements the boss object's animation frame countdown and, when it reaches one, increments the frame
   index to step to the next animation frame. */
void advance_boss_animation_frame(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Starts a large explosion on an object using a different state and animation table, with the same
   explosion-cleanup check. */
void start_explosion_large(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x13u, 0xBu);
	io_write8(object + 0x16u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 7u);
		io_write8(object + 0x74u, TABLE8(data_015a1c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* When the boss object's flag bit 2 is set (it has reached the player), starts its attack animation,
   clears its direction, and sets its state to 0x1E. */
void check_boss_reached_player(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0u);
		io_write8(object + 0x13u, 0x1Eu);
		io_write8(object + 0x16u, 0u);
	}
}

/* Dispatches the rider's motion sub-state to landing, knockback, sprite collision, ground snap, or
   platform contact. */
void dispatch_rider_motion_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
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
		process_rider_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 4:
		update_rider_knockback(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_motion_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		snap_object_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 16:
		update_rider_platform_contact((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	}
}

/* Processes the rider object's landing on a surface, checking map and sprite collisions and
   transitioning its state to land, fall, or slide depending on the current action. */
void process_rider_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_y_position = *p_updated_y_position;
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
		updated_y_position = (uint16_t)x_position;
		r82 = updated_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		r82 = m68k_shift(M68K_ROXR, (uint8_t)r82, 1u, extend, 8);
		d7_2 = io_read8(object + 0x6Fu) & 0xFu;
		if (d7_2 == 3u)
		{
			io_write8(object + 0x2Au, 0x22u);
			io_write8(object + 0x73u, 0u);
		}
		else if (d7_2 == 5u)
		{
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			io_write8(object + 0x2Au, 0x24u);
			io_write8(object + 0x73u, 0u);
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
			updated_y_position = (uint16_t)x_position;
			r82 = updated_y_position;
			d7_3 = y_position;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_y_position, &d7_3, p_target_slot, &carry, &extend);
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
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			io_write8(object + 0x13u, 0x20u);
			io_write8(object + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(object + 0x2Au, 0x2Au);
		io_write8(object + 0x73u, 0u);
	}
	*p_collision_tile = collision_tile;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Unused: Sets the object's type byte to 0x23 and clears its active flag, likely a reset or removal path
   that is never reached. */
void unreached_04d412(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x23u);
	mem_write8(object + 0x73u, 0u);
}

/* Updates the rider's map collision and applies a knockback velocity vector upward when the object is in
   a knocked-back state. */
void update_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_speed, p_target_slot);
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
			*p_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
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
			*p_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's collision with the map and other sprites, stopping it or bouncing it back with a
   forced direction vector when it hits a solid tile. */
void resolve_motion_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t distance = *p_distance;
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
		*p_distance = distance;
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (io_read8(object + 0x75u) != 0u && io_read8(object + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(object + 0x54u), 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, object);
		*p_distance = distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &distance, p_frame_counter, p_target_slot);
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
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		r79 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_distance = distance;
		return;
	}
	if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
	{
		if ((uint8_t)r76 == 4u)
		{
			io_write8(object + 0x13u, 0x21u);
			io_write8(object + 0x16u, 0u);
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		r79 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	if ((uint8_t)r76 >= 8u || (uint8_t)r76 == 5u)
	{
		*p_distance = distance;
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		if (unk_104300 == 5u && unk_106032 >= 0x9E0u)
		{
			*p_distance = distance;
			return;
		}
	}
	else if ((uint8_t)r76 != 6u)
	{
		if (io_read8(object + 0x75u) != 0u && (r76 & 0x400u) != 0u)
		{
			*p_distance = distance;
			return;
		}
		if ((uint8_t)r76 == 4u)
		{
			io_write8(object + 0x13u, 0x21u);
			io_write8(object + 0x16u, 0u);
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		r79 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	io_write16(object + 0x78u, 0u);
	saved_r76 = r76;
	stack = (distance & ~0xFFu) | (r79 & 0xFFu);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	y_position = 0xFFE8u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
	{
		*p_collision_tile = (int16_t)saved_r76;
		r76 = *p_collision_tile;
		distance = (int16_t)stack;
		r79 = distance;
		*p_distance = distance;
		return;
	}
	*p_collision_tile = (int16_t)saved_r76;
	r76 = *p_collision_tile;
	distance = (int16_t)stack;
	r79 = distance;
	if ((uint8_t)r76 == 4u)
	{
		io_write8(object + 0x13u, 0x21u);
		io_write8(object + 0x16u, 0u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_collision_tile &= ~0xFFu;
	distance = (distance & ~0xFFFFu) | 0x240u;
	r79 = distance;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
	*p_distance = distance;
}

/* Checks for a map collision and then a sprite collision to detect ground landing, snaps the object to
   the surface, clears its vertical state, and increments its landing counter. */
void snap_object_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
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

/* Updates the rider's map collision animations and checks for contact with a platform surface. */
void update_rider_platform_contact(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t d6 = 0, ignored = 0, sprite_flags = 0;

	d6 = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = d6;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &d6, &sprite_flags, &ignored);
	*p_speed = r84 & ~0xFFFFu;
	r67 = palettes_00fff0_ADDRESS;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}

/* Checks for a sprite collision at the object's position, sets or clears the object's contact flag from
   the platform data, decrements the platform timer, and resets the object when the timer expires. */
void check_object_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint32_t platform_flags = *p_platform_flags;
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint16_t t1 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &platform_flags, p_target_slot);
	platform_flags = LINKED(platform_flags, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)platform_flags;
	platform_flags = LINKED(platform_flags, (uint16_t)platform_flags >> 4);
	platform_flags = LINKED(platform_flags, (uint16_t)(platform_flags << 1));
	platform_flags = LINKED(platform_flags, data_04d71c[(uint16_t)platform_flags / 2u]);
	if ((platform_flags & shl32(1u, (int)(d7 & 0xFu))) != 0u)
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
	r82 = platform_flags;
	*p_platform_flags = (*p_platform_flags & 0xFFFF0000u) | (platform_flags & 0xFFFFu);
}

/* Dispatches the rider's action sub-state to landing, ground check, shooting, state update, or platform
   contact. */
void dispatch_rider_action_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		resolve_rider_map_direction(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_ground_below(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		rider_shoot_and_check_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_update_state_and_check(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_check_platform_contact(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks map direction and sprite collision for a rider, snaps position to the ground on a hit, or
   nudges the rider upward and resets velocities when airborne. */
void resolve_rider_map_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	d7 = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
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

/* Checks map direction and resets velocity when the rider's vertical speed is too negative, then checks
   sprite collision to land the rider on a surface. */
void rider_check_ground_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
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

/* Updates rider animations, plays a gunshot sound, and checks for a sprite collision to apply an offset
   from the hit target. */
void rider_shoot_and_check_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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

/* Updates rider animations, sets a platform contact flag when a state bit is active, and checks for a
   sprite collision to apply an offset. */
void rider_update_state_and_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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

/* Updates rider animations and checks for platform contact beneath the rider, storing the platform flags
   and target slot. */
void rider_check_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_platform_flags = r84 & ~0xFFFFu;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_platform_flags, p_target_slot);
}

/* Unused: Dispatches the rider's sub-state at offset 0x73 to the landing check, ground check, disembark
   state, boss hit animation, or platform contact handler. */
void unreached_04d824(uint8_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t rider, uint8_t sr_system)
{
	switch ((uint32_t)(int8_t)mem_read8(rider + 0x73u))
	{
	case 0:
		check_rider_landing_for_system(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 1:
		check_rider_ground(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 2:
		rider_set_disembark_state(x_position, tile_number, collision_tile, y_distance, rider);
		return;
	case 3:
		update_boss_hit_animation(rider);
		return;
	case 4:
		check_rider_platform_contact(x_position, tile_number, collision_tile, y_distance, platform_flags, rider, sr_system);
		return;
	}
}

/* Checks whether the rider lands on a surface for the given system, passing through the collision and
   distance values. */
void check_rider_landing_for_system(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t rider, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	resolve_rider_map_direction(x_position, y_position, tile_number, rider, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Combines the high byte of the x position with the given low byte and calls rider_check_ground_below to
   test the rider's landing surface. */
void check_rider_ground(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_check_ground_below(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Updates rider animations and sets the object's animation and state fields to transition the rider to a
   disembarking or walking state. */
void rider_set_disembark_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	mem_write8(object + 0x13u, 0x23u);
	mem_write8(object + 0x16u, 0u);
	mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
	mem_write8(object + 6u, 2u);
	mem_write8(object + 0x86u, 2u);
	mem_write8(object + 0x106u, 2u);
}

/* When the boss object's flag bit 2 is set, increments its hit-state counter and resets its animation
   frame timer to trigger the hit reaction animation. */
void update_boss_hit_animation(uint32_t object)
{
	if ((mem_read8(object + 0x16u) & 4u) != 0u)
	{
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		mem_write16(object + 0x74u, 0x3Fu);
	}
}

/* Checks whether the rider's object is standing on a platform and updates the collision tile, vertical
   distance, and platform flags. */
void check_rider_platform_contact(uint8_t direction, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t object, uint8_t sr_system)
{
	uint32_t ignored = 0;

	check_object_platform_contact(direction, tile_number, object, sr_system, &collision_tile, &y_distance, &platform_flags, &ignored);
}

/* Reads the rider's sub-state from offset 0x73 and dispatches to the explosion init, dismount, sprite
   collision, ground snap, or platform update handler. */
void dispatch_rider_substate_group(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_speed = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_speed = (uint16_t)(r67 & 0xFFFFu);
		collide_hit_init_explosion(x_position, y_speed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		handle_rider_dismount(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		resolve_substate_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		snap_rider_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 16:
		update_rider_platform((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Resets the object's timers and facing, checks sprite collision, randomly selects a hit effect when one
   is found, and enqueues a wave command. */
void collide_hit_init_explosion(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;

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
	io_write8(object + 0x75u, 0u);
	d6 = (uint16_t)direction;
	r82 = d6;
	d7_2 = y_speed;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &d6, &d7_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		d7_2 = generate_random_seed(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
			collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
			r76 = collision_tile;
			io_write8(object + 0x75u, collision_tile);
			d7_2 = io_read16(object + 0x54u);
			carry = d7_2 < 0x18u;
			extend = carry;
			io_write8(object + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_2 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(object + 0x13u, 0x24u);
	io_write8(object + 0x16u, 0u);
	push_wave_command(d7_2, object);
	*p_collision_tile = collision_tile;
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions and handles dismounting by clearing vertical
   state and resetting movement when the dismount flag is set. */
void handle_rider_dismount(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_landing_count, p_target_slot);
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
		*p_landing_count = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's map and sprite collisions, pushing it off ledges or into a knockback state when
   it hits a solid tile. */
void resolve_substate_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t speed = *p_speed;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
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
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_speed, p_frame_counter, p_target_slot);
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
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &speed, p_frame_counter, &ignored);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	r82 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 == 0xBu || (uint8_t)r76 == 0xCu)
	{
		if ((uint8_t)r76 != 4u)
			io_write8(object + 0x13u, 0x25u);
		else
			io_write8(object + 0x13u, 0x21u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		r79 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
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
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
		{
			*p_collision_tile = (int16_t)saved_r76;
			r76 = *p_collision_tile;
			speed = (int16_t)stack;
			r79 = speed;
			*p_speed = speed;
			return;
		}
		*p_collision_tile = (int16_t)saved_r76;
		r76 = *p_collision_tile;
		speed = (int16_t)stack;
		r79 = speed;
		if ((uint8_t)r76 != 4u)
			io_write8(object + 0x13u, 0x25u);
		else
			io_write8(object + 0x13u, 0x21u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		*p_collision_tile &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		r79 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if (io_read8(object + 0x75u) != 0u && (r76 & 0x400u) != 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)r76 != 4u)
		io_write8(object + 0x13u, 0x25u);
	else
		io_write8(object + 0x13u, 0x21u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((speed & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	*p_collision_tile &= ~0xFFu;
	speed = (speed & ~0xFFFFu) | 0x240u;
	r79 = speed;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
	*p_speed = speed;
}

/* Snaps the rider's object to the ground surface using map and sprite collision checks, clearing
   vertical state and updating the landing counter. */
void snap_rider_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	snap_object_to_ground(x_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_landing_count = (*p_landing_count & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Forwards the rider's position and object to update_rider_platform_contact to refresh platform
   collision state and map animations. */
void update_rider_platform(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	update_rider_platform_contact(x_position, tile_number, object, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}

/* Clears the scroll state memory block, resets the scroll state machine, loads the stage record, and
   updates the stage display. */
void reset_scroll_and_stage_state(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d7 = 0u;
	a6 = unk_106000_ADDRESS;
	count = 0x1FFu;
	do
	{
		mem_write32(a6, d7);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	init_scroll_state(&ignored, &ignored_2);
	load_stage_record();
	update_stage_display();
	unk_1060AD = 0u;
	unk_10619C = 0u;
	unk_106043 = 0u;
	unk_106042 = 0u;
}

/* Dispatches the stage display update by resetting, clearing, or starting the display depending on the
   current stage display mode. */
void update_stage_display(void)
{
	switch ((uint32_t)(int8_t)unk_104300)
	{
	case 1:
		reset_stage_display();
		return;
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		clear_stage_display();
		return;
	case 4:
		start_stage_display();
		return;
	}
}

/* Resets the stage display by toggling the tile layer, clearing the stage display, and setting up the
   layer parameters. */
void reset_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612A = 0x10u;
	unk_10612C = 8u;
	unk_106121 = 9u;
	unk_106163 = 2u;
	clear_stage_display();
}

/* Clears the stage display state by writing to the tile layer registers. */
void clear_stage_display(void)
{
}

/* Resets the stage display layer and initialises its timers and counters for a new stage. */
void start_stage_display(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612E = 0x10u;
	unk_106130 = 8u;
	unk_106121 = 0xDu;
	unk_106163 = 2u;
}

/* Reads the current stage's record from the area table and loads all layer priorities, tile settings,
   and display parameters into the stage state. */
void load_stage_record(void)
{
	uint32_t a6 = 0;

	a6 = TABLE32(area_records, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2));
	unk_106008 = mem_read8(a6);
	a6++;
	unk_10600C = mem_read8(a6);
	a6++;
	unk_10600A = mem_read16(a6);
	a6 += 2u;
	unk_10600E = mem_read16(a6);
	a6 += 2u;
	unk_106010 = (unk_106010 & 0xFFu) | ((mem_read8(a6) & 0xFFu) << 8u);
	a6++;
	unk_106009 = mem_read8(a6);
	unk_106196 = unk_106009;
	a6++;
	unk_106044 = mem_read16(a6);
	a6 += 2u;
	unk_10608A = mem_read32(a6);
	a6 += 4u;
	unk_10608E = mem_read32(a6);
	a6 += 4u;
	unk_10603A = mem_read32(a6);
	a6 += 4u;
	unk_10603E = mem_read32(a6);
	a6 += 4u;
	unk_106092 = mem_read32(a6);
	a6 += 4u;
	unk_106096 = mem_read32(a6);
	a6 += 4u;
	unk_10604C = mem_read32(a6);
	a6 += 4u;
	unk_106050 = mem_read32(a6);
	a6 += 4u;
	unk_106082 = mem_read32(a6);
	a6 += 4u;
	unk_106086 = mem_read32(a6);
	a6 += 4u;
	unk_106012 = (unk_106012 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106016 = (unk_106016 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_106186 = (unk_106186 & 0xFFFFu) | (((uint16_t)(unk_106016 >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601E = (unk_10601E & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_10618A = (unk_10618A & 0xFFFFu) | (((uint16_t)(unk_10601E >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_1060A2 = mem_read32(a6);
	a6 += 4u;
	unk_1060AE = mem_read32(a6);
	a6 += 4u;
	unk_1060A6 = mem_read32(a6);
	a6 += 4u;
	unk_1060B2 = mem_read32(a6);
	a6 += 4u;
	unk_106032 = mem_read16(a6);
	a6 += 2u;
	unk_106036 = (unk_106036 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	io_write8(PRIORITY_5C0709, mem_read8(a6));
	a6++;
	io_write8(PRIORITY_5C0707, mem_read8(a6));
	a6++;
	io_write8(TILES_603B00, mem_read8(a6));
	a6++;
	io_write8(TILES_603E00, mem_read8(a6));
	a6++;
	unk_1060F8 = mem_read8(a6);
	a6++;
	unk_1060F9 = mem_read8(a6);
	a6++;
	unk_1060FA = mem_read8(a6);
	a6++;
	unk_1060FB = mem_read8(a6);
	a6++;
	unk_1060FC = mem_read8(a6);
	a6++;
	unk_1060FD = mem_read8(a6);
	a6++;
	unk_1060FE = mem_read8(a6);
	a6++;
	unk_1060FF = mem_read8(a6);
	a6++;
	unk_10610C = mem_read32(a6);
	a6 += 4u;
	unk_106110 = mem_read32(a6);
	a6 += 4u;
	unk_1060EE = mem_read32(a6);
	a6 += 4u;
	unk_1060F2 = mem_read32(a6);
	a6 += 4u;
	unk_1060E6 = mem_read32(a6);
	unk_1060EA = mem_read32(a6 + 4u);
}

/* Sets a pending event flag and initialises camera speeds or clears the stage flag depending on the
   current event mode. */
void trigger_camera_event(void)
{
	unk_106043 = 1u;
	switch ((uint32_t)(int8_t)unk_106042)
	{
	case 0:
		init_camera_speeds();
		return;
	case 1:
		clear_stage_flag();
		return;
	}
}

/* Resets the camera state and scroll speed accumulators for both axes, applying direction flags to set
   the initial scroll direction and speed, then writes a speed command into the wave buffer. */
void init_camera_speeds(void)
{
	uint16_t value = 0;
	uint32_t d1 = 0, d2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	unk_106004 = 0u;
	unk_106006 = 0u;
	unk_104302 = 0u;
	unk_1060AC = 1u;
	unk_10609A = unk_106012;
	unk_10609E = unk_10601A;
	unk_1060AB = unk_106008;
	unk_106008 = (unk_106008 | 0x11u) & 0x7Fu;
	d1 = 0x40000u;
	unk_1060AA = 0x58u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 1u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_106012 += d2;
	unk_106012 &= ~0x1FFFFFu;
	unk_1040F8 = d1;
	d1 = 0x40000u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 4u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_10601A += d2;
	unk_10601A &= ~0x1FFFFFu;
	unk_104100 = d1;
	if (unk_104300 == 4u)
		unk_10601A = 0u;
	value = 0x1300u;
	advance_wave_buffer(value);
	unk_106042++;
}

/* Clears the stage active flag when the stage is not running. */
void clear_stage_flag(void)
{
	if (unk_1060AC == 0u)
		unk_106043 = 0u;
}

/* Renders all scroll layers and sprites, updates camera positions, dispatches screen commands from
   queued state changes, and plays stage-end or boss-approach sounds. */
void render_scroll_and_camera(uint32_t *p_scroll_command_byte, uint32_t *p_flipped_scroll_accumulator, uint32_t *p_camera_x, uint32_t *p_camera_y, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed, uint32_t *p_source_table)
{
	uint8_t sound_byte = 0;
	uint32_t axis_value = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	draw_sprites_scroll_x(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	draw_sprites_scroll_y(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	scroll_camera_layer_rows(p_camera_x, p_camera_y, p_horizontal_speed, p_source_table);
	update_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	update_vertical_camera_scroll(p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed);
	render_normal_scroll_layer(&ignored, &ignored_2, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	render_flipped_scroll_layer(p_scroll_command_byte, p_flipped_scroll_accumulator, p_camera_x, p_camera_y, p_vertical_speed, p_horizontal_speed, &ignored_3, p_source_table, &ignored_4);
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106009 = unk_106196;
	unk_104302 = unk_106197;
	unk_1060AD = unk_10619C;
	axis_value = unk_106118_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106198;
	r67 = (r67 & ~0xFFu) | unk_10619A;
	dispatch_screen_command((uint8_t)*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	unk_106198 = 0u;
	axis_value = unk_106119_ADDRESS;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106199;
	r67 = (r67 & ~0xFFu) | unk_10619B;
	dispatch_screen_command((uint8_t)*p_scroll_command_byte, axis_value, p_horizontal_speed, p_source_table);
	unk_106199 = 0u;
	if (unk_106104 == 0u || (int8_t)unk_106104 < 0)
	{
		return;
	}
	if (unk_10611F != 0u)
	{
		t1 = unk_10611F;
		unk_10611F = t1 - 1u;
		if (t1 != 1u)
		{
			return;
		}
	}
	if (unk_106120 == 0u)
	{
		unk_10611F = 0x10u;
		sound_byte = 0xDu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	unk_10611F = 0x18u;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | unk_106156;
	*p_scroll_command_byte = (*p_scroll_command_byte & ~0xFFu) | (uint8_t)(*p_scroll_command_byte + 1u);
	unk_106156 = *p_scroll_command_byte;
	if ((uint8_t)*p_scroll_command_byte < 2u)
	{
		if (unk_1060AD != 0u)
		{
			sound_byte = 0x5Eu;
			queue_or_play_sound(sound_byte, ignored_4);
			return;
		}
		sound_byte = 0xEu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	if ((uint8_t)*p_scroll_command_byte == 2u)
	{
		return;
	}
	unk_106156 = 0u;
	if (unk_1060AD != 0u)
	{
		sound_byte = 0x5Eu;
		queue_or_play_sound(sound_byte, ignored_4);
		return;
	}
	sound_byte = 0xEu;
	queue_or_play_sound(sound_byte, ignored_4);
}

/* Updates the camera scroll position by computing the scroll speed, clamping it to the stage boundary,
   and reading a camera keyframe table when the camera reaches the end of the current segment. */
void update_camera_scroll(uint32_t *p_camera_x, uint32_t *p_scroll_speed, uint32_t *p_vertical_speed, uint32_t *p_horizontal_speed)
{
	uint32_t camera_x = *p_camera_x;
	uint32_t scroll_speed = *p_scroll_speed;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3 = 0, d4 = 0, d7 = 0, ignored = 0, y_speed = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	set_stage_camera_pan();
	unk_10618E = 0u;
	unk_106192 = 0u;
	if ((unk_106008 & 8u) == 0u)
	{
		compute_scroll_speed(&d1, &y_speed, &d7);
		r84 = y_speed;
		if (d1 == 0u)
		{
			t1 = (y_speed & 0xFFFFu) | (r84 & ~0xFFFFu);
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		camera_x = AT32(unk_106032, -2) + d1;
		AT32(unk_106032, -2) = camera_x;
		*p_horizontal_speed = d1;
		d4 = unk_106044;
		d4 = (d4 << 16) | (d4 >> 16);
		t2 = camera_x;
		d3 = t2 - d4;
		if ((int32_t)d4 <= (int32_t)t2)
		{
			AT32(unk_106032, -2) = d4;
			unk_10619C = 1u;
			unk_106197 &= 0x7Fu;
			d1 -= d3;
			r70 = camera_x & 0xFF00u;
			get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
		}
		else
		{
			a1 = unk_10608A;
			d3 = mem_read16(a1);
			a1 += 2u;
			if (d3 == 0xFFFFu)
			{
				r49 = a1;
				r70 = camera_x & 0xFF00u;
				get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
			}
			else
			{
				d3 = (d3 << 16) | (d3 >> 16);
				t3 = camera_x;
				t4 = t3 - d3;
				zero = t4 == 0u;
				camera_x = t4;
				if (t3 < d3)
				{
					r49 = a1;
					r70 = camera_x & 0xFF00u;
					get_horizontal_camera_speed(d1, (uint8_t)d7, &scroll_speed, p_vertical_speed);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_1040F8 || mem_read32(a1 + 4u) != unk_1040FC))
					{
						AT32(unk_106032, -2) = d3;
						d1 -= camera_x;
					}
					get_horizontal_camera_speed(d1, (uint8_t)d7, &ignored, p_vertical_speed);
					unk_1060A2 = mem_read32(a1);
					a1 += 4u;
					scroll_speed = mem_read32(a1);
					unk_1060AE = scroll_speed;
					a1 += 4u;
					scroll_speed = (scroll_speed & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~3u;
					unk_106196 |= scroll_speed;
					a1++;
					scroll_speed = (scroll_speed & ~0xFFu) | mem_read8(a1);
					unk_106197 = scroll_speed;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106198 = mem_read8(a1);
					unk_10619A = d1_2;
					a1++;
					unk_10608A = a1;
					r49 = a1;
					r70 = camera_x & 0xFF00u;
					r74 = scroll_speed;
				}
			}
		}
	}
	*p_camera_x = camera_x;
	*p_scroll_speed = scroll_speed;
}

/* Computes the horizontal camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_horizontal_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if (snap_flag == 0u)
	{
		d3 = unk_1040F8;
		d4 = unk_1040FC;
		scale_speed_pair(speed_factor, &d3, &d4);
	}
	else
	{
		t1 = unk_1040F8;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_1040F8 >= 0)
				d3 = speed_factor;
			else
				d3 = 0u - speed_factor;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = speed_factor;
			else
				d4 = 0u - speed_factor;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_10618E = d3;
	unk_106192 = d4;
	r74 = d3;
	r76 = d4;
	*p_x_speed = d3;
	*p_y_speed = d4;
}

/* Scales both a speed pair by a fixed-point factor derived from the first argument's upper byte. */
void scale_speed_pair(uint32_t factor, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	factor = factor >> 8;
	*p_scaled_x_speed = (uint32_t)(int16_t)(*p_scaled_x_speed >> 8) * (int16_t)factor;
	*p_scaled_y_speed = (uint32_t)(int16_t)(*p_scaled_y_speed >> 8) * (int16_t)factor;
}

/* Sets the camera pan position and scroll offsets for a special stage effect, then clears the pending
   flag. */
void set_stage_camera_pan(void)
{
	if ((unk_106118 & 0x40u) != 0u && unk_105856 != 0u)
	{
		unk_1040F8 = pose_008000_ADDRESS;
		unk_1060A2 = pose_008000_ADDRESS;
		unk_1040FC = 0xFFFF8000u;
		unk_1060AE = 0xFFFF8000u;
		unk_104100 = init_video_and_palette_ADDRESS;
		unk_1060A6 = init_video_and_palette_ADDRESS;
		unk_104104 = 0xFFFFF000u;
		unk_1060B2 = 0xFFFFF000u;
		unk_106118 &= 0xBFu;
		unk_106008 |= 0x11u;
	}
}

/* Advances the vertical camera scroll by the current speed, clamping to the next scroll-table entry and
   calling get_vertical_camera_speed to set the new vertical rates. */
void update_vertical_camera_scroll(uint32_t *p_scroll_position, uint32_t *p_vertical_speed, uint32_t *p_vertical_subpixel_speed, uint32_t *p_scroll_distance)
{
	uint32_t scroll_position = *p_scroll_position;
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3 = 0, d4 = 0, d7 = 0, ignored = 0, y_speed = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	unk_106190 = 0u;
	unk_106194 = 0u;
	if ((unk_106008 & 0x80u) == 0u)
	{
		compute_scroll_speed_multi(&d1, &y_speed, &d7);
		r84 = y_speed;
		if (d1 == 0u)
		{
			t1 = (y_speed & 0xFFFFu) | (r84 & ~0xFFFFu);
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		scroll_position = unk_106036 + d1;
		*p_scroll_distance = d1;
		unk_106036 = scroll_position;
		d4 = unk_106044;
		d4 = (d4 << 16) | (d4 >> 16);
		t2 = scroll_position;
		d3 = t2 - d4;
		if ((int32_t)d4 <= (int32_t)t2)
		{
			unk_106036 = d4;
			d1 -= d3;
			r70 = scroll_position & 0xFF00u;
			get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
		}
		else
		{
			a1 = unk_10608E;
			d3 = mem_read16(a1);
			a1 += 2u;
			if (d3 == 0xFFFFu)
			{
				r49 = a1;
				r70 = scroll_position & 0xFF00u;
				get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
			}
			else
			{
				d3 = (d3 << 16) | (d3 >> 16);
				t3 = scroll_position;
				t4 = t3 - d3;
				zero = t4 == 0u;
				scroll_position = t4;
				if (t3 < d3)
				{
					r49 = a1;
					r70 = scroll_position & 0xFF00u;
					get_vertical_camera_speed(d1, (uint8_t)d7, &vertical_speed, p_vertical_subpixel_speed);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_104100 || mem_read32(a1 + 4u) != unk_104104))
					{
						unk_106036 = d3;
						d1 -= scroll_position;
					}
					get_vertical_camera_speed(d1, (uint8_t)d7, &ignored, p_vertical_subpixel_speed);
					unk_1060A6 = mem_read32(a1);
					a1 += 4u;
					vertical_speed = mem_read32(a1);
					unk_1060B2 = vertical_speed;
					a1 += 4u;
					vertical_speed = (vertical_speed & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~0xCu;
					unk_106196 |= vertical_speed;
					a1++;
					vertical_speed = (vertical_speed & ~0xFFu) | mem_read8(a1);
					unk_106197 |= vertical_speed;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106199 = mem_read8(a1);
					unk_10619B = d1_2;
					a1++;
					unk_10608E = a1;
					r49 = a1;
					r70 = scroll_position & 0xFF00u;
					r74 = vertical_speed;
				}
			}
		}
	}
	*p_scroll_position = scroll_position;
	*p_vertical_speed = vertical_speed;
}

/* Computes the vertical camera scroll speed by scaling or snapping the current rate, then stores and
   returns both speed components. */
void get_vertical_camera_speed(uint32_t speed_factor, uint8_t snap_flag, uint32_t *p_x_speed, uint32_t *p_y_speed)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((uint8_t)snap_flag == 0u)
	{
		d3 = unk_104100;
		d4 = unk_104104;
		scale_speed_pair(speed_factor, &d3, &d4);
	}
	else
	{
		t1 = unk_104100;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_104100 >= 0)
				d3 = speed_factor;
			else
				d3 = 0u - speed_factor;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = speed_factor;
			else
				d4 = 0u - speed_factor;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_106190 = d3;
	unk_106194 = d4;
	r74 = d3;
	r76 = d4;
	*p_x_speed = d3;
	*p_y_speed = d4;
}

/* Looks up a screen command number in a table and dispatches to the matching routine for screen state,
   scrolling, text layers, flags, or palette cycling. */
void dispatch_screen_command(uint8_t command, uint32_t axis_value, uint32_t *p_palette_entry_count, uint32_t *p_palette_entry_pointer)
{
	uint8_t axis_and_sign = 0;
	uint16_t d0 = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	t1 = command & 0xFFu;
	d0 = t1;
	if (t1 == 0u || d0 >= 0x18u)
		skip_camera_command();
	else
	{
		a2 = code_table_04e1fa[d0 & 0x3FFFu];
		r50 = a2;
		switch (a2)
		{
		case reset_screen_state_ADDRESS:
			reset_screen_state();
			break;
		case clear_screen_flag_ADDRESS:
			clear_screen_flag();
			break;
		case enable_screen_scroll_ADDRESS:
			enable_screen_scroll();
			break;
		case start_camera_axis_move_ADDRESS:
			start_camera_axis_move(axis_value);
			break;
		case set_camera_axis_table_ADDRESS:
			axis_and_sign = (uint8_t)(r67 & 0xFFu);
			set_camera_axis_table(axis_and_sign, axis_value);
			break;
		case skip_camera_command_ADDRESS:
			skip_camera_command();
			return;
		case set_screen_flags_ADDRESS:
			set_screen_flags();
			break;
		case set_screen_active_flag_ADDRESS:
			set_screen_active_flag();
			break;
		case set_scroll_update_pending_ADDRESS:
			set_scroll_update_pending();
			break;
		case update_scroll_layer_params_ADDRESS:
			update_scroll_layer_params();
			break;
		case set_scroll_update_flag_ADDRESS:
			set_scroll_update_flag();
			break;
		case set_text_update_pending_ADDRESS:
			set_text_update_pending();
			break;
		case enable_text_layer_display_ADDRESS:
			enable_text_layer_display();
			break;
		case disable_text_layer_display_ADDRESS:
			disable_text_layer_display();
			break;
		case set_game_state_flag_ADDRESS:
			set_game_state_flag();
			break;
		case clear_game_state_flags_ADDRESS:
			clear_game_state_flags();
			break;
		case load_palette_cycle_record_ADDRESS:
			load_palette_cycle_record(p_palette_entry_count, p_palette_entry_pointer);
			break;
		case set_video_flag_ADDRESS:
			set_video_flag();
			break;
		case clear_video_flag_ADDRESS:
			clear_video_flag();
			break;
		case set_display_flags_ADDRESS:
			set_display_flags();
			break;
		case clear_display_flags_ADDRESS:
			clear_display_flags();
			break;
		case enable_overlay_flag_ADDRESS:
			enable_overlay_flag();
			break;
		case disable_overlay_flag_ADDRESS:
			disable_overlay_flag();
			break;
		case enable_unused_flag_ADDRESS:
			enable_unused_flag();
			break;
		}
	}
}

/* Resets the screen state variables, clearing two values and setting a third to one. */
void reset_screen_state(void)
{
	unk_104100 = 0xFFFF8000u;
	unk_1060A6 = 0xFFFF8000u;
	unk_106104 = 1u;
}

/* Clears the screen state flag at the address set by reset_screen_state to zero. */
void clear_screen_flag(void)
{
	unk_106104 = 0u;
}

/* Enables the screen scroll by setting a mode value and OR-ing a bit into the screen flags. */
void enable_screen_scroll(void)
{
	unk_106104 = 0x81u;
	unk_106119 |= 2u;
}

/* Starts a camera axis move by setting the scroll state to active and calling set_camera_axis_table with
   axis 3. */
void start_camera_axis_move(uint32_t axis_config)
{
	uint8_t axis_and_sign = 0;

	if ((mem_read8(axis_config) & 1u) != 0u)
	{
		skip_camera_command();
		return;
	}
	unk_106104 = 1u;
	unk_106009 |= 4u;
	unk_106196 |= 4u;
	axis_and_sign = 3u;
	set_camera_axis_table(axis_and_sign, axis_config);
}

/* Selects a camera axis from the argument, loads scroll-rate and direction values from a lookup table,
   and calls the camera update routine. */
void set_camera_axis_table(uint8_t axis_and_sign, uint32_t register_address)
{
	uint16_t d0 = 0, d2 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	d0 = (uint16_t)((axis_and_sign & 0xFEu) << 1);
	a2 = data_04e430_ADDRESS;
	d2 = data_04e430[d0 / 2u];
	d0 = rom_04E432[d0 / 2u];
	t1 = axis_and_sign & 1u;
	r67 = t1;
	if (t1 != 0u)
	{
		unk_106116 = d2;
		unk_10611C = d0;
	}
	else
	{
		unk_106114 = d2;
		unk_10611A = d0;
	}
	mem_write8(register_address, mem_read8(register_address) | 1u);
	r50 = a2;
	r65 = d0;
	r70 = d2;
	skip_camera_command();
}

/* Does nothing: the camera and screen commands' empty step. */
void skip_camera_command(void)
{
}

/* Sets two screen state variables to one, likely marking a screen transition or animation as active. */
void set_screen_flags(void)
{
	unk_1060AD = 1u;
	unk_10619C = 1u;
}

/* Sets a single screen state variable to one, marking the screen as active. */
void set_screen_active_flag(void)
{
	unk_10611E = 1u;
}

/* Sets a flag to request a scroll layer update. */
void set_scroll_update_pending(void)
{
	unk_106120 = 1u;
}

/* Writes scroll layer parameters and clears a bit in the scroll layer flags. */
void update_scroll_layer_params(void)
{
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	unk_106118 &= ~4u;
}

/* Sets a flag in the scroll layer state to request a scroll update. */
void set_scroll_update_flag(void)
{
	unk_10611E |= 0x80u;
}

/* Sets a flag to request a text layer update. */
void set_text_update_pending(void)
{
	unk_104318 = 1u;
}

/* Sets the high bit of both text layer flags to enable text layer display. */
void enable_text_layer_display(void)
{
	unk_106118 |= 0x80u;
	unk_106119 |= 0x80u;
}

/* Clears the high bit of the first text layer flag and keeps the second text layer flag's high bit to
   disable text layer display. */
void disable_text_layer_display(void)
{
	unk_106118 &= 0x7Fu;
	unk_106119 &= 0x80u;
}

/* Sets bit 6 of the game state flags. */
void set_game_state_flag(void)
{
	unk_106118 |= 0x40u;
}

/* Clears bits 1, 2 and 4 of the game state flags. */
void clear_game_state_flags(void)
{
	unk_106008 &= 0xEEu;
}

/* Removes the old palette lookup entries and copies the palette cycle record into the palette RAM banks. */
void load_palette_cycle_record(uint32_t *p_entry_count, uint32_t *p_first_entry)
{
	uint32_t entry_list = 0, ignored = 0, record = 0;

	entry_list = colour_cycles_011c56_ADDRESS;
	*p_first_entry = remove_palette_lookup_entry(entry_list);
	record = palette_record_0107b8_ADDRESS;
	copy_palette_from_record(record, p_entry_count, &ignored, p_first_entry);
}

/* Sets bit 3 of the video flags. */
void set_video_flag(void)
{
	unk_106118 |= 8u;
}

/* Clears bit 3 of the video flags. */
void clear_video_flag(void)
{
	unk_106118 &= ~8u;
}

/* Sets bit 5 of the display flags and bits 0, 4 and 5 of the game state flags. */
void set_display_flags(void)
{
	unk_106119 |= 0x20u;
	unk_106008 |= 0x11u;
}

/* Clears bit 5 of the display flags and bits 1, 2 and 4 of the game state flags. */
void clear_display_flags(void)
{
	unk_106119 &= 0xDFu;
	unk_106008 &= 0xEEu;
}

/* Sets bit four of the overlay flag byte, turning on an overlay mode. */
void enable_overlay_flag(void)
{
	unk_106119 |= 0x10u;
}

/* Clears bit four of the overlay flag byte, turning off the overlay mode. */
void disable_overlay_flag(void)
{
	unk_106119 &= 0xEFu;
}

/* Sets the saloon scene flag and state, then queues the sound command for the saloon scene. */
void trigger_saloon_scene_sound(void)
{
	uint8_t sound_byte = 0;

	unk_10619D = 0x80u;
	unk_106184 = 1u;
	sound_byte = 0x54u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Resets the stage counters at offsets 0x619D and 0x6184 to zero. */
void reset_stage_counters(void)
{
	unk_10619D = 0u;
	unk_106184 = 0u;
}

/* Ticks the scroll state machine, applies camera and scroll offsets with optional auto-scroll and
   boundary clamping, then renders the normal scroll layer. */
void render_normal_scroll_layer(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_scroll_state)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, d1 = 0;
	uint32_t t1 = 0, t2 = 0;

	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	if (unk_1060AD != 0u)
		tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
	else
	{
		sprite_flags = (uint32_t)(int16_t)unk_106192 << 8;
		r84 = sprite_flags;
		unk_106012 += (uint32_t)(int16_t)unk_10618E << 8;
		unk_106186 += sprite_flags;
		if ((unk_106118 & 4u) != 0u)
		{
			d1 = unk_1040F8;
			d0 = unk_10612A;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				halt_forever();
			unk_106122 += d1;
			d1 = unk_1040F8;
			d0 = unk_10612C;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				halt_forever();
			unk_106164 += d1;
		}
		if ((unk_106118 & 1u) != 0u)
		{
			t1 = (int16_t)unk_106114;
			d0_2 = t1;
			if ((int32_t)t1 < 0)
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				t2 = unk_1040F8;
				d0_2 = t2;
				if ((int32_t)t2 < 0 || (uint16_t)(d0_2 >> 8) <= unk_10611A)
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
			else
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				if (unk_10611A <= (uint16_t)(unk_1040F8 >> 8))
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
		}
		unk_106016 = unk_106186;
		render_normal_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, &sprite_flags, p_tile_value, p_scroll_state);
		tick_scroll_camera_position(p_scroll_offset, p_camera_position, p_scroll_state);
	}
	*p_sprite_flags = sprite_flags;
}

/* Computes the camera position from the scroll offset and ticks the scroll state machine. */
void tick_scroll_camera_position(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	AT32(unk_1040C8, -3) = unk_106012 - 0x15A0000u;
	unk_106132 = unk_106122 - 0x15A0000u;
	unk_10616C = unk_106164 - 0x15A0000u;
	tick_scroll_state_machine(p_scroll_offset, p_camera_position, p_scroll_state);
}

/* Ticks the scroll state machine, accumulates the scroll offset into the camera position, and stores the
   resulting sub-pixel offset. */
void tick_scroll_state_machine(uint32_t *p_scroll_offset, uint32_t *p_camera_position, uint32_t *p_scroll_state)
{
	uint32_t camera_position = 0, scroll_offset = 0;

	unk_106016 = unk_106186;
	*p_scroll_state = run_scroll_state_machine(*p_scroll_state);
	camera_position = unk_106016;
	unk_10614A += (uint16_t)unk_106150;
	scroll_offset = AT32(unk_10614A, -2);
	camera_position += scroll_offset;
	unk_106016 = camera_position;
	camera_position = 0u - (camera_position + 0x80000u);
	unk_1040CC = camera_position;
	r64 = scroll_offset;
	r65 = scroll_offset;
	*p_scroll_offset = scroll_offset;
	*p_camera_position = camera_position;
}

/* Ticks the scroll state machine, counting down a delay and dispatching the current state to clear
   shots, fire bursts, or advance the scroll delay. */
uint32_t run_scroll_state_machine(uint32_t state)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	if (unk_10619D != 0u && (int8_t)unk_10619D >= 0)
	{
		t1 = unk_10619D;
		unk_10619D = t1 - 1u;
		if (t1 == 1u)
		{
			reset_stage_counters();
			return state;
		}
	}
	a6 = code_table_04e5ce[unk_106184];
	switch (a6)
	{
	case clear_shot_state_ADDRESS:
		clear_shot_state();
		return a6;
	case start_shot_burst_ADDRESS:
		start_shot_burst();
		return a6;
	case tick_shot_burst_ADDRESS:
		tick_shot_burst();
		return a6;
	case tick_scroll_delay_ADDRESS:
		tick_scroll_delay();
		return a6;
	}
	unreachable();
}

/* Clears the shot state fields at offsets 0x614A through 0x6154, resetting them to zero. */
void clear_shot_state(void)
{
	AT32(unk_10614A, -2) = 0u;
	unk_106150 = 0u;
	unk_10614E = 0u;
	unk_106154 = 0u;
}

/* Starts a shot burst by setting the countdown to two, incrementing the stage counter, and setting the
   shot's low word to one. */
void start_shot_burst(void)
{
	unk_106162 = 2u;
	unk_106184++;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
	unk_106154 = 1u;
}

/* Decrements the shot burst countdown; when it reaches one, resets it to four, sets the shot's low word
   to all-ones, and increments the stage counter. */
void tick_shot_burst(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_106162 = 4u;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0xFFFFu;
	unk_106154 = 0xFFFFu;
	unk_106184++;
}

/* Decrements a delay counter each call and, when it reaches zero, resets it to four, decrements a second
   counter, and sets the scroll speed and a one-frame scroll flag. */
void tick_scroll_delay(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106162 = 4u;
		unk_106184--;
		unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
		unk_106154 = 1u;
	}
}

/* Computes the scroll x and y speed, zeroing them when scrolling is paused, passing raw values through
   during a cutscene, or scaling them otherwise. */
void compute_scroll_speed(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_frame_flag)
{
	uint32_t frame_flag = 0, x_speed = 0, y_speed = 0;

	frame_flag = 0u;
	if (unk_1060AD != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 1u) != 0u)
	{
		frame_flag = (uint8_t)(frame_flag + 1u);
		*p_x_speed = unk_1040F8;
		*p_y_speed = unk_1040FC;
	}
	else
	{
		x_speed = unk_1040F8;
		y_speed = unk_1040FC;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
	*p_frame_flag = frame_flag;
}

/* Renders the flipped scroll layer, updates the scroll accumulators, and handles the auto-scroll speed
   and boundary checks. */
void render_flipped_scroll_layer(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_x_position, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_row_count, uint32_t *p_scroll_word, uint32_t *p_scroll_y_position, uint32_t *p_sprite_flags, uint32_t *p_tile_value)
{
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, ignored = 0;
	uint32_t t1 = 0;

	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	if (unk_104300 == 4u)
	{
		read_scroll_subpixel_offset(p_scroll_x_position, p_scroll_y_position, &ignored);
		r84 = *p_scroll_y_position;
	}
	else
	{
		if (unk_106104 == 0u && unk_1060AD != 0u)
		{
			*p_scroll_accumulator = d0_2;
			update_scroll_accumulator(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		*p_scroll_x_position = (uint32_t)(int16_t)unk_106190 << 8;
		*p_scroll_y_position = (uint32_t)(int16_t)unk_106194 << 8;
		r84 = *p_scroll_y_position;
	}
	unk_10601A += *p_scroll_x_position;
	unk_10618A += (*p_scroll_y_position & 0xFFFFu) | (r84 & ~0xFFFFu);
	if ((unk_106119 & 4u) != 0u)
	{
		*p_scroll_x_position = unk_104100;
		d0 = unk_10612E;
		*p_scroll_x_position = d0 == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, d0);
		if (d0 == 0u)
			halt_forever();
		unk_106126 += *p_scroll_x_position;
		*p_scroll_x_position = unk_104100;
		d0 = unk_106130;
		*p_scroll_x_position = d0 == 0u ? *p_scroll_x_position : m68k_divu(*p_scroll_x_position, d0);
		if (d0 == 0u)
			halt_forever();
		unk_106168 += *p_scroll_x_position;
	}
	if ((unk_106119 & 1u) == 0u)
	{
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	t1 = (int16_t)unk_106116;
	d0_2 = t1;
	if ((int32_t)t1 < 0)
	{
		d0_2 = d0_2 << 8;
		unk_104100 += d0_2;
		unk_1060A6 += d0_2;
		if ((int16_t)unk_10611C < (int16_t)(unk_104100 >> 8))
		{
			unk_10601E = unk_10618A;
			render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
			*p_scroll_accumulator = d0_2;
			update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
			return;
		}
		d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
		unk_104100 = d0_2;
		unk_1060A6 = d0_2;
		unk_106119 &= ~1u;
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	d0_2 = d0_2 << 8;
	unk_104100 += d0_2;
	unk_1060A6 += d0_2;
	if ((uint16_t)(unk_104100 >> 8) < unk_10611C)
	{
		unk_10601E = unk_10618A;
		render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
		*p_scroll_accumulator = d0_2;
		update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
		return;
	}
	d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
	unk_104100 = d0_2;
	unk_1060A6 = d0_2;
	unk_106119 &= ~1u;
	unk_10601E = unk_10618A;
	render_flipped_layer(p_tile_index, p_x_position, p_row_count, p_scroll_word, p_scroll_y_position, p_sprite_flags, p_tile_value);
	*p_scroll_accumulator = d0_2;
	update_scroll_accumulator_pair(p_scroll_accumulator, p_scroll_x_position);
}

/* Converts three work-RAM scroll positions to screen-relative values and then updates both scroll
   accumulators for the next frame. */
void update_scroll_accumulator_pair(uint32_t *p_x_accumulator, uint32_t *p_y_accumulator)
{
	unk_1040D0 = unk_10601A - 0x15A0000u;
	unk_10613E = unk_106126 - 0x15A0000u;
	unk_106178 = unk_106168 - 0x15A0000u;
	update_scroll_accumulator(p_x_accumulator, p_y_accumulator);
}

/* Adds the scroll speed to the accumulator, splits the result into a fractional part and a pixel
   position, and stores both with a sub-pixel offset for smooth scrolling. */
void update_scroll_accumulator(uint32_t *p_scroll_accumulator, uint32_t *p_scroll_position)
{
	uint32_t scroll_accumulator = 0, scroll_position = 0;

	unk_10601E = unk_10618A;
	scroll_position = unk_10601E;
	unk_10614E += unk_106154;
	scroll_accumulator = (((uint32_t)unk_10614E << 16u) | (unk_106150 >> 16u));
	scroll_position += scroll_accumulator;
	unk_10601E = scroll_position;
	scroll_position = 0u - (scroll_position + 0x80000u);
	unk_1040D4 = scroll_position;
	r64 = scroll_accumulator;
	r65 = scroll_accumulator;
	r67 = scroll_position & 0xFF00u;
	*p_scroll_accumulator = scroll_accumulator;
	*p_scroll_position = scroll_position;
}

/* Computes the scroll x and y speed for the active or secondary scroll layer, choosing between scaled
   speed, raw pass-through, or sub-pixel reading based on the scroll mode. */
void compute_scroll_speed_multi(uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_subpixel_flag)
{
	uint32_t x_speed = 0, y_speed = 0;

	*p_subpixel_flag = 0u;
	if (unk_106104 != 0u)
	{
		if ((unk_106119 & 2u) != 0u)
		{
			unk_104100 = unk_1040F8;
			unk_1060A6 = unk_1060A2;
			unk_104104 = unk_1040FC;
			unk_1060B2 = unk_1060AE;
		}
		if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
			read_scroll_subpixel_offset(p_x_speed, p_y_speed, p_subpixel_flag);
		else if (unk_104300 == 5u)
		{
			x_speed = unk_1040F8;
			y_speed = unk_1040FC;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
		else
		{
			x_speed = unk_104100;
			y_speed = unk_104104;
			scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
		}
	}
	else if (unk_1060AD != 0u)
	{
		*p_x_speed = 0u;
		*p_y_speed = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
		read_scroll_subpixel_offset(p_x_speed, p_y_speed, p_subpixel_flag);
	else if (unk_104300 == 5u)
	{
		x_speed = unk_1040F8;
		y_speed = unk_1040FC;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
	else
	{
		x_speed = unk_104100;
		y_speed = unk_104104;
		scale_scroll_speed(x_speed, y_speed, p_x_speed, p_y_speed);
	}
}

/* Reads the current scroll x and y positions and increments the sub-pixel offset byte. */
void read_scroll_subpixel_offset(uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_subpixel_offset)
{
	uint8_t subpixel_offset = (uint8_t)*p_subpixel_offset;

	subpixel_offset++;
	*p_scroll_x = unk_104100;
	*p_scroll_y = unk_104104;
	*p_subpixel_offset = (*p_subpixel_offset & 0xFFFFFF00u) | subpixel_offset;
}

/* Multiplies the horizontal and vertical speeds by a scale factor stored in work RAM to convert them
   into scroll-rate values. */
void scale_scroll_speed(uint32_t x_speed, uint32_t y_speed, uint32_t *p_scaled_x_speed, uint32_t *p_scaled_y_speed)
{
	*p_scaled_x_speed = (uint32_t)(int16_t)unk_106000 * (int16_t)(x_speed >> 8);
	*p_scaled_y_speed = (uint32_t)(int16_t)unk_106002 * (int16_t)(y_speed >> 8);
}

/* Renders the camera scroll phases: initial layer pass, optional extra flipped pass, then horizontal and
   vertical catch-up loops that update the scroll state. */
void render_scroll_phases(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type, uint32_t *p_scroll_state)
{
	uint8_t snap_flag = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, speed_factor = 0;
	uint8_t t1 = 0, t2 = 0;

	unk_10604A = 0u;
	unk_10604B = 0u;
	unk_106054 = 0u;
	unk_106055 = 0u;
	run_layer_c_handler();
	run_sprite_scroll_handler(p_scroll_base, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	do
	{
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, &ignored, &ignored_2);
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(&ignored_3, &ignored_4, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		t1 = unk_1060AA;
		unk_1060AA = t1 - 1u;
	} while (t1 != 1u);
	if (unk_104300 == 4u)
	{
		unk_1060AA = 0x28u;
		do
		{
			speed_factor = 0x40000u;
			snap_flag = 1u;
			get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
			render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			t2 = unk_1060AA;
			unk_1060AA = t2 - 1u;
		} while (t2 != 1u);
	}
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_106012 >> 16u);
		if ((uint16_t)(unk_10609A >> 16u) <= (uint16_t)d1)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_horizontal_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_normal_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	unk_106012 = unk_10609A;
	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		r67 = d1;
		if ((uint16_t)(unk_10609E >> 16u) <= (uint16_t)d1)
			break;
		speed_factor = 0x40000u;
		snap_flag = 1u;
		get_vertical_camera_speed(speed_factor, snap_flag, p_x_speed, p_y_speed);
		render_flipped_scroll_layer(p_scroll_accumulator, &d1, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
	}
	unk_10601A = unk_10609E;
	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_106008 = unk_1060AB;
	d1 = (d1 & ~0xFFu) | unk_10600C;
	if ((int8_t)d1 > 1)
	{
		render_background_layer(p_x_speed, p_y_speed, p_speed_flags, p_extra_flags);
		render_layer_with_flags(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
		do
		{
			dispatch_layer_render_normal(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			dispatch_layer_render_flipped(p_scroll_accumulator, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, p_scroll_state);
			d1 = (d1 & ~0xFFu) | unk_106055;
		} while ((uint8_t)d1 != 2u);
	}
	unk_1060AC = 0u;
	r67 = (r67 & ~0xFFu) | (d1 & 0xFFu);
	*p_result_flags = d1;
}

/* Computes and writes the first scroll layer's tile index and speed to video hardware, storing the
   accumulated position and sub-pixel offset. */
void update_scroll_layer_one(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t d5 = 0, d6 = 0, priority_register = 0, tile_index = 0, tile_ram = 0;

	*p_scroll_base = AT16(unk_10600C, -1);
	scroll_base = (uint16_t)(unk_106012 >> 16u);
	tile_offset = (uint16_t)(unk_106186 >> 16u);
	d5 = unk_106008;
	flags = unk_106009;
	tile_ram = unk_1060BA_ADDRESS;
	priority_register = unk_1060F6_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &d5, &d6, &scroll_accumulator);
	r82 = d6;
	unk_10606E = scroll_accumulator;
	unk_10607E = r82;
	unk_1060B6 = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Computes and writes the second scroll layer's tile index and speed to video hardware, storing the
   accumulated position and sub-pixel offset. */
void update_scroll_layer_two(uint32_t scroll_accumulator, uint32_t *p_scroll_base, uint32_t *p_speed_flags, uint32_t *p_extra_flags)
{
	uint8_t flags = 0;
	uint16_t scroll_base = 0, tile_offset = 0;
	uint32_t d5 = 0, d6 = 0, priority_register = 0, tile_index = 0, tile_ram = 0;

	d5 = unk_106008 >> 4;
	flags = unk_106009 >> 2;
	*p_scroll_base = unk_106010;
	scroll_base = (uint16_t)(unk_10601A >> 16u);
	tile_offset = (uint16_t)(unk_10618A >> 16u);
	tile_ram = 0x1060BBu;
	priority_register = unk_1060F7_ADDRESS;
	compute_scroll_offset(*p_scroll_base, scroll_base, tile_offset, flags, tile_ram, priority_register, &tile_index, &d5, &d6, &scroll_accumulator);
	r82 = d6;
	unk_106072 = scroll_accumulator;
	unk_10607F = r82;
	unk_1060B7 = tile_index;
	*p_speed_flags = (*p_speed_flags & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_extra_flags = (*p_extra_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Computes the scroll tile index and sub-pixel offset from position and speed, writes the tile and
   priority to video hardware, and accumulates the scroll position. */
void compute_scroll_offset(uint32_t x_position, uint16_t scroll_base, uint16_t tile_offset, uint8_t flags, uint32_t tile_ram, uint32_t priority_register, uint32_t *p_tile_index, uint32_t *p_speed, uint32_t *p_extra_offset, uint32_t *p_scroll_accumulator)
{
	uint16_t tile_index = (uint16_t)*p_tile_index;
	uint8_t speed = (uint8_t)*p_speed;
	uint16_t d0 = 0, d5 = 0, extra_offset = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	flags = (uint8_t)((flags & 3u) | ((speed & 0xFu) << 2));
	extra_offset = (uint16_t)tile_offset;
	d5 = x_position >> 8;
	tile_index = (uint16_t)((tile_index & ~0xFFu) | 0x1Fu);
	if (unk_104300 == 7u)
		tile_index = (uint16_t)((tile_index & ~0xFFu) | 0x1Eu);
	tile_offset += 0x11u;
	t1 = tile_offset;
	d0 = (uint16_t)(t1 - x_position);
	if ((int16_t)t1 <= (int16_t)x_position)
	{
		t2 = extra_offset;
		d0 = (uint16_t)(t2 - 0xF8u);
		if (t2 < 0xF8u)
			tile_index -= (uint16_t)(0u - d0) >> 2;
		mem_write8(tile_ram, 1u);
		extra_offset = (uint16_t)(0u - ((((uint16_t)(extra_offset + 0x10u) >> 3) & 3u) - 3u));
		x_position = (uint16_t)(x_position - tile_offset);
		x_position = x_position >> 2;
		x_position = x_position & ~7u;
	}
	else
	{
		x_position = 0u;
		extra_offset &= ~0xFFu;
		d0 = d0 >> 3;
		d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
		mem_write8(priority_register, (uint8_t)d0);
		tile_index -= d0;
		mem_write8(tile_ram, 3u);
	}
	if ((flags & 1u) != 0u)
	{
		t3 = scroll_base;
		scroll_base = (uint16_t)(t3 - 0x180u);
		if (t3 < 0x180u)
			mem_write8(tile_ram, mem_read8(tile_ram) & ~1u);
	}
	if ((flags & 0x10u) != 0u)
		scroll_base &= 0x1FFu;
	scroll_base = scroll_base >> 5;
	x_position = (uint16_t)(x_position + ((scroll_base & 7u) + (((uint32_t)(scroll_base >> 3) * d5) << 6)));
	if ((flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_accumulator += x_position;
	r76 = tile_offset;
	r79 = d5;
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | tile_index;
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
	*p_extra_offset = (*p_extra_offset & 0xFFFF0000u) | extra_offset;
}

/* Computes the tile index, y offset and scroll address for the layer A background from its position and
   flags, then stores them. */
void compute_layer_a_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	*p_x_position = AT16(unk_10600C, -1);
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint16_t)(unk_106186 >> 16u);
	tile_flags = unk_106008;
	scroll_flags_2 = unk_106009;
	tile_data = unk_1060BC_ADDRESS;
	scroll_flags = (scroll_flags & ~0xFFu) | (r82 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	r82 = scroll_flags;
	unk_106076 = scroll_address;
	unk_106080 = r82;
	unk_1060B8 = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Computes the tile index, y offset and scroll address for the layer B background from its position and
   flags, then stores them. */
void compute_layer_b_background_scroll(uint32_t scroll_address, uint32_t *p_tile_index, uint32_t *p_x_position, uint32_t *p_scroll_flags)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint8_t scroll_flags_2 = 0, tile_flags = 0;
	uint16_t tile_x = 0, y_position = 0;
	uint32_t tile_data = 0, y_offset = 0;

	tile_flags = unk_106008 >> 4;
	scroll_flags_2 = unk_106009 >> 2;
	*p_x_position = unk_106010;
	y_position = (uint16_t)(unk_10601A >> 16u);
	tile_x = (uint16_t)(unk_10618A >> 16u);
	tile_data = 0x1060BDu;
	scroll_flags = (scroll_flags & ~0xFFu) | (r82 & 0xFFu);
	compute_tile_scroll_offset(*p_x_position, y_position, tile_x, tile_flags, scroll_flags_2, tile_data, p_tile_index, &y_offset, &scroll_flags, &scroll_address);
	r82 = scroll_flags;
	unk_10607A = scroll_address;
	unk_106081 = r82;
	unk_1060B9 = y_offset;
	*p_scroll_flags = (*p_scroll_flags & 0xFFFF0000u) | (scroll_flags & 0xFFFFu);
}

/* Computes the scroll address, tile index and y offset for a tile from its position and the scroll
   flags. */
void compute_tile_scroll_offset(uint32_t x_position, uint16_t y_position, uint16_t tile_x, uint8_t tile_flags, uint8_t scroll_flags, uint32_t tile_data, uint32_t *p_tile_index, uint32_t *p_y_offset, uint32_t *p_scroll_flags_out, uint32_t *p_scroll_address)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint16_t scroll_flags_out = (uint16_t)*p_scroll_flags_out;
	uint16_t d0 = 0, d3 = 0, d5 = 0;
	uint32_t tile_index = 0;
	uint16_t t1 = 0, t2 = 0;

	scroll_flags = (uint8_t)((scroll_flags & 3u) | ((tile_flags & 0xFu) << 2));
	d5 = (uint16_t)x_position;
	tile_x += 0x11u;
	if ((scroll_flags & 2u) == 0u)
	{
		scroll_flags_out = (uint16_t)tile_x;
		if ((int16_t)tile_x <= (int16_t)x_position)
		{
			mem_write8(tile_data, 1u);
			scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
			x_position = (uint16_t)(x_position - tile_x);
			x_position = x_position >> 2;
			x_position = x_position & ~7u;
		}
		else
			mem_write8(tile_data, 0u);
	}
	else
	{
		t1 = tile_x;
		tile_x = (uint16_t)(t1 - 0xF0u);
		if (t1 < 0xF0u)
			mem_write8(tile_data, 0u);
		else
		{
			scroll_flags_out = (uint16_t)tile_x;
			if ((int16_t)tile_x <= (int16_t)x_position)
			{
				mem_write8(tile_data, 1u);
				scroll_flags_out = (uint16_t)(0u - ((((uint16_t)(scroll_flags_out - 1u) >> 3) & 3u) - 3u));
				x_position = (uint16_t)(x_position - tile_x);
				x_position = x_position >> 2;
				x_position = x_position & ~7u;
			}
			else
				mem_write8(tile_data, 0u);
		}
	}
	d5 = d5 >> 8;
	y_offset = (uint16_t)((y_offset & ~0xFFu) | 8u);
	d0 = 0x160u;
	if ((scroll_flags & 1u) != 0u)
		d0 = 0x180u;
	t2 = y_position;
	d3 = (uint16_t)(t2 - d0);
	if (t2 < d0)
		d3 += 0x20u;
	if ((scroll_flags & 0x10u) != 0u)
		d3 &= 0x1FFu;
	d3 = d3 >> 5;
	tile_index = d3 >> 3;
	scroll_flags_out |= tile_index << 7;
	tile_index = tile_index * d5;
	tile_index = (uint16_t)(tile_index << 6);
	d3 &= 7u;
	y_offset -= d3;
	x_position = (uint16_t)(x_position + (d3 + tile_index));
	if ((scroll_flags & 8u) != 0u)
		x_position = (uint16_t)(x_position << 1);
	*p_scroll_address += x_position;
	*p_tile_index = tile_index;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
	*p_scroll_flags_out = (*p_scroll_flags_out & 0xFFFF0000u) | scroll_flags_out;
}

/* Accumulates the sprite scroll address and tile index for the layer A sprite scroll, stores the
   results, and returns the y offset. */
uint32_t accumulate_layer_a_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	a2 = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	scroll_flags = unk_106009;
	r49 = unk_1060BA_ADDRESS;
	accumulate_sprite_scroll(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	r50 = a2;
	r51 = tile_index;
	if ((unk_106008 & 2u) != 0u)
		unk_106066 = (tile_index & ~0xFFFFu) | (r51 & 0xFFFFu);
	unk_106056 = r50;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index for the layer B sprite scroll, stores the
   results, and returns the y offset. */
uint32_t accumulate_layer_b_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	scroll_flags = unk_106009 >> 2;
	a2 = TILE_RAM + 0x2000u;
	y_position = (uint16_t)(unk_10601A >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_10618A >> 16u);
	r49 = 0x1060BBu;
	accumulate_sprite_scroll(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	r50 = a2;
	r51 = tile_index;
	unk_10605A = r50;
	return y_offset;
}

/* Accumulates the sprite scroll address and tile index from position and flags for one scroll layer. */
void accumulate_sprite_scroll(uint16_t y_position, uint16_t tile_x, uint8_t scroll_flags, uint32_t *p_y_offset, uint32_t *p_scroll_address, uint32_t *p_tile_index)
{
	uint16_t y_offset = 0;

	*p_tile_index = 0x106800u;
	y_position += 0x60u;
	tile_x = (uint16_t)((uint32_t)((uint8_t)~tile_x >> 3) << 6);
	y_offset = (uint16_t)tile_x;
	if ((scroll_flags & 1u) != 0u)
		y_position -= 0x180u;
	y_position = (y_position & 0x1E0u) >> 3;
	tile_x += y_position;
	y_offset = (uint16_t)((uint32_t)(y_offset + y_position) << 1);
	*p_scroll_address += y_offset;
	*p_tile_index += tile_x;
	r70 = tile_x;
	r74 = y_offset;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | y_offset;
}

/* Accumulates the sprite scroll address and tile index for the layer A wide sprite scroll with
   horizontal wrap, stores the results, and returns the y offset. */
uint32_t accumulate_layer_a_wide_sprite_scroll(uint32_t y_offset)
{
	uint8_t scroll_flags = 0, tile_x = 0;
	uint16_t y_position = 0;
	uint32_t a2 = 0, tile_index = 0;

	a2 = TILE_RAM + 0x1000u;
	y_position = (uint16_t)(unk_106012 >> 16u);
	tile_x = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	scroll_flags = unk_106009;
	accumulate_sprite_scroll_wide(y_position, tile_x, scroll_flags, &y_offset, &a2, &tile_index);
	if ((unk_106008 & 2u) != 0u)
		unk_10606A = tile_index;
	unk_10605E = a2;
	return y_offset;
}
