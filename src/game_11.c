/**
 *    Name:        game_11.c
 *    Description: the game's functions, part 11 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Advances the boss's walk animation frame, clamps the limb spread, and returns the facing angle and
   vector toward the player. */
void update_boss_walk_frame(uint32_t boss, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(boss, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(boss + 0x28u);
	if (d7 < 0x50u)
		d7 = 0x50u;
	if (d7 > 0xB0u)
		d7 = 0xB0u;
	io_write8(boss + 0x28u, d7);
	io_write8(boss + 0x26u, d7);
	io_write8(boss + 0xA6u, d7);
	io_write8(boss + 0x126u, d7);
	t1 = io_read8(boss + 0x72u);
	io_write8(boss + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
		io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
	}
	else
	{
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) - 1u);
		io_write8(boss + 0x16u, io_read8(boss + 0x16u) | 1u);
		io_write8(boss + 0x96u, io_read8(boss + 0x96u) | 1u);
		io_write8(boss + 0x116u, io_read8(boss + 0x116u) | 1u);
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_facing_vector = (*p_facing_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks the boss's attack and stance flags to switch between attack and walk states, clearing or
   setting animation bits and playing a sound. */
void handle_boss_attack_transition(uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(boss + 0x39u);
	io_write8(boss + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(boss + 0x73u, 4u);
		return;
	}
	t2 = io_read8(boss + 0x39u);
	io_write8(boss + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
	io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
	io_write8(boss + 0x116u, io_read8(boss + 0x116u) & ~4u);
	sound_byte = 0xAu;
	queue_or_play_sound(sound_byte, 0u);
	t3 = io_read8(boss + 0x39u);
	io_write8(boss + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(boss + 0x73u, 5u);
		io_write8(boss + 0x72u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
}

/* Sets the object's timer step counter to four when a flag in the object's state byte is set. */
void set_timer_step_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x73u, 4u);
}

/* Resets the object's timer step counter to zero and loads a value from a rank table when a flag in the
   state byte is set. */
void reset_timer_step_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, 0u);
		io_write8(object + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	}
}

/* Decrements the boss delay timer; when it reaches one, increments the animation frame and resets it to
   four if the sprite is no longer active. */
void update_boss_delay_timer(uint32_t speed_z, uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss_object + 0x72u);
	io_write8(boss_object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(boss_object + 0x73u, io_read8(boss_object + 0x73u) + 1u);
		compute_entity_sprite_speeds(boss_object, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			io_write8(boss_object + 0x73u, 4u);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Puts the boss into a jump-attack animation state with the spread flag set, clamps the limb spread, and
   returns the facing data. */
void start_boss_jump_attack(uint32_t boss, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(boss, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(boss + 0x28u);
	if (d7 < 0x50u)
		d7 = 0x50u;
	if (d7 > 0xB0u)
		d7 = 0xB0u;
	io_write8(boss + 0x28u, d7);
	io_write8(boss + 0x26u, d7);
	io_write8(boss + 0xA6u, d7);
	io_write8(boss + 0x126u, d7);
	io_write8(boss + 0x13u, 4u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x73u, 2u);
	io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_facing_vector = (*p_facing_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches the boss wave phase through the animation frame field: advances the wave phase, applies a
   spawn delay, or retreats to the previous phase. */
void dispatch_boss_wave_phase(uint32_t boss_object, uint32_t *p_spawn_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(boss_object + 0x73u))
	{
	case 0:
		advance_boss_wave_phase(boss_object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	case 1:
		advance_wave_spawner_with_delay(boss_object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	case 2:
		retreat_boss_wave_phase(boss_object, p_spawn_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data_out);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Increments the boss's wave phase and initialises the next batch of enemies, resetting the boss's
   timers and animation fields first. */
void advance_boss_wave_phase(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint32_t count = *p_count;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	table_address = child_script_0212c6_ADDRESS;
	if (unk_105CA1 != 0u)
	{
		table_address = child_script_0212d8_ADDRESS;
		if (unk_105CA2 != 0u)
		{
			io_write8(boss + 0x2Au, 1u);
			return;
		}
	}
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	io_write8(boss + 0x13u, 3u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 6u, 8u);
	io_write8(boss + 0x86u, 8u);
	io_write8(boss + 0x106u, 8u);
	initialise_wave_batch(boss, table_address, p_sub_state, &count, p_y_position, p_speed_x, p_speed_y, &ignored, &ignored_2, p_object_pointer, &extend);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Advances the wave spawner for an object when its flag is set, then counts down a delay and
   reinitializes the object's timers when the delay expires. */
void advance_wave_spawner_with_delay(uint32_t object, uint32_t *p_spawn_result, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t ignored = 0;

	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		advance_wave_spawner_direct(object, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
		*p_spawn_result = r64 & 0xFFu;
		if (*p_spawn_result == 0xFu)
		{
			io_write8(object + 0x75u, io_read8(object + 0x75u) - 1u);
			if (io_read8(object + 0x75u) == 0u || (unk_105CA1 != 0u && unk_105CA2 != 0u))
				init_object_timers(object);
			else
				io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		}
	}
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Initializes an object by setting its state to one, clearing its timer step and state flags, and
   setting its timers to eight and two fields to thirty-two. */
void init_object_timers(uint32_t object)
{
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x13u, 4u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 0x20u);
	io_write8(object + 0x106u, 0x20u);
}

/* Decrements the boss's wave phase and initialises the matching enemy batch, or reinitialises the boss's
   timers when the alternate phase flag is set. */
void retreat_boss_wave_phase(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint32_t count = *p_count;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, table_address = 0;

	table_address = child_script_0212c6_ADDRESS;
	if (unk_105CA1 == 0u)
	{
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) - 1u);
		initialise_wave_batch(boss, table_address, p_sub_state, &count, p_y_position, p_speed_x, p_speed_y, &ignored, &ignored_2, p_object_pointer, &extend);
	}
	else
	{
		table_address = child_script_0212d8_ADDRESS;
		if (unk_105CA2 != 0u)
			init_object_timers(boss);
		else
		{
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) - 1u);
			initialise_wave_batch(boss, table_address, p_sub_state, &count, p_y_position, p_speed_x, p_speed_y, &ignored, &ignored_2, p_object_pointer, &extend);
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Dispatches a boss's step through its state byte, running the matching attack, stomp, fall, or death
   handler and writing back the updated tile and speed. */
void boss_step_dispatch(uint32_t boss, uint32_t *p_sound_byte, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t speed = *p_speed;

	switch ((uint32_t)(int8_t)io_read8(boss + 0x73u))
	{
	case 0:
		spawn_boss_attack_wave(boss, p_sound_byte, &tile_number, p_collision_tile, &speed, p_y_distance, p_target_slot);
		break;
	case 1:
		set_position_on_flag(boss);
		break;
	case 2:
		boss_stomp_hit_check(tile_number, boss, p_collision_tile, &speed, p_y_distance, p_target_slot);
		break;
	case 3:
		boss_downward_hit_check(tile_number, boss, p_collision_tile, &speed, p_y_distance, p_target_slot);
		break;
	case 4:
		speed = force_object_state_transition(speed, boss);
		break;
	case 5:
		decrement_enemy_delay_timer(boss);
		break;
	case 6:
		speed = advance_object_death_timer(speed, boss);
		break;
	case 7:
		decrement_delay_trigger_event(boss);
		break;
	case 8:
		clear_enemy_object_state();
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_speed = speed;
}

/* Increments the boss's wave phase, resets its animation fields, spawns a batch of enemies, and queues
   two attack sounds. */
void spawn_boss_attack_wave(uint32_t boss, uint32_t *p_sound_byte, uint32_t *p_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_object_pointer)
{
	uint32_t count = *p_count;
	uint32_t extend = 0;
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	io_write8(boss + 0x13u, 5u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 6u, 8u);
	io_write8(boss + 0x86u, 8u);
	io_write8(boss + 0x106u, 8u);
	a6 = child_script_0213e4_ADDRESS;
	initialise_wave_batch(boss, a6, &ignored, &count, p_y_position, p_speed_x, p_speed_y, &ignored_2, &ignored_3, p_object_pointer, &extend);
	*p_sound_byte = r64 & 0xFFu;
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, a6);
	sound_byte = 9u;
	queue_or_play_sound(sound_byte, a6);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Sets the object's position word to a negative offset and increments its timer step counter when a flag
   in the state byte is set. */
void set_position_on_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object + 0x7Eu, 0xFFD0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Checks for a collision below the boss, and on hit advances the boss's state and plays a stomp sound. */
void boss_stomp_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t object = 0, y_position = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < -0x700)
	{
		io_write16(boss + 0x7Cu, 0xF900u);
		io_write16(boss + 0x7Eu, 0u);
	}
	*p_y_distance = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFE0u;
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
		io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
		io_write8(boss + 0x116u, io_read8(boss + 0x116u) & ~4u);
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		collision_tile &= ~0xFFu;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x480u;
		r79 = collision_distance;
		object = boss;
		*p_y_distance = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
		sound_byte = 0x4Eu;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
}

/* Checks for a collision below a falling boss and on hit advances the boss's state to the next animation
   step. */
void boss_downward_hit_check(uint32_t tile_number, uint32_t boss, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < -0x700)
	{
		io_write16(boss + 0x7Cu, 0xF900u);
		io_write16(boss + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(boss + 0x7Cu) >= 0)
		return;
	*p_y_distance = 0u;
	r82 = 0u;
	r84 = 0u;
	y_position = 0xFFE0u;
	check_sprite_collision(tile_number, boss, 0u, p_collision_tile, p_collision_distance, p_y_distance, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x16u, io_read8(boss + 0x16u) & ~4u);
	io_write8(boss + 0x96u, io_read8(boss + 0x96u) & ~4u);
	io_write8(boss + 0x116u, io_read8(boss + 0x116u) & ~4u);
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
}

/* Clears the object's active and state flags, sets its state, resets the sprite write position, and
   plays a sound to force a state change. */
uint32_t force_object_state_transition(uint32_t return_value, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t d5 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return return_value;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x72u, 0x84u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	d5 = reset_sprite_write_position();
	sound_byte = 0x27u;
	queue_or_play_sound(sound_byte, 0u);
	return d5;
}

/* Decrements the enemy's delay counter and when it reaches zero increments the step counter and resets
   the animation frame. */
void decrement_enemy_delay_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 6u);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* If the object's death flag is set, increments the carry counter, resets the death timer, and sets the
   sprite write position to maximum. */
uint32_t advance_object_death_timer(uint32_t result, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x72u, 0x80u);
		unk_105830 = 1u;
		result = set_sprite_write_position_max();
	}
	return result;
}

/* Decrements the enemy's delay counter and when it reaches zero increments the step counter and signals
   a global event. */
void decrement_delay_trigger_event(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		unk_104007++;
	}
}

/* Clears the state of the enemy object at the current address. */
void clear_enemy_object_state(void)
{
}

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

/* Dispatches on the type index: loads a type 14 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_14(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)type_index)
	{
	case 0:
		return load_type_14_object(object);
	case 4:
		skip_stage_load_handler();
		return result;
	}
	unreachable();
}

/* Loads object data from the shared parts table, sets the object's animation speed to 0x80, and advances
   its part counter. */
uint32_t load_type_14_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x304E6u);
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* A placeholder routine with an empty body that does nothing. */
void skip_stage_load_handler(void)
{
}

/* Dispatches on the type index: loads a type 15 object for index 0 or does nothing for index 4. */
uint32_t dispatch_load_type_15(uint32_t result, uint16_t type_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)type_index)
	{
	case 4:
		skip_stage_load_handler();
		return result;
	case 0:
		return load_type_15_object(object);
	}
	unreachable();
}

/* Loads object data from the shared parts table, sets the object's animation speed to 2, and advances
   its part counter. */
uint32_t load_type_15_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x30570u);
	data_pointer = part_records_021738_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads the boss object's parts when the command is zero or clears it when the command is four, then
   checks the object against the group bounds. */
uint32_t load_boss_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		result = load_boss_object_parts(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the boss's parts-table pointer and loads its sprite and animation data from the parts table. */
uint32_t load_boss_object_parts(uint32_t boss)
{
	io_write32(boss + 0x4Cu, 0x30CCEu);
	return load_object_parts(boss);
}

/* Loads object data from the parts table, sets the object's position fields, updates a global counter,
   and plays a sound. */
uint32_t load_object_parts(uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0217cc_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	unk_105801 = 0x20u;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, a6);
	return d4;
}

/* Clears the object's position, speed and animation fields to zero when its flag bit is set. */
void clear_object_if_flagged(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write16(object, 0u);
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
		io_write16(object + 6u, 0u);
		io_write16(object + 0x22u, 0u);
	}
}

/* Spawns a simple object when the command is zero or clears it when the command is four, then checks the
   object against the group bounds. */
uint32_t spawn_object_and_check_bounds(uint32_t result, uint16_t command, uint32_t object)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		result = spawn_simple_object(object);
		break;
	case 4:
		clear_object_if_flagged(object);
		break;
	}
	bounds = box_01449e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Sets the object's parts table pointer and loads its parts with load_object_parts. */
uint32_t spawn_simple_object(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x30FD0u);
	return load_object_parts(object);
}

/* Dispatches on the type index through a jump table: loads a type 16 object for one case or does nothing
   for the other, then checks the object's group bounds. */
uint32_t dispatch_load_type_16(uint32_t result, uint16_t type_index, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021830, 0x8u + (uint32_t)(int16_t)type_index);
	switch (jump_target)
	{
	case load_type_16_object_ADDRESS:
		result = load_type_16_object(object);
		break;
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return result;
}

/* Loads object data from the type 16 parts table and advances the object's part counter. */
uint32_t load_type_16_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x312D2u);
	data_pointer = type_16_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* An empty function body that executes no instructions. */
void idle_stub(void)
{
}

/* Dispatches the object's state through a handler table for state set A, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_a(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218a4, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_a_ADDRESS:
		return_value = set_object_sprite_set_a(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Writes sprite set values 0x29 and 0x31 to the object's sprite slots and loads its data from the parts
   table. */
uint32_t set_object_sprite_set_a(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x29u);
	io_write8(object + 0x16Cu, 0x2Cu);
	io_write8(object + 0x1ECu, 0x29u);
	io_write8(object + 0x26Cu, 0x29u);
	io_write8(object + 0xECu, 0x31u);
	return load_type_16_object(object);
}

/* Dispatches the object's state through a handler table for state set B, optionally changing its sprite
   set, and checks group bounds. */
uint32_t handle_state_b(uint32_t return_value, uint16_t state, uint32_t object)
{
	uint32_t bounds = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218ee, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case idle_stub_ADDRESS:
		idle_stub();
		break;
	case set_object_sprite_set_b_ADDRESS:
		return_value = set_object_sprite_set_b(object);
		break;
	}
	bounds = box_01448e_ADDRESS;
	check_group_bounds(object, bounds);
	return return_value;
}

/* Writes sprite set values 0x2A and 0x31 to the object's sprite slots and loads its data from the parts
   table. */
uint32_t set_object_sprite_set_b(uint32_t object)
{
	io_write8(object + 0x6Cu, 0x2Au);
	io_write8(object + 0x16Cu, 0x2Cu);
	io_write8(object + 0x1ECu, 0x2Au);
	io_write8(object + 0x26Cu, 0x2Au);
	io_write8(object + 0xECu, 0x31u);
	return load_type_16_object(object);
}

/* Advances the object's part counter for variant 0 or calls a stub for variant 4. */
void set_object_by_variant(uint16_t variant, uint32_t object)
{
	switch ((uint32_t)(int16_t)variant)
	{
	case 0:
		increment_object_byte_31(object);
		return;
	case 4:
		void_stub();
		return;
	}
}

/* Increments the byte at offset 0x31 of the object by one. */
void increment_object_byte_31(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* A routine with no body that returns immediately. */
void void_stub(void)
{
}

/* Dispatches the Dark Horse boss to the handler for its current state: spawn, wave spawner update, or
   idle. */
uint32_t dark_horse_state_dispatch(uint32_t return_value, uint16_t state, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021954, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_dark_horse_boss_ADDRESS:
		return spawn_dark_horse_boss(boss);
	case update_boss_spawners_and_timer_ADDRESS:
		update_boss_spawners_and_timer(boss);
		return return_value;
	case enemy_idle_handler_ADDRESS:
		enemy_idle_handler();
		return return_value;
	case enemy_idle_handler_alt_ADDRESS:
		enemy_idle_handler_alt();
		return return_value;
	}
	unreachable();
}

/* Loads the Dark Horse boss parts from the table, sets its initial direction, increments its wave
   counter, and starts its boss appearance sequence. */
uint32_t spawn_dark_horse_boss(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x321FAu);
	a6 = dark_horse_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	start_boss_appearance(object);
	return d4;
}

/* Steps the timers of the boss's three wave spawner slots and ticks the boss entry timer with sound
   eighty-eight. */
void update_boss_spawners_and_timer(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x180u;
	update_spawner_timer(entity);
	entity = boss + 0x200u;
	update_spawner_timer(entity);
	entity = boss + 0x280u;
	update_spawner_timer(entity);
	sound_number = 0x88u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Empty handler for an enemy state. */
void enemy_idle_handler(void)
{
}

/* Empty handler for another enemy state. */
void enemy_idle_handler_alt(void)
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

/* Starts the object's explosion when its flag is set, sets a direction-dependent speed, and signals the
   explosion to begin. */
void start_explosion(uint32_t object)
{
	uint16_t d7 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x16u, 0u);
	d7 = 0x200u;
	if (io_read8(object + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(object + 0x78u, d7);
	unk_105830 = 1u;
}

/* Resets the explosion's timers and speed when its position leaves the screen bounds. */
void check_explosion_bounds(uint32_t object)
{
	if (io_read16(object + 0x50u) < 8u || io_read16(object + 0x50u) >= 0x1F8u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		unk_104007++;
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 2u, 0u);
		io_write16(object + 0x60u, 0u);
	}
}

/* Clears the explosion state variables to reset the explosion system. */
void clear_explosion_state(void)
{
}

/* Steps the object through its phase machine, loading parts data or checking the explosion target
   depending on the phase. */
uint32_t step_object_phase(uint32_t return_value, uint16_t phase_index, uint32_t object)
{
	switch ((uint32_t)(int16_t)phase_index)
	{
	case 0:
		return load_object_data_from_parts_table(object);
	case 4:
		check_explosion_target(object);
		return return_value;
	}
	unreachable();
}

/* Loads the object's sprite and behaviour data from the parts table, sets its facing direction, and
   advances its step counter. */
uint32_t load_object_data_from_parts_table(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x33ED8u);
	data_pointer = type_62_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x32u, 0x78u);
	return d4;
}

/* Checks the explosion's target and decrements the object's timer, clearing the target flag when it
   expires or the target is gone. */
void check_explosion_target(uint32_t object)
{
	uint32_t a2 = 0, d7 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	t1 = io_read32(object + 0x40u);
	d7 = t1;
	if (t1 == 0u)
	{
		if (unk_104007 == 0u)
		{
			t2 = io_read16(object + 0x32u);
			io_write16(object + 0x32u, t2 - 1u);
			if (t2 == 1u)
				io_write16(object + 2u, 0u);
			return;
		}
	}
	else
	{
		a2 = d7;
		r50 = a2;
		if (mem_read8(a2 + 0x2Au) < 4u)
		{
			if (unk_104007 == 0u)
			{
				t2 = io_read16(object + 0x32u);
				io_write16(object + 0x32u, t2 - 1u);
				if (t2 == 1u)
					io_write16(object + 2u, 0u);
				return;
			}
			io_write16(object + 2u, 0u);
			return;
		}
	}
	io_write16(object + 2u, 0u);
}

/* Jumps to the boss's current state handler from a table of addresses. */
uint32_t run_boss_state_handler(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0221cc, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case load_el_greco_boss_ADDRESS:
		return load_el_greco_boss(boss);
	case update_boss_spawner_timers_ADDRESS:
		update_boss_spawner_timers(boss);
		return return_value;
	case trigger_explosion_ADDRESS:
		trigger_explosion(boss);
		return return_value;
	case reset_explosion_flags_ADDRESS:
		reset_explosion_flags();
		return return_value;
	}
	unreachable();
}

/* Loads the El Greco boss's data from its table, sets its initial direction, advances its animation
   counter, and starts its appearance sequence. */
uint32_t load_el_greco_boss(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(boss + 0x4Cu, 0x33F12u);
	a6 = el_greco_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Steps the boss spawner's timer and plays the boss entry sound when its countdown reaches one. */
void update_boss_spawner_timers(uint32_t boss)
{
	uint8_t sound_number = 0;
	uint32_t entity = 0;

	entity = boss + 0x500u;
	update_spawner_timer(entity);
	sound_number = 0x8Au;
	tick_boss_entry_timer(sound_number, boss);
}

/* Triggers an explosion on the object by setting its state, resetting all its timers and speeds, and
   incrementing the explosion counter. */
void trigger_explosion(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(object + 0x2Au, 8u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Resets the explosion system flags and counters to prepare for a new explosion sequence. */
void reset_explosion_flags(void)
{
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
