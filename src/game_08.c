/**
 *    Name:        game_08.c
 *    Description: the game's functions, part 08 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Checks the map collision for the rider and sets its knockback speed to push it away from the obstacle. */
void rider_map_step_knockback_speed(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
	set_knockback_speed(object);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clears the object's knockback, sets its speed to 0x40 (reversed if a direction bit is set), and writes
   the speed to offsets 0xA6, 0x126, and 0x13. */
void set_knockback_speed(uint32_t object)
{
	uint8_t d7 = 0;

	clear_object_knockback(object);
	d7 = 0x40u;
	if ((io_read8(object + 0x6Fu) & 0x80u) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	io_write8(object + 0x13u, 0x14u);
}

/* Checks the map collision for the rider and, if the upward-launch flag is set, fires the object upward
   and returns the direction. */
void rider_map_step_launch_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_direction, p_target_slot_out);
	fire_object_upward(object, p_speed, p_direction);
}

/* Launches an object upward at a fixed speed when its upward-launch flag is set, clearing the flag and
   returning the direction. */
void fire_object_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t d4 = 0;
	uint32_t object_2 = 0;

	if ((io_read8(object + 0x96u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	d4 = 0x10u;
	if (io_read8(object + 0x26u) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x140u;
	r79 = 0x140u;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	*p_direction = set_sprite_direction_vector(d4, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Resolves horizontal map and sprite collisions for an object, pushing it out of walls and clearing its
   velocities and state flags when blocked. */
void resolve_horizontal_map_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_r76 = 0;

	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) >= 0)
	{
		if (io_read16(object + 0x7Cu) == 0u)
		{
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
			io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		}
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, p_target_slot_out);
	}
	else
	{
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, &ignored);
		target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
		r76 = collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 == 3u)
			{
				io_write16(object + 0x78u, 0u);
				saved_r76 = r76;
				stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
				target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_r76;
					y_distance = (int16_t)stack;
					r79 = y_distance;
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(object);
					io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
					io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x7Eu, 0xFFC0u);
					collision_tile &= ~0xFFu;
					y_distance = (y_distance & ~0xFFFFu) | 0x240u;
					r79 = y_distance;
					object_2 = object;
					target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
				}
				else
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					y_distance = (int16_t)stack;
					r79 = y_distance;
				}
			}
			else
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
				io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x7Eu, 0xFFC0u);
				collision_tile &= ~0xFFu;
				y_distance = (y_distance & ~0xFFFFu) | 0x240u;
				r79 = y_distance;
				object_2 = object;
				target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_target_slot = target_slot;
}

/* Resolves vertical map and sprite collisions for an object, pushing it out of walls and clearing its
   velocities and state flags when blocked. */
void resolve_vertical_map_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, &y_distance, &target_slot, p_target_slot_out);
	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		target_slot = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 != 3u)
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
				io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x74u, 0x3Fu);
			}
			else
			{
				stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
				target_slot = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
				r76 = *p_collision_tile;
				if (carry == 0u || (uint8_t)r76 != 3u)
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					r79 = y_distance;
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(object);
					io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
					io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x74u, 0x3Fu);
				}
				else
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					r79 = y_distance;
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Updates the rider's facing direction, sets a facing flag from a bitmask table, and decrements a
   countdown, zeroing all velocities when it reaches zero. */
void rider_step_face_and_decay(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	target_slot = LINKED(target_slot, io_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x80u);
	}
	else
	{
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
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
	r82 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Dispatches the rider's map step by its sub-state, either setting state sixteen or stopping on
   collision. */
void rider_step_normal(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t d6 = 0;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_map_step_set_state(direction, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
		break;
	case 1:
		rider_step_stop_on_collision(direction, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the map collision for the rider, clears its knockback, and sets the object's state byte to
   sixteen. */
void rider_map_step_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
	clear_object_knockback(object);
	io_write8(object + 0x13u, 0x10u);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches the rider's knockback step by its sub-state, either clearing knockback and setting state
   twenty-eight or stopping on collision. */
void rider_step_knockback_check(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t d6 = 0;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_step_clear_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
		break;
	case 1:
		rider_step_stop_on_collision(direction, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot_out);
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the rider's map collision, clears the object's knockback, and sets its state to 28. */
void rider_step_clear_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clear_object_knockback(object);
	io_write8(object + 0x13u, 0x1Cu);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the rider's map collision and zeroes all velocities and movement when the object's flag bit is
   set. */
void rider_step_stop_on_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object, 0u);
		io_write16(object + 6u, 0u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Clears bit 2 of the object's byte at offset 0x16 and clears the matching bit at offset 0x96 or 0x116
   depending on the flag at offset 0x40. */
void clear_object_bit_two(uint32_t object)
{
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	if (io_read8(object + 0x40u) == 0u)
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	else
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
}

/* Advances the object's animation frame, clears its knockback flag, zeroes a field, and clears its
   velocities and movement. */
void clear_object_knockback(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 2u, io_read8(object + 2u) & ~8u);
	io_write8(object + 0x2Bu, 0u);
	clear_object_velocities(object);
	io_write8(object + 0x16u, 0u);
}

/* Dispatches the player's recovery walk by sub-state, starting recovery, walking right, walking left, or
   handling knockback. */
void rider_step_recovery(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		rider_map_step_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
		break;
	case 1:
		start_player_recovery_walk(object);
		break;
	case 2:
		player_recovery_walk_right(object);
		break;
	case 3:
		player_recovery_walk_left(object);
		break;
	case 4:
		empty_placeholder_three();
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Starts the player's recovery walk after being hit, setting the state counter and clearing the hit
   flag. */
void start_player_recovery_walk(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		clear_object_bit_two(player);
		io_write8(player + 6u, 2u);
		io_write8(player + 0x86u, 2u);
		io_write16(player + 0x7Eu, 0xFFC0u);
	}
}

/* Moves the player right during recovery, flipping the sprite and clearing velocities when the walk
   target is reached. */
void player_recovery_walk_right(uint32_t player)
{
	uint16_t d7 = 0;
	uint32_t d0 = 0;

	clamp_object_y_position(player);
	if ((int8_t)io_read8(player + 0x7Cu) >= 0)
		return;
	d7 = (uint16_t)(io_read16(player + 0x54u) - 0x10u);
	d0 = build_word_value(0u);
	r65 = d0;
	if ((int16_t)d7 <= (int16_t)d0)
	{
		d0 = (uint16_t)(d0 + 0x10u);
		r65 = d0;
		io_write16(player + 0x54u, d0);
		io_write8(player + 2u, io_read8(player + 2u) ^ 0x20u);
		io_write16(player + 0x7Au, 0u);
		io_write16(player + 0x78u, 0u);
		clear_object_bit_two(player);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write16(player + 0x7Eu, 0xFFC0u);
		io_write16(player + 0x7Cu, 0x180u);
	}
}

/* Moves the player left during recovery, clearing velocities when the walk target is reached. */
void player_recovery_walk_left(uint32_t player)
{
	uint16_t d7 = 0;
	uint32_t d0 = 0;

	clamp_object_y_position(player);
	if ((int8_t)io_read8(player + 0x7Cu) >= 0)
		return;
	d7 = (uint16_t)(io_read16(player + 0x54u) - 0x10u);
	d0 = build_word_value(0u);
	r65 = d0;
	if ((int16_t)d0 < (int16_t)d7)
	{
		empty_placeholder_three();
		return;
	}
	d0 = (uint16_t)(d0 + 0x10u);
	io_write16(player + 0x54u, d0);
	clear_object_velocities(player);
	clear_object_bit_two(player);
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	r65 = d0;
	empty_placeholder_three();
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_three(void)
{
}

/* Builds a word value in the low bits of the input, using 0x68 or 8 depending on whether a global flag
   equals 1. */
uint32_t build_word_value(uint32_t value)
{
	value = (value & ~0xFFFFu) | 0x68u;
	if (unk_104300 != 1u)
		value = (value & ~0xFFFFu) | 8u;
	return value;
}

/* Dispatches a rider post-step action by the state byte at offset 0x73: knockback speed, launch up,
   clamp to ground, recovery walk stop, or face and decay. */
void dispatch_rider_post_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_knockback_speed(object);
		return;
	case 1:
		fire_object_upward(object, p_y_distance, p_target_slot);
		return;
	case 4:
		*p_target_slot = r84 & ~0xFFFFu;
		rider_step_face_and_decay(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		clamp_object_to_ground(object, p_y_distance, p_target_slot);
		return;
	case 3:
		player_recovery_walk_stop(object);
		return;
	}
}

/* Clamps the object's vertical position to the ground and, if it has fallen below, resets it to a fixed
   height with zero velocity and launches it upward. */
void clamp_object_to_ground(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) >= 0)
	{
		if (io_read16(object + 0x7Cu) != 0u)
			return;
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		return;
	}
	if ((int16_t)(io_read16(object + 0x54u) - 0x10u) > 0x88)
		return;
	io_write16(object + 0x54u, 0x98u);
	clear_object_velocities(object);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	direction = 0u;
	speed = 0x240u;
	r79 = 0x240u;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Stops the player's recovery walk when it reaches the walk limit, clearing velocities and the hit flag. */
void player_recovery_walk_stop(uint32_t player)
{
	clamp_object_y_position(player);
	if ((int8_t)io_read8(player + 0x7Cu) < 0 && (int16_t)(io_read16(player + 0x54u) - 0x10u) <= 0x88)
	{
		io_write16(player + 0x54u, 0x98u);
		clear_object_velocities(player);
		io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
		io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write16(player + 0x74u, 0x3Fu);
	}
}

/* Clamps the signed 16-bit value at offset 0x7C of the object to a floor of -0x700, resetting it to
   0xF900 and zeroing offset 0x7E when it goes below. */
void clamp_object_y_position(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
}

/* Decrements the object's frame timer and draws one frame of a boxed message through the shared text
   display routine. */
void run_box_message_frame(uint32_t object, uint32_t *p_text_number, uint32_t *p_box_flags, uint32_t *p_colour, uint32_t *p_text_position, uint32_t *p_extra_flags, uint32_t *p_code_table)
{
	uint32_t box_flags = *p_box_flags;
	uint32_t position_data = 0;

	if (io_read16(object + 0xF4u) != 0u)
		io_write16(object + 0xF4u, io_read16(object + 0xF4u) - 1u);
	position_data = box_01cb34_ADDRESS;
	*p_code_table = code_table_01cb3c_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_text_number, &box_flags, p_colour, p_text_position, p_extra_flags, p_code_table);
	*p_box_flags = (*p_box_flags & 0xFFFF0000u) | (box_flags & 0xFFFFu);
}

/* Loads the rider's position and speed, then dispatches to the correct collision or movement handler
   based on the rider's state byte at offset 0x2A. */
void run_rider_state_logic(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t d2 = 0;
	uint32_t jump_target = 0;

	x_position = (x_position & ~0xFFFFu) | mem_read16(position_data);
	r65 = x_position;
	position_data += 2u;
	r67 = mem_read16(position_data);
	position_data += 2u;
	d2 = mem_read16(position_data);
	r70 = d2;
	tile_number = (tile_number & ~0xFFFFu) | mem_read16(position_data + 2u);
	r74 = tile_number;
	if ((int8_t)io_read8(rider + 0x26u) < 0)
		r70 = (uint16_t)(0u - d2);
	jump_target = mem_read32(*p_target_slot + (uint16_t)((uint32_t)io_read8(rider + 0x2Au) << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_mounted_hit_ADDRESS:
		check_rider_mounted_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks the rider for map and sprite collisions and sets the object's state accordingly, falling back
   to double-jump checks or zone proximity when no sprite is hit. */
void resolve_rider_map_sprite_hit(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t first_y = 0, second_x = 0, y_position_2 = 0;
	uint32_t d7 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, object, &collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot);
		if (io_read8(object + 0x73u) != 0u)
		{
			updated_x_position = (uint16_t)r70;
			r82 = updated_x_position;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(y_position, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry || (uint8_t)r76 == 1u || (uint8_t)r76 == 2u)
			{
				if ((uint8_t)r76 != 3u)
				{
					updated_x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = updated_x_position;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(y_position, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u)
						reset_rider_state_to_seven(object);
					else
					{
						collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
						apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
						carry = check_screen_scroll_position();
						if (carry)
						{
							switch ((uint32_t)(int8_t)r76)
							{
							case 5:
								reset_rider_state_to_seven(object);
								break;
							case 3:
								x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
								first_y = (uint16_t)(r67 & 0xFFFFu);
								second_x = (uint16_t)(r70 & 0xFFFFu);
								y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
								check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
								break;
							case 1:
								toggle_object_state_four_three(object);
								break;
							case 2:
								toggle_object_state_three_four(object);
								break;
							case 4:
								reset_player_state_for_rider(object);
								break;
							case 6:
								clear_rider_state_fields();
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
								reset_rider_state_and_velocities(object);
								break;
							case 8:
								set_player_state_forty_six(object);
								break;
							}
						}
						else
						{
							check_horizontal_proximity_four_zones(object, &updated_x_position, &carry);
							if (carry)
							{
								if ((io_read8(r49 + 0x23u) & 1u) != 0u)
								{
									io_write8(object + 0x2Au, 0xAu);
									clear_player_state_and_velocities(object);
								}
								else
								{
									io_write8(object + 0x2Au, 0x18u);
									clear_player_state_and_velocities(object);
								}
							}
							else
							{
								switch ((uint32_t)(int8_t)r76)
								{
								case 5:
									reset_rider_state_to_seven(object);
									break;
								case 3:
									x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
									first_y = (uint16_t)(r67 & 0xFFFFu);
									second_x = (uint16_t)(r70 & 0xFFFFu);
									y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
									check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
									break;
								case 1:
									toggle_object_state_four_three(object);
									break;
								case 2:
									toggle_object_state_three_four(object);
									break;
								case 4:
									reset_player_state_for_rider(object);
									break;
								case 6:
									clear_rider_state_fields();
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
									reset_rider_state_and_velocities(object);
									break;
								case 8:
									set_player_state_forty_six(object);
									break;
								}
							}
						}
					}
				}
				else
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					first_y = (uint16_t)(r67 & 0xFFFFu);
					second_x = (uint16_t)(r70 & 0xFFFFu);
					y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
					check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				}
			}
			else
			{
				io_write8(object + 0x2Au, 6u);
				clear_player_state_and_velocities(object);
			}
		}
		else
		{
			d7 = randomize_sprite_attribute(d7, object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x13u, 2u);
			io_write8(object + 0x16u, 0u);
			d7 = generate_random_seed(d7);
			io_write8(object + 0x72u, ((uint8_t)d7 >> 4) + 8u);
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state to seven and clears its state counter and all velocities. */
void reset_rider_state_to_seven(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	clear_player_state_and_velocities(object);
}

/* Resets the player's state counter to zero and clears all velocity fields. */
void clear_player_state_and_velocities(uint32_t player)
{
	io_write8(player + 0x73u, 0u);
	clear_object_velocities(player);
}

/* Clears the object's velocity and movement fields at offsets 0x78 to 0x7E to zero. */
void clear_object_velocities(uint32_t object)
{
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks for a collision at two positions around the player, setting state five, seven, eight, nine, or
   toggling a flag and setting state one depending on which tile type is hit. */
void check_player_double_jump_collision(uint16_t first_x, uint16_t first_y, uint16_t second_x, uint32_t second_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_second_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t second_x_result = 0, y_position = 0;

	second_x_result = second_x;
	r82 = second_x_result;
	y_position = (uint16_t)(second_y + 0x48u);
	r74 = second_y;
	check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 3u)
	{
		io_write8(player + 0x2Au, 5u);
		clear_player_state_and_velocities(player);
	}
	else
	{
		second_x_result = (uint16_t)first_x;
		r82 = second_x_result;
		y_position = first_y;
		r74 = second_y;
		check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
			reset_rider_state_to_seven(player);
		else if ((r76 & 0x200u) != 0u)
		{
			io_write8(player + 0x2Au, 8u);
			clear_player_state_and_velocities(player);
		}
		else if ((r76 & 0x400u) != 0u)
		{
			io_write8(player + 0x2Au, 9u);
			clear_player_state_and_velocities(player);
		}
		else
		{
			io_write8(player + 0x2Bu, io_read8(player + 0x2Bu) ^ 1u);
			reset_rider_state_and_velocities(player);
		}
	}
	*p_second_x_result = (*p_second_x_result & 0xFFFF0000u) | (second_x_result & 0xFFFFu);
}

/* Sets the object's state to eight, nine, or five depending on which of the two flag bits is set,
   clearing velocities each time. */
void set_object_state_by_bit(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		io_write8(object + 0x2Au, 8u);
		clear_player_state_and_velocities(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		io_write8(object + 0x2Au, 9u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write8(object + 0x2Au, 5u);
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to four if its secondary state byte is nonzero, otherwise to three, clearing
   velocities each time. */
void toggle_object_state_four_three(uint32_t object)
{
	if (io_read8(object + 0x2Bu) != 0u)
	{
		io_write8(object + 0x2Au, 4u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write8(object + 0x2Au, 3u);
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to three if its secondary state byte is nonzero, otherwise to four, clearing
   velocities each time. */
void toggle_object_state_three_four(uint32_t object)
{
	if (io_read8(object + 0x2Bu) != 0u)
	{
		io_write8(object + 0x2Au, 3u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write8(object + 0x2Au, 4u);
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 and resets the state counter and all velocities. */
void reset_player_state_for_rider(uint32_t player)
{
	io_write8(player + 0x2Au, 2u);
	clear_player_state_and_velocities(player);
}

/* Clears the object's unused state fields to zero. */
void clear_rider_state_fields(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and all velocities. */
void reset_rider_state_and_velocities(uint32_t player)
{
	io_write8(player + 0x2Au, 1u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 38 and resets the state counter and all velocities. */
void set_player_state_forty_six(uint32_t player)
{
	io_write8(player + 0x2Au, 0x26u);
	clear_player_state_and_velocities(player);
}

/* Updates a rider's state each frame by checking map and sprite collisions, adjusting the vertical
   position, and transitioning to the appropriate state based on what the rider lands on or near. */
void resolve_rider_collision_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
		if (io_read8(rider + 0x73u) != 0u)
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
			r82 = *p_y_position;
			y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = *p_tile_line;
			if (carry == 0u && (uint8_t)r76 != 1u && (uint8_t)r76 != 2u)
			{
				io_write8(rider + 0x2Au, 6u);
				clear_player_state_and_velocities(rider);
				return;
			}
			if ((uint8_t)r76 == 3u)
			{
				io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
				first_y = (uint16_t)(r67 & 0xFFFFu);
				second_x = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				check_player_double_jump_collision((uint16_t)*p_x_position, first_y, second_x, tile_number, rider, p_tile_line, p_y_distance, p_y_position, p_target_slot);
				return;
			}
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_y_position;
			y_position_3 = (uint16_t)r67;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = *p_tile_line;
			if (carry == 0u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			*p_tile_line = (*p_tile_line & ~0xFFu) | (r76 & 0xFFu);
			apply_offset_to_position((uint8_t)*p_tile_line, rider, *p_target_slot);
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			carry = check_screen_scroll_position();
			if (carry == 0u)
			{
				check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
				if (carry)
				{
					if ((io_read8(r49 + 0x23u) & 1u) != 0u)
					{
						io_write8(rider + 0x2Au, 0xAu);
						clear_player_state_and_velocities(rider);
						return;
					}
					io_write8(rider + 0x2Au, 0x18u);
					clear_player_state_and_velocities(rider);
					return;
				}
			}
			d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
			switch ((uint32_t)(int16_t)d7)
			{
			case 20:
				reset_rider_state_to_seven(rider);
				return;
			case 12:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (r76 & 0xFF00u);
				set_object_state_by_bit((uint16_t)*p_tile_line, rider);
				break;
			case 4:
				toggle_object_state_four_three(rider);
				break;
			case 8:
				toggle_object_state_three_four(rider);
				break;
			case 16:
				reset_player_state_for_rider(rider);
				break;
			case 24:
				clear_rider_state_fields();
				break;
			case 28:
			case 32:
			case 36:
			case 40:
			case 52:
			case 56:
			case 60:
				reset_rider_state_and_velocities(rider);
				break;
			case 0:
			case 44:
			case 48:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (r76 & 0xFF00u);
				check_player_layer_and_face((uint16_t)*p_tile_line, d7, rider, p_x_position, p_y_position);
				break;
			}
		}
		else
		{
			if ((unk_104302 & 0x80u) != 0u)
				io_write8(rider + 0x2Bu, 1u);
			else if (io_read16(rider + 0xF4u) != 0u)
			{
				if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x58u)
				{
					io_write8(rider + 0x2Bu, 1u);
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = *p_y_position;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
					r76 = *p_tile_line;
					if (carry == 0u || (uint8_t)r76 == 5u)
						reset_rider_state_to_seven(rider);
					else
					{
						io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
						io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
						if (io_read8(rider + 0x13u) == 3u)
							aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
						else
							aim_sprite_with_direction(rider, p_y_distance, p_y_position);
					}
					return;
				}
				if (io_read16(rider + 0x50u) < 0x70u)
					io_write8(rider + 0x72u, 1u);
				else if (io_read16(rider + 0x50u) >= 0x190u)
				{
					if (io_read16(rider + 0x50u) < 0x1C0u)
					{
						io_write8(rider + 0x72u, 1u);
						*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
						r82 = *p_y_position;
						y_position_3 = (uint16_t)r67;
						check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
						r76 = *p_tile_line;
						if (carry == 0u || (uint8_t)r76 == 5u)
							reset_rider_state_to_seven(rider);
						else
						{
							io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
							io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
							if (io_read8(rider + 0x13u) == 3u)
								aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
							else
								aim_sprite_with_direction(rider, p_y_distance, p_y_position);
						}
						return;
					}
					io_write8(rider + 0x2Bu, 0u);
				}
			}
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_y_position;
			y_position_3 = (uint16_t)r67;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = *p_tile_line;
			if (carry == 0u || (uint8_t)r76 == 5u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			if (io_read8(rider + 0x13u) == 3u)
				aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
			else
				aim_sprite_with_direction(rider, p_y_distance, p_y_position);
		}
	}
}

/* Resets the aim flags, reads the facing and speed, sets the sprite direction vector, and writes the
   speed into the upper half of the speed result. */
void aim_sprite_with_direction(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(player + 0x13u, 3u);
	io_write8(player + 0x16u, 0u);
	d4 = io_read8(player + 0x26u);
	if (io_read8(player + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = player;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Decides whether the player stays onscreen or goes offscreen based on sprite position and state, and
   sets state 8 or 9 with a reset when the player must be repositioned. */
void check_player_layer_and_face(uint16_t layer_flags, uint32_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	sprite_attribute = (sprite_attribute & ~0xFFu) | io_read8(player + 0x51u);
	sprite_attribute = sprite_attribute & ~0xE0u;
	carry = (uint8_t)sprite_attribute < 0x1Eu;
	if ((uint8_t)sprite_attribute < 0x1Eu)
		resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
	else
	{
		sprite_attribute = generate_random_seed(sprite_attribute);
		carry = (uint8_t)sprite_attribute < 0x40u;
		if ((uint8_t)sprite_attribute >= 0x40u)
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
		else
		{
			carry = (uint8_t)sprite_attribute < 0x20u;
			if ((uint8_t)sprite_attribute >= 0x20u)
			{
				if ((layer_flags & 0x200u) != 0u)
				{
					io_write8(player + 0x2Au, 8u);
					clear_player_state_and_velocities(player);
				}
				else
					resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
			}
			else if ((layer_flags & 0x400u) == 0u)
				resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
			else if (unk_104300 != 2u)
			{
				io_write8(player + 0x2Au, 9u);
				clear_player_state_and_velocities(player);
			}
			else
			{
				carry = 0u;
				if (unk_10432B == 0u)
				{
					io_write8(player + 0x2Au, 9u);
					clear_player_state_and_velocities(player);
				}
				else if ((layer_flags & 0x200u) != 0u)
				{
					io_write8(player + 0x2Au, 8u);
					clear_player_state_and_velocities(player);
				}
				else
					resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
			}
		}
	}
}

/* Finds a free sprite slot for the player, then resolves its layer priority against the reference player
   to move it on or offscreen. */
void resolve_player_layer_priority(uint16_t layer_flags, uint32_t slot_index, uint32_t player, uint32_t carry, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint8_t d7 = 0;
	uint32_t other_player = 0;
	uint8_t t1 = 0;

	find_free_sprite_slot(player, p_slot_offset, &slot_index, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_object_offscreen_by_position(player);
		return;
	}
	if (io_read8(player + 0x72u) != 0u)
	{
		t1 = io_read8(player + 0x72u);
		io_write8(player + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_offscreen_flag = set_object_offscreen_by_position(player);
			return;
		}
	}
	randomize_sprite_attribute(slot_index, player);
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | io_read8(r49 + 3u);
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | ((uint8_t)*p_slot_offset >> 4);
	*p_slot_offset = *p_slot_offset & ~0xFCu;
	d7 = (io_read8(player + 3u) >> 4) & 3u;
	if ((uint8_t)*p_slot_offset == d7)
	{
		other_player = r49;
		r82 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if (d7 <= (uint8_t)*p_slot_offset)
	{
		if ((layer_flags & 0x200u) != 0u)
		{
			io_write8(player + 0x2Au, 8u);
			r82 = *p_slot_offset;
			clear_player_state_and_velocities(player);
			return;
		}
		other_player = r49;
		r82 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if ((layer_flags & 0x400u) == 0u)
	{
		other_player = r49;
		r82 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(player + 0x2Au, 9u);
	r82 = *p_slot_offset;
	clear_player_state_and_velocities(player);
}

/* Updates the player's offscreen flag based on screen scroll and position relative to another player,
   resetting the state counter. */
void update_player_offscreen_flag(uint32_t player, uint32_t other_player, uint32_t *p_offscreen_flag, uint32_t *p_scroll_position)
{
	uint32_t offscreen_flag = *p_offscreen_flag;
	uint16_t scroll_position = (uint16_t)*p_scroll_position;

	if (io_read8(player + 0xF3u) != 0u)
		io_write8(player + 0x73u, 0u);
	else
	{
		offscreen_flag = 0u;
		r65 = 0u;
		if ((unk_104302 & 0x80u) != 0u)
		{
			offscreen_flag = (uint8_t)(offscreen_flag + 1u);
			io_write8(player + 0x2Bu, offscreen_flag);
			io_write8(player + 0x73u, 0u);
		}
		else if (io_read16(player + 0xF4u) == 0u)
			offscreen_flag = set_player_offscreen_flag(player);
		else
		{
			scroll_position = io_read16(other_player + 0x50u);
			r82 = scroll_position;
			if (io_read16(player + 0x50u) <= scroll_position)
			{
				io_write8(player + 0x2Bu, offscreen_flag);
				io_write8(player + 0x73u, 0u);
			}
			else
			{
				offscreen_flag = (uint8_t)(offscreen_flag + 1u);
				io_write8(player + 0x2Bu, offscreen_flag);
				io_write8(player + 0x73u, 0u);
			}
		}
	}
	*p_offscreen_flag = offscreen_flag;
	*p_scroll_position = (*p_scroll_position & 0xFFFF0000u) | scroll_position;
}

/* Sets the object's offscreen flag at offset 0x2B based on its horizontal position and a global
   screen-scroll flag, and clears the state counter at offset 0x73. */
uint32_t set_player_offscreen_flag(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r65 = 0u;
	io_write8(object + 0xF3u, 1u);
	if ((unk_104302 & 0x80u) != 0u || (int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x58u || (io_read16(object + 0x50u) < 0x1C0u && io_read16(object + 0x50u) < 0x100u))
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x2Bu, d0);
	io_write8(object + 0x73u, 0u);
	return d0;
}

/* Sets the object's offscreen flag and resets its state counter based on its horizontal screen position. */
uint32_t set_object_offscreen_by_position(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r65 = 0u;
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(object + 0x2Bu, 1u);
		io_write8(object + 0x73u, 0u);
		return d0;
	}
	if (io_read16(object + 0xF4u) == 0u)
		return set_player_offscreen_flag(object);
	if ((int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x58u)
	{
		io_write8(object + 0x2Bu, 1u);
		io_write8(object + 0x73u, 0u);
		return d0;
	}
	if (io_read16(object + 0x50u) < 0x70u || io_read16(object + 0x50u) >= 0x1C0u)
	{
		io_write8(object + 0x2Bu, 0u);
		io_write8(object + 0x73u, 0u);
		return d0;
	}
	if (io_read16(object + 0x50u) >= 0x190u)
	{
		io_write8(object + 0x2Bu, 1u);
		io_write8(object + 0x73u, 0u);
		return d0;
	}
	return d0;
}

/* Updates the rider's mounted state each frame by checking map and sprite collisions, then transitions
   the state based on the collision type and zone. */
void update_rider_mounted_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(rider + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(rider + 0x2Bu, 1u);
		else if (io_read16(rider + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(rider + 0x50u) < 0 || io_read16(rider + 0x50u) < 0x58u)
			{
				io_write8(rider + 0x2Bu, 1u);
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = *p_updated_x_position;
				y_position_2 = (uint16_t)r67;
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
				r76 = *p_collision_tile;
				if (carry == 0u || (uint8_t)r76 == 5u)
				{
					reset_rider_state_to_seven(rider);
					return;
				}
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
				io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				if (io_read8(rider + 0x13u) == 4u)
				{
					aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
					return;
				}
				io_write8(rider + 0x13u, 4u);
				io_write8(rider + 0x16u, 0u);
				aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
				return;
			}
			if (io_read16(rider + 0x50u) < 0x70u)
				io_write8(rider + 0x72u, 1u);
			else if (io_read16(rider + 0x50u) >= 0x190u)
			{
				if (io_read16(rider + 0x50u) < 0x1C0u)
				{
					io_write8(rider + 0x72u, 1u);
					*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = *p_updated_x_position;
					y_position_2 = (uint16_t)r67;
					check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
					r76 = *p_collision_tile;
					if (carry == 0u || (uint8_t)r76 == 5u)
					{
						reset_rider_state_to_seven(rider);
						return;
					}
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					if (io_read8(rider + 0x13u) == 4u)
					{
						aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
						return;
					}
					io_write8(rider + 0x13u, 4u);
					io_write8(rider + 0x16u, 0u);
					aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
					return;
				}
				io_write8(rider + 0x2Bu, 0u);
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_rider_state_to_seven(rider);
			return;
		}
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(rider + 0x13u) == 4u)
		{
			aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
			return;
		}
		io_write8(rider + 0x13u, 4u);
		io_write8(rider + 0x16u, 0u);
		aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(rider + 0x2Au, 6u);
		clear_player_state_and_velocities(rider);
		return;
	}
	carry = check_screen_scroll_position();
	if (carry == 0u)
	{
		check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
		if (carry)
		{
			if ((io_read8(r49 + 0x23u) & 1u) != 0u)
			{
				io_write8(rider + 0x2Au, 0xAu);
				clear_player_state_and_velocities(rider);
				return;
			}
			io_write8(rider + 0x2Au, 0x18u);
			clear_player_state_and_velocities(rider);
			return;
		}
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)(((tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 != 3u)
		{
			io_write8(rider + 0x2Au, 0x16u);
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_rider_state_to_seven(rider);
			return;
		}
		if ((r76 & 0x200u) != 0u)
		{
			io_write8(rider + 0x2Au, 0x17u);
			clear_player_state_and_velocities(rider);
			return;
		}
		if ((r76 & 0x400u) != 0u)
		{
			io_write8(rider + 0x2Au, 9u);
			clear_player_state_and_velocities(rider);
			return;
		}
		io_write8(rider + 0x2Bu, io_read8(rider + 0x2Bu) ^ 1u);
		io_write8(rider + 0x2Au, 2u);
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(rider);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, rider, *p_target_slot);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_rider_state_to_seven(rider);
		return;
	case 4:
		toggle_object_state_four_three(rider);
		return;
	case 8:
		toggle_object_state_three_four(rider);
		return;
	case 24:
		clear_rider_state_fields();
		return;
	case 0:
	case 28:
	case 36:
	case 40:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_rider_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_forty_six(rider);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		set_state_from_action_flags((uint16_t)*p_collision_tile, rider);
		return;
	case 16:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		check_enemy_layer_transition((uint16_t)*p_collision_tile, d7, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* Reads the facing and speed and sets the sprite direction vector without resetting the aim flags first. */
void aim_sprite_no_flag_reset(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = io_read8(player + 0x26u);
	if (io_read8(player + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = player;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Sets the player's state byte to 23, 9, or 22 depending on which action flags are set, then clears the
   state counter and velocities. */
void set_state_from_action_flags(uint16_t action_flags, uint32_t player)
{
	if ((action_flags & 0x200u) != 0u)
	{
		io_write8(player + 0x2Au, 0x17u);
		clear_player_state_and_velocities(player);
		return;
	}
	if ((action_flags & 0x400u) != 0u)
	{
		io_write8(player + 0x2Au, 9u);
		clear_player_state_and_velocities(player);
		return;
	}
	io_write8(player + 0x2Au, 0x16u);
	clear_player_state_and_velocities(player);
}

/* Checks whether the enemy should change layers or go offscreen, comparing its layer to the player's and
   using random chance to decide whether to switch to a different state. */
void check_enemy_layer_transition(uint16_t spawn_flags, uint32_t object_data, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t other_player = 0;
	uint8_t t1 = 0;

	object_data = (object_data & ~0xFFu) | io_read8(enemy + 0x51u);
	object_data = object_data & ~0xE0u;
	carry = (uint8_t)object_data < 0x1Eu;
	if ((uint8_t)object_data >= 0x1Eu)
	{
		object_data = generate_random_seed(object_data);
		carry = (uint8_t)object_data < 0x40u;
		if ((uint8_t)object_data < 0x40u)
		{
			carry = (uint8_t)object_data < 0x20u;
			if ((uint8_t)object_data >= 0x20u)
			{
				if ((spawn_flags & 0x200u) != 0u)
				{
					io_write8(enemy + 0x2Au, 0x17u);
					clear_player_state_and_velocities(enemy);
					return;
				}
			}
			else if ((spawn_flags & 0x400u) != 0u)
			{
				io_write8(enemy + 0x2Au, 9u);
				clear_player_state_and_velocities(enemy);
				return;
			}
		}
	}
	find_free_sprite_slot(enemy, p_sprite_attribute, &object_data, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_object_offscreen_by_position(enemy);
		return;
	}
	if (io_read8(enemy + 0x72u) != 0u)
	{
		t1 = io_read8(enemy + 0x72u);
		io_write8(enemy + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_offscreen_flag = set_object_offscreen_by_position(enemy);
			return;
		}
	}
	randomize_sprite_attribute(object_data, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | io_read8(r49 + 3u);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	*p_sprite_attribute = *p_sprite_attribute & ~0xFCu;
	r82 = *p_sprite_attribute;
	d7 = (io_read8(enemy + 3u) >> 4) & 3u;
	if ((uint8_t)*p_sprite_attribute == d7)
	{
		other_player = r49;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if (d7 <= (uint8_t)*p_sprite_attribute)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			io_write8(enemy + 0x2Au, 0x17u);
			clear_player_state_and_velocities(enemy);
			return;
		}
		other_player = r49;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		other_player = r49;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	io_write8(enemy + 0x2Au, 9u);
	clear_player_state_and_velocities(enemy);
}

/* Checks the rider's platform and sprite collisions each frame, transitions to falling, jumping, or
   landing state, and launches a downward shot when the rider is on a platform. */
void update_rider_platform_state(uint32_t tile_number, uint32_t object, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(object + 0x2Bu, 1u);
		else if (io_read16(object + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x58u)
			{
				io_write8(object + 0x2Bu, 1u);
				*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = *p_y_position;
				y_position_3 = (uint16_t)r67;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
				r76 = *p_collision_tile;
				if (carry == 0u || (uint8_t)r76 == 5u)
				{
					reset_rider_state_to_seven(object);
					return;
				}
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				if (io_read8(object + 0x13u) == 3u)
				{
					launch_downward_projectile(object, p_y_distance, p_y_position);
					return;
				}
				launch_enemy_downward_shot(object, p_y_distance, p_y_position);
				return;
			}
			if (io_read16(object + 0x50u) < 0x70u)
				io_write8(object + 0x72u, 1u);
			else if (io_read16(object + 0x50u) >= 0x190u)
			{
				if (io_read16(object + 0x50u) < 0x1C0u)
				{
					io_write8(object + 0x72u, 1u);
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = *p_y_position;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
					r76 = *p_collision_tile;
					if (carry == 0u || (uint8_t)r76 == 5u)
					{
						reset_rider_state_to_seven(object);
						return;
					}
					io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					if (io_read8(object + 0x13u) == 3u)
					{
						launch_downward_projectile(object, p_y_distance, p_y_position);
						return;
					}
					launch_enemy_downward_shot(object, p_y_distance, p_y_position);
					return;
				}
				io_write8(object + 0x2Bu, 0u);
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 == 5u)
		{
			reset_rider_state_to_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x13u) == 3u)
		{
			launch_downward_projectile(object, p_y_distance, p_y_position);
			return;
		}
		launch_enemy_downward_shot(object, p_y_distance, p_y_position);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		carry = check_screen_scroll_position();
		if (carry == 0u)
		{
			check_horizontal_proximity_four_zones(object, p_y_position, &carry);
			if (carry)
			{
				if ((io_read8(r49 + 0x23u) & 1u) != 0u)
				{
					io_write8(object + 0x2Au, 0xAu);
					clear_player_state_and_velocities(object);
					return;
				}
				io_write8(object + 0x2Au, 0x18u);
				clear_player_state_and_velocities(object);
				return;
			}
		}
		if ((uint8_t)r76 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (r65 & 0xFF00u);
			first_y = (uint16_t)(r67 & 0xFFFFu);
			second_x = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_player_double_jump_collision((uint16_t)*p_x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_rider_state_to_seven(object);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_by_bit((uint16_t)*p_collision_tile, object);
		return;
	case 16:
		reset_player_state_for_rider(object);
		return;
	case 24:
		clear_rider_state_fields();
		return;
	case 0:
	case 28:
	case 36:
	case 40:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		reset_rider_state_and_velocities(object);
		return;
	case 32:
		set_player_state_forty_six(object);
		return;
	case 4:
		resolve_layer_priority_or_reset(d7, object, p_x_position, p_y_position);
		return;
	case 8:
		resolve_layer_priority_or_reset_alt(d7, object, p_x_position, p_y_position);
		return;
	}
}

/* Sets the enemy's animation and launches a projectile downward, storing the resulting speed and
   direction. */
void launch_enemy_downward_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t d5 = 0;

	io_write8(enemy + 0x13u, 3u);
	io_write8(enemy + 0x16u, 0u);
	launch_downward_projectile(enemy, &d5, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Launches a projectile downward at 0x20 degrees (mirrored when the object faces left), sets the
   object's speed and calls set_sprite_direction_vector. */
void launch_downward_projectile(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = 0x20u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Applies the layer priority from the reference player when the player's state byte is zero, otherwise
   resets the player's state to 4 and clears its velocities. */
void resolve_layer_priority_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(player + 0x2Bu) == 0u)
	{
		apply_layer_priority_from_r44(sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Resolves the player's layer priority against the reference player using the current layer flags from
   the global state. */
void apply_layer_priority_from_r44(uint16_t sprite_attribute, uint32_t player, uint32_t carry, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = (uint16_t)(r76 & 0xFF00u);
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
}

/* Applies the layer priority from the reference player when the player's state byte is nonzero,
   otherwise resets the player's state to 4 and clears its velocities. */
void resolve_layer_priority_or_reset_alt(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		apply_layer_priority_from_r44(sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(player + 0x2Au, 4u);
	clear_player_state_and_velocities(player);
}

/* Checks the rider's map collision, then checks for a sprite below or beside it and either resets to
   state seven or increments the jump counter and launches an upward shot. */
void check_rider_map_and_shoot(uint32_t tile_number, uint32_t object, uint32_t *p_screen_x, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_screen_x = (*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)*p_screen_x, y_position, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, &ignored, &ignored_2);
		if (io_read8(object + 0x73u) != 0u)
		{
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)r70;
			r82 = *p_screen_y;
			y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry)
			{
				carry = check_screen_scroll_position();
				if (carry == 0u)
				{
					check_horizontal_proximity_four_zones(object, p_screen_y, &carry);
					if (carry)
					{
						if ((io_read8(r49 + 0x23u) & 1u) != 0u)
						{
							io_write8(object + 0x2Au, 0xAu);
							clear_player_state_and_velocities(object);
						}
						else
						{
							io_write8(object + 0x2Au, 0x18u);
							clear_player_state_and_velocities(object);
						}
						return;
					}
				}
				if ((uint8_t)r76 == 3u)
				{
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u);
					first_y = (uint16_t)(r67 & 0xFFFFu);
					second_x = (uint16_t)(r70 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
					check_player_double_jump_collision((uint16_t)*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				}
			}
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_screen_y;
			y_position_2 = (uint16_t)r67;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry == 0u)
				reset_rider_state_to_seven(object);
			else
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
				d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
				switch ((uint32_t)(int16_t)d7)
				{
				case 20:
					reset_rider_state_to_seven(object);
					return;
				case 12:
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u);
					first_y = (uint16_t)(r67 & 0xFFFFu);
					second_x = (uint16_t)(r70 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
					check_player_double_jump_collision((uint16_t)*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				case 16:
					reset_player_state_for_rider(object);
					break;
				case 24:
					clear_rider_state_fields();
					break;
				case 0:
				case 28:
				case 36:
				case 40:
				case 44:
				case 48:
				case 52:
				case 56:
				case 60:
					reset_rider_state_and_velocities(object);
					break;
				case 32:
					set_player_state_forty_six(object);
					break;
				case 4:
					resolve_priority_alt_or_reset(d7, object, p_screen_x, p_screen_y);
					break;
				case 8:
					resolve_layer_priority_alt_inverted(d7, object, p_screen_x, p_screen_y);
					break;
				}
			}
		}
		else
		{
			if ((unk_104302 & 0x80u) != 0u)
				io_write8(object + 0x2Bu, 1u);
			else if (io_read16(object + 0xF4u) != 0u)
			{
				if ((int16_t)io_read16(object + 0x50u) < 0 || io_read16(object + 0x50u) < 0x58u)
				{
					io_write8(object + 0x2Bu, 1u);
					*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = *p_screen_y;
					y_position_2 = (uint16_t)r67;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = *p_collision_tile;
					if (carry == 0u || (uint8_t)r76 == 5u)
						reset_rider_state_to_seven(object);
					else
					{
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
						if (io_read8(object + 0x13u) == 3u)
							aim_rider_upward(object, p_tile_line, p_screen_y);
						else
							launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
					}
					return;
				}
				if (io_read16(object + 0x50u) < 0x70u)
					io_write8(object + 0x72u, 1u);
				else if (io_read16(object + 0x50u) >= 0x190u)
				{
					if (io_read16(object + 0x50u) < 0x1C0u)
					{
						io_write8(object + 0x72u, 1u);
						*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u));
						r82 = *p_screen_y;
						y_position_2 = (uint16_t)r67;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
						r76 = *p_collision_tile;
						if (carry == 0u || (uint8_t)r76 == 5u)
							reset_rider_state_to_seven(object);
						else
						{
							io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
							io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
							if (io_read8(object + 0x13u) == 3u)
								aim_rider_upward(object, p_tile_line, p_screen_y);
							else
								launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
						}
						return;
					}
					io_write8(object + 0x2Bu, 0u);
				}
			}
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_screen_y;
			y_position_2 = (uint16_t)r67;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry == 0u || (uint8_t)r76 == 5u)
			{
				reset_rider_state_to_seven(object);
				return;
			}
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_tile_line & ~0xFFu) | (r79 & 0xFFu)));
			if (io_read8(object + 0x13u) == 3u)
				aim_rider_upward(object, p_tile_line, p_screen_y);
			else
				launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
		}
	}
}

/* Sets the enemy's animation and launches a projectile upward, storing the resulting speed and
   direction. */
void launch_enemy_upward_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t d5 = 0;

	io_write8(enemy + 0x13u, 3u);
	io_write8(enemy + 0x16u, 0u);
	aim_rider_upward(enemy, &d5, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Launches a projectile upward at 0x60 degrees (mirrored when the object faces left), sets the object's
   speed and calls set_sprite_direction_vector. */
void aim_rider_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = 0x60u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Applies the alternate layer priority resolution when the player's state byte is nonzero, otherwise
   sets the player's state to 3 and clears its velocities. */
void resolve_priority_alt_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		apply_layer_priority_from_r44_alt(sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
		return;
	}
	io_write8(player + 0x2Au, 3u);
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 and clears velocities when the state byte is nonzero, otherwise applies
   the alternate layer priority resolution. */
void resolve_layer_priority_alt_inverted(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		io_write8(player + 0x2Au, 3u);
		clear_player_state_and_velocities(player);
		return;
	}
	apply_layer_priority_from_r44_alt(sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
}

/* Resolves the player's layer priority against the reference player using the current layer flags from
   the global state. */
void apply_layer_priority_from_r44_alt(uint16_t sprite_attribute, uint32_t player, uint32_t carry, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = (uint16_t)(r76 & 0xFF00u);
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, carry, p_offscreen_flag, p_slot_offset);
}

/* Tries to enter state thirty-two, then updates the rider's map direction and dispatches to ledge
   bounce, forward landing, or collision handling by sub-state. */
void rider_step_jump_and_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		enemy_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		check_forward_landing_with_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		check_forward_landing_entry(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Checks for a sprite collision at the enemy's jumping position and, on a hit that is not a wall,
   bounces the enemy off the ledge. */
void enemy_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(enemy + 0x13u, 7u);
	x_position_2 = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Unused: Sets the object's launch velocity using a direction vector computed from its facing sign, with
   a higher speed when a collision is detected at the launch position. */
void unreached_01d508(uint16_t launch_x, uint32_t launch_y, uint32_t unused_param_d4, uint32_t unused_param_d5, uint32_t object, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d4 = 0;
	uint16_t speed = 0;
	uint32_t d6 = 0, ignored = 0, object_2 = 0, y_position = 0;

	mem_write8(object + 0x16u, 0u);
	d6 = (uint16_t)launch_x;
	r82 = d6;
	y_position = (uint16_t)(launch_y + 0x28u);
	check_sprite_collision(launch_y, object, sr_system, &unused_param_d4, &unused_param_d5, &d6, &y_position, &ignored, &carry, &extend);
	if (carry)
	{
		d4 = 8u;
		if ((int8_t)mem_read8(object + 0x26u) < 0)
			d4 = (uint8_t)(0u - d4);
		speed = 0x640u;
		r79 = 0x640u;
	}
	else
	{
		d4 = 8u;
		if ((int8_t)mem_read8(object + 0x26u) < 0)
			d4 = (uint8_t)(0u - d4);
		speed = 0x540u;
		r79 = 0x540u;
	}
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	set_sprite_direction_vector(d4, speed, object_2);
}

/* Checks vertical proximity with a timer, then checks for a forward landing surface and stores the
   resulting vertical distance. */
void check_forward_landing_with_timer(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;
	uint16_t x_offset = 0;

	check_vertical_proximity_with_timer(object, &result_y, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	x_offset = (uint16_t)(r67 & 0xFFFFu);
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks vertical proximity entry, then checks for a forward landing surface and stores the resulting
   vertical distance. */
void check_forward_landing_entry(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;
	uint16_t x_offset = 0;

	check_vertical_proximity_entry(object, &result_y, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	x_offset = (uint16_t)(r67 & 0xFFFFu);
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks ground below the falling enemy, then looks for a surface ahead and stops the enemy on it, or
   sets its state to 32 when the stage is not ready. */
void check_forward_landing(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t result_y = *p_result_y;
	uint32_t carry = 0, extend = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	clamp_object_y_position(enemy);
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, &y_distance, &result_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			result_y = (uint16_t)y_position;
			r82 = result_y;
			y_position_2 = x_offset;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry && (uint8_t)r76 != 5u)
			{
				if ((uint8_t)r76 != 3u)
				{
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
					clear_object_velocities(enemy);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
				}
				else
				{
					stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
					result_y = (uint16_t)y_position;
					r82 = result_y;
					y_position_2 = (uint16_t)(x_offset - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
					r76 = *p_collision_tile;
					if (carry == 0u || (uint8_t)r76 != 3u)
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						clear_object_velocities(enemy);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						r79 = y_distance;
					}
				}
			}
		}
		else
			set_enemy_state_32(enemy);
	}
	*p_y_distance = y_distance;
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Sets the enemy's state to 32 by clearing its facing, animation, and velocities. */
void set_enemy_state_32(uint32_t enemy)
{
	set_player_state_32(enemy);
}

/* Checks for a sprite collision and, on a hit, adjusts the scroll position and changes the object's
   state according to the tile type. */
void collide_and_change_state(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = (uint16_t)angle;
	r82 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 8:
			set_player_state_forty_six(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_fourteen(object);
			break;
		case 4:
			set_object_state_fifteen(object);
			break;
		case 5:
			y_distance = (y_distance & ~0xFFu) | (r79 & 0xFFu);
			subtract_object_scroll_x((uint16_t)y_distance, object);
			break;
		}
	}
	*p_y_distance = y_distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's type byte to 14 and resets its state counter and velocities. */
void set_object_state_fourteen(uint32_t object)
{
	io_write8(object + 0x2Au, 0xEu);
	clear_player_state_and_velocities(object);
}

/* Sets the object's type byte to 15 and resets its state counter and velocities. */
void set_object_state_fifteen(uint32_t object)
{
	io_write8(object + 0x2Au, 0xFu);
	clear_player_state_and_velocities(object);
}

/* Subtracts the given amount from the object's horizontal scroll position at offset 0x54. */
void subtract_object_scroll_x(uint16_t amount, uint32_t object)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) - amount);
}

/* Checks state twenty, updates the rider's map direction, then dispatches to a collision or landing
   check based on the rider's sub-state. */
void rider_dispatch_collision_substates(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		collide_and_change_state(x_position, distance, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_offset = (uint16_t)(r67 & 0xFFFFu);
		check_forward_bounce(x_position, x_offset, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_step_screen_offset_landing((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_screen_and_check_forward_landing((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and bounces the enemy off it, or stops it in state 7 when nothing is hit. */
void check_forward_bounce(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | (uint16_t)y_position;
	r82 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(enemy + 0x13u, 0xFu);
	io_write8(enemy + 0x16u, 0u);
	x_position = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	bounce_off_ledge(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset from its velocities, then checks for a forward landing surface with
   a timer. */
void rider_step_screen_offset_landing(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;

	update_object_screen_offset(object);
	check_forward_landing_with_timer(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Updates the object's screen offset at offsets 0x108 and 0x10C by adding a velocity pair, choosing
   between two velocity sets based on a facing-direction bit. */
void update_object_screen_offset(uint32_t object)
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

/* Updates the object's screen offset, then checks for a forward landing surface and stores the resulting
   vertical distance. */
void update_screen_and_check_forward_landing(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;

	update_object_screen_offset(object);
	check_forward_landing_entry(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Dispatches enemy collision handling by sub-state, performing map direction update, state change,
   forward redirect, or overhead checks. */
void enemy_state_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 3:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_offset = (uint16_t)(r67 & 0xFFFFu);
		check_forward_redirect(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		check_overhead_with_timer((uint8_t)y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		check_overhead_entry((uint8_t)y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and redirects the enemy away from it, or stops it in state 7 when nothing
   is hit. */
void check_forward_redirect(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | (uint16_t)y_position;
	r82 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write8(enemy + 0x13u, 8u);
	angle = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Checks for a collision and, whether hit or not, sets the object's direction and speed to move away
   from or toward the obstacle. */
void collide_and_set_direction(uint16_t angle, uint32_t tile_number, uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	io_write8(object + 0x16u, 0u);
	if (unk_104300 != 4u || unk_106032 < 0x520u || (unk_106032 < 0x680u && unk_106032 >= 0x5C0u))
	{
		direction = (direction & ~0xFFu) | 0xCu;
		if (io_read8(object + 0x2Bu) != 0u)
			direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
		speed = (speed & ~0xFFFFu) | 0x380u;
		r79 = speed;
		d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
	}
	else
	{
		d6 = angle;
		r82 = d6;
		y_position = (uint16_t)(tile_number - 0x20u);
		check_sprite_collision(tile_number, object, 0u, &direction, &speed, &d6, &y_position, p_target_slot, &carry, &extend);
		if (carry == 0u)
		{
			direction = (direction & ~0xFFu) | 0x20u;
			if (io_read8(object + 0x2Bu) != 0u)
				direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
			speed = (speed & ~0xFFFFu) | 0x4C0u;
			r79 = speed;
			d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
		}
		else
		{
			direction = (direction & ~0xFFu) | 0xCu;
			if (io_read8(object + 0x2Bu) != 0u)
				direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
			speed = (speed & ~0xFFFFu) | 0x380u;
			r79 = speed;
			d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
		}
	}
	*p_direction = direction;
	*p_speed = speed;
	*p_direction_vector = d6;
}

/* Checks vertical proximity with a timer, then checks for an overhead ceiling and adjusts the object's
   vertical position. */
void check_overhead_with_timer(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;

	check_vertical_proximity_with_timer(object, &result_y, &extend);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks vertical proximity entry, then checks for an overhead ceiling and adjusts the object's vertical
   position. */
void check_overhead_entry(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;

	check_vertical_proximity_entry(object, &result_y, &extend);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks ground below the falling enemy, then checks for a ceiling above and adjusts the enemy's
   vertical position accordingly. */
void check_overhead_clearance(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t distance = 0, x_position = 0;

	clamp_object_y_position(enemy);
	if (io_read16(enemy + 0x7Cu) == 0u)
	{
		if (io_read16(enemy + 0x7Eu) == 0u)
			io_write16(enemy + 0x7Eu, 0xFFC0u);
	}
	else if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		x_position = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
		{
			y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
			distance = (uint16_t)(r67 & 0xFFFFu);
			collide_check_above(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		}
		else
			set_enemy_state_32(enemy);
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks for a collision and, on a hit with a non-floor tile, re-checks eight units above to decide
   whether to stop the object or keep its height. */
void collide_check_above(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;
	uint16_t stack = 0;

	y_position = (uint16_t)angle;
	r82 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 != 5u)
	{
		if ((uint8_t)r76 != 3u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		}
		else
		{
			stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
			y_position = (uint16_t)angle;
			r82 = y_position;
			y_position_2 = (uint16_t)(distance - 8u);
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry == 0u || (uint8_t)r76 != 3u)
			{
				y_distance = (y_distance & ~0xFFFFu) | stack;
				r79 = y_distance;
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
				clear_object_velocities(object);
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			}
			else
			{
				y_distance = (y_distance & ~0xFFFFu) | stack;
				r79 = y_distance;
			}
		}
	}
	*p_y_distance = y_distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Tries to enter state 20, otherwise updates the rider's map direction and branches on the object's
   sub-state to collide, bounce downward, or stop on ground below. */
void rider_movement_and_bounce(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t distance = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 2:
			y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
			distance = (uint16_t)(r67 & 0xFFFFu);
			collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		case 0:
			result_y = bounce_object_downward(result_y, object);
			break;
		case 1:
			check_below_and_stop(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		}
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Increments the object's bounce counter, checks vertical proximity, sets the object's facing direction
   based on whether it carries, clears its velocities and sets a downward speed. */
uint32_t bounce_object_downward(uint32_t vertical_distance, uint32_t object)
{
	uint32_t carry = 0, extend = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
	if (carry == 0u)
		io_write8(object + 0x13u, 9u);
	else
		io_write8(object + 0x13u, 0x1Bu);
	io_write8(object + 0x16u, 0u);
	clear_object_velocities(object);
	io_write16(object + 0x7Eu, 0xFFC0u);
	return vertical_distance;
}

/* Checks vertical proximity, then checks for ground below the enemy and stops it if it hits solid
   ground. */
void check_below_and_stop(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t distance = 0;
	uint32_t d6 = 0, ignored = 0;

	check_vertical_proximity_entry(enemy, &ignored, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	distance = (uint16_t)(r67 & 0xFFFFu);
	collide_check_below(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the object's vertical position, checks for a collision with a non-floor tile, and stops the
   object if it hits solid ground. */
void collide_check_below(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	y_position = (uint16_t)angle;
	r82 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (uint8_t)r76 != 5u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches rider collision handling by sub-state, covering sprite collision, platform landing,
   overhead, facing direction, and projectile launch. */
void rider_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_position = (uint16_t)(r67 & 0xFFFFu);
		rider_sprite_collision_check(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 3:
		*p_result_y = update_object_facing_direction(*p_result_y, object);
		return;
	case 4:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		check_platform_landing(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 5:
		launch_horizontal_projectile(object, p_y_distance, p_result_y);
		return;
	case 6:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		check_rider_platform_below(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 7:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		check_rider_platform_transition(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction, checks for a sprite collision, and either resets the object to
   state seven or advances its sub-state and applies upward velocity offsets. */
void rider_sprite_collision_check(uint16_t y_position, uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, result_y = 0, y_position_2 = 0;

	update_rider_map_direction(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	result_y = (uint16_t)y_position;
	r82 = result_y;
	y_position_2 = x_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks the rider's map and sprite collision and sets state seven on a miss, or lands the rider on the
   platform with a bounce when the landing flag is set. */
void check_rider_platform_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	r82 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
		io_write8(object + 0x2Au, 7u);
		clear_player_state_and_velocities(object);
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	*p_collision_tile &= ~0xFFu;
	clear_object_velocities(object);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	r79 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks map and sprite collisions above the rider and sets a downward velocity when no blocking tile is
   found at the primary or secondary height. */
void check_rider_platform_overhead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write16(object + 0x7Eu, 0xFFC0u);
		}
	}
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the sprite frame counter and increments the state counter while clearing the facing-direction
   flag when the object is moving left. */
uint32_t update_object_facing_direction(uint32_t count, uint32_t object)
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

/* Checks for a platform or surface under the object and, on a hit, increments its landing counter and
   adjusts its vertical position. */
void check_platform_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	r82 = x_position;
	y_position_2 = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(object);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* If the object's flag bit is set, increments the bounce counter, clears the flag, and launches a
   projectile horizontally at speed 0x4C0 using set_sprite_direction_vector. */
void launch_horizontal_projectile(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	direction = 0u;
	speed = 0x4C0u;
	r79 = 0x4C0u;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's vertical offset and checks for a platform below, landing on it and clearing
   velocities when the collision is valid. */
void check_rider_platform_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	if ((int8_t)io_read8(object + 0x7Cu) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		io_write8(object + 6u, 8u);
		io_write8(object + 0x86u, 8u);
		io_write8(object + 0x106u, 8u);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map and sprite collisions for the rider and transitions to the appropriate state based on the
   collision tile type when the landing flag is set. */
void check_rider_platform_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			collision_tile = (collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
			set_object_state_by_bit((uint16_t)collision_tile, object);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			clear_rider_state_fields();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_forty_six(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's platform-related sub-state to the appropriate
   collision, landing, or surface check. */
void rider_dispatch_platform_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_platform_below(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_platform_transition(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_check_and_set_state_ten(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		update_screen_and_check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		update_screen_and_check_rider_overhead(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		*p_target_slot = update_object_position_and_facing(*p_target_slot, rider);
		return;
	case 4:
		check_surface_below(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 5:
		launch_enemy_horizontal_shot(rider, p_y_distance, p_target_slot);
		return;
	}
}

/* Checks for a map and sprite collision at the rider's position and sets state seven on no hit or a
   state change with a specific timer value on a hit. */
void rider_check_and_set_state_ten(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x10u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the object's screen offset and then checks for a rider platform landing surface. */
void update_screen_and_check_rider_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;

	update_object_screen_offset(object);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset and then checks for a rider platform overhead ceiling. */
void update_screen_and_check_rider_overhead(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_object_screen_offset(object);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the object's screen offset and then its facing direction and state counter. */
uint32_t update_object_position_and_facing(uint32_t count, uint32_t object)
{
	update_object_screen_offset(object);
	return update_object_facing_direction(count, object);
}

/* Updates the object's screen offset and checks for a platform or surface beneath it to land on. */
void check_surface_below(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t d6 = 0;

	update_object_screen_offset(enemy);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	check_platform_landing(y_position, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Updates the enemy's screen offset and launches a horizontal projectile, storing the resulting speed
   and direction. */
void launch_enemy_horizontal_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t speed_result = *p_speed_result;

	update_object_screen_offset(enemy);
	launch_horizontal_projectile(enemy, &speed_result, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (speed_result & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's jump-related sub-state to the appropriate proximity,
   collision, or map check. */
void rider_dispatch_jump_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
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
		rider_check_and_set_state_eleven(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_collide_and_launch(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 8:
		update_rider_position_with_proximity(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 12:
		rider_check_vertical_proximity_jump(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 16:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Checks for a map and sprite collision at the rider's position and sets state seven on no hit or a
   state change with a different timer value on a hit. */
void rider_check_and_set_state_eleven(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xBu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position, and on a hit adjusts the scroll, clears velocities,
   and launches the object in a new direction. */
void rider_collide_and_launch(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
	if (carry == 0u || (uint8_t)r76 == 5u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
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
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	r79 = *p_y_distance;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks vertical proximity with a timer, then updates the rider's position and checks for map or sprite
   collisions. */
void update_rider_position_with_proximity(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;
	uint32_t d6 = 0, ignored = 0;

	check_vertical_proximity_with_timer(object, &ignored, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	rider_update_position_and_collide(y_position, y_position_2, tile_number, object, extend, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks vertical proximity for entry, then updates the rider's position and collision for the jump
   state. */
void rider_check_vertical_proximity_jump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	check_vertical_proximity_entry(rider, &ignored, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	rider_update_position_and_collide(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the object's vertical position, then updates map direction or checks sprite collision depending
   on the vertical state, adjusting the scroll and clearing velocities on a hit. */
void rider_update_position_and_collide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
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
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			clear_object_velocities(object);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 6u, 0x20u);
			io_write8(object + 0x86u, 0x20u);
			io_write8(object + 0x106u, 0x20u);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Combines the high byte of the x position with globals, then checks for a map collision and changes the
   object's state accordingly. */
void rider_map_collide_and_change_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	distance = (uint16_t)(r67 & 0xFFFFu);
	collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks vertical proximity and map animations for the walking state, then checks platform landing or
   sprite collision. */
void rider_check_vertical_proximity_walk(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t jump_height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			jump_height = (uint16_t)(r67 & 0xFFFFu);
			check_platform_landing_jump(x_position, jump_height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			rider_collide_with_offset_and_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object after a jump, applying a position offset and setting the
   object's animation state on a hit, or resetting it to state seven on a miss. */
void check_platform_landing_jump(uint16_t y_position, uint16_t jump_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = (uint16_t)y_position;
	r82 = x_position;
	y_position_2 = jump_height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		tile_result = (tile_result & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 0xCu);
		io_write8(object + 0x16u, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Combines the high byte of the x position with globals, checks for a collision with offset, and sets
   the object's state on a hit when a flag is active. */
void rider_collide_with_offset_and_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_sprite_and_set_state(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks for a sprite collision and sets the object's state according to the collision type, or state
   seven if nothing was hit. */
void check_sprite_and_set_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t second_x = 0;
	uint32_t d6 = 0, y_position_2 = 0;

	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			second_x = (uint16_t)(r70 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
			check_player_double_jump_collision(x_position, y_position, second_x, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			clear_rider_state_fields();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_forty_six(object);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks vertical proximity and map animations for the falling state, then checks platform landing or
   sprite landing. */
void rider_check_vertical_proximity_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t walk_height = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			walk_height = (uint16_t)(r67 & 0xFFFFu);
			check_platform_landing_walk(x_position, walk_height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			check_rider_landing_sprite(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object while walking, incrementing the landing counter and setting the
   object's animation state on a hit, or resetting it to state seven on a miss. */
void check_platform_landing_walk(uint16_t y_position, uint16_t walk_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = (uint16_t)y_position;
	r82 = x_position;
	y_position_2 = walk_height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u || (uint8_t)r76 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 0xDu);
		io_write8(object + 0x16u, 0u);
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a sprite collision and sets the rider's state according to the collision type, or state
   seven if nothing was hit. */
void check_rider_landing_sprite(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t x_position_result = (uint16_t)*p_x_position_result;
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	if ((io_read8(rider + 0x116u) & 4u) == 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_sprite_and_set_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's platform-fall sub-state to the appropriate jump,
   landing, or fall check. */
void rider_dispatch_platform_fall(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 16:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		rider_jump_from_platform(x_position, tile_number, d7, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		rider_handle_platform_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 8:
		rider_check_platform_fall_timed(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 12:
		rider_check_platform_fall_entry(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Generates a random direction, updates the rider's map direction, increments the jump counter, and sets
   the rider's animation states for a jump from a platform. */
void rider_jump_from_platform(uint16_t x_position, uint32_t tile_number, uint32_t seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	seed = generate_random_seed(seed);
	io_write8(rider + 0x74u, (uint16_t)((seed & 0xF0u) + 0x80u) >> 4);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &d6, p_target_slot);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x13u, 0xEu);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 6u, 4u);
	io_write8(rider + 0x86u, 4u);
	io_write8(rider + 0x106u, 4u);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}
