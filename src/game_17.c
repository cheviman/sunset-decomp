/**
 *    Name:        game_17.c
 *    Description: the game's functions, part 17 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* When the hit flag is set, increments the player's animation frame, clears the hit bit in the state and
   animation bytes, and sets the invulnerability flag. */
void set_player_hit_state(uint32_t player)
{
	if (unk_106185 != 0u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
		io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
		io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
		io_write8(player + 0x2Bu, 1u);
	}
}

/* When the hit bit is set in the player's state, resets the animation state to 7, clears the hit bit,
   increments the animation frame and sets the frame delay. */
void trigger_player_hit_animation(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x13u, 7u);
		io_write8(player + 0x16u, 0u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x72u, 0x10u);
	}
}

/* Decrements the player's hit timer; when it reaches 1, increments the animation frame and clears the
   hit flag. */
void decrement_player_hit_timer(uint32_t player)
{
	uint8_t t1 = 0;

	t1 = io_read8(player + 0x72u);
	io_write8(player + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		unk_106185 = 0u;
	}
}

/* When knockback is not active, sets the player's movement flags to 0xC0, advances the animation state
   by 2, resets the frame counter and clears the hit bit. */
void set_player_knockback(uint32_t player)
{
	if (unk_104318 == 0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) | 0xC0u);
		io_write8(player + 0x2Au, io_read8(player + 0x2Au) + 2u);
		io_write8(player + 0x73u, 0u);
		io_write8(player + 0x13u, 2u);
		io_write8(player + 0x16u, 0u);
	}
}

/* Dispatches the object's action state through four phases: set fall speed, check fire and set state,
   set global action flag, and reset to idle. */
void handle_object_fall_fire_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_player_fall_speed(object);
		return;
	case 1:
		check_enemy_fire_and_set_state(object);
		return;
	case 2:
		set_global_action_flag(object);
		return;
	case 3:
		reset_enemy_to_idle(object);
		return;
	}
}

/* Increments the player's animation frame and sets the vertical speed to 0x40 in the player and its
   three shadow copies. */
void set_player_fall_speed(uint32_t player)
{
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write8(player + 0x26u, 0x40u);
	io_write8(player + 0xA6u, 0x40u);
	io_write8(player + 0x126u, 0x40u);
	io_write8(player + 0x1A6u, 0x40u);
}

/* When the enemy's action flag is set, sets its state byte to 8, clears the flag, and advances the frame
   counter. */
void check_enemy_fire_and_set_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x13u, 8u);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* When the enemy's action flag is set, sets a global action flag and advances the enemy's frame counter. */
void set_global_action_flag(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		unk_106185 = 1u;
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Resets the enemy to its idle state by clearing the global action flag, setting animation flags,
   advancing the state, and zeroing the frame counter. */
void reset_enemy_to_idle(uint32_t enemy)
{
	if (unk_106185 == 0u)
	{
		unk_104318 = 0u;
		io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0xC0u);
		io_write8(enemy + 0x2Au, io_read8(enemy + 0x2Au) + 1u);
		io_write8(enemy + 0x73u, 0u);
		io_write8(enemy + 0x13u, 3u);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* Steps a Smith brother's scroll and spawn state, setting sprite scroll, checking sprite slots, spawning
   wave batches, or clearing the frame counter on action. */
void step_brother_scroll_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	switch ((uint32_t)(int8_t)io_read8(brother + 0x73u))
	{
	case 0:
		set_brother_sprite_scroll(brother, p_speed_x, p_scroll_tile);
		break;
	case 1:
		check_sprite_slots_and_advance(brother);
		break;
	case 2:
		spawn_brother_wave_on_flag(brother, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		break;
	case 3:
		clear_frame_counter_on_action(brother);
		break;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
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

/* Initialises the rider's wave entry by reading its position, clamping it, and spawning a batch of
   enemies if the position is below a threshold. */
void initialise_rider_wave_entry(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint32_t screen_position = *p_screen_position;
	uint32_t speed_x = *p_speed_x;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_3 = 0, ignored_4 = 0, table_address = 0;

	screen_position = (screen_position & ~0xFFFFu) | io_read16(rider + 0x54u);
	r65 = screen_position;
	if ((uint16_t)screen_position < 0x61u)
	{
		io_write16(rider + 0x54u, 0x60u);
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
		table_address = child_script_028b66_ADDRESS;
		initialise_wave_batch(rider, table_address, &ignored, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored_3, &ignored_4, p_wave_data, &extend);
		screen_position = r64 & 0xFFu;
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x32u, 0x28u);
	}
	*p_screen_position = screen_position;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
}

/* Advances the Smith brothers' wave spawner, clears direction bits, and sets a fixed scroll speed when
   direction reaches fifteen. */
void update_brother_wave_motion(uint32_t brother, uint32_t *p_direction, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t ignored = 0;

	clear_entity_direction_bits(brother);
	advance_wave_spawner_direct(brother, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_direction = r64 & 0xFFu;
	if (*p_direction == 0xFu)
	{
		io_write16(brother + 0x34u, 0x28u);
		io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	}
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Counts down the entity's timer at offset 0x32 and, when it expires, clears the high bit of four
   direction or facing fields. */
void clear_entity_direction_bits(uint32_t entity)
{
	uint8_t t1 = 0;

	t1 = io_read8(entity + 0x32u);
	io_write8(entity + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(entity + 2u, io_read8(entity + 2u) & 0x7Fu);
		io_write8(entity + 0x82u, io_read8(entity + 0x82u) & 0x7Fu);
		io_write8(entity + 0x102u, io_read8(entity + 0x102u) & 0x7Fu);
		io_write8(entity + 0x182u, io_read8(entity + 0x182u) & 0x7Fu);
	}
}

/* Counts down a 16-bit timer at offset 0x34 and, when it expires, reloads it with a default value,
   increments the animation frame, and sets a global flag. */
void reset_entity_long_timer(uint32_t entity)
{
	uint16_t t1 = 0;

	t1 = io_read16(entity + 0x34u);
	io_write16(entity + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(entity + 0x34u, 0x12Cu);
		io_write8(entity + 0x73u, io_read8(entity + 0x73u) + 1u);
		unk_105830 = 1u;
	}
}

/* Decrements the object's 16-bit countdown at offset 0x34, increments the sub-state at offset 0x73 and a
   global counter when it reaches 1, then resets the entity's action state. */
void advance_brother_state_timer(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		reset_entity_action_state();
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	unk_104007++;
	reset_entity_action_state();
}

/* Resets the entity's action state bytes at offsets 0x13 and 0x16. */
void reset_entity_action_state(void)
{
}

/* Spawns a batch of enemies for the rider using one of two wave tables depending on a flag in the
   rider's data. */
void spawn_rider_wave_batch(uint32_t rider, uint32_t *p_screen_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	if (io_read8(rider + 0x43u) == 0u)
	{
		table_address = 0x28BC8u;
		initialise_wave_batch(rider, table_address, p_screen_position, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data, &extend);
	}
	else
	{
		table_address = child_script_028bc0_ADDRESS;
		initialise_wave_batch(rider, table_address, p_screen_position, &speed_x, p_speed_y, p_speed_z, p_object_pointer, &ignored, &ignored_2, p_wave_data, &extend);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
}

/* Decrements the object's 16-bit value at offset 0x54 by 17 and then delegates to the stream handler
   that sets control and speed fields. */
uint32_t stream_handler_028bd0(uint32_t stream_data, uint32_t object)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) - 0x11u);
	return stream_handler_028bd6(stream_data, object);
}

/* Reads the entity's control byte, clears its upper bits, sets a fixed value, and writes the result to
   four control fields and four speed fields. */
uint32_t stream_handler_028bd6(uint32_t stream_data, uint32_t entity)
{
	stream_data = (stream_data & ~0xFFu) | io_read8(entity + 0x6Cu);
	stream_data = stream_data & ~0xE0u;
	stream_data = stream_data | 0x20u;
	io_write8(entity + 0x6Cu, stream_data);
	io_write8(entity + 0xECu, stream_data);
	io_write8(entity + 0x16Cu, stream_data);
	io_write8(entity + 0x1ECu, stream_data);
	io_write8(entity + 6u, 0x10u);
	io_write8(entity + 0x86u, 0x10u);
	io_write8(entity + 0x106u, 0x10u);
	io_write8(entity + 0x186u, 0x10u);
	return stream_data;
}

/* Handles the boss object's current state by spawning an explosion object or clearing its motion fields. */
uint32_t handle_boss_phase(uint32_t return_value, uint16_t index, uint32_t object)
{
	switch ((uint32_t)(int16_t)index)
	{
	case 0:
		return spawn_explosion_object(object);
	case 4:
		clear_motion_on_flag(object);
		return return_value;
	}
	unreachable();
}

/* Loads object data from a table, sets the object's type and offset 0x86 to 0x20, starts the explosion
   animation, and returns the loaded count. */
uint32_t spawn_explosion_object(uint32_t table_base)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(table_base, &d4, &ignored, &data_pointer);
	io_write8(table_base + 6u, 0x20u);
	io_write8(table_base + 0x86u, 0x20u);
	set_explosion_sequence(table_base);
	return d4;
}

/* Dispatches the Smith brothers' state handler and clears the motion fields when the scroll offset
   exceeds the threshold. */
void dispatch_brother_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t brother_object, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile, uint32_t *p_x_position)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028c46, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_brother_group_data_ADDRESS:
		load_brother_group_data(brother_object, p_count, p_scroll_x, p_scroll_tile);
		break;
	case check_rider_fall_death_ADDRESS:
		check_rider_fall_death(tile_number, brother_object, p_count, p_scroll_x, p_scroll_tile, p_x_position);
		break;
	case clear_motion_on_flag_ADDRESS:
		clear_motion_on_flag(brother_object);
		break;
	}
	if (io_read16(brother_object + 0x54u) >= 0x200u)
		clear_object_motion_fields(brother_object);
}

/* Loads the Smith brothers' group data from a ROM table, sets their scroll offset, animation state and
   spawn position. */
void load_brother_group_data(uint32_t brother, uint32_t *p_count, uint32_t *p_scroll_x, uint32_t *p_scroll_tile)
{
	uint8_t d1 = 0;
	uint32_t a1 = 0, d0 = 0, d7 = 0, data_pointer = 0;
	uint32_t t1 = 0;

	io_write32(brother + 0x4Cu, 0x3D4AAu);
	data_pointer = part_records_028cac_ADDRESS;
	load_object_data_from_table(brother, p_count, &d7, &data_pointer);
	compute_sprite_scroll_offset_swapped(d7, brother, p_scroll_x, p_scroll_tile);
	r82 = *p_scroll_tile;
	io_write16(brother + 0x78u, (*p_scroll_tile & ~0xFFu) | (r82 & 0xFFu));
	d1 = 0x10u;
	t1 = io_read32(brother + 0x40u);
	d0 = t1;
	if (t1 != 0u)
	{
		a1 = d0;
		r49 = a1;
		if ((mem_read8(a1 + 3u) & 0x20u) != 0u)
			d1 = 0x20u;
	}
	io_write8(brother + 0x40u, d1);
	io_write8(brother + 0x13u, 6u);
	io_write8(brother + 6u, 0x40u);
	io_write8(brother + 0x86u, 0x40u);
	io_write8(brother + 0x31u, io_read8(brother + 0x31u) + 1u);
	r67 = d1;
}

/* Checks whether a rider has fallen below the ground level and triggers an explosion and death if so. */
void check_rider_fall_death(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t t1 = 0;

	check_rider_facing_update(tile_number, object, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
	clamp_object_y_position(object);
	if ((int16_t)io_read16(object + 0x7Cu) >= 0)
	{
		return;
	}
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFF8u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	if (io_read8(object + 0x40u) == 0x20u)
	{
		if ((uint8_t)r76 == 0xBu)
			io_write16(object + 0x54u, io_read16(object + 0x54u) - 4u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
		sound_byte = 3u;
		queue_or_play_sound(sound_byte, 0u);
		set_explosion_sequence(object);
		return;
	}
	if ((uint8_t)r76 == 0xBu)
	{
		return;
	}
	t1 = r76 & 0x800u;
	r76 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 3u, io_read8(object + 3u) | 0x30u);
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	set_explosion_sequence(object);
}

/* Sets the object's animation to a 56-frame sequence, resets two sub-timers, increments the frame
   counter, and restarts the global explosion timer. */
void set_explosion_sequence(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x38014u);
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

/* If the rider's state byte at 0x40 is 0x20, sets a facing bit and updates the map collision direction
   flags. */
void check_rider_facing_update(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint16_t sprite_flags = 0;

	if (io_read8(rider + 0x40u) != 0x20u)
		return;
	io_write8(rider + 2u, io_read8(rider + 2u) | 4u);
	*p_collision_flags = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFF8u;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_collision_flags, p_sprite_flags);
}

/* Clears the object's motion fields (speeds and position) only when bit 2 of the action-state byte at
   offset 0x16 is set. */
void clear_motion_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	clear_object_motion_fields(object);
}

/* Zeroes the object's x and y speed, position, and two related motion fields. */
void clear_object_motion_fields(uint32_t object)
{
	io_write16(object, 0u);
	io_write16(object + 2u, 0u);
	io_write16(object + 0x60u, 0u);
	io_write16(object + 6u, 0u);
	io_write16(object + 0x22u, 0u);
}

/* Dispatches the scenery object's state to scroll, sprite init, or landing handlers, and clears motion
   fields when the object is off-screen. */
void dispatch_scenery_state_b(uint32_t tile_number, uint16_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028d86, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_scenery_state_after_delay_ADDRESS:
		advance_scenery_state_after_delay(object);
		break;
	case update_object_scroll_motion_ADDRESS:
		update_object_scroll_motion(object);
		break;
	case update_scenery_scroll_state_ADDRESS:
		update_scenery_scroll_state(object);
		break;
	case initialise_object_sprite_ADDRESS:
		initialise_object_sprite(object, p_collision_tile, p_y_distance, p_y_position);
		break;
	case clear_landing_flag_and_land_ADDRESS:
		clear_landing_flag_and_land(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if (io_read16(object + 0x54u) >= 0x200u)
		clear_object_motion_fields(object);
}

/* Loads the object's sprite data from the type-minus-45 table, computes the scroll offset, negates it,
   and writes the initial facing and state fields. */
void initialise_object_sprite(uint32_t object, uint32_t *p_count, uint32_t *p_scroll_offset, uint32_t *p_encoded_scroll)
{
	uint32_t d6 = 0, d7 = 0, data_pointer = 0;

	io_write32(object + 0x4Cu, 0x3AB8Au);
	data_pointer = type_minus_45_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &d7, &data_pointer);
	compute_sprite_scroll_offset(d7, object, p_scroll_offset, &d6);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
	io_write16(object + 0x78u, d6);
	io_write8(object + 0x13u, 0x1Du);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	r82 = d6;
	*p_encoded_scroll = d6;
}

/* Clears the rider's landing flag when airborne, then lands the rider on the surface below. */
void clear_landing_flag_and_land(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	if (io_read16(rider + 0x7Cu) == 0u)
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
	land_rider_on_surface(tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Finds a free sprite slot, computes the scroll offset between it and the object, and stores the encoded
   result. */
void compute_sprite_scroll_offset(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, source_object = 0, sprite_pointer = 0;
	uint32_t t1 = 0, t2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	r49 = sprite_pointer;
	if (carry)
	{
		io_write32(object + 0x40u, r49);
		t1 = io_read32(r49 + 0x50u);
		t2 = io_read32(object + 0x50u);
		d6 = t2 - t1;
		r84 = d6;
		if (t2 < t1)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
			source_object = r49;
			set_scroll_offsets(object, source_object, p_scroll_x, &d6);
		}
	}
	else
	{
		select_next_sprite_slot(&d6, &random_seed, &carry);
		if (carry == 0u)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			io_write32(object + 0x40u, r49);
			t1 = io_read32(r49 + 0x50u);
			t2 = io_read32(object + 0x50u);
			d6 = t2 - t1;
			r84 = d6;
			if (t2 < t1)
				d6 = encode_sprite_ram_word(d6, random_seed, object);
			else
			{
				d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
				source_object = r49;
				set_scroll_offsets(object, source_object, p_scroll_x, &d6);
			}
		}
	}
	*p_encoded_scroll_word = d6;
}

/* Like compute_sprite_scroll_offset but subtracts the scroll source offset from the object offset
   instead of the other way round. */
void compute_sprite_scroll_offset_swapped(uint32_t random_seed, uint32_t object, uint32_t *p_scroll_x, uint32_t *p_encoded_scroll_word)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, source_object = 0, sprite_pointer = 0;
	uint32_t t1 = 0, t2 = 0;

	find_available_sprite_slot(&sprite_pointer, &carry);
	r49 = sprite_pointer;
	if (carry)
	{
		io_write32(object + 0x40u, r49);
		t1 = io_read32(object + 0x50u);
		t2 = io_read32(r49 + 0x50u);
		d6 = t2 - t1;
		r84 = d6;
		if (t2 < t1)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
			source_object = r49;
			set_scroll_offsets(object, source_object, p_scroll_x, &d6);
		}
	}
	else
	{
		select_next_sprite_slot(&d6, &random_seed, &carry);
		if (carry == 0u)
			d6 = encode_sprite_ram_word(d6, random_seed, object);
		else
		{
			io_write32(object + 0x40u, r49);
			t1 = io_read32(object + 0x50u);
			t2 = io_read32(r49 + 0x50u);
			d6 = t2 - t1;
			r84 = d6;
			if (t2 < t1)
				d6 = encode_sprite_ram_word(d6, random_seed, object);
			else
			{
				d6 = (d6 & 0xFFFFu) | (r84 & ~0xFFFFu);
				source_object = r49;
				set_scroll_offsets(object, source_object, p_scroll_x, &d6);
			}
		}
	}
	*p_encoded_scroll_word = d6;
}

/* Computes the scroll offset from the source object's flag and the coordinates, divides the vertical
   part by 51, and stores the results in the object's scroll fields. */
void set_scroll_offsets(uint32_t object, uint32_t source_object, uint32_t *p_x_value, uint32_t *p_y_value)
{
	uint32_t x_value = *p_x_value;
	uint32_t y_value = *p_y_value;
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	d7 = 0x200u;
	if ((io_read8(source_object + 3u) & 0x20u) != 0u)
	{
		x_value = ((y_value << 16) | (y_value >> 16)) & 0xFFu;
		x_value = x_value >> 2;
		x_value = ((x_value << 16) | (x_value >> 16)) >> 1;
		y_value = y_value + 0x280000u + x_value;
		x_value = (x_value << 16) | (x_value >> 16);
		x_value = (x_value & ~0xFFFFu) | (uint16_t)(x_value << 4);
		d7 += x_value;
	}
	y_value = y_value >> 8;
	y_value = 0x33u == 0u ? y_value : y_value / 0x33u;
	r84 = y_value;
	if (0x33u == 0u)
		halt_forever();
	y_value = y_value & ~0x3Fu;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)y_value;
	t1 = x_value;
	x_value = (x_value & ~0xFFFFu) | (uint16_t)(t1 - 0x600u);
	if (t1 >= 0x600u)
	{
		x_value = x_value & ~0xFE3Fu;
		d7 += x_value;
		y_value = (y_value & ~0xFFFFu) | 0x600u;
	}
	io_write16(object + 0x7Cu, d7);
	io_write16(object + 0x7Eu, 0xFFC0u);
	r79 = x_value;
	*p_x_value = x_value;
	*p_y_value = y_value;
}

/* Generates a random seed, writes a direction value to the object's offset 0x7C, and encodes the seed
   into a packed word. */
uint32_t encode_sprite_ram_word(uint32_t seed, uint32_t random_seed, uint32_t object)
{
	random_seed = generate_random_seed(random_seed);
	seed = (seed & ~0xFFFFu) | (uint16_t)random_seed;
	io_write16(object + 0x7Cu, ((random_seed & 7u) + 1u) << 7);
	io_write16(object + 0x7Eu, 0xFFC0u);
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	seed = seed & ~0xFFF8u;
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed << 6);
	seed = (seed & ~0xFFFFu) | (uint16_t)(seed + 0x100u);
	return seed;
}

/* Checks four sprite slots at fixed offsets in sprite RAM and returns the first one whose hit condition
   is not met. */
void find_available_sprite_slot(uint32_t *p_sprite_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	carry = check_object_hit_condition(a1);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		carry = check_object_hit_condition(a1);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			carry = check_object_hit_condition(a1);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				carry = check_object_hit_condition(a1);
			}
		}
	}
	*p_sprite_pointer = a1;
	*p_carry = carry;
}

/* Returns whether the object's hit condition is met, based on its alive flag, animation state, and
   direction. */
uint32_t check_object_hit_condition(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = 0u;
	if (io_read8(object + 2u) != 0u && (io_read8(object + 0x60u) & 0x80u) != 0u && (io_read8(object + 3u) & 0x20u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Dispatches to the handler for the object's current part state, loading parts, updating the destruction
   timer, or clearing the enemy slot. */
uint32_t dispatch_part_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028eee, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_18_parts_ADDRESS:
		return load_type_18_parts(object);
	case update_object_destruction_timer_ADDRESS:
		update_object_destruction_timer(object);
		return passthrough_value;
	case keep_object_state_ADDRESS:
		keep_object_state();
		return passthrough_value;
	case clear_enemy_slot_if_flag_ADDRESS:
		clear_enemy_slot_if_flag(object);
		return passthrough_value;
	}
	unreachable();
}

/* Loads object data from the type minus 18 parts table and sets the object's animation and behaviour
   fields. */
uint32_t load_type_18_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3D4AAu);
	data_pointer = type_minus_18_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x34u, 3u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the object's destruction timer and, when it reaches zero, resets its animation, position,
   and flags for reuse. */
void update_object_destruction_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		return;
	}
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x31u, 1u);
	io_write16(object + 0xAu, io_read16(object + 0x62u));
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void keep_object_state(void)
{
}

/* Clears the enemy slot table when the object's byte at offset 0x16 has bit 2 set. */
void clear_enemy_slot_if_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		clear_enemy_slot_table(object);
		return;
	}
}

/* Dispatches to the handler for variant A part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_a_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028f96, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_part_records_variant_a_ADDRESS:
		return load_part_records_variant_a(object);
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	}
	unreachable();
}

/* Sets the object's behaviour fields and loads object data from the part records table. */
uint32_t load_part_records_variant_a(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x6Cu, 0xAu);
	io_write8(object + 0xECu, 0xAu);
	io_write8(object + 0x16Cu, 0xAu);
	io_write32(object + 0x4Cu, 0x3DCB0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	io_write8(object + 0x13u, 1u);
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void leave_object_alone(void)
{
}

/* Dispatches to the handler for variant B part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_b_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029002, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	case load_part_records_variant_b_ADDRESS:
		return load_part_records_variant_b(object);
	}
	unreachable();
}

/* Sets the object's behaviour fields with a slightly different variant value and loads object data from
   the part records table. */
uint32_t load_part_records_variant_b(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x6Cu, 0xBu);
	io_write8(object + 0xECu, 0xBu);
	io_write8(object + 0x16Cu, 0xBu);
	io_write32(object + 0x4Cu, 0x3DCB0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	io_write8(object + 0x13u, 1u);
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Dispatches the player's state to start a slide or to dispatch the rider action state for collision and
   movement. */
void dispatch_player_slide_state(uint8_t x_position, uint32_t tile_number, uint16_t state, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029032, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_player_slide_ADDRESS:
		*p_collision_tile = start_player_slide(player);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Looks up the rider's state handler from the state index in a jump table and calls it to set slide
   speed or dispatch the rider's action state. */
void dispatch_rider_jump_table(uint8_t x_position, uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02904a, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case set_object_slide_speed_ADDRESS:
		*p_collision_tile = set_object_slide_speed(object);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		break;
	}
}

/* Starts the player's slide by setting the slide flags and initialising the slide data. */
uint32_t start_player_slide(uint32_t player)
{
	io_write16(player + 0x78u, 0xFD00u);
	io_write8(player + 0x2Bu, 1u);
	return init_slide_data(player);
}

/* Sets the object's speed to the slide value and initialises its slide data. */
uint32_t set_object_slide_speed(uint32_t object)
{
	io_write16(object + 0x78u, 0x300u);
	return init_slide_data(object);
}

/* Initialises the player's slide by setting vertical speed and position, then loads slide animation data
   from a table. */
uint32_t init_slide_data(uint32_t player)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write16(player + 0x7Cu, 0x500u);
	io_write16(player + 0x7Eu, 0xFFC0u);
	io_write16(player + 0x26u, 0x40u);
	io_write8(player + 6u, 0x40u);
	io_write32(player + 0x4Cu, 0x3DCB0u);
	io_write8(player + 0x31u, io_read8(player + 0x31u) + 1u);
	data_pointer = part_records_02909c_ADDRESS;
	load_object_data_from_table(player, &d4, &ignored, &data_pointer);
	return d4;
}

/* Updates the rider's map collision and then dispatches its action state to fire collision, ground
   collision, direction, or step timer. */
void dispatch_rider_action_state(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;

	*p_count = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFDFu;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 3:
		check_rider_fire_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 0:
		check_rider_ground_collision(tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 1:
		enemy_set_direction(rider);
		return;
	case 2:
		enemy_step_timer_update(rider);
		return;
	}
}

/* Clamps the rider's vertical position, checks for a ground sprite collision when below the threshold,
   and on a hit clears velocities and advances the rider's state. */
void check_rider_ground_collision(uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;

	clamp_object_y_position(rider);
	if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		return;
	*p_x_position = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFDFu;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_x_position, &y_position, p_carry_flag, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		return;
	}
	clear_object_velocities(rider);
	io_write8(rider + 0x13u, 0x1Du);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	io_write8(rider + 0x6Eu, 0x60u);
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x10u);
}

/* Sets the enemy's direction to 0x60 and flags it as active, and increments its step counter when it is
   not in a special state. */
void enemy_set_direction(uint32_t enemy)
{
	io_write8(enemy + 0x6Eu, 0x60u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x10u);
	io_write8(enemy + 0x31u, 1u);
	if ((io_read8(enemy + 0x16u) & 4u) == 0u)
	{
		io_write8(enemy + 0x74u, 0xB4u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Decrements the enemy's step timer and when it expires resets it to 0x3F, increments the step counter,
   and clears the direction flag. */
void enemy_step_timer_update(uint32_t enemy)
{
	uint8_t t1 = 0;

	io_write8(enemy + 0x6Eu, 0x60u);
	io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0x10u);
	io_write8(enemy + 0x31u, 1u);
	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(enemy + 0x74u, 0x3Fu);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) & 0xEFu);
	}
}

/* Reads enemy data from a table, sets the enemy's direction and type, initialises its sub-objects, and
   returns the direction and count. */
void enemy_init_from_data(uint32_t enemy, uint32_t *p_direction, uint32_t *p_count)
{
	uint8_t d1 = 0;
	uint32_t a2 = 0, a4 = 0, count = 0, d0 = 0, direction = 0;
	uint16_t t1 = 0;

	d0 = 0u;
	r65 = 0u;
	if (io_read16(enemy + 0x50u) >= 0x100u)
		d0 = d0 ^ 1u;
	a2 = r50 + 1u;
	io_write8(enemy + 0x2Bu, mem_read8(r50));
	io_write8(enemy + 0x2Bu, d0);
	direction = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	io_write8(enemy + 0x2Au, mem_read8(a2));
	a2++;
	r50 = a2 + 2u;
	io_write16(enemy + 0x76u, mem_read16(a2));
	r84 = 0u;
	count = io_read8(enemy + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = enemy;
	do
	{
		io_write8(a4 + 0x26u, direction);
		io_write8(a4 + 0x27u, direction);
		io_write8(a4 + 0x28u, direction);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	unk_105804 |= 1u;
	r67 = d1;
	r82 = count;
	*p_direction = direction;
	*p_count = count;
}

/* Dispatches the object's step handler by index to Chief Scalpem init, brother death, brother handler,
   or the empty handler. */
uint32_t dispatch_step_handler(uint32_t return_value, uint16_t handler_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0291c2, 0x8u + (uint32_t)(int16_t)handler_index);
	switch (jump_target)
	{
	case initialise_chief_scalpem_boss_ADDRESS:
		return initialise_chief_scalpem_boss(object);
	case trigger_brother_death_ADDRESS:
		trigger_brother_death(object);
		return return_value;
	case step_brother_handler_ADDRESS:
		step_brother_handler(object);
		return return_value;
	case enemy_step_handler_empty_ADDRESS:
		enemy_step_handler_empty();
		return return_value;
	}
	unreachable();
}

/* Initialises Chief Scalpem as the boss by loading his object data, setting his direction, and starting
   his appearance sequence. */
uint32_t initialise_chief_scalpem_boss(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_10615C = boss;
	io_write32(boss + 0x4Cu, 0x3E9D6u);
	unk_10615C = boss;
	unk_104318 = 1u;
	a6 = chief_scalpem_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x75u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Triggers a Smith brother's death sequence by decrementing a counter, setting the death animation and
   state, queuing sound effects, and stepping the brother handler. */
void trigger_brother_death(uint32_t brother)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(brother + 0x31u, io_read8(brother + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(brother + 0x2Au, 4u);
	io_write8(brother + 0x73u, 0u);
	io_write8(brother + 0x40u, 0u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
	step_brother_handler(brother);
}

/* Steps the Smith brothers' main handler, updating the spawner timer when active, ticking the entry
   timer, and running the empty step handler. */
void step_brother_handler(uint32_t brother)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	if (io_read8(brother + 0x2Au) == 1u)
	{
		entity = brother + 0x80u;
		update_spawner_timer(entity);
	}
	sound_number = 0x90u;
	tick_boss_entry_timer(sound_number, brother);
	enemy_step_handler_empty();
}

/* A handler for the enemy step state that does nothing. */
void enemy_step_handler_empty(void)
{
}

/* Dispatches the rider's state from its byte at offset 0x2A to the matching handler for slide, group
   movement, phases, entity state, or jump. */
void dispatch_rider_phase(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;

	switch (io_read8(object + 0x2Au))
	{
	case 0:
		run_object_slide_state(object);
		break;
	case 1:
		update_rider_group_movement(object, p_speed_x, p_speed_y, &angle, &facing_offset);
		break;
	case 2:
		*p_speed_x = process_slide_phases(*p_speed_x, object);
		break;
	case 3:
		dispatch_rider_phase_state(object, p_speed_x, p_speed_y, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 4:
		*p_speed_y = run_enemy_jump_state(*p_speed_y, object);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Dispatches the object's slide state to the matching handler: face left, check landing, check special
   state, or start slide. */
void run_object_slide_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		enemy_set_direction_left(object);
		return;
	case 1:
		update_slide_landing(object);
		return;
	case 2:
		enemy_check_special_state(object);
		return;
	case 3:
		player_start_slide(object);
		return;
	}
}

/* Sets the enemy's direction to face left, resets its state flags, and increments its step counter. */
void enemy_set_direction_left(uint32_t enemy)
{
	io_write16(enemy + 0x78u, 0xFE00u);
	io_write16(enemy + 0x7Cu, 0x400u);
	io_write16(enemy + 0x7Eu, 0xFFC0u);
	io_write8(enemy + 0x13u, 5u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Checks if the player has landed during a slide and stops the slide if they are moving upward or have
   not reached the target height. */
void update_slide_landing(uint32_t player)
{
	clamp_object_y_position(player);
	if (io_read16(player + 0x7Cu) == 0u)
	{
		io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
		io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
		io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
		return;
	}
	if ((int16_t)io_read16(player + 0x7Cu) < 0 && io_read16(player + 0x54u) < 0x39u)
	{
		io_write16(player + 0x54u, 0x38u);
		clear_object_velocities(player);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x13u, 0u);
		io_write8(player + 0x16u, 0u);
	}
}

/* If the enemy's special state flag is set, resets its direction and state and increments its step
   counter. */
void enemy_check_special_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x116u) & 4u) != 0u)
	{
		io_write8(enemy + 0x13u, 0xFu);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Starts a slide when the slide button is held: sets the slide timer, animation frame, and clears the
   slide flag. */
void player_start_slide(uint32_t player)
{
	if ((io_read8(player + 0x116u) & 4u) != 0u)
	{
		unk_104318 = 0u;
		io_write8(player + 0x60u, io_read8(player + 0x60u) | 0x40u);
		io_write32(player + 0x48u, 0x152E4u);
		io_write8(player + 0x2Au, 1u);
		io_write8(player + 0x73u, 0u);
		io_write8(player + 0x13u, 2u);
		io_write8(player + 0x16u, 0u);
	}
}

/* Updates the rider's group movement by decrementing the slide timer and moving the group forward or in
   reverse depending on the rider's state. */
void update_rider_group_movement(uint32_t rider, uint32_t *p_position_x, uint32_t *p_position_y, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;

	decrement_slide_timer(rider);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		update_object_group_position(rider, p_position_x, p_position_y, &spacing, &group_offset);
		break;
	case 1:
		update_object_group_reverse(rider, p_position_x, p_position_y, &spacing, &group_offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Updates the object's position each frame: initialises the group spacing when the group is not yet
   active, otherwise finds a nearby sprite slot and adjusts the facing and slide state accordingly. */
void update_object_group_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t x_position = *p_x_position;
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;
	uint32_t carry = 0;

	if (io_read8(object + 0x72u) == 0u)
		initialise_object_group(object, &spacing, &group_offset);
	else
	{
		find_closest_sprite_slot(object, &x_position, p_y_position, &carry);
		if (carry)
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0xE0u, io_read8(object + 0xE0u) | 0xC0u);
			x_position = (x_position & ~0xFFu) | 3u;
			if (io_read16(object + 0x54u) < 0x58u)
				x_position = (x_position & ~0xFFu) | (uint8_t)(x_position + 1u);
			io_write8(object + 0x13u, x_position);
			io_write8(object + 0x16u, 0u);
		}
		else
		{
			find_nearby_sprite_frame(object, p_y_position, &carry);
			if (carry)
			{
				io_write8(object + 0x2Au, 2u);
				io_write8(object + 0x73u, 0u);
			}
		}
	}
	*p_x_position = x_position;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Reads the global group index to compute a randomised spacing and offset, sets the object's slide
   state, and writes the results back. */
void initialise_object_group(uint32_t object, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t d6 = 0;
	uint32_t d7 = 0, spacing = 0;

	d6 = unk_104310;
	if (d6 >= 8u)
		d6 = 7u;
	d6 &= 7u;
	d7 = d6;
	d6 = (uint8_t)((uint32_t)d6 << 1);
	d6 = (uint8_t)(d6 - 0x14u);
	r82 = (uint8_t)(0u - d6);
	d7 = (uint8_t)(d7 << 3);
	d7 = (uint8_t)(d7 - 0x60u);
	d7 = (uint8_t)(0u - d7);
	d6 = (uint16_t)r82;
	randomise_group_spacing(d6, &spacing, &d7);
	io_write8(object + 0x72u, d7);
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | d6;
}

/* Decrements the slide timer by one each frame while it is above zero. */
void decrement_slide_timer(uint32_t player)
{
	if (io_read8(player + 0x72u) != 0u)
		io_write8(player + 0x72u, io_read8(player + 0x72u) - 1u);
}

/* Updates the object's position in reverse: initialises the group spacing when inactive, otherwise finds
   a nearby sprite slot and resets the facing and clears the slide flag when none is found. */
void update_object_group_reverse(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;
	uint32_t carry = 0;

	if (io_read8(object + 0x72u) == 0u)
		initialise_object_group(object, &spacing, &group_offset);
	else
	{
		find_closest_sprite_slot(object, p_x_position, p_y_position, &carry);
		if (carry == 0u)
		{
			io_write8(object + 0xE0u, io_read8(object + 0xE0u) & 0x3Fu);
			io_write8(object + 0x13u, 2u);
			io_write8(object + 0x16u, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) - 1u);
		}
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Processes the player's slide state, transitioning between phases: ending the slide, calculating
   direction, or resetting. */
uint32_t process_slide_phases(uint32_t speed, uint32_t player)
{
	decrement_slide_timer(player);
	switch ((uint32_t)(int8_t)io_read8(player + 0x73u))
	{
	case 0:
		player_end_slide(player);
		return speed;
	case 1:
		return player_slide_direction(speed, player);
	case 2:
		player_reset_slide(player);
		return speed;
	}
	unreachable();
}

/* Ends the slide by incrementing the slide counter and setting the animation frame and state for
   standing up. */
void player_end_slide(uint32_t player)
{
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write8(player + 0x13u, 6u);
	io_write8(player + 0x16u, 0u);
}

/* Returns the slide speed (reversed if the player faces left) and clears the slide flags on the player. */
uint32_t player_slide_direction(uint32_t speed, uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return speed;
	speed = 1u;
	r65 = 1u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		speed = (uint16_t)(0u - speed);
		r65 = speed;
	}
	io_write16(player + 0x50u, io_read16(player + 0x50u) + speed);
	io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
	io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
	io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
	io_write8(player + 0x196u, io_read8(player + 0x196u) & ~4u);
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	return speed;
}

/* Resets the slide state by clearing the slide timer and setting the animation frame and state when the
   slide flag is set. */
void player_reset_slide(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return;
	io_write8(player + 0x2Au, 1u);
	io_write8(player + 0x73u, 0u);
	io_write8(player + 0x13u, 2u);
	io_write8(player + 0x16u, 0u);
}

/* Dispatches the entity's state from the byte at offset 0x73, calling the matching update routine and
   passing back the modified angle and facing offset. */
void dispatch_rider_phase_state(uint32_t entity, uint32_t *p_speed_x, uint32_t *p_frame_offset, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(entity + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		update_brother_sprite_speeds(d7, entity, p_speed_x, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 4:
		calculate_object_approach(entity, p_speed_x, p_frame_offset, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 8:
		player_slide_save_position(entity);
		break;
	case 12:
		check_slide_height(entity);
		break;
	case 16:
		update_enemy_aim_and_clamp_y(entity, &angle, &facing_offset);
		break;
	case 20:
		enemy_enter_jump_state(entity);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the brothers' sprite speeds for four slots and advances the sub-state by one. */
void update_brother_sprite_speeds(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_x_low = *p_speed_x_low;
	uint32_t speed_y = *p_speed_y;
	uint32_t ignored = 0;

	compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &ignored);
	io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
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

/* Scans the sprite RAM range for a slot whose size is nonzero and close enough to the object's position,
   returning the closest match's adjusted coordinates and a found flag. */
void find_closest_sprite_slot(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(a1 + 0x50u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - io_read16(object + 0x3Cu));
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + 0x38u);
			r65 = x_position;
			if ((uint16_t)x_position < 0x70u)
			{
				y_position = (y_position & ~0xFFFFu) | io_read16(a1 + 0x54u);
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - io_read16(object + 0x3Eu));
				y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + 0x38u);
				r67 = y_position;
				if ((uint16_t)y_position < 0x70u)
				{
					y_position = 0u;
					if (io_read16(object + 0x54u) < 0x58u && (uint16_t)x_position < 0x38u)
						y_position = (uint8_t)(y_position + 1u);
					set_sprite_frame_offset((uint8_t)y_position, object, &x_position, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					r49 = a1;
					r67 = y_position;
					break;
				}
			}
		}
		a1 += 0x80u;
		carry = a1 < SPRITE_RAM + 0x3880u;
		if (a1 >= SPRITE_RAM + 0x3880u)
		{
			r49 = a1;
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_carry = carry;
}

/* Sets the object's frame offset and, when the object is in range, adjusts its scroll position by the
   speed delta. */
void set_sprite_frame_offset(uint8_t frame_offset, uint32_t object, uint32_t *p_speed_delta, uint32_t *p_carry)
{
	uint32_t speed_delta = *p_speed_delta;
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x2Bu);
	carry = (uint8_t)frame_offset < t1;
	if ((uint8_t)frame_offset != t1)
	{
		io_write8(object + 0x2Bu, frame_offset);
		t2 = io_read16(object + 0x54u);
		carry = t2 < 0x58u;
		if (t2 >= 0x58u)
		{
			speed_delta = 0x10u;
			r65 = 0x10u;
			if ((uint8_t)frame_offset != 0u)
			{
				speed_delta = (uint16_t)(0u - speed_delta);
				r65 = speed_delta;
			}
			t3 = io_read16(object + 0x50u);
			carry = (uint16_t)(t3 + speed_delta) < t3;
			io_write16(object + 0x50u, t3 + speed_delta);
		}
	}
	*p_speed_delta = speed_delta;
	*p_carry = carry;
}

/* Scans sprite RAM for nearby active sprites and adjusts the object's frame offset when one is close
   enough. */
void find_nearby_sprite_frame(uint32_t object, uint32_t *p_result, uint32_t *p_carry)
{
	uint32_t result = *p_result;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x54u);
	carry = t1 < 0x58u;
	if (t1 < 0x58u)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		r49 = SPRITE_RAM + 0x1C80u;
		do
		{
			if (io_read8(a1 + 2u) != 0u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(object + 0x3Cu) + 0x30u);
				r65 = d0;
				if (d0 < 0x60u)
				{
					result = (result & ~0xFFFFu) | io_read16(a1 + 0x54u);
					result = (result & ~0xFFFFu) | (uint16_t)(result - io_read16(object + 0x3Eu));
					result = (result & ~0xFFFFu) | (uint16_t)(result + 0x30u);
					r67 = result;
					if ((uint16_t)result < 0x60u)
					{
						result = 0u;
						if (d0 < 0x30u)
							result = (uint8_t)(result + 1u);
						carry = 0u;
						io_write8(object + 0x2Bu, result);
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						r67 = result;
						break;
					}
				}
			}
			a1 += 0x300u;
			r49 = a1;
			carry = a1 < SPRITE_RAM + 0x2880u;
		} while (a1 < SPRITE_RAM + 0x2880u);
	}
	*p_result = result;
	*p_carry = carry;
}

/* Dispatches the object's state handler by looking up the state index in a table of handler addresses. */
void dispatch_object_state(uint16_t state_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029952, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_object_ADDRESS:
		spawn_object(object);
		return;
	case clamp_object_frame_ADDRESS:
		clamp_object_frame(object);
		return;
	case set_object_idle_state_ADDRESS:
		set_object_idle_state(object);
		return;
	case skip_idle_object_state_ADDRESS:
		skip_idle_object_state();
		return;
	}
}

/* Initialises a new object with default values, sets its animation table, and increments the animation
   counter. */
void spawn_object(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x3E9D6u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, data_029990);
	io_write16(object + 0x60u, rom_029992);
}

/* Clamps the object's frame counter to a maximum and resets its animation state when the limit is
   reached. */
void clamp_object_frame(uint32_t object)
{
	if (io_read16(object + 0x54u) < 0x19u)
	{
		io_write16(object + 0x54u, 0x18u);
		io_write8(object + 0x13u, 0x10u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Sets the object's state byte to idle, clears a sub-field, decrements the animation frame counter, and
   calls the empty handler. */
void set_object_idle_state(uint32_t object)
{
	io_write8(object + 0x13u, 0x11u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	skip_idle_object_state();
}

/* An empty handler that leaves the object untouched. */
void skip_idle_object_state(void)
{
}

/* Dispatches on the boss's state index through a jump table, calling the handler for each state such as
   loading parts, death, or boss entry. */
uint32_t dispatch_richard_rose_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0299cc, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_richard_rose_parts_ADDRESS:
		return load_richard_rose_parts(boss);
	case handle_object_death_ADDRESS:
		handle_object_death(boss);
		return return_value;
	case trigger_boss_entry_ADDRESS:
		trigger_boss_entry(boss);
		return return_value;
	case tick_boss_entry_ADDRESS:
		tick_boss_entry(boss);
		return return_value;
	case skip_richard_rose_phase_ADDRESS:
		skip_richard_rose_phase();
		return return_value;
	}
	unreachable();
}

/* Initializes the object with a vertical speed offset, sets the parts table, loads object data from the
   table, sets the initial direction, and increments the animation frame counter. */
uint32_t load_richard_rose_parts(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_106158 = object;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 6u);
	io_write32(object + 0x4Cu, 0x3F80Au);
	unk_104318 = 1u;
	a6 = sir_richard_rose_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Handles the object's death by decrementing the frame counter, setting the death state, and playing the
   appropriate sound depending on whether the object is in a special state. */
void handle_object_death(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	if (io_read8(object + 0xC3u) == 0u)
	{
		io_write8(object + 0x2Au, 0xDu);
		io_write8(object + 0x73u, 0u);
		sound_byte = 9u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	unk_104007++;
	io_write8(object + 0x2Au, 0xCu);
	io_write8(object + 0x73u, 0u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, ignored);
}

/* When the boss entry flag is set, increments the boss's counter and starts the boss appearance
   sequence. */
void trigger_boss_entry(uint32_t boss)
{
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		start_boss_appearance(boss);
	}
}
