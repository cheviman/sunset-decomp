/**
 *    Name:        bosses/dialog.c
 *    Description: the bosses' lines and the explosions of their defeat
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets the explosion animation frame based on whether the explosion type is two, and advances the
   animation counter. */
void set_explosion_state(uint32_t object)
{
	if (io_read8(object + 0x43u) != 2u)
	{
		io_write8(object + 0x13u, 0x16u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 2u);
	}
	else
	{
		io_write8(object + 0x13u, 0x17u);
		io_write8(object + 0x72u, 0x40u);
	}
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Decrements the explosion duration counter and, when it expires, resets the explosion speed and
   advances the animation. */
void update_explosion_duration(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x34u, 0x2D0u);
		io_write8(object + 0x33u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Steps through the boss's scripted dialog, playing a sound and showing secret text before moving to the
   next step. */
void advance_boss_dialog_step(uint32_t boss)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d0 = 0, sound_byte = 0;
	uint32_t data_pointer = 0, entry_table = 0, ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d0 = io_read8(boss + 0x33u);
	carry = d0 == 0u;
	if (d0 == 1u)
	{
		if (io_read16(boss + 0x34u) == 0x258u)
			unk_106157 = 2u;
		t1 = io_read16(boss + 0x34u);
		io_write16(boss + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			clear_boss_dialog_state();
			return;
		}
		io_write8(boss + 0x13u, 0x16u);
		io_write8(boss + 0x16u, 0u);
		io_write8(boss + 0x72u, 0x40u);
		io_write8(boss + 0x33u, io_read8(boss + 0x33u) + 1u);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	if (carry == 0u)
	{
		t2 = io_read8(boss + 0x72u);
		io_write8(boss + 0x72u, t2 - 1u);
		if (t2 != 1u)
		{
			clear_boss_dialog_state();
			return;
		}
		entry_table = rose_secret_text_ADDRESS;
		decompress_text_entry(entry_table);
		unk_106185++;
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		clear_boss_dialog_state();
		return;
	}
	io_write8(boss + 0x13u, 0x15u);
	io_write8(boss + 0x16u, 0u);
	sound_byte = 0x49u;
	queue_or_play_sound(sound_byte, 0u);
	io_write8(boss + 0x33u, io_read8(boss + 0x33u) + 1u);
	data_pointer = rose_secret_text_ADDRESS;
	read_hex_word_from_data(&ignored, &data_pointer, &extend);
}

/* Clears the object's state variables, likely resetting its animation or status fields to zero. */
void clear_boss_dialog_state(void)
{
}

/* Dispatches the object's state index through the handler table to run the matching state action. */
void run_state_handler(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_state_value, uint32_t *p_sprite_flags)
{
	uint32_t state_value = *p_state_value;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0267ac, 0x14u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case initialise_rider_from_table_ADDRESS:
		initialise_rider_from_table(tile_number, object, p_collision_tile, p_y_distance, &state_value, p_sprite_flags);
		break;
	case reset_explosion_if_needed_ADDRESS:
		reset_explosion_if_needed(object);
		break;
	case set_explosion_position_ADDRESS:
		set_explosion_position(object);
		break;
	case advance_object_step_counter_ADDRESS:
		advance_object_step_counter(object);
		break;
	case update_train_car_timer_ADDRESS:
		update_train_car_timer(object);
		break;
	case check_train_car_active_ADDRESS:
		check_train_car_active(object);
		break;
	case reset_stream_handler_state_ADDRESS:
		reset_stream_handler_state();
		break;
	}
	*p_state_value = (*p_state_value & 0xFFFF0000u) | (state_value & 0xFFFFu);
}

/* Loads the rider's object data from the ROM table, updates map collision direction, sets initial facing
   and movement flags, and increments the spawn counter. */
void initialise_rider_from_table(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint8_t d0 = 0;
	uint16_t sprite_flags = 0;
	uint32_t d6 = 0, data_pointer = 0, ignored = 0;

	io_write32(rider + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_48_parts_ADDRESS;
	load_object_data_from_table(rider, p_collision_tile, &ignored, &data_pointer);
	d6 = 0u;
	r82 = 0u;
	sprite_flags = 0xFFEBu;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, &d6, p_sprite_flags);
	io_write8(rider + 6u, 1u);
	io_write8(rider + 0x86u, 1u);
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + 4u);
	d0 = 0x40u;
	if (io_read16(rider + 0x50u) >= 0x120u)
		d0 = 0xC0u;
	io_write8(rider + 0x26u, d0);
	io_write8(rider + 0xA6u, d0);
	io_write8(rider + 0x13u, 0x18u);
	io_write8(rider + 0x31u, io_read8(rider + 0x31u) + 1u);
	*p_collision_flags = (*p_collision_flags & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Resets the explosion timer, speed, and animation state when the global explosion flag is set or the
   timer has expired. */
void reset_explosion_if_needed(uint32_t object)
{
	if (unk_104317 != 0u || io_read8(object + 0x42u) != 0u)
	{
		io_write8(object + 0x42u, 0u);
		io_write8(object + 0x60u, 0u);
		io_write8(object + 0x31u, 0xFFu);
	}
}

/* Sets the explosion position, animation frame, and speed values, and advances the animation counter. */
void set_explosion_position(uint32_t object)
{
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write16(object + 0x7Cu, 0x380u);
	io_write8(object + 0x13u, 0x19u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 0xCu);
	io_write16(object + 0x40u, io_read16(object + 0x54u));
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* When the object's step counter has reached the stored target, advances it, clears two fields, and
   decrements the state counter. */
void advance_object_step_counter(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read16(object + 0x40u);
	if (io_read16(object + 0x54u) <= d0)
	{
		io_write16(object + 0x54u, d0);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements the train car's timer, and deactivates the car when the global flag is set or the timer
   expires. */
void update_train_car_timer(uint32_t train_car)
{
	if ((io_read8(train_car + 0x16u) & 4u) == 0u)
		return;
	if (unk_104317 != 0u)
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		deactivate_train_car(train_car);
		return;
	}
	io_write8(train_car + 2u, io_read8(train_car + 2u) & 0x7Fu);
	io_write8(train_car + 0x82u, io_read8(train_car + 0x82u) & 0x7Fu);
	io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
}

/* Deactivates the train car if its active flag is zero, otherwise resets the stream handler state. */
void check_train_car_active(uint32_t train_car)
{
	if (io_read8(train_car + 0x42u) == 0u)
	{
		reset_stream_handler_state();
		return;
	}
	deactivate_train_car(train_car);
}

/* Deactivates a train car by reversing its direction, setting sprite flags, disabling it, and
   decrementing the step counter. */
void deactivate_train_car(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;

	io_write8(object + 0x13u, 0x13u);
	io_write8(object + 0x16u, 0u);
	d0 = 0xFF00u;
	d1 = 0xC0u;
	if (io_read16(object + 0x50u) >= 0x120u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = 0x40u;
	}
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xA6u, d1);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 0x42u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	r67 = d1;
	reset_stream_handler_state();
}

/* Resets the stream handler's state to its initial default values. */
void reset_stream_handler_state(void)
{
}

/* Unused: Decrements the object's active flag at offset 0x42 and calls the stream handler toggle for
   that object. */
void unreached_026904(uint32_t object)
{
	mem_write8(object + 0x42u, mem_read8(object + 0x42u) - 1u);
	stream_handler_026908(0u, object);
}

/* Reads the object's byte at offset 0x26, toggles bit 7, writes the result back to that byte and to two
   other offsets, and returns it. */
uint32_t stream_handler_026908(uint32_t stream_value, uint32_t object)
{
	stream_value = (stream_value & ~0xFFu) | io_read8(object + 0x26u);
	stream_value = stream_value ^ 0x80u;
	io_write8(object + 0x26u, stream_value);
	io_write8(object + 0xA6u, stream_value);
	io_write8(object + 0x126u, stream_value);
	return stream_value;
}

/* Dispatches the effect object's step code to spawn an explosion, sync or update the boss dialog, tick
   its countdown, or clear the secondary stream state. */
uint32_t dispatch_effect_step(uint32_t return_value, uint16_t step_code, uint32_t object)
{
	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		return init_explosion_effect(object);
	case 4:
		sync_boss_sprite_position(object);
		return return_value;
	case 8:
		update_boss_dialog_animation(object);
		return return_value;
	case 12:
		advance_effect_countdown(object);
		return return_value;
	case 16:
		clear_secondary_stream_state();
		return return_value;
	}
	unreachable();
}

/* Initializes an explosion effect with sprite type 8, sets its position and speed, marks it as the
   active explosion, and increments its step counter. */
uint32_t init_explosion_effect(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3E9D6u);
	io_write8(object + 0x2Bu, 1u);
	data_pointer = type_minus_66_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 8u);
	io_write8(object + 0x106u, 8u);
	io_write8(object + 0x186u, 8u);
	io_write8(object + 0x13u, 0xCu);
	io_write16(object + 0x50u, 0x1A0u);
	io_write16(object + 0x54u, 0x38u);
	io_write16(object + 0x78u, 0xFE80u);
	unk_106158 = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x72u, 3u);
	return d4;
}

/* Plays the boss dialog lines, then syncs the boss's position and sprite slot to a shared reference
   object and advances its animation step. */
void sync_boss_sprite_position(uint32_t boss)
{
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint32_t a1 = 0, sprite_slot = 0;

	play_boss_dialog_lines(boss);
	a1 = unk_10615C;
	r49 = a1;
	if ((uint16_t)(io_read16(boss + 0x50u) - mem_read16(a1 + 0x50u) + 2u) >= 5u)
		return;
	io_write16(boss + 0x50u, mem_read16(a1 + 0x50u));
	io_write8(boss + 0x2Bu, mem_read8(a1 + 0x2Bu));
	io_write16(boss + 0x78u, 0u);
	find_idle_sprite_slot(&sprite_slot, &zero);
	r49 = sprite_slot;
	d1 = 0xAu;
	r67 = 0xAu;
	if (io_read16(boss + 0x50u) < io_read16(r49 + 0x50u))
	{
		d1++;
		r67 = d1;
	}
	io_write8(boss + 0x13u, d1);
	io_write8(boss + 0x40u, d1);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
}

/* Plays the boss dialog lines and clears the motion flag when the animation countdown has expired. */
void update_boss_dialog_animation(uint32_t boss)
{
	play_boss_dialog_lines(boss);
	if ((int8_t)io_read8(boss + 0x72u) < 0)
	{
		io_write8(boss + 0x196u, io_read8(boss + 0x196u) & ~4u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		return;
	}
}

/* Plays a sequence of dialog sounds from a table, counting down a delay between each line. */
void play_boss_dialog_lines(uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x74u) != 0u)
	{
		t1 = io_read8(boss + 0x74u);
		io_write8(boss + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((int8_t)io_read8(boss + 0x72u) >= 0)
			{
				a2 = 0x26B17u + (int16_t)((int8_t)io_read8(boss + 0x72u) * 0xCu);
				io_write8(boss + 0x74u, DATA8(a2));
				a2++;
				sound_byte = (uint8_t)DATA16(a2);
				stack = a2 + 2u;
				queue_or_play_sound(sound_byte, 0u);
				r50 = stack;
				io_write8(boss + 0x72u, io_read8(boss + 0x72u) - 1u);
			}
		}
		return;
	}
	if ((int8_t)io_read8(boss + 0x72u) >= 0)
	{
		a2 = 0x26B17u + (int16_t)((int8_t)io_read8(boss + 0x72u) * 0xCu);
		io_write8(boss + 0x74u, DATA8(a2));
		a2++;
		sound_byte = (uint8_t)DATA16(a2);
		stack = a2 + 2u;
		queue_or_play_sound(sound_byte, 0u);
		r50 = stack;
		io_write8(boss + 0x72u, io_read8(boss + 0x72u) - 1u);
	}
}

/* Decrements the object's countdown byte and, when it reaches one, copies the object's byte at 0x40 into
   0x13, clears 0x16, bumps the counter at 0x31 and resets the secondary stream state. */
void advance_effect_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x13u, io_read8(object + 0x40u));
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	clear_secondary_stream_state();
}

/* Clears the secondary stream handler's state to its initial default values. */
void clear_secondary_stream_state(void)
{
}
