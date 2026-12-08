/**
 *    Name:        bosses/bosses.c
 *    Description: the bosses: their states, actions and battles
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the boss's state machine, dispatching to the correct handler for score display, flag clearing, or
   timer decrement based on the state. */
uint32_t run_boss_state(uint16_t state, uint32_t object, uint32_t return_value)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_boss_score_display(object);
	case 4:
		clear_object_flags();
		return return_value;
	case 8:
		return setup_boss_score_display_second(object);
	case 12:
		boss_rider_tick_timer(object);
		return return_value;
	}
	unreachable();
}

/* Sets up the boss's score display by reading animation and score data from the object, writing the
   score digit with priority, and incrementing the digit counter. */
uint32_t setup_boss_score_display(uint32_t object)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint32_t a3 = 0, a5 = 0, vram_base = 0;

	io_write32(object + 0x4Cu, TABLE32(animation_bases_007d22, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x76u) << 2)));
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
	io_write8(object + 0x21u, 2u);
	io_write16(object + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x54u, mem_read16(a3));
	io_write8(object + 6u, 0x80u);
	io_write8(object + 0x86u, 0x80u);
	a3 += 2u;
	vram_base = mem_read32(a3);
	r76 = mem_read16(a3 + 4u);
	bcd_count = 0u;
	digit_value = (uint8_t)(r76 & 0xFFu);
	a5 = write_single_digit_with_priority(digit_value, bcd_count, vram_base);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return a5;
}

/* Clears the object's flags or resets its state fields. */
void clear_object_flags(void)
{
}

/* Sets up a second boss score display, writing the score digit with priority, setting sprite attributes,
   and enabling a visibility flag. */
uint32_t setup_boss_score_display_second(uint32_t object)
{
	uint8_t bcd_count = 0, digit_value = 0;
	uint16_t d7 = 0;
	uint32_t a3 = 0, a5 = 0, vram_base = 0;

	d7 = (uint16_t)((uint32_t)io_read16(object + 0x22u) << 2);
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)d7) + 4u;
	vram_base = mem_read32(a3);
	r76 = mem_read16(a3 + 4u);
	bcd_count = mem_read8(TABLE32(data_0078c6, (uint32_t)(int16_t)d7));
	digit_value = (uint8_t)(r76 & 0xFFu);
	a5 = write_single_digit_with_priority(digit_value, bcd_count, vram_base);
	io_write8(object + 0x6Cu, 0x2Cu);
	io_write8(object + 0xECu, 0x2Cu);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x30u, 0xCu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return a5;
}

/* Counts the object's timer down and, when it reaches one, clears two fields, sets a flag bit in two
   places and starts the object's next state. */
void boss_rider_tick_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x6Cu, 0u);
		io_write8(object + 0xECu, 0u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
		io_write8(object + 0x31u, 1u);
	}
}

/* Dispatches the boss phase through a jump table, handling Simon Greedwell spawning, boss entry sound,
   and sprite death. */
uint32_t dispatch_boss_phase(uint32_t return_value, uint16_t boss_step, uint32_t boss_object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020e80, 0x8u + (uint32_t)(int16_t)boss_step);
	switch (jump_target)
	{
	case spawn_boss_simon_greedwell_ADDRESS:
		return spawn_boss_simon_greedwell(boss_object);
	case play_boss_entry_sound_ADDRESS:
		play_boss_entry_sound(boss_object);
		return return_value;
	case trigger_sprite_death_ADDRESS:
		trigger_sprite_death(boss_object);
		return return_value;
	case skip_boss_phase_step_ADDRESS:
		skip_boss_phase_step();
		return return_value;
	}
	unreachable();
}

/* Loads Simon Greedwell's parts from the ROM table, sets his initial direction, increments the part
   counter, and triggers the boss appearance sequence. */
uint32_t spawn_boss_simon_greedwell(uint32_t wave_data)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(wave_data + 0x4Cu, 0x2F98Eu);
	a6 = simon_greedwell_parts_ADDRESS;
	load_object_data_from_table(wave_data, &d4, &ignored, &a6);
	set_object_initial_direction(wave_data, a6);
	io_write8(wave_data + 0x31u, io_read8(wave_data + 0x31u) + 1u);
	start_boss_appearance(wave_data);
	return d4;
}

/* Sets the boss's entry timer, stores the appearance sound number, and plays the boss entrance sound. */
void start_boss_appearance(uint32_t boss)
{
	uint8_t sound_byte = 0;

	io_write8(boss + 0x6Du, 0x80u);
	unk_104305 = 0u;
	sound_byte = 0xFDu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Counts down the boss's entry timer each frame and plays the stored sound when the timer reaches one. */
void tick_boss_entry_timer(uint8_t sound_number, uint32_t boss)
{
	uint8_t t1 = 0;

	if (io_read8(boss + 0x6Du) != 0u)
	{
		t1 = io_read8(boss + 0x6Du);
		io_write8(boss + 0x6Du, t1 - 1u);
		if (t1 == 1u)
		{
			unk_104305 = sound_number;
			queue_or_play_sound(sound_number, 0u);
			return;
		}
	}
}

/* Plays sound 131 to accompany the boss's entry. */
void play_boss_entry_sound(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x83u;
	tick_boss_entry_timer(sound_number, boss);
}

/* Decrements the object's state counter, sets its state to 3, clears a sub-field, and increments a
   global counter. */
void trigger_sprite_death(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
}

/* An empty function body that performs no operations on any object or board state. */
void skip_boss_phase_step(void)
{
}

/* Dispatches the boss's per-frame step by its state byte to the boss state machine, state step, wave
   phase, or step dispatch handler. */
void dispatch_boss_step_state(uint32_t boss, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_speed_flag, uint32_t *p_wave_data, uint32_t *p_tile_pointer)
{
	switch (io_read8(boss + 0x2Au))
	{
	case 0:
		run_boss_state_machine(boss, p_speed_y, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 1:
		run_boss_state_step(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data);
		return;
	case 2:
		dispatch_boss_wave_phase(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	case 3:
		boss_step_dispatch(boss, p_speed_x, p_speed_y, p_speed_z, p_speed_flag, p_wave_data, p_tile_pointer);
		return;
	}
}

/* Dispatches on the boss's state byte to advance the timer, update the fade palette, copy sprite carry,
   start the walk cycle, or trigger death. */
void run_boss_state_machine(uint32_t boss, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_last_palette_word, uint32_t *p_tile_pointer)
{
	uint32_t count = *p_count;
	uint32_t speed = *p_speed;
	uint32_t last_palette_word = *p_last_palette_word;

	switch ((uint32_t)(int8_t)io_read8(boss + 0x73u))
	{
	case 0:
		advance_timer_state(boss);
		break;
	case 1:
		update_fade_palette(boss, &count, &speed, &last_palette_word, p_tile_pointer);
		break;
	case 2:
		update_object_sprite_carry(boss, &count, &last_palette_word, p_tile_pointer);
		break;
	case 3:
		speed = begin_boss_walk_cycle(speed, boss);
		break;
	case 4:
		speed = trigger_object_death(speed, boss);
		break;
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_speed = speed;
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | (last_palette_word & 0xFFFFu);
}

/* Advances the object's timer state and increments its step counter when the timer is at or below a
   threshold. */
void advance_timer_state(uint32_t object)
{
	if (io_read16(object + 0x50u) <= 0x10Au)
	{
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the object's countdown at offset 0x72 and, when it reaches one, decodes the fade palette
   entries into the video RAM buffer and updates the output counters and pointer. */
void update_fade_palette(uint32_t object, uint32_t *p_count, uint32_t *p_last_palette_word, uint32_t *p_last_shifted_word, uint32_t *p_tile_pointer)
{
	uint32_t count = *p_count;
	uint32_t last_palette_word = *p_last_palette_word;
	uint16_t last_shifted_word = (uint16_t)*p_last_shifted_word;
	uint32_t d6 = 0, entry_list = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Cu, 0u - io_read16(object + 0x76u));
	entry_list = fade_00e542_ADDRESS;
	decode_palette_entries(entry_list, &count, &last_palette_word, &d6, p_tile_pointer);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_last_palette_word = (*p_last_palette_word & 0xFFFF0000u) | (last_palette_word & 0xFFFFu);
	*p_last_shifted_word = (*p_last_shifted_word & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Copies packed sprite RAM words into video RAM and increments the object's carry counter when the
   update wraps. */
void update_object_sprite_carry(uint32_t object, uint32_t *p_count, uint32_t *p_packed_nybbles, uint32_t *p_next_write_ptr)
{
	uint32_t count = *p_count;
	uint32_t packed_nybbles = *p_packed_nybbles;
	uint32_t carry = 0;

	update_sprite_ram_words(&count, &packed_nybbles, p_next_write_ptr, &carry);
	if (carry)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_packed_nybbles = (*p_packed_nybbles & 0xFFFF0000u) | (packed_nybbles & 0xFFFFu);
}

/* Resets the boss's walk-cycle limbs and starts the walk animation and sound, skipping if the boss is
   already past a threshold. */
uint32_t begin_boss_walk_cycle(uint32_t return_value, uint32_t boss)
{
	uint8_t sound_byte = 0;
	uint32_t d5 = 0;

	if (io_read16(boss + 0x54u) > 0xC0u)
		return return_value;
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
	io_write8(boss + 0x13u, 1u);
	io_write8(boss + 0x16u, 0u);
	io_write8(boss + 0x72u, 0x6Cu);
	d5 = reset_sprite_write_position();
	sound_byte = 0x26u;
	queue_or_play_sound(sound_byte, 0u);
	return d5;
}

/* Decrements the object's death timer and when it expires, sets the death state, clears the animation
   frame, and resets the sprite write position. */
uint32_t trigger_object_death(uint32_t result, uint32_t object)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return result;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	io_write8(object + 0x2Au, 2u);
	io_write8(object + 0x73u, 0u);
	unk_105CA1 = 0u;
	unk_105CA2 = 0u;
	io_write8(object + 0x26u, 0x80u);
	io_write8(object + 0xA6u, 0x80u);
	io_write8(object + 0x126u, 0x80u);
	d7 = unk_1041A1;
	if (unk_10430B != 0u)
		d7 = 4u;
	io_write8(object + 0x75u, data_0210a0[d7]);
	io_write32(object + 0x48u, 0x15774u);
	io_write8(object + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 6u, 8u);
	io_write8(object + 0x86u, 0x20u);
	io_write8(object + 0x106u, 0x20u);
	unk_104318 = 0u;
	result = set_sprite_write_position_max();
	return result;
}

/* Reads the boss's animation state and dispatches to the matching handler to update its sprite frame,
   walk, attack, timer, delay, or jump. */
void run_boss_state_step(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_facing_angle, uint32_t *p_facing_vector)
{
	uint32_t facing_angle = *p_facing_angle;
	uint32_t facing_vector = *p_facing_vector;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		update_boss_sprite_frame(d7, boss, p_x_position, p_y_position, p_speed_flag, &facing_angle, &facing_vector);
		break;
	case 4:
		update_boss_walk_frame(boss, &facing_angle, &facing_vector);
		break;
	case 8:
		handle_boss_attack_transition(boss);
		break;
	case 12:
		set_timer_step_on_flag(boss);
		break;
	case 16:
		reset_timer_step_on_flag(boss);
		break;
	case 20:
		update_boss_delay_timer(d7, boss, p_x_position, p_y_position, p_speed_flag, &facing_angle, &facing_vector);
		break;
	case 24:
		start_boss_jump_attack(boss, &facing_angle, &facing_vector);
		break;
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (facing_angle & 0xFFFFu);
	*p_facing_vector = (*p_facing_vector & 0xFFFF0000u) | (facing_vector & 0xFFFFu);
}

/* Computes entity sprite speeds for the boss; when the sprite is active, increments the boss animation
   frame, otherwise resets it to state two. */
void update_boss_sprite_frame(uint32_t speed_z, uint32_t boss_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;

	if (io_read8(boss_object + 0x75u) == 0u || (unk_105CA1 != 0u && unk_105CA2 != 0u))
	{
		compute_entity_sprite_speeds(boss_object, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &sprite);
		if (io_read8(sprite + 0x12u) != 0u)
			io_write8(boss_object + 0x73u, io_read8(boss_object + 0x73u) + 1u);
	}
	else
	{
		io_write8(boss_object + 0x2Au, 2u);
		io_write8(boss_object + 0x73u, 0u);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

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

/* When the screen flash flag is set, activates the flash and advances the object's animation state. */
void trigger_boss_screen_flash(uint32_t object)
{
	uint32_t a1 = 0;

	if (unk_1060AD != 0u)
	{
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Clears the hit flash bit from all eight animation frame entries and resets their tile data, then
   advances the object's state. */
void clear_hit_flash_frames(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		io_write8(object + 0x186u, 0x20u);
		io_write8(object + 0x206u, 0x20u);
		io_write8(object + 0x286u, 0x20u);
		io_write8(object + 0x306u, 0x20u);
		io_write8(object + 0x386u, 0x20u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	r49 = a1;
}

/* Stops the hit flash countdown by clearing the flash bit from all animation frame entries and advancing
   the object's state. */
void stop_hit_flash_timer(uint32_t object)
{
	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		io_write8(object + 0x72u, 0x42u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the hit flash countdown timer and when it reaches one, sets the facing direction and
   advances the object's state. */
void tick_hit_flash_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Checks the wave flag on the object, clears it on all sub-entities, increments the spawn counter, and
   spawns the next wave of enemies. */
void spawn_wave_from_object(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, table_address = 0;

	if ((io_read8(object + 0x96u) & 4u) == 0u)
		return;
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	entity = object;
	table_address = child_script_029c7c_ADDRESS;
	spawn_wave_from_entity(entity, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, &ignored, &ignored_2, p_table_address, &table_address, &extend);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* When the hit flash bit is set, activates the flash and sets all eight animation frame entries to tile
   data 8, then advances the object's state. */
void trigger_hit_flash_frames(uint32_t object)
{
	uint32_t a1 = 0;

	if ((io_read8(object + 0x96u) & 4u) != 0u)
	{
		a1 = unk_10615C;
		r49 = a1;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 6u, 8u);
		io_write8(object + 0x86u, 8u);
		io_write8(object + 0x106u, 8u);
		io_write8(object + 0x186u, 8u);
		io_write8(object + 0x206u, 8u);
		io_write8(object + 0x286u, 8u);
		io_write8(object + 0x306u, 8u);
		io_write8(object + 0x386u, 8u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* When the direction flag is set, clears the high bit from all eight animation frame direction bytes,
   resets the flash timer, and advances the object's state. */
void clear_direction_high_bit(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write8(object + 0x102u, io_read8(object + 0x102u) & 0x7Fu);
		io_write8(object + 0x182u, io_read8(object + 0x182u) & 0x7Fu);
		io_write8(object + 0x202u, io_read8(object + 0x202u) & 0x7Fu);
		io_write8(object + 0x282u, io_read8(object + 0x282u) & 0x7Fu);
		io_write8(object + 0x302u, io_read8(object + 0x302u) & 0x7Fu);
		io_write8(object + 0x382u, io_read8(object + 0x382u) & 0x7Fu);
		io_write8(object + 0x72u, 0x30u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	r49 = a1;
}

/* Decrements the object's bullet timer and, when it reaches one, sets the animation bit, adjusts the
   animation frame, and moves the object to its next state. */
void decrement_bullet_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x80u);
		io_write8(object + 0x182u, io_read8(object + 0x182u) | 0x80u);
		io_write8(object + 0x202u, io_read8(object + 0x202u) | 0x80u);
		io_write8(object + 0x282u, io_read8(object + 0x282u) | 0x80u);
		io_write8(object + 0x302u, io_read8(object + 0x302u) | 0x80u);
		io_write8(object + 0x382u, io_read8(object + 0x382u) | 0x80u);
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + 0x60u);
		io_write8(object + 3u, io_read8(object + 3u) & 0xEFu);
		io_write8(object + 3u, io_read8(object + 3u) | 0x20u);
		io_write16(object + 0x7Cu, 0xFF00u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Handles a rider being hit by a projectile, loading a new map block and resetting the object's state. */
void rider_hit_by_projectile(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_map_row_count, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_map_flags, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, source_pointer = 0, y_position = 0;

	*p_x_position |= r65 & 0xFF00u;
	*p_y_position = (*p_y_position & ~0xFFFFu) | (r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_x_position, (uint16_t)*p_y_position, *p_tile_number, object, p_collision_tile, p_y_distance, p_map_flags, &ignored);
	*p_map_flags = (*p_map_flags & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_map_flags;
	y_position = (uint16_t)r67;
	check_sprite_collision(*p_tile_number, object, 0u, p_collision_tile, p_y_distance, p_map_flags, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	io_write16(object + 0x7Cu, 0u);
	unk_104318 = 0u;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	source_pointer = data_029df2_ADDRESS;
	*p_map_flags = 0x68u;
	d7 = 0x20u;
	load_map_block_with_source(source_pointer, p_x_position, p_y_position, p_map_row_count, p_tile_number, p_y_distance, p_map_flags, &d7, p_target_slot);
	generate_random_object_speed(d7, object);
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
}

/* Counts down the boss's facing timer and calls boss_face_player when it expires, or faces the player's
   position otherwise. */
void boss_handle_facing_timer(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x74u) == 0u)
		boss_face_player(boss, &angle, &facing_offset);
	else
	{
		t1 = io_read8(boss + 0x74u);
		io_write8(boss + 0x74u, t1 - 1u);
		if (t1 == 1u)
			boss_face_player(boss, &angle, &facing_offset);
		else if (io_read8(boss + 0x41u) != 2u)
		{
			a4 = boss;
			lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
			if (mem_read8(lookup_result + 2u) == 0u)
				cycle_facing_animation(boss);
			else
				face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
		}
		else
		{
			carry = check_screen_proximity_four(boss);
			if (carry)
			{
				io_write8(boss + 0x2Au, 1u);
				io_write8(boss + 0x73u, 0u);
			}
			else
			{
				a4 = boss;
				lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
				if (mem_read8(lookup_result + 2u) == 0u)
					cycle_facing_animation(boss);
				else
					face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			}
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the facing angle from the object's screen position toward a target, writes the facing byte on
   all sub-entities, and sets the facing flag on each. */
void face_toward_target_position(uint32_t object, uint32_t screen_position, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint8_t d7 = 0;
	uint32_t combined_angle = 0, ignored = 0, x_component = 0;

	compute_sprite_facing_from_offset(object, screen_position, target_position, &combined_angle, &x_component, &ignored);
	d7 = io_read8(object + 0x28u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	io_write8(object + 0x1A6u, d7);
	io_write8(object + 0x226u, d7);
	io_write8(object + 0x2A6u, d7);
	io_write8(object + 0x326u, d7);
	io_write8(object + 0x3A6u, d7);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) | 1u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) | 1u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) | 1u);
	io_write8(object + 0x296u, io_read8(object + 0x296u) | 1u);
	io_write8(object + 0x316u, io_read8(object + 0x316u) | 1u);
	io_write8(object + 0x396u, io_read8(object + 0x396u) | 1u);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
}

/* Looks up the boss's sprite table and decides how to face the player, advancing the aim state, setting
   the facing animation, or starting a charge, then writes back the angle and offset. */
void boss_face_player(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (mem_read8(lookup_result + 2u) == 0u || (mem_read8(lookup_result + 0x60u) & 0x40u) == 0u)
	{
		io_write8(boss + 0x75u, io_read8(boss + 0x75u) - 1u);
		cycle_facing_animation(boss);
	}
	else if ((io_read8(boss + 3u) & 0x20u) == 0u)
	{
		if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
		else if ((mem_read8(lookup_result + 0x23u) & 1u) != 0u)
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			io_write8(boss + 0x2Au, 3u);
			io_write8(boss + 0x73u, 1u);
			io_write8(boss + 0x39u, 0u);
			face_toward_sprite_table(boss, &angle, &facing_offset);
		}
		else
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
	}
	else if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
	{
		if ((mem_read8(lookup_result + 0x23u) & 1u) != 0u)
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			io_write8(boss + 0x2Au, 3u);
			io_write8(boss + 0x73u, 1u);
			io_write8(boss + 0x39u, 0u);
			face_toward_sprite_table(boss, &angle, &facing_offset);
		}
		else
		{
			face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
			io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
			io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
		}
	}
	else
	{
		face_toward_target_position(boss, a4, lookup_result, &angle, &facing_offset);
		io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
		io_write8(boss + 0x39u, io_read8(boss + 0x39u) | 0x10u);
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Clears two landing-related flags on the object, resetting the animation state and advancing the timer
   when either flag was set. */
void clear_bullet_landing_flags(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
		io_write8(object + 0x396u, io_read8(object + 0x396u) & ~4u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Counts down the facing timer and advances the animation frame counter while the facing flag is set. */
void advance_facing_timer(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(object + 0x75u) != 0u)
		io_write8(object + 0x75u, io_read8(object + 0x75u) - 1u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Cycles the animation frame counter from one to five, and sets the sprite number and animation state
   from the facing direction table. */
void cycle_facing_animation(uint32_t object)
{
	io_write8(object + 0x12u, io_read8(object + 0x12u) + 1u);
	if (io_read8(object + 0x12u) >= 5u)
		io_write8(object + 0x12u, 1u);
	if (io_read8(object + 0x75u) == 0u)
	{
		io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		return;
	}
	io_write8(object + 0x73u, 1u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

/* Updates the boss's map direction, then dispatches on the state byte to check screen position, update
   facing and action, or reset the boss to idle. */
void handle_boss_screen_state(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0;

	*p_screen_x |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction((uint16_t)*p_screen_x, y_position, *p_screen_y, boss, p_speed_flag, p_angle, &d6, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		boss_check_screen_position(d7, boss, p_screen_x, p_screen_y, p_speed_flag, p_angle, &d6);
		break;
	case 4:
	case 20:
		update_boss_facing_and_action(boss, p_angle, &d6);
		break;
	case 8:
	case 24:
		handle_facing_interrupt(boss);
		break;
	case 12:
		tick_facing_frame(boss);
		break;
	case 16:
		set_facing_frame_and_sprite(boss);
		break;
	case 28:
		check_player_duck_release(boss);
		break;
	case 32:
		reset_player_to_idle(boss);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Reads the boss's screen position and resets it to idle when it goes off screen, otherwise sets its
   state and either decides the boss's next action or advances its state. */
void boss_check_screen_position(uint32_t speed_z, uint32_t boss, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t sprite = 0;
	uint16_t t1 = 0;

	screen_x = (screen_x & ~0xFFFFu) | io_read16(boss + 0x50u);
	t1 = screen_x;
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
	{
		r65 = screen_x;
		reset_player_to_idle(boss);
	}
	else
	{
		screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x20u);
		if ((uint16_t)screen_x >= 0x100u)
		{
			r65 = screen_x;
			reset_player_to_idle(boss);
		}
		else
		{
			io_write32(boss + 0x48u, 0x1531Cu);
			io_write8(boss + 0x13u, 4u);
			io_write8(boss + 0x16u, 0u);
			compute_entity_sprite_speeds(boss, &screen_x, p_screen_y, p_speed_flag, &angle, &facing_offset, &speed_z, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				boss_decide_action(boss, &angle, &facing_offset);
			else
			{
				io_write8(boss + 0x73u, io_read8(boss + 0x73u) + 1u);
				io_write8(boss + 0x39u, 0u);
			}
		}
	}
	*p_screen_x = screen_x;
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the boss's facing and action: if in special state and near a screen position, resets to idle;
   otherwise ticks a timer and either faces toward the sprite table or decides the next action. */
void update_boss_facing_and_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x41u) != 2u)
	{
		if (io_read8(boss + 0x74u) == 0u)
			face_toward_sprite_table(boss, &angle, &facing_offset);
		else
		{
			t1 = io_read8(boss + 0x74u);
			io_write8(boss + 0x74u, t1 - 1u);
			if (t1 == 1u)
				face_toward_sprite_table(boss, &angle, &facing_offset);
			else
				boss_decide_action(boss, &angle, &facing_offset);
		}
	}
	else
	{
		carry = check_screen_proximity_four(boss);
		if (carry)
			reset_player_to_idle(boss);
		else if (io_read8(boss + 0x74u) == 0u)
			face_toward_sprite_table(boss, &angle, &facing_offset);
		else
		{
			t1 = io_read8(boss + 0x74u);
			io_write8(boss + 0x74u, t1 - 1u);
			if (t1 == 1u)
				face_toward_sprite_table(boss, &angle, &facing_offset);
			else
				boss_decide_action(boss, &angle, &facing_offset);
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the angle to the player and decides whether the boss charges, jumps away, or faces the
   player, setting the boss's action byte and timers accordingly. */
void boss_decide_action(uint32_t boss, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t zero = 0;
	uint8_t d1 = 0, direction = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = boss;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(boss, a4, a6, &d5, &d6, &d7);
	d7 = (d7 & ~0xFFu) | io_read8(boss + 0x28u);
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0x30u);
	if ((uint8_t)d7 < 0x20u)
	{
		direction = 0x40u;
		set_all_facing_directions(direction, boss);
	}
	else
	{
		d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x80u);
		if ((uint8_t)d7 >= 0x20u)
		{
			if (io_read8(boss + 0x41u) != 2u)
			{
				io_write32(boss + 0x48u, 0x15300u);
				d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
				io_write8(boss + 0x75u, d1);
				io_write8(boss + 0x2Au, 2u);
				io_write8(boss + 0x73u, 1u);
				io_write8(boss + 0x39u, 0u);
				io_write8(boss + 0x13u, 3u);
				io_write8(boss + 0x16u, 0u);
				r67 = d1;
				boss_face_player(boss, &d5, &d6);
			}
			else
			{
				d7 = generate_random_seed(d7);
				if ((d7 & 0x20u) == 0u)
				{
					if ((io_read8(boss + 3u) & 0x20u) != 0u)
					{
						io_write8(boss + 0x2Bu, 0u);
						io_write8(boss + 0x2Au, 9u);
						clear_player_state_and_velocities(boss);
					}
					else
					{
						io_write8(boss + 0x2Au, 5u);
						clear_player_state_and_velocities(boss);
					}
				}
				else
				{
					io_write32(boss + 0x48u, 0x15300u);
					d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
					io_write8(boss + 0x75u, d1);
					io_write8(boss + 0x2Au, 2u);
					io_write8(boss + 0x73u, 1u);
					io_write8(boss + 0x39u, 0u);
					io_write8(boss + 0x13u, 3u);
					io_write8(boss + 0x16u, 0u);
					r67 = d1;
					boss_face_player(boss, &d5, &d6);
				}
			}
		}
		else
		{
			direction = 0xC0u;
			set_all_facing_directions(direction, boss);
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the facing direction on all eight facing slots of the object and enables the facing flag on each
   one. */
void set_all_facing_directions(uint8_t direction, uint32_t object)
{
	io_write8(object + 0x28u, direction);
	io_write8(object + 0x26u, direction);
	io_write8(object + 0xA6u, direction);
	io_write8(object + 0x126u, direction);
	io_write8(object + 0x1A6u, direction);
	io_write8(object + 0x226u, direction);
	io_write8(object + 0x2A6u, direction);
	io_write8(object + 0x326u, direction);
	io_write8(object + 0x3A6u, direction);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) | 1u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) | 1u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) | 1u);
	io_write8(object + 0x216u, io_read8(object + 0x216u) | 1u);
	io_write8(object + 0x296u, io_read8(object + 0x296u) | 1u);
	io_write8(object + 0x316u, io_read8(object + 0x316u) | 1u);
	io_write8(object + 0x396u, io_read8(object + 0x396u) | 1u);
}

/* Looks up the object's sprite table, computes the facing angle toward it, sets all facing directions to
   left or right based on the facing byte, and increments the state counter. */
void face_toward_sprite_table(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0;
	uint8_t direction = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, ignored = 0, x_component = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(object, a4, a6, &combined_angle, &x_component, &ignored);
	direction = 0x40u;
	if (io_read8(object + 0x28u) >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
}

/* Unused: Sets all facing directions based on the facing byte, tries to find a nearby sprite slot, and
   either sets facing, resets to idle, or clears the state counter. */
void unreached_02a530(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t direction = 0;

	direction = 0x40u;
	if (mem_read8(object + 0x28u) >= 0x80u)
		direction = 0xC0u;
	set_all_facing_directions(direction, object);
	carry = find_nearby_sprite_slot(object);
	if (carry == 0u)
	{
		set_object_facing(object);
		return;
	}
	if (mem_read8(object + 0x40u) == 0u)
	{
		reset_player_to_idle(object);
		return;
	}
	mem_write8(object + 0x73u, 0u);
}

/* Checks the facing interrupt flags; the first flag jumps the animation state to eight, the second
   clears the facing flag and advances the animation. */
void handle_facing_interrupt(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x73u, 8u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Advances the animation frame counter when the facing flag is set. */
void tick_facing_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Advances the animation frame counter and sets the sprite number from the facing direction table. */
void set_facing_frame_and_sprite(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

/* Updates the boss each frame, checking scroll position to spawn groups, dispatching state handlers, and
   advancing animation and screen position. */
void update_boss_state(uint32_t *p_scroll_position, uint32_t *p_boss_flags, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_data, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t scroll_position = *p_scroll_position;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, action_table = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint8_t t1 = 0, t4 = 0, t5 = 0;
	uint16_t t2 = 0, t3 = 0;

	if (unk_104300 == 5u || (unk_104302 & 0x80u) == 0u)
	{
		scroll_position = (scroll_position & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = scroll_position;
		if ((uint16_t)scroll_position >= 0x120u)
		{
			*p_scroll_position = scroll_position;
			spawn_or_clear_boss_group(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		if ((unk_104302 & 0x80u) == 0u && (io_read8(boss + 0x22u) & 0x80u) == 0u && io_read8(boss + 0x31u) != 5u && io_read8(boss + 0xFAu) == 0u)
		{
			scroll_position = io_read32(boss + 0x50u) - 0x630000u;
			r65 = scroll_position;
			if (scroll_position >= 0x1350000u)
			{
				*p_scroll_position = scroll_position;
				spawn_or_clear_boss_group(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
				*p_boss = boss;
				*p_carry = carry;
				return;
			}
		}
	}
	if (unk_10611E != 0u)
	{
		*p_scroll_position = scroll_position;
		boss_spawn_attack_group(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0x2Eu) != 0u && mem_read8(io_read32(boss + 0xC4u) + 0x31u) >= 4u)
	{
		io_write16(boss + 0xC6u, 0u);
		io_write16(boss + 0xC4u, 0u);
		io_write8(boss + 0x2Cu, 0u);
		io_write8(boss + 0x2Eu, 0u);
		io_write8(boss + 0x75u, 0u);
		io_write8(boss + 0x13u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xECFFu);
		if (unk_104162 == 0u && io_read8(boss + 0x6Cu) != 0u && (io_read8(boss + 0x60u) & 0x80u) != 0u)
		{
			io_write8(boss + 0x60u, 0xC0u);
			io_write8(boss + 0x35u, 0u);
			clear_object_velocities(boss);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			if (io_read8(boss + 0x17u) != 0xFFu)
				io_write8(boss + 0x17u, 0u);
			t1 = io_read8(boss + 0xAu);
			carry = t1 < 0xFFu;
			if (t1 == 0xFFu)
			{
				*p_scroll_position = scroll_position;
				*p_boss = boss;
				*p_carry = carry;
				return;
			}
			carry = 0u;
			io_write8(boss + 0xAu, 0u);
			*p_scroll_position = scroll_position;
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		scroll_position = (scroll_position & ~0xFFFFu) | io_read16(boss + 0x22u);
		r65 = scroll_position;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | (uint16_t)scroll_position;
		t2 = *p_boss_flags & 0xE804u;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | t2;
		r67 = *p_boss_flags;
		if (t2 == 0u)
		{
			if ((scroll_position & 1u) == 0u)
			{
				t3 = scroll_position & 0x402u;
				scroll_position = (scroll_position & ~0xFFFFu) | t3;
				r65 = scroll_position;
				if (t3 != 0u)
					boss_group_spawner(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
			}
			else
			{
				spawn_boss_group_with_direction(boss, p_sprite_attributes, p_sprite_flags, p_sound_data);
				scroll_position = 0x7D007Au;
				r65 = 0x7D007Au;
				boss_group_spawn_with_direction(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, p_source_data, p_source_data_2, p_sound_data, &carry);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
				io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 8u);
				io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
			}
			io_write8(boss + 0x12u, 0u);
		}
	}
	if (io_read8(boss + 0xFu) == 0u && (io_read8(boss + 0x60u) & 1u) == 0u)
	{
		update_boss_scroll_layer(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
		t4 = io_read8(boss + 0x31u);
		carry = t4 < 4u;
		if (t4 == 4u)
		{
			*p_scroll_position = scroll_position;
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		boss_spawn_on_clear(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		check_boss_spawn_ready(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
		if (io_read8(boss + 0x31u) == 5u)
		{
			*p_scroll_position = scroll_position;
			update_boss_group_variant_with_linked(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		update_sprite_animation(boss);
		run_horse_rider_state_step(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
		check_player_fire_input(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
		run_horse_rider_spawn_step(scroll_position, *p_source_data_2, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_sound_data);
		boss_dispatch_state_handler(boss, &d0, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
		boss_spawn_wave_group(d0, *p_boss_flags, boss, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
		*p_scroll_position = scroll_position;
		update_object_screen_x_clamped(boss, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	io_write8(boss + 0x60u, io_read8(boss + 0x60u) & ~1u);
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
	scroll_position = scroll_position & ~0xF0u;
	t5 = scroll_position;
	scroll_position = (scroll_position & ~0xFFu) | (uint8_t)(t5 - 0xBu);
	if (t5 >= 0xBu)
	{
		decrement_boss_timer_and_tick(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_source_data, p_source_data_2, p_sound_data);
		update_boss_scroll_layer(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
		t4 = io_read8(boss + 0x31u);
		carry = t4 < 4u;
		if (t4 != 4u)
		{
			boss_spawn_on_clear(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			check_boss_spawn_ready(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_count_3, p_source_data_2, p_sound_data);
			if (io_read8(boss + 0x31u) == 5u)
				update_boss_group_variant_with_linked(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
			else
			{
				update_sprite_animation(boss);
				run_horse_rider_state_step(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
				check_player_fire_input(&scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_source_data_2, p_sound_data);
				run_horse_rider_spawn_step(scroll_position, *p_source_data_2, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, &boss, p_sound_data);
				boss_dispatch_state_handler(boss, &d0, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_count_3, p_source_data_2, p_sound_data);
				boss_spawn_wave_group(d0, *p_boss_flags, boss, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_source_data, p_source_data_2, p_sound_data);
				update_object_screen_x_clamped(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, p_source_data_2, &carry);
			}
		}
		*p_scroll_position = scroll_position;
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
	scroll_position = scroll_position & ~0xF0u;
	if ((uint8_t)scroll_position == 0xAu)
	{
		carry = 0u;
		io_write8(boss + 0x6Fu, 0u);
		*p_scroll_position = scroll_position;
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0x2Cu) == 4u)
	{
		io_write8(boss + 6u, io_read8(boss + 0xE4u));
		io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
		io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
		io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
		io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
		io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
	}
	io_write8(boss + 0x2Cu, 0u);
	mem_write16(io_read32(boss + 0xE6u) + 0x12u, io_read16(boss + 0x22u));
	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		action_table = code_table_05077c_ADDRESS;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
		r67 = (r67 & ~0xFFu) | (uint8_t)scroll_position;
		*p_scroll_position = scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	carry = advance_sprite_scroll(boss);
	scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x2Eu);
	if ((scroll_position & 0x7Fu) != 0u)
	{
		a1 = io_read32(boss + 0xC4u);
		mem_write8(a1 + 0x31u, 3u);
		scroll_position = (scroll_position & ~0xFFu) | 0x40u;
		*p_boss_flags = (*p_boss_flags & ~0xFFFFu) | io_read16(boss + 0x50u);
		d2 = (uint16_t)(io_read16(boss + 0x54u) + 0x10u);
		r70 = d2;
		mem_write16(a1 + 0x50u, *p_boss_flags);
		mem_write16(a1 + 0x54u, d2);
		mem_write8(a1 + 0x26u, scroll_position);
		mem_write16(a1 + 0x7Eu, 0xFFC0u);
		mem_write16(a1 + 0x7Au, 0u);
		mem_write16(a1 + 0x78u, 0u);
		mem_write16(a1 + 0x7Cu, 0u);
		io_write8(boss + 0x2Eu, 0u);
	}
	if (io_read8(boss + 0xFu) == 0u)
	{
		io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
		action_table = code_table_05073c_ADDRESS;
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		scroll_position = (scroll_position & ~0xFFu) | io_read8(boss + 0x6Fu);
		r67 = (r67 & ~0xFFu) | (uint8_t)scroll_position;
		*p_scroll_position = scroll_position;
		run_object_action_dispatch(action_table, p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	if (io_read8(boss + 0xFu) == 1u)
	{
		sound_byte = 7u;
		queue_or_play_sound(sound_byte, *p_sound_data);
		io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
		spawn_boss_entry_group(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, &ignored_3, &ignored_4, p_sound_data);
		*p_scroll_position = scroll_position;
		update_boss_group_linked_objects(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
		*p_boss = boss;
		*p_carry = carry;
		return;
	}
	io_write16(boss + 0x78u, 0x600u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	sprite_index = 0xAu;
	boss_spawn_first_group(boss, &sprite_index, p_boss_flags, &ignored, p_sprite_attributes, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	scroll_position = 9u;
	boss_spawn_followup_group(boss, &scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_sprite_flags, p_count_3, &ignored_3, p_source_data_2, p_sound_data, &carry);
	carry = reset_object_combat_state(boss);
	io_write8(boss + 0x35u, 0x38u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 2u);
	io_write8(boss + 0x6Cu, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0xFu, 0u);
	io_write8(boss + 0xBu, 0u);
	io_write8(boss + 6u, 0x40u);
	*p_scroll_position = scroll_position;
	update_boss_group_variant_with_linked(p_scroll_position, p_boss_flags, p_count, p_sprite_attributes, p_extra_data, p_sprite_flags, p_count_3, &boss, p_source_data, p_source_data_2, p_sound_data, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Spawns the boss group when its state is below 4, or clears the group state when the state is 4 or
   above and the sub-timer has expired. */
void spawn_or_clear_boss_group(uint32_t boss, uint32_t *p_count_2, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(boss + 0x31u) < 4u)
	{
		sound_byte = 7u;
		*p_carry_result = queue_or_play_sound(sound_byte, *p_carry_result);
		count = 0x153u;
		r65 = 0x153u;
		spawn_boss_group_plain(boss, &count, p_sprite_index, &ignored, p_count_3, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_result);
		boss_group_spawn_facing_right(boss, &ignored_5, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, p_carry_result, &carry);
		io_write8(boss + 0x31u, 4u);
		io_write8(boss + 0x35u, 0x12u);
		io_write8(boss + 0x34u, 0x3Cu);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		check_group_slot_state(boss, p_count_2, &carry);
	}
	else if (io_read8(boss + 0x31u) != 4u)
		clear_group_state(boss, p_count_2, p_source_data, p_carry_result, &carry);
	else
	{
		t1 = io_read8(boss + 0x35u);
		carry = t1 < 0x12u;
		if (t1 != 0x12u)
			clear_group_state(boss, p_count_2, p_source_data, p_carry_result, &carry);
	}
	*p_carry = carry;
}

/* Applies the object's speed to its screen X, clamping at boundaries and setting flags, then updates the
   mounted sprite batch. */
void update_object_screen_x_clamped(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_linked_object, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;
	uint32_t current_position = 0, d1 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0;

	io_write8(object + 0x36u, io_read8(object + 0x36u) & 0x3Fu);
	io_write32(object + 0x5Cu, io_read32(object + 0x50u));
	io_write32(object + 0xD0u, io_read32(object + 0x54u));
	add_linked_object_offset(object, &ignored, p_linked_object);
	get_object_speed_offset(object, &ignored, &d1, &current_position);
	if (((io_read8(object + 0x23u) & 0x40u) != 0u && ((int16_t)io_read16(object + 0x78u) < 0 || io_read16(object + 0x78u) == 0u)) || io_read8(object + 0x31u) < 2u || io_read8(object + 0x2Cu) == 4u)
	{
		io_write32(object + 0x50u, d1);
		io_write32(object + 0xB8u, io_read32(object + 0x50u));
		io_write32(object + 0xBCu, io_read32(object + 0x54u));
		update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
		*p_screen_x = d1;
		*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
		*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
		*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
		*p_carry = carry;
		return;
	}
	d0 = io_read16(object + 0x22u);
	if ((int32_t)d1 <= 0x1700000)
	{
		if ((unk_104302 & 0x80u) != 0u)
		{
			t1 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8);
			io_write16(object + 0x56u, t1);
			io_write16(object + 0x54u, t1 >> 16);
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((unk_105852 == 0u || (int16_t)io_read16(object + 0x78u) < 0) && (int32_t)d1 < 0x900000)
		{
			if ((d0 & 0x402u) == 0u)
			{
				update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
				if (carry == 0u)
				{
					d1 = current_position;
					io_write32(object + 0x50u, d1);
					io_write32(object + 0xB8u, io_read32(object + 0x50u));
					io_write32(object + 0xBCu, io_read32(object + 0x54u));
					update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
					*p_screen_x = d1;
					*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
					*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
					*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
					*p_carry = carry;
					return;
				}
			}
			else
				update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if ((int16_t)io_read16(object + 0x78u) >= 0)
			{
				io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
				io_write32(object + 0x50u, d1);
				io_write32(object + 0xB8u, io_read32(object + 0x50u));
				io_write32(object + 0xBCu, io_read32(object + 0x54u));
				update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
				*p_screen_x = d1;
				*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
				*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			if (current_position < 0x900000u)
			{
				d1 = current_position;
				io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
				io_write32(object + 0x50u, d1);
				io_write32(object + 0xB8u, io_read32(object + 0x50u));
				io_write32(object + 0xBCu, io_read32(object + 0x54u));
				update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
				*p_screen_x = d1;
				*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
				*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			d1 = 0x900000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x80u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((d0 & 0x402u) == 0u)
		{
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if (carry == 0u)
				d1 = current_position;
		}
		else
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
	}
	else
	{
		if ((d0 & 0x402u) != 0u)
		{
			update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
			if ((int16_t)io_read16(object + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x40u);
			io_write32(object + 0x50u, d1);
			io_write32(object + 0xB8u, io_read32(object + 0x50u));
			io_write32(object + 0xBCu, io_read32(object + 0x54u));
			update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
			*p_screen_x = d1;
			*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
			*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		update_object_screen_x(object, p_speed_offset, p_new_screen_x, &carry);
		if (carry)
		{
			if ((int16_t)io_read16(object + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(object + 0x36u, io_read8(object + 0x36u) | 0x40u);
		}
		else
			d1 = current_position;
	}
	io_write32(object + 0x50u, d1);
	io_write32(object + 0xB8u, io_read32(object + 0x50u));
	io_write32(object + 0xBCu, io_read32(object + 0x54u));
	update_mounted_sprite_batch(object, p_sprite_flags, &d1, &sprite_data, p_new_screen_x, &d6, &d7, &carry);
	*p_screen_x = d1;
	*p_sprite_data = (*p_sprite_data & 0xFFFFFF00u) | (sprite_data & 0xFFu);
	*p_sprite_y_low = (*p_sprite_y_low & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_sprite_y_high = (*p_sprite_y_high & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

/* Applies the object's speed to its screen X position, wrapping around when it goes past the screen
   edge. */
void update_object_screen_x(uint32_t object, uint32_t *p_x_offset, uint32_t *p_new_screen_x, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t new_screen_x = 0;

	*p_x_offset = (uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8;
	new_screen_x = io_read32(object + 0x54u) + *p_x_offset;
	if ((unk_106118 & 8u) == 0u || (int16_t)io_read16(object + 0x7Cu) < 0 || io_read16(object + 0x7Cu) == 0u || (io_read8(object + 0x22u) & 8u) != 0u)
	{
		carry = 0u;
		io_write32(object + 0x54u, new_screen_x);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else if ((io_read8(object + 0x23u) & 2u) != 0u)
	{
		if (new_screen_x >= 0xD90000u)
		{
			io_write16(object + 0x7Cu, 0u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
		else
		{
			carry = 0u;
			io_write32(object + 0x54u, new_screen_x);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if (new_screen_x >= 0xC90000u)
	{
		io_write16(object + 0x7Cu, 0u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		carry = 0u;
		io_write32(object + 0x54u, new_screen_x);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_new_screen_x = new_screen_x;
	*p_carry = carry;
}

/* Reads the object's speed offset and adds it to the object's current position to produce the new
   position. */
void get_object_speed_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_new_position, uint32_t *p_current_position)
{
	uint8_t d1 = 0, d2 = 0;
	uint32_t new_position = 0, speed_offset = 0;

	speed_offset = 0u;
	d1 = io_read8(object + 0x37u);
	d2 = 0x10u;
	if ((int16_t)io_read16(object + 0x78u) < 0)
		d2 = 0x20u;
	if ((d1 & d2) == 0u)
		speed_offset = (uint32_t)(int16_t)io_read16(object + 0x78u) << 8;
	new_position = io_read32(object + 0x50u);
	*p_current_position = new_position;
	new_position += speed_offset;
	*p_speed_offset = speed_offset;
	*p_new_position = new_position;
}

/* Adds the linked object's speed offset to the object's position when the link flag is set. */
void add_linked_object_offset(uint32_t object, uint32_t *p_speed_offset, uint32_t *p_linked_object)
{
	uint32_t t1 = 0;

	if ((io_read8(object + 0x23u) & 0x40u) == 0u)
		return;
	*p_linked_object = io_read32(object + 0xDCu);
	*p_speed_offset = (uint32_t)(int16_t)mem_read16(*p_linked_object + 0x78u) << 8;
	t1 = io_read32(object + 0x50u) + *p_speed_offset;
	io_write16(object + 0x52u, t1);
	io_write16(object + 0x50u, t1 >> 16);
}

/* Applies a sprite offset from a table to the linked object's position, optionally flipping the offset
   direction. */
uint32_t apply_mounted_sprite_offset(uint32_t screen_x, uint32_t object, uint32_t linked_object)
{
	uint16_t d0 = 0, d4 = 0;
	uint32_t a2 = 0;

	if (io_read8(linked_object + 0x74u) == 0u)
		return screen_x;
	screen_x = (screen_x & ~0xFFFFu) | io_read16(object + 0xECu);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 5u);
	if ((uint16_t)screen_x < 6u)
		a2 = offset_pairs_0505ca_ADDRESS;
	else
	{
		screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xC5u);
		if ((uint16_t)screen_x < 0xBu)
			a2 = 0x505E2u;
		else
		{
			screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x54u);
			if ((uint16_t)screen_x >= 8u)
			{
				screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0xEu);
				if ((uint16_t)screen_x < 0xBu)
					a2 = 0x505E2u;
				else
				{
					screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x - 0x32u);
					if ((uint16_t)screen_x >= 2u)
						return screen_x;
					screen_x = 0u;
					a2 = 0x505E2u;
				}
			}
			else
				a2 = 0x505EEu;
		}
	}
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x << 2);
	a2 += (int16_t)screen_x;
	d0 = DATA16(a2);
	r65 = d0;
	a2 += 2u;
	r50 = a2 + 2u;
	d4 = DATA16(a2);
	r76 = d4;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		r65 = d0;
	}
	screen_x = (screen_x & ~0xFFFFu) | io_read16(linked_object + 0xCu);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + d0);
	io_write16(linked_object + 0xCu, screen_x);
	screen_x = (screen_x & ~0xFFFFu) | io_read16(linked_object + 8u);
	screen_x = (screen_x & ~0xFFFFu) | (uint16_t)(screen_x + d4);
	io_write16(linked_object + 8u, screen_x);
	return screen_x;
}

/* Sets the boss's scroll speed and facing direction from the flags, spawns its group, plays a sound,
   then finishes through the common finaliser. */
void boss_spawn_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint8_t direction_flags = (uint8_t)*p_direction_flags;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t d2 = 0, sound_byte = 0;
	uint16_t d0 = 0;
	uint32_t count = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = 0x500u;
	d2 = 0x10u;
	r70 = 0x10u;
	if ((direction_flags & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
		r70 = 0u;
	}
	io_write16(boss + 0x78u, d0);
	io_write8(boss + 0xBu, d2);
	io_write8(boss + 0x35u, 8u);
	count = 0x41u;
	r65 = 0x41u;
	spawn_boss_group_plain(boss, &count, &d1, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	boss_group_spawn_facing_right(boss, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x7Cu, 0x600u);
	io_write16(boss + 0x7Eu, 0xFF80u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x30u);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	*p_direction_flags = d1;
	*p_boss = boss;
	update_boss_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Sets the boss's scroll speed and facing direction, picks its action state from a flag, spawns the
   first group, plays a sound, then finishes through the common finaliser. */
void boss_spawn_first_group_with_action(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t d2 = 0, sound_byte = 0;
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	d0 = 0x100u;
	d2 = 0x10u;
	r70 = 0x10u;
	if ((*p_direction_flags & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
		r70 = 0u;
	}
	io_write16(boss + 0xB2u, d0);
	io_write8(boss + 0xBu, d2);
	if ((io_read8(boss + 0x36u) & 4u) == 0u)
	{
		io_write8(boss + 0x35u, 0u);
		sprite_index = 6u;
	}
	else
	{
		io_write8(boss + 0x35u, 5u);
		sprite_index = 7u;
	}
	boss_spawn_first_group(boss, &sprite_index, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	boss_group_spawn_facing_right(boss, p_sprite_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
	sound_byte = 7u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	*p_boss = boss;
	boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's group on horseback or on foot depending on a flag, then finishes through the common
   finaliser. */
void boss_spawn_mounted_or_foot_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(boss + 0x35u, 0x11u);
	clear_object_velocities(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
	{
		boss_spawn_group_with_horse(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	else
	{
		boss_group_spawner(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, p_sound_data, &carry);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB3FDu);
		io_write16(boss + 0x7Eu, 0x40u);
		carry = reset_object_combat_state(boss);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Spawns the boss's follow-up group, either through the action-spawn path or by spawning a plain group
   and a follow-up group with a sound, then finishes through the common finaliser. */
void boss_spawn_secondary_group(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		*p_direction_flags = r67 & 0xFFu;
		boss_spawn_group_with_action(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	else
	{
		io_write16(boss + 0x32u, 0x168u);
		io_write8(boss + 3u, io_read8(boss + 3u) | 8u);
		io_write8(boss + 6u, 2u);
		io_write8(boss + 0x35u, 7u);
		carry = advance_sprite_scroll(boss);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x1Cu);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x1Cu);
		count = 0x13u;
		r65 = 0x13u;
		spawn_boss_group_plain(boss, &count, p_direction_flags, &ignored, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		*p_sprite_word = 0x23u;
		boss_spawn_followup_group(boss, p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, p_sound_data, &carry);
		sound_byte = 7u;
		*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
		boss_clear_velocities_finish(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, &boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Clears the boss's scroll position and velocity fields, then finishes through the common finaliser. */
void boss_clear_velocities_finish(uint32_t *p_sprite_word, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_unused_data, uint32_t *p_sprite_attributes, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_unused_address, uint32_t *p_unused_pointer, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;

	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x30u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	*p_boss = boss;
	update_boss_group_linked_objects(p_sprite_word, p_direction_flags, p_sprite_index, p_sprite_flags, p_unused_data, p_sprite_attributes, p_sound_number, p_boss, p_unused_address, p_unused_pointer, p_sound_data, &carry);
	*p_carry = carry;
}

/* Checks the boss state and sprite flags, and spawns a boss group or triggers the attack transition when
   the conditions are met. */
void boss_check_attack_transition(uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_word = *p_sprite_word;
	uint32_t boss = *p_boss;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (unk_104300 == 7u)
	{
		if (io_read8(boss + 0x31u) == 3u && io_read8(boss + 0x24u) == 0u && io_read8(boss + 0x2Cu) != 4u)
		{
			sprite_word = (sprite_word & ~0xFFFFu) | io_read16(boss + 0x22u);
			t1 = sprite_word & 0x8606u;
			sprite_word = (sprite_word & ~0xFFFFu) | t1;
			r65 = sprite_word;
			if (t1 == 0u)
			{
				io_write32(boss + 0xDCu, *p_source_data_2);
				io_write8(*p_source_data_2 + 0x60u, io_read8(*p_source_data_2 + 0x60u) & 0xCFu);
				io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xA67Au);
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				io_write8(boss + 3u, io_read8(boss + 3u) | 0x10u);
				io_write8(boss + 6u, 0x20u);
				io_write8(*p_source_data_2 + 0x31u, 2u);
				io_write8(boss + 0x35u, 0u);
				carry = advance_sprite_scroll(boss);
				io_write8(boss + 0xE4u, io_read8(boss + 6u));
				carry = apply_scroll_speed_offset(boss);
				spawn_boss_group_with_phase_data(boss, &sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &carry);
				io_write8(boss + 0x2Cu, 4u);
				io_write8(boss + 0x75u, 0xCu);
				io_write8(boss + 0xF5u, 0u);
				io_write8(boss + 0xF3u, io_read8(boss + 0xCCu));
				clear_object_velocities(boss);
			}
		}
	}
	else if (unk_104162 == 0u && io_read8(boss + 0x31u) == 3u)
	{
		sprite_word = (sprite_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		t2 = sprite_word & 0x402u;
		sprite_word = (sprite_word & ~0xFFFFu) | t2;
		r65 = sprite_word;
		if (t2 == 0u && (io_read8(boss + 0x60u) & 0x80u) != 0u)
		{
			mem_write16(io_read32(boss + 0xE6u) + 0x12u, io_read16(boss + 0x22u));
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write8(boss + 0x60u, 0u);
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
			io_write8(boss + 0xD4u, 1u);
			*p_sprite_word = d0;
			*p_boss = boss;
			boss_enter_attack_state(p_sprite_word, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
			return;
		}
	}
	*p_sprite_word = sprite_word;
}

/* Clears the boss explosion, spawns its attack group, copies boss data to a sub-object at offset 0x100,
   spawns that group, plays a sound, and continues the boss sequence. */
void boss_enter_attack_state(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t a1 = 0, boss_group = 0, count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0;

	clear_explosion_object(boss);
	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	io_write8(boss + 0x3Bu, 1u);
	io_write8(boss + 0x35u, 0xCu);
	io_write16(boss + 0x1ECu, io_read16(boss + 0xECu));
	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		count = 0x126u;
		r65 = 0x126u;
		spawn_boss_group_plain(boss, &count, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		boss_group_spawn_facing_right(boss, &d0, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
	}
	else
		boss_spawn_group_facing_right(boss, &d0, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	a1 = boss + 0x100u;
	io_write8(a1 + 0x3Bu, 3u);
	io_write16(a1 + 0x22u, io_read16(boss + 0x22u));
	io_write8(a1 + 0x35u, 0xEu);
	io_write16(a1 + 2u, io_read16(boss + 2u));
	io_write8(a1 + 6u, io_read8(boss + 6u));
	io_write16(a1 + 0x10u, io_read16(boss + 0x10u));
	io_write16(a1 + 0x14u, io_read16(boss + 0x14u));
	io_write8(a1 + 0x38u, io_read8(boss + 0x38u));
	io_write32(a1 + 0x4Cu, io_read32(boss + 0x4Cu));
	io_write32(a1 + 0xA4u, io_read32(boss + 0xA4u));
	io_write32(a1 + 0x1Cu, io_read32(boss + 0x1Cu));
	io_write8(a1 + 0x20u, io_read8(boss + 0x20u));
	apply_position_offset_table(d0, *p_animation_link, boss, a1);
	io_write16(a1 + 0xE0u, io_read16(boss + 0xE0u) - 0x10u);
	io_write16(a1 + 0x78u, 0x180u);
	io_write16(a1 + 0x7Au, 0u);
	io_write16(a1 + 0x7Cu, 0x300u);
	io_write16(a1 + 0x7Eu, 0xFFC0u);
	stack = boss;
	boss = a1;
	*p_sprite_index = 0x3Cu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
	boss_group = stack;
	sound_byte = 7u;
	*p_object_slot = queue_or_play_sound(sound_byte, *p_object_slot);
	*p_boss = boss_group;
	update_boss_group_linked_objects(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Sets the boss's facing flags, velocity, and timers, then spawns its entry group of sprites with a
   projectile using boss_spawn_group_with_projectile. */
void spawn_boss_entry_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t threshold = *p_threshold;
	uint16_t d0 = 0;
	uint32_t ignored = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(boss + 3u, io_read8(boss + 3u) | 8u);
	io_write8(boss + 0x83u, io_read8(boss + 0x83u) | 8u);
	io_write8(boss + 0x103u, io_read8(boss + 0x103u) | 8u);
	io_write8(boss + 0x183u, io_read8(boss + 0x183u) | 8u);
	io_write8(boss + 0x203u, io_read8(boss + 0x203u) | 8u);
	io_write8(boss + 0x283u, io_read8(boss + 0x283u) | 8u);
	io_write8(boss + 6u, 0x40u);
	io_write8(boss + 0x86u, 0x40u);
	io_write8(boss + 0x106u, 0x40u);
	io_write8(boss + 0x186u, 0x40u);
	io_write8(boss + 0x206u, 0x40u);
	io_write8(boss + 0x286u, 0x40u);
	d0 = 0x200u;
	y_position = (y_position & ~0xFFFFu) | 0xFFF0u;
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		y_position = (y_position & ~0xFFFFu) | (uint16_t)(0u - y_position);
	}
	io_write16(boss + 0x78u, d0);
	io_write16(boss + 0x7Au, y_position);
	io_write8(boss + 0x35u, 0x10u);
	*p_sprite_index = 0x5Fu;
	boss_spawn_group_with_projectile(boss, p_sprite_index, &y_position, p_sprite_flags, p_sprite_attributes, &threshold, p_screen_y, &ignored, p_source_data, p_source_data_2, p_object_slot);
	*p_y_position = y_position;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
}

/* Reads the scale index from the object and looks up the mount scale value, returning the table address. */
uint32_t get_mount_scale_from_object(uint32_t object)
{
	uint16_t scale_index = 0;
	uint32_t a6 = 0, ignored = 0;

	scale_index = io_read16(object + 0x32u);
	init_mount_scale(scale_index, object, &ignored, &a6);
	return a6;
}

/* Sets the object's mount scale to the default value of 64 and computes the corresponding scale factor
   and table address. */
void set_default_mount_scale(uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t scale_index = 0;

	scale_index = 0x40u;
	init_mount_scale(scale_index, object, p_scale_factor, p_table_address);
}

/* Looks up a scale value from the table, stores it on the object, and computes the inverse scale factor
   for rendering. */
void init_mount_scale(uint16_t scale_index, uint32_t object, uint32_t *p_scale_factor, uint32_t *p_table_address)
{
	uint16_t d1 = 0;
	uint32_t scale_factor = 0;

	*p_table_address = scale_table_ADDRESS;
	d1 = TABLE16(scale_table, (uint32_t)(int16_t)((uint32_t)scale_index << 1));
	io_write16(object + 0x94u, d1);
	io_write16(object + 0x90u, d1);
	scale_factor = 0x800u;
	scale_factor = d1 == 0u ? scale_factor : m68k_divs(scale_factor, d1);
	if (d1 == 0u)
		halt_forever();
	io_write16(object + 0xDAu, scale_factor);
	r65 = scale_factor;
	r67 = d1 & 0xFFu;
	*p_scale_factor = scale_factor;
}

/* Sets the boss to state 5, spawns its attack group with flip or offset depending on the sprite flags,
   and continues the boss sequence. */
void boss_spawn_attack_group(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_sound_number, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(boss + 0x31u, 5u);
	io_write8(boss + 0x35u, 0xDu);
	if ((io_read16(boss + 0x22u) & 0x402u) != 0u)
	{
		d0 = 0x12D00CBu;
		if (io_read16(boss + 0x7Cu) == 0u)
			d0 += 0x10001u;
		r65 = d0;
		spawn_boss_group_with_flip(boss, &d0, &ignored, p_sprite_attributes, p_object_slot);
		d0 = 0x1120101u;
		r65 = 0x1120101u;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_sound_number, &ignored_2, p_source_data_2, p_object_slot, &carry);
	}
	else
		spawn_boss_group_with_offset(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_sound_number, p_source_data_2, p_object_slot);
	*p_sprite_index = d0;
	*p_boss = boss;
	update_boss_group_variant_with_linked(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_sound_number, p_boss, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Reads a position from the source object, looks up an offset table chosen by the target's index, and
   adds the offset to the target's position fields. */
void apply_position_offset_table(uint32_t x_position, uint32_t y_position, uint32_t source_object, uint32_t target_object)
{
	uint16_t d2 = 0;
	uint32_t a2 = 0;

	x_position = (x_position & ~0xFFFFu) | io_read16(source_object + 0x50u);
	y_position = (y_position & ~0xFFFFu) | io_read16(source_object + 0x54u);
	a2 = data_050c40_ADDRESS;
	d2 = (uint16_t)(io_read16(target_object + 0xECu) - 0xCAu);
	if (d2 < 0xBu)
	{
		d2 = (uint16_t)((uint32_t)d2 << 2);
		a2 += (int16_t)d2;
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
		y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
		io_write16(target_object + 0x50u, x_position);
		io_write16(target_object + 0x54u, y_position);
		io_write32(target_object + 0x5Cu, x_position);
		io_write32(target_object + 0xD0u, y_position);
	}
	else
	{
		a2 = data_050c4c_ADDRESS;
		d2 -= 0x54u;
		if (d2 < 8u)
		{
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
		a2 = data_050c40_ADDRESS;
		d2 -= 0xEu;
		if (d2 < 0xBu)
		{
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
		d2 -= 0x32u;
		if (d2 < 2u)
		{
			d2 = 0u;
			d2 = (uint16_t)((uint32_t)d2 << 2);
			a2 += (int16_t)d2;
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + DATA16(a2));
			y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position + DATA16(a2 + 2u));
			io_write16(target_object + 0x50u, x_position);
			io_write16(target_object + 0x54u, y_position);
			io_write32(target_object + 0x5Cu, x_position);
			io_write32(target_object + 0xD0u, y_position);
			r70 = d2 & 0xFFu;
			return;
		}
	}
	r70 = d2 & 0xFFu;
}

/* Updates the horse rider's mount when it is facing forward, dispatching its substate, refreshing the
   mounted sprite batch, and applying speed offsets with direction flags. */
void update_horse_rider_mount(uint32_t *p_sprite_flags, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t mount_y_position = *p_mount_y_position;
	uint32_t horse_rider = *p_horse_rider;
	uint32_t carry = *p_carry;
	uint32_t current_position = 0, d0 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	carry = 0u;
	if ((int8_t)io_read8(horse_rider + 0xCDu) >= 0)
	{
		update_boss_scroll_layer(p_sprite_flags, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &horse_rider, &ignored, p_linked_object, p_table_address, &carry);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x8000u);
		dispatch_horse_rider_substate(*p_sprite_flags, horse_rider, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		boss_dispatch_state_handler(horse_rider, &d0, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_final_y, p_linked_object, p_table_address);
		dispatch_rider_state_from_script((uint16_t)*p_final_y, *p_linked_object, &d0, &mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, &horse_rider, p_table_address);
		boss_spawn_wave_group(d0, mount_y_position, horse_rider, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) & 0x3Fu);
		io_write32(horse_rider + 0x5Cu, io_read32(horse_rider + 0x50u));
		io_write32(horse_rider + 0xD0u, io_read32(horse_rider + 0x54u));
		add_linked_object_offset(horse_rider, &ignored_2, p_linked_object);
		get_object_speed_offset(horse_rider, &ignored_2, &mount_y_position, &current_position);
		if ((int32_t)mount_y_position <= 0x1700000)
		{
			if ((int32_t)mount_y_position < 0x900000)
			{
				if ((int16_t)io_read16(horse_rider + 0x78u) < 0)
					mount_y_position = current_position;
				io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) | 0x80u);
			}
		}
		else
		{
			if ((int16_t)io_read16(horse_rider + 0x78u) >= 0)
				mount_y_position = current_position;
			io_write8(horse_rider + 0x36u, io_read8(horse_rider + 0x36u) | 0x40u);
		}
		io_write32(horse_rider + 0x50u, mount_y_position);
		t1 = io_read32(horse_rider + 0x54u) + ((uint32_t)(int16_t)io_read16(horse_rider + 0x7Cu) << 8);
		io_write16(horse_rider + 0x56u, t1);
		io_write16(horse_rider + 0x54u, t1 >> 16);
		io_write32(horse_rider + 0xB8u, io_read32(horse_rider + 0x50u));
		io_write32(horse_rider + 0xBCu, io_read32(horse_rider + 0x54u));
		update_mounted_sprite_batch(horse_rider, p_sprite_flags, &mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, &carry);
	}
	*p_mount_y_position = mount_y_position;
	*p_horse_rider = horse_rider;
	*p_carry = carry;
}

/* Checks the boss entry screen trigger during the boss phase and spawns the entry group when the
   threshold is met, then processes the boss group's action and any active linked objects. */
void update_boss_group_with_screen_trigger(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t final_y = *p_final_y;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	if (unk_104300 == 4u && io_read8(boss_group + 0x35u) != 1u)
	{
		final_y = (final_y & ~0xFFFFu) | io_read16(boss_group + 0x54u);
		final_y = (final_y & ~0xFFFFu) | (uint16_t)(final_y - 0x21u);
		if ((int16_t)final_y <= 8 && io_read8(boss_group + 0x35u) != 0x10u)
		{
			sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss_group + 0xECu);
			sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(sprite_index - 0x2Bu);
			r65 = sprite_index;
			if ((uint16_t)sprite_index >= 3u)
				spawn_boss_entry_group(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
		}
	}
	process_boss_group_linked_objects(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, &final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			process_boss_group_linked_objects(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, &final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_final_y = final_y;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Processes the boss group's action and then iterates through up to five linked objects, running each
   one's update when it is active. */
void update_boss_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	update_boss_group_mount_and_render(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			update_boss_group_mount_and_render(boss_group, &sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Runs the boss group's state handler and dispatches its current action, then processes the linked
   object if it is active. */
void process_boss_group_linked_objects(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	update_boss_scroll_layer(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	dispatch_boss_group_action(p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_boss_group, p_source_data, p_linked_object, p_table_address);
	carry = 0u;
	if (io_read8(*p_boss_group + 2u) != 0u)
		update_boss_group_mount_and_render(*p_boss_group, p_sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	*p_carry = carry;
}

/* Updates the boss group's mount scale, position, and rendering, spawning or clearing the boss group
   when the position exceeds the threshold or refreshing the mounted sprites otherwise. */
void update_boss_group_mount_and_render(uint32_t boss_group, uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0;

	boss_spawn_wave_group(sprite_index, *p_mount_y_position, boss_group, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_source_data, p_linked_object, p_table_address);
	if (io_read8(boss_group + 0x35u) == 9u)
		set_default_mount_scale(boss_group, &ignored, p_table_address);
	else if (io_read8(boss_group + 0x35u) == 0xAu)
		*p_table_address = get_mount_scale_from_object(boss_group);
	update_mount_position(boss_group, &d0, p_mount_y_position, p_final_y);
	add_linked_object_offset(boss_group, &d0, p_linked_object);
	d0 = (d0 & ~0xFFFFu) | io_read16(boss_group + 0x54u);
	if ((uint16_t)d0 >= 0x120u)
	{
		r65 = d0;
		spawn_or_clear_boss_group(boss_group, &d0, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_y, p_final_y, p_source_data, p_linked_object, p_table_address, &carry);
	}
	else
		refresh_mounted_sprite_render(boss_group, &d0, p_mount_y_position, p_sprite_priority, p_base_x, p_base_y, p_final_y, &carry);
	*p_sprite_index = d0;
	*p_carry = carry;
}

/* Processes the boss group's state and then iterates through up to five linked objects, running each
   one's variant update when it is active. */
void update_boss_group_variant_with_linked(uint32_t *p_sprite_index, uint32_t *p_mount_y_position, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_linked_object, uint32_t *p_table_address, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t boss_group = *p_boss_group;
	uint32_t carry = *p_carry;

	tick_mounted_boss_render(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	sprite_index = (sprite_index & ~0xFFu) | io_read8(boss_group + 0x3Bu);
	carry = (uint8_t)sprite_index < 5u;
	if ((uint8_t)sprite_index < 5u)
	{
		sprite_index = (uint8_t)(sprite_index + 1u) * 0x80u;
		r65 = sprite_index;
		boss_group += (int16_t)sprite_index;
		carry = 0u;
		if (io_read8(boss_group + 2u) != 0u)
			tick_mounted_boss_render(&sprite_index, p_mount_y_position, p_sprite_priority, p_sprite_colour, p_base_x, p_base_y, p_final_y, &boss_group, p_source_data, p_linked_object, p_table_address, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_boss_group = boss_group;
	*p_carry = carry;
}

/* Ticks the mounted boss's render each frame, updating its mount position and refreshing its sprite, or
   decrementing its timer and ticking its action when the frame flag is set. */
void tick_mounted_boss_render(uint32_t *p_sprite_flags, uint32_t *p_y_position, uint32_t *p_sprite_word, uint32_t *p_unused_data, uint32_t *p_unused_data_2, uint32_t *p_source_data, uint32_t *p_y_offset, uint32_t *p_boss, uint32_t *p_unused_data_3, uint32_t *p_unused_data_4, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint16_t y_offset = (uint16_t)*p_y_offset;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, d7 = 0;
	uint8_t t1 = 0;

	dispatch_boss_rider_state(y_offset, *p_unused_data_4, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, &boss, p_source_data_2);
	boss_spawn_wave_group(*p_sprite_flags, *p_y_position, boss, p_sprite_word, p_unused_data, p_unused_data_2, p_source_data, p_unused_data_3, p_unused_data_4, p_source_data_2);
	update_mount_position(boss, &d0, p_y_position, &d7);
	if ((io_read8(boss + 0x60u) & 1u) == 0u)
		refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
	else
	{
		io_write8(boss + 0x60u, io_read8(boss + 0x60u) & ~1u);
		d0 |= io_read8(boss + 0x6Fu);
		d0 = d0 & ~0xF0u;
		t1 = d0;
		d0 = (d0 & ~0xFFu) | (uint8_t)(t1 - 0xBu);
		if (t1 < 0xBu)
			refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
		else
		{
			decrement_boss_timer_and_tick(boss, &d0, p_y_position, p_sprite_word, p_unused_data, p_unused_data_2, p_unused_data_3, p_unused_data_4, p_source_data_2);
			refresh_mounted_sprite_render(boss, p_sprite_flags, p_y_position, p_sprite_word, p_unused_data_2, p_source_data, &d7, &carry);
		}
	}
	*p_y_offset = d7;
	*p_boss = boss;
	*p_carry = carry;
}

/* Copies the object's render position fields and updates a batch of mounted sprites, writing back the
   low bytes of colour and the low words of position. */
void refresh_mounted_sprite_render(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t sprite_colour = *p_sprite_colour;
	uint32_t carry = *p_carry;
	uint32_t d5 = 0, d6 = 0, d7 = 0;

	io_write32(object + 0xB8u, io_read32(object + 0x50u));
	io_write32(object + 0xBCu, io_read32(object + 0x54u));
	update_mounted_sprite_batch(object, p_sprite_flags, p_sprite_priority, &sprite_colour, &d5, &d6, &d7, &carry);
	*p_sprite_colour = (*p_sprite_colour & 0xFFFFFF00u) | (sprite_colour & 0xFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a batch of mounted sprites by applying sprite offsets, setting priority and colour bits, and
   adjusting position fields for the mount's rendering. */
void update_mounted_sprite_batch(uint32_t object, uint32_t *p_sprite_flags, uint32_t *p_sprite_priority, uint32_t *p_sprite_colour, uint32_t *p_base_x, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t sprite_priority = *p_sprite_priority;
	uint8_t sprite_colour = (uint8_t)*p_sprite_colour;
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint32_t a1 = 0, d0 = 0, d5 = 0, d6 = 0, final_y = 0, ignored = 0, sprite_flags = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	update_projectile_batch_from_object(object, &ignored, &d5, &d6, &final_y);
	a1 = object;
	count = io_read8(object + 0x3Bu);
	do
	{
		if (io_read8(a1 + 0x1Au) == 0u && io_read8(a1 + 2u) != 0u)
		{
			if ((io_read8(a1 + 3u) & 8u) == 0u)
				io_write8(a1 + 6u, io_read8(object + 6u));
			io_write8(a1, io_read8(a1) & 0xCFu);
			sprite_priority = (sprite_priority & ~0xFFu) | io_read8(a1 + 0xEu);
			sprite_colour = (uint8_t)(io_read8(object + 0xBu) ^ sprite_priority);
			io_write8(a1, io_read8(a1) | sprite_colour);
			sprite_priority = apply_mounted_sprite_offset(sprite_priority, object, a1);
		}
		t1 = io_read8(a1 + 0x72u);
		sprite_priority = (sprite_priority & ~0xFFu) | t1;
		if (t1 == 0u)
			sprite_priority = (sprite_priority & ~0xFFu) | io_read8(object + 0x38u);
		sprite_priority = (sprite_priority & ~0xFFu) | (uint8_t)(sprite_priority << 5);
		sprite_flags = io_read8(a1 + 0x19u);
		sprite_flags = sprite_flags & 0x1Fu;
		sprite_flags = (uint8_t)(sprite_flags | sprite_priority);
		io_write8(a1 + 0x19u, sprite_flags);
		t2 = count - 1u;
		count = t2;
		a1 += 0x80u;
	} while (t2 != 0xFFFFu);
	carry = 0u;
	if (io_read8(object + 0x2Eu) != 0u && (int8_t)io_read8(object + 0x2Eu) >= 0)
	{
		a1 = io_read32(object + 0xC4u);
		d0 = io_read16(object + 0x50u);
		mem_write16(a1 + 0x50u, d0);
		sprite_flags = io_read16(object + 0x54u);
		sprite_flags = (uint16_t)(sprite_flags - 0x20u);
		r65 = sprite_flags;
		carry = 0u;
		mem_write16(a1 + 0x54u, sprite_flags);
	}
	r67 = sprite_priority & 0xFFu;
	r70 = count & 0xFFu;
	*p_sprite_flags = sprite_flags;
	*p_sprite_priority = sprite_priority;
	*p_sprite_colour = (*p_sprite_colour & 0xFFFFFF00u) | sprite_colour;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
	*p_carry = carry;
}

/* Adds the mount's speed offsets to the object's position and updates the vertical speed. */
void update_mount_position(uint32_t object, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_vertical_speed)
{
	uint32_t current_position = 0;
	uint32_t t1 = 0;

	io_write16(object + 0x78u, io_read16(object + 0x78u) + io_read16(object + 0x7Au));
	get_object_speed_offset(object, p_new_x, p_new_y, &current_position);
	r67 = *p_new_y & 0xFFu;
	r70 = current_position & 0xFFu;
	io_write32(object + 0x50u, (*p_new_y & ~0xFFu) | r67);
	io_write16(object + 0x7Cu, io_read16(object + 0x7Cu) + io_read16(object + 0x7Eu));
	*p_vertical_speed = (uint32_t)(int16_t)io_read16(object + 0x7Cu) << 8;
	t1 = io_read32(object + 0x54u) + *p_vertical_speed;
	io_write16(object + 0x56u, t1);
	io_write16(object + 0x54u, t1 >> 16);
}

/* Scans the active sprites to compute the bounding box for the camera scroll position and clamps it to
   the screen boundaries. */
void calculate_camera_scroll_bounds(uint32_t *p_min_x, uint32_t *p_max_x, uint32_t *p_min_y, uint32_t *p_max_y, uint32_t *p_scroll_limit, uint32_t *p_count)
{
	uint32_t min_x = *p_min_x;
	uint32_t max_x = *p_max_x;
	uint32_t min_y = *p_min_y;
	uint32_t max_y = *p_max_y;
	uint32_t scroll_limit = *p_scroll_limit;
	uint32_t count = *p_count;
	bool L_051006 = false;
	uint32_t negative = 0;
	uint32_t a0 = 0, boundary = 0, d2 = 0, d5 = 0, d6 = 0;
	uint16_t t1 = 0, t2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	d6 = 0u;
	if (unk_1060AD != 0u)
		L_051006 = true;
	else
	{
		count = 3u;
		a0 = SPRITE_RAM + 0x1C80u;
		for (;;)
		{
			if (io_read8(a0 + 2u) == 0u || io_read8(a0 + 0x31u) == 4u)
			{
				t1 = count - 1u;
				count = t1;
				a0 += 0x300u;
				if (t1 == 0xFFFFu)
					break;
				continue;
			}
			min_x = io_read32(a0 + 0x50u);
			max_x = min_x;
			min_y = io_read32(a0 + 0x54u);
			r74 = min_y;
			max_y = min_y;
			d6 = clamp_speed_to_one(d6, a0);
			if (count != 0u)
			{
				count = (uint16_t)(count - 1u);
				a0 += 0x300u;
				do
				{
					if (io_read8(a0 + 2u) != 0u && io_read8(a0 + 0x31u) != 4u)
					{
						d2 = io_read32(a0 + 0x50u);
						if (min_x < d2)
							min_x = d2;
						if (d2 < max_x)
							max_x = d2;
						d6 = clamp_speed_to_one(d6, a0);
						d5 = io_read32(a0 + 0x54u);
						if (min_y < d5)
						{
							min_y = d5;
							r74 = min_y;
						}
						if (d5 < max_y)
							max_y = d5;
					}
					t2 = count - 1u;
					count = t2;
					a0 += 0x300u;
				} while (t2 != 0xFFFFu);
			}
			if ((int32_t)unk_1040F8 < 0)
			{
				d2 = 0u - (min_x - 0x1700000u);
				min_x = 0u - (max_x - 0xFC0000u);
				max_x = d2;
				r67 = max_x;
			}
			else
			{
				max_x -= 0x900000u;
				r67 = max_x;
				min_x -= 0x1040000u;
			}
			scroll_limit = max_x;
			r79 = scroll_limit;
			boundary = 0x18000u;
			r70 = 0x18000u;
			clamp_mount_position(boundary, &min_x, &max_x, &negative);
			if (negative == 0u)
				unk_106000 = (max_x & ~0xFFu) | (r67 & 0xFFu);
			L_051006 = (uint8_t)d6 != 0u;
			if (L_051006)
				break;
			min_x = min_y;
			max_x = max_y;
			if ((int32_t)unk_1040FC < 0)
			{
				min_x = 0u - (min_x - 0x980000u);
				max_x = 0u - (max_x - 0x580000u);
				r67 = max_x;
			}
			else if (unk_1040F8 != 0u)
			{
				max_x -= 0x980000u;
				r67 = max_x;
				min_x = max_x;
			}
			else if (unk_104300 == 5u)
			{
				max_x -= 0x580000u;
				r67 = max_x;
				min_x = max_x;
			}
			else
			{
				max_x -= 0x380000u;
				r67 = max_x;
				min_x = max_x;
			}
			boundary = 0x20000u;
			r70 = 0x20000u;
			clamp_mount_position(boundary, &min_x, &max_x, &negative);
			L_051006 = negative;
			if (L_051006)
				break;
			unk_106002 = (max_x & ~0xFFu) | (r67 & 0xFFu);
			L_051006 = true;
			break;
		}
	}
	if (L_051006)
	{
		if ((unk_106118 & 8u) != 0u)
		{
			scroll_limit = scroll_limit >> 8;
			r79 = scroll_limit;
			min_x = (min_x & ~0xFFFFu) | unk_106000;
			max_x = (max_x & ~0xFFFFu) | unk_106002;
			r67 = max_x;
			if ((uint16_t)max_x < (uint16_t)min_x)
			{
				max_x = (max_x & ~0xFFFFu) | (uint16_t)min_x;
				r67 = max_x;
			}
			if ((uint16_t)scroll_limit <= (uint16_t)max_x)
			{
				max_x = (max_x & ~0xFFFFu) | (uint16_t)scroll_limit;
				r67 = max_x;
			}
			unk_106000 = max_x;
			if (unk_1040FC != 0u && (unk_106118 & 0x80u) == 0u)
			{
				if (unk_104300 == 5u)
				{
					if ((int32_t)max_y > 0x580000)
						unk_106002 = max_x;
				}
				else if ((int32_t)max_y > 0x380000)
					unk_106002 = max_x;
			}
		}
	}
	*p_min_x = min_x;
	*p_max_x = max_x;
	*p_min_y = min_y;
	*p_max_y = max_y;
	*p_scroll_limit = scroll_limit;
	*p_count = count;
}

/* Unused: Sets a global variable to the value when the value exceeds the threshold. */
void unreached_05106c(uint16_t threshold, uint16_t value)
{
	if ((uint16_t)value <= (uint16_t)threshold)
		return;
	unk_106000 = value;
}

/* Clamps the speed byte to one when the object's flags indicate it is in a state that limits speed, such
   as being hit or climbing. */
uint32_t clamp_speed_to_one(uint32_t speed, uint32_t object)
{
	uint16_t d5 = 0;

	d5 = io_read16(object + 0x22u);
	if ((d5 & 0x400u) != 0u)
		speed = (speed & ~0xFFu) | 1u;
	else if ((unk_106118 & 0x80u) != 0u && (io_read8(object + 3u) & 0x20u) == 0u)
	{
		d5 &= 0x802u;
		if (d5 == 2u || (io_read8(object + 0x22u) & 0x40u) != 0u || (d5 & 0x800u) == 0u)
		{
			speed = (speed & ~0xFFu) | 1u;
			return speed;
		}
	}
	return speed;
}

/* Clamps the object's position to the boundary and resets the fractional speed remainders. */
void clamp_mount_position(uint32_t boundary, uint32_t *p_new_x, uint32_t *p_new_y, uint32_t *p_negative)
{
	uint32_t new_x = *p_new_x;
	uint32_t new_y = *p_new_y;
	uint32_t negative = *p_negative;
	uint32_t t1 = 0;

	negative = new_x >> 31;
	if ((int32_t)new_x >= 0)
	{
		t1 = (new_y & ~0xFFu) | (r67 & 0xFFu);
		negative = t1 >> 31;
		if ((int32_t)t1 >= 0)
		{
			boundary |= r70 & 0xFFu;
			new_x = clamp_signed_minimum(new_x, boundary);
			boundary = (boundary & ~0xFFu) | (r70 & 0xFFu);
			new_y = clamp_position_byte(new_y, boundary);
			if (new_x < ((new_y & ~0xFFu) | (r67 & 0xFFu)))
				new_y = new_x;
			new_y = new_y >> 8;
			r67 = new_y;
			negative = 0u;
			r70 = 0u;
		}
	}
	*p_new_x = new_x;
	*p_new_y = new_y;
	*p_negative = negative;
}

/* Returns the value if it is greater than or equal to the minimum, otherwise returns the minimum. */
uint32_t clamp_signed_minimum(uint32_t value, uint32_t minimum)
{
	if ((int32_t)value <= (int32_t)minimum)
		return value;
	value = minimum;
	return value;
}

/* Clamps the low byte of the coordinate to the minimum, updating the global byte when clamped. */
uint32_t clamp_position_byte(uint32_t coordinate, uint32_t minimum)
{
	if ((int32_t)((coordinate & ~0xFFu) | (r67 & 0xFFu)) <= (int32_t)minimum)
		return coordinate;
	coordinate = minimum;
	r67 = coordinate;
	return coordinate;
}

/* Resets the boss's scroll state and spawns a group of riders or guards, then fetches scroll tile lines
   to check screen boundaries and layer data before proceeding with stage transitions. */
void update_boss_scroll_layer(uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t map_base = *p_map_base;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	bool L_051168 = false, L_051180 = false, L_0511A0 = false, L_0511D6 = false, L_05123C = false, L_051292 = false, L_051296 = false, L_0512AA = false, L_0512C4 = false;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t4 = 0, t7 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t5 = 0, t6 = 0, t8 = 0, t9 = 0;

	io_write16(boss + 0x76u, 0u);
	io_write8(boss + 0xFEu, 0u);
	io_write16(boss + 0xEAu, io_read16(boss + 0x36u));
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x7Fu);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xC000u);
	process_horse_rider_action(&scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &boss, p_source_data, p_tile_data_table, p_tile_pattern_table);
	if (io_read8(boss + 0x2Cu) != 4u)
	{
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			scroll_offset = 0u;
			r84 = 0u;
			tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
			r82 = 0u;
			check_screen_boundary(boss, &map_base, p_tile_offset, &scroll_offset, &tile_position, &carry);
			io_write16(boss + 0x36u, io_read16(boss + 0x36u) | map_base);
			L_0512C4 = true;
		}
		else if ((io_read8(boss + 0x36u) & 0x10u) == 0u && io_read8(boss + 0xFEu) == 0u)
		{
			scroll_flags &= ~0xFFu;
			scroll_offset = 0u;
			r84 = 0u;
			if ((io_read8(boss + 0x23u) & 0x40u) == 0u)
			{
				tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
				fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				L_0511D6 = carry;
				if (!L_0511D6)
				{
					io_write16(boss + 0x76u, tile_position);
					tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xEAu);
					tile_position = tile_position & ~0xF7FFu;
					map_base = (map_base & ~0xFFFFu) | (((map_base & ~0xFF00u) | (r74 & 0xFF00u)) & 0xF7FFu);
					map_base = map_base | (uint16_t)tile_position;
					r74 = map_base;
					tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0x22u);
					t1 = ((scroll_flags & ~0xFF00u) | (r65 & 0xFF00u)) & 0x4C02u;
					scroll_flags = (scroll_flags & ~0xFFFFu) | t1;
					r65 = scroll_flags;
					if (t1 != 0u)
						L_051168 = true;
					else
					{
						tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xEAu);
						tile_position = tile_position & ~0xFFF8u;
						tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position - 1u);
						L_051296 = (uint16_t)tile_position < 2u;
						if (!L_051296)
							L_051168 = true;
					}
					if (!L_051296)
					{
						if (L_051168)
						{
							io_write16(boss + 0x76u, 0u);
							io_write16(boss + 0x36u, io_read16(boss + 0x36u) | map_base);
							L_051180 = true;
						}
					}
				}
			}
			if (L_0511D6 || !L_051296)
			{
				if (L_0511D6 || !L_051180)
				{
					if (!L_0511D6)
					{
						tile_position = (tile_position & ~0xFFFFu) | 0xFFACu;
						fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
						tile_position &= ~0xFFFFu;
					}
					io_write16(boss + 0x36u, io_read16(boss + 0x36u) | (map_base & ~0xFF00u) | (r74 & 0xFF00u));
					map_base = map_base & ~0xF8u;
					if ((uint8_t)map_base != 5u)
					{
						if ((uint8_t)map_base != 3u)
						{
							scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
							scroll_flags = scroll_flags & ~0xB7FDu;
							r65 = scroll_flags;
							if ((uint16_t)scroll_flags == 2u)
							{
								L_051292 = unk_104300 == 1u || (io_read8(boss + 0xB6u) & 8u) != 0u || (r74 & 0x800u) == 0u;
								if (!L_051292)
								{
									L_0512AA = (r74 & 0x400u) != 0u;
									if (!L_0512AA)
									{
										io_write16(boss + 0x76u, tile_position);
										L_0512AA = (unk_106119 & 0x10u) != 0u;
										if (!L_0512AA)
										{
											scroll_offset = 0u;
											r84 = 0u;
											tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
											tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position - 8u);
											fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
											L_0512AA = carry == 0u;
											if (!L_0512AA)
												L_051296 = true;
										}
									}
								}
							}
							if (!L_051292)
							{
								if (!L_0512AA)
								{
									if (!L_0512AA)
									{
										if (!L_0512AA)
										{
											if (!L_051296)
											{
												if (unk_104300 != 0u)
													L_05123C = true;
												else
												{
													scroll_offset = (scroll_offset & ~0xFFFFu) | unk_106032;
													scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0x5F8u);
													L_051292 = (uint16_t)scroll_offset < 0xB9u;
													if (!L_051292)
														L_05123C = true;
												}
												if (!L_051292)
												{
													if (L_05123C)
													{
														L_051292 = io_read8(boss + 0x13u) == 0u;
														if (!L_051292)
														{
															io_write8(boss + 0x32u, 6u);
															L_0512AA = (r74 & 0x400u) != 0u;
															if (!L_0512AA)
															{
																io_write8(boss + 0x32u, 0u);
																L_051292 = true;
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
						if (!L_051292)
						{
							if (!L_0512AA)
							{
								if (!L_0512AA)
								{
									if (!L_0512AA)
									{
										if (!L_051296)
										{
											if (!L_051292)
											{
												if (!L_051292)
												{
													if (!L_0512AA)
													{
														if (!L_051292)
														{
															L_051180 = io_read8(boss + 0xE5u) != 0u;
															if (!L_051180)
															{
																scroll_offset = 0u;
																r84 = 0u;
																tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
																tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + 8u);
																fetch_scroll_line_full_scroll_layer(boss, &scroll_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
																L_051180 = carry == 0u;
																if (!L_051180)
																{
																	map_base = map_base & ~0xF8u;
																	L_051180 = (uint8_t)map_base == 3u;
																	if (!L_051180)
																	{
																		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 8u);
																		L_051292 = true;
																	}
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
			if (!L_051296 && !L_051292 && !L_0512AA && !L_0512AA && !L_0512AA && !L_051296 && !L_051292 && !L_051292 && !L_0512AA && !L_051292 && !L_051292 && (io_read8(boss + 0x31u) == 5u || unk_104300 != 4u))
				L_0511A0 = true;
			else
			{
				if (!L_051296)
				{
					if (!L_051292)
					{
						if (!L_0512AA)
						{
							if (!L_0512AA)
							{
								if (!L_0512AA)
								{
									if (!L_051296)
									{
										if (!L_051292)
										{
											if (!L_051292)
											{
												if (!L_0512AA)
												{
													if (!L_051292)
													{
														if (!L_051292)
														{
															tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0x54u);
															tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + io_read16(boss + 0xAEu));
															t2 = tile_position;
															tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(t2 - 8u);
															L_0511A0 = (int16_t)t2 > 8;
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
				if (L_051296 || L_051292 || L_0512AA || L_0512AA || L_0512AA || L_051296 || L_051292 || L_051292 || L_0512AA || L_051292 || L_051292 || !L_0511A0)
				{
					if (L_051296 || L_051292 || !L_0512AA)
					{
						if (L_051296 || L_051292 || !L_0512AA)
						{
							if (L_051296 || L_051292 || !L_0512AA)
							{
								if (L_051296 || L_051292 || L_051296 || L_051292 || L_051292 || !L_0512AA)
								{
									if (!L_051296)
									{
										if (L_051292 || !L_051296)
										{
											if (!L_051292)
											{
												if (!L_051292)
												{
													if (!L_051292)
													{
														if (!L_051292)
														{
															if (!L_051292)
															{
																io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
																tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(0u - tile_position);
																io_write8(boss + 0x24u, 0u);
																io_write8(boss + 0xFu, 1u);
																if (io_read8(boss + 0x13u) != 0u)
																	io_write8(boss + 0xFu, 2u);
															}
														}
													}
												}
											}
											io_write16(boss + 0x76u, tile_position);
										}
									}
									io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x40u);
									scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
									t3 = scroll_flags & 0x4C72u;
									scroll_flags = (scroll_flags & ~0xFFFFu) | t3;
									r65 = scroll_flags;
									if (t3 == 0u)
										tile_position = horse_rider_adjust_speed(tile_position, boss);
								}
							}
						}
					}
					L_0512C4 = io_read8(boss + 0x24u) == 0u;
				}
			}
			if (L_0511A0)
			{
				boss_reset_and_spawn_group(boss, &scroll_flags, p_action_flags, p_tile_index, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				L_0512C4 = io_read8(boss + 0x24u) == 0u;
			}
		}
		if (L_0512C4)
		{
			map_base = (map_base & ~0xFFFFu) | io_read16(boss + 0x36u);
			r74 = map_base;
			scroll_flags = 1u;
			r65 = 1u;
			if ((map_base & 0x100u) != 0u)
				scroll_flags = (uint8_t)(scroll_flags + 1u);
			io_write8(boss + 0x38u, scroll_flags);
			if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				scroll_flags = 0x20u;
				scroll_offset = (scroll_offset & ~0xFFu) | 0x10u;
				if ((map_base & 0x800u) != 0u)
				{
					scroll_flags = 8u;
					scroll_offset = (scroll_offset & ~0xFFu) | 0x20u;
				}
				if ((io_read8(boss + 3u) & 8u) == 0u && io_read8(boss + 0x2Cu) != 4u)
				{
					io_write8(boss + 6u, scroll_flags);
					io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
					io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
					io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
					io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
					io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
				}
				io_write8(boss + 3u, io_read8(boss + 3u) | scroll_offset);
			}
		}
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
	r82 = scroll_offset;
	fetch_scroll_line_with_sprite_check(boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		t4 = map_base & 0xFu;
		map_base = (map_base & ~0xFFu) | t4;
		if (t4 != 0u || (unk_104300 != 4u && (r74 & 0x800u) != 0u))
		{
			boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry)
				io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
			else if ((uint8_t)map_base == 3u)
			{
				scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
				scroll_flags = scroll_flags & ~0xB7FDu;
				r65 = scroll_flags;
				if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				else
				{
					t5 = r74 & 0x800u;
					map_base = (map_base & ~0xFFFFu) | t5;
					r74 = map_base;
					if (t5 == 0u)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				}
			}
		}
		else
		{
			scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t6 = scroll_flags & 0x402u;
			scroll_flags = (scroll_flags & ~0xFFFFu) | t6;
			r65 = scroll_flags;
			if (t6 == 0u || (io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				if (carry)
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
				else if ((uint8_t)map_base == 3u)
				{
					scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
					scroll_flags = scroll_flags & ~0xB7FDu;
					r65 = scroll_flags;
					if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					else
					{
						t5 = r74 & 0x800u;
						map_base = (map_base & ~0xFFFFu) | t5;
						r74 = map_base;
						if (t5 == 0u)
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					}
				}
			}
			else
			{
				stack_8 = (map_base & ~0xFF00u) | (r74 & 0xFF00u);
				stack = tile_position;
				scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 8u);
				r82 = scroll_offset;
				tile_position = io_read16(boss + 0xAEu);
				scroll_flags &= ~0xFFFFu;
				r65 = scroll_flags;
				fetch_scroll_line_scroll_layer((uint8_t)scroll_flags, boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				map_base = stack_8;
				r74 = map_base;
				tile_position = stack;
				if (carry || io_read16(boss + 0x78u) == 0u || (int16_t)io_read16(boss + 0x78u) < 0)
				{
					boss_update_stage_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					if (carry)
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
					else if ((uint8_t)map_base == 3u)
					{
						scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
						scroll_flags = scroll_flags & ~0xB7FDu;
						r65 = scroll_flags;
						if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
						else
						{
							t5 = r74 & 0x800u;
							map_base = (map_base & ~0xFFFFu) | t5;
							r74 = map_base;
							if (t5 == 0u)
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
						}
					}
				}
				else
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x10u);
			}
		}
	}
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	r82 = scroll_offset;
	fetch_scroll_line_with_sprite_check(boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		t7 = map_base & 0xFu;
		map_base = (map_base & ~0xFFu) | t7;
		if (t7 != 0u || (unk_104300 != 4u && (r74 & 0x800u) != 0u))
		{
			boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry)
			{
				carry = 0u;
				io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
			}
			else
			{
				carry = (uint8_t)map_base < 3u;
				if ((uint8_t)map_base == 3u)
				{
					scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
					scroll_flags = scroll_flags & ~0xB7FDu;
					r65 = scroll_flags;
					if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
					{
						carry = 0u;
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
					}
					else
					{
						t8 = r74 & 0x800u;
						carry = 0u;
						map_base = (map_base & ~0xFFFFu) | t8;
						r74 = map_base;
						if (t8 == 0u)
						{
							carry = 0u;
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
						}
					}
				}
			}
		}
		else
		{
			scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
			t9 = scroll_flags & 0x402u;
			scroll_flags = (scroll_flags & ~0xFFFFu) | t9;
			r65 = scroll_flags;
			if (t9 == 0u || (io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				if (carry)
				{
					carry = 0u;
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
				}
				else
				{
					carry = (uint8_t)map_base < 3u;
					if ((uint8_t)map_base == 3u)
					{
						scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
						scroll_flags = scroll_flags & ~0xB7FDu;
						r65 = scroll_flags;
						if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
						{
							carry = 0u;
							io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
						}
						else
						{
							t8 = r74 & 0x800u;
							carry = 0u;
							map_base = (map_base & ~0xFFFFu) | t8;
							r74 = map_base;
							if (t8 == 0u)
							{
								carry = 0u;
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
							}
						}
					}
				}
			}
			else
			{
				stack_8 = (map_base & ~0xFF00u) | (r74 & 0xFF00u);
				stack = tile_position;
				scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + 8u);
				r82 = scroll_offset;
				tile_position = io_read16(boss + 0xAEu);
				scroll_flags &= ~0xFFFFu;
				r65 = scroll_flags;
				fetch_scroll_line_scroll_layer((uint8_t)scroll_flags, boss, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
				map_base = stack_8;
				r74 = map_base;
				tile_position = stack;
				if (carry || (int16_t)io_read16(boss + 0x78u) >= 0)
				{
					boss_handle_riding_transition(boss, &scroll_flags, p_action_flags, &map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					if (carry)
					{
						carry = 0u;
						io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
					}
					else
					{
						carry = (uint8_t)map_base < 3u;
						if ((uint8_t)map_base == 3u)
						{
							scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
							scroll_flags = scroll_flags & ~0xB7FDu;
							r65 = scroll_flags;
							if ((uint16_t)scroll_flags != 2u || (io_read8(boss + 0xB6u) & 8u) != 0u)
							{
								carry = 0u;
								io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
							}
							else
							{
								t8 = r74 & 0x800u;
								carry = 0u;
								map_base = (map_base & ~0xFFFFu) | t8;
								r74 = map_base;
								if (t8 == 0u)
								{
									carry = 0u;
									io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
								}
							}
						}
					}
				}
				else
				{
					carry = 0u;
					io_write8(boss + 0x37u, io_read8(boss + 0x37u) | 0x20u);
				}
			}
		}
	}
	*p_scroll_flags = scroll_flags;
	*p_map_base = map_base;
	*p_scroll_offset = scroll_offset;
	*p_tile_position = tile_position;
	*p_boss = boss;
	*p_carry = carry;
}

/* Fetches the background scroll tile line for the boss, optionally searching for the closest active
   sprite first and adjusting the flags when one is found. */
void fetch_scroll_line_with_sprite_check(uint32_t boss, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t flags = *p_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t scroll_flags = 0;
	uint32_t stack = 0, stack_8 = 0;

	tile_position = (tile_position & ~0xFFFFu) | io_read16(boss + 0xAEu);
	if ((io_read8(boss + 0x23u) & 0x20u) != 0u)
		tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(tile_position + 0x2Cu);
	if (unk_105852 == 0u)
	{
		scroll_flags = 0u;
		r65 = 0u;
		fetch_scroll_line_scroll_layer(scroll_flags, boss, &flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	}
	else
	{
		stack_8 = (scroll_offset & 0xFF00u) | (r82 & 0xFFu) | (r84 & ~0xFFFFu);
		stack = tile_position;
		tile_position = (uint16_t)(tile_position + 1u);
		scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
		find_closest_sprite_to_point((uint16_t)scroll_offset, (uint16_t)tile_position, boss, &flags, p_tile_offset, p_tile_data_table, &carry);
		scroll_offset = stack_8;
		r82 = scroll_offset;
		r84 = scroll_offset;
		tile_position = stack;
		if (carry && (uint8_t)flags == 3u)
		{
			flags = (flags & ~0xFFFFu) | (uint16_t)((flags & ~0xFF00u) | (r74 & 0xFF00u) | 0x800u);
			r74 = flags;
			carry = 0u;
			tile_position &= ~0xFFFFu;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			scroll_flags = 0u;
			r65 = 0u;
			fetch_scroll_line_scroll_layer(scroll_flags, boss, &flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
		}
	}
	*p_flags = flags;
	*p_scroll_offset = scroll_offset;
	*p_tile_position = tile_position;
	*p_carry = carry;
}

/* Updates the boss's stage state, either forcing a transition or fetching the scroll tile line and
   spawning or initializing the next boss stage. */
void boss_update_stage_transition(uint32_t boss, uint32_t *p_result_flags, uint32_t *p_sprite_index, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_tile_pattern_table, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	if ((uint8_t)state_flags != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(boss + 0x23u) & 4u) != 0u || (io_read8(boss + 0x22u) & 0x40u) != 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u || io_read8(boss + 0x31u) == 4u)
	{
		state_flags = (state_flags & ~0xFFFFu) | 3u;
		r74 = state_flags;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0xC0u);
		result_flags = result_flags & ~0xFCu;
		if ((uint8_t)result_flags == 0u || ((uint8_t)result_flags == 1u && (int16_t)io_read16(boss + 0x7Cu) < 0))
		{
			d6 = io_read16(boss + 0xB0u);
			r82 = d6;
			fetch_scroll_line_offset_position(boss, &state_flags, p_tile_index, p_tile_offset, &d6, &ignored, p_tile_pattern_table, p_tile_data_table, &carry);
			if (carry == 0u)
			{
				state_flags = (state_flags & ~0xFFFFu) | 3u;
				r74 = state_flags;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) | 0x80u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
					boss_check_riding_spawn(boss, &result_flags, p_sprite_index, &state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table, &carry);
				else
				{
					carry = 0u;
					io_write8(boss + 0xBu, 0u);
					boss_try_init_stage_two(boss, &result_flags, p_sprite_index, &state_flags, p_tile_index, &ignored_2, &ignored, p_source_data, p_tile_pattern_table, p_tile_data_table, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			state_flags = (state_flags & ~0xFFFFu) | 3u;
			r74 = state_flags;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_result_flags = result_flags;
	*p_state_flags = state_flags;
	*p_carry = carry;
}

/* When the boss's riding flag is set, clears its movement state and spawns it with facing using
   boss_spawn_with_facing, then stores the result. */
void boss_check_riding_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((io_read8(boss + 0x23u) & 0x20u) != 0u)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		io_write16(boss + 0x7Cu, 0u);
		boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, &result_flags, p_sprite_attributes, p_d6, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	}
	result_flags = (result_flags & ~0xFFFFu) | 3u;
	r74 = result_flags;
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_result_flags = result_flags;
	*p_carry = carry;
}

/* Checks the boss's riding state, fetches the scroll line to decide if the boss can dismount, and either
   spawns the boss with facing or initializes the second stage. */
void boss_handle_riding_transition(uint32_t boss, uint32_t *p_facing_flags, uint32_t *p_spawn_flags, uint32_t *p_state_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t facing_flags = *p_facing_flags;
	uint32_t state_flags = *p_state_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((uint8_t)state_flags != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else if ((io_read8(boss + 0x23u) & 4u) != 0u || (io_read8(boss + 0x22u) & 0x40u) != 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u || io_read8(boss + 0x31u) == 4u)
	{
		state_flags = (state_flags & ~0xFFFFu) | 3u;
		r74 = state_flags;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		facing_flags = (facing_flags & ~0xFFu) | io_read8(boss + 0xC0u);
		facing_flags = facing_flags & ~0xFCu;
		if ((uint8_t)facing_flags == 0u || ((uint8_t)facing_flags == 1u && (int16_t)io_read16(boss + 0x7Cu) < 0))
		{
			scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xB0u);
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
			r82 = scroll_offset;
			fetch_scroll_line_offset_position(boss, &state_flags, p_tile_index, p_tile_offset, &scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
			if (carry == 0u)
			{
				state_flags = (state_flags & ~0xFFFFu) | 3u;
				r74 = state_flags;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
			else
			{
				io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) | 0x80u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
					boss_check_riding_spawn(boss, &facing_flags, p_spawn_flags, &state_flags, p_tile_index, &scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
				else
				{
					carry = 0u;
					io_write8(boss + 0xBu, 0x10u);
					boss_try_init_stage_two(boss, &facing_flags, p_spawn_flags, &state_flags, p_tile_index, &scroll_offset, p_tile_position, p_source_data, p_tile_data_table, p_tile_pattern_table, &carry);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
		else
		{
			state_flags = (state_flags & ~0xFFFFu) | 3u;
			r74 = state_flags;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	*p_facing_flags = facing_flags;
	*p_state_flags = state_flags;
	*p_scroll_offset = scroll_offset;
	*p_carry = carry;
}

/* Fetches the background scroll tile line for the boss using a position offset from the boss's stored
   coordinate, and sets the carry flag based on the resulting tile flags. */
void fetch_scroll_line_offset_position(uint32_t boss, uint32_t *p_flags, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t scroll_flags = 0;
	uint32_t tile_position = 0;

	tile_position = (uint16_t)(io_read16(boss + 0xAEu) + 0x30u);
	scroll_flags = 0u;
	r65 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, boss, p_flags, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
	{
		carry = (uint8_t)*p_flags < 6u;
		if ((uint8_t)*p_flags != 6u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Processes the horse rider's action by finding the closest sprite and dispatching to the appropriate
   handler such as mount, dismount, charge, or spawn. */
void process_horse_rider_action(uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_closest_distance, uint32_t *p_horse_rider, uint32_t *p_source_data, uint32_t *p_closest_sprite, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint16_t d6 = 0, target_x = 0, target_y = 0;
	uint16_t t1 = 0;

	t1 = io_read16(*p_horse_rider + 0x22u) & 0x6802u;
	d6 = t1;
	if (t1 != 0u && (d6 & 0x2000u) == 0u && (int16_t)io_read16(*p_horse_rider + 0x7Cu) >= 0)
	{
		io_write8(*p_horse_rider + 0x23u, io_read8(*p_horse_rider + 0x23u) & 0xBFu);
		return;
	}
	target_x = 0u;
	r84 = 0u;
	if ((io_read8(*p_horse_rider + 0x23u) & 8u) != 0u)
	{
		target_x = 0x1Cu;
		r84 = 0x1Cu;
	}
	target_y = io_read16(*p_horse_rider + 0xAEu);
	if (io_read8(*p_horse_rider + 0x6Du) != 0u)
	{
		boss_update_combat_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	}
	find_closest_sprite_to_point(target_x, target_y, *p_horse_rider, p_sprite_flags, p_closest_distance, p_closest_sprite, &carry);
	if (carry == 0u)
	{
		io_write8(*p_horse_rider + 0x23u, io_read8(*p_horse_rider + 0x23u) & 0xBFu);
		return;
	}
	*p_sprite_flags = LINKED(*p_sprite_flags, *p_sprite_flags & 0xFu);
	*p_sprite_flags = LINKED(*p_sprite_flags, (uint16_t)(*p_sprite_flags << 2));
	switch ((uint16_t)*p_sprite_flags)
	{
	case 60:
		r74 = *p_sprite_flags;
		boss_check_attack_transition(p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_closest_distance, p_horse_rider, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 12:
		r74 = *p_sprite_flags;
		horse_rider_try_mount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 24:
		r74 = *p_sprite_flags;
		*p_source_data_2 = horse_rider_charge_check(*p_horse_rider, *p_closest_sprite, *p_source_data_2);
		return;
	case 0:
	case 4:
	case 8:
	case 16:
	case 20:
	case 28:
		r74 = *p_sprite_flags;
		skip_horse_rider_action();
		return;
	case 32:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		mount_object((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 36:
		r74 = *p_sprite_flags;
		spawn_boss_group_on_signal(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 40:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		horse_rider_approach_target((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 44:
		*p_closest_distance = (*p_closest_distance & ~0xFFu) | (r79 & 0xFFu);
		r74 = *p_sprite_flags;
		horse_rider_dismount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 48:
		r74 = *p_sprite_flags;
		horse_rider_check_mount((uint16_t)*p_closest_distance, *p_horse_rider, *p_closest_sprite);
		return;
	case 52:
		r74 = *p_sprite_flags;
		boss_update_riding_state(*p_horse_rider, p_sprite_data, p_sprite_count, p_sprite_flags, p_sprite_attributes, p_source_data, p_closest_sprite, p_source_data_2);
		return;
	case 56:
		r74 = *p_sprite_flags;
		horse_rider_face_left(*p_horse_rider);
		return;
	}
}

/* Calls horse_rider_approach_target to check mounting only when the group is active and its flag at 0x80
   is set, otherwise does nothing. */
void horse_rider_try_mount(uint16_t sprite_flags, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 != 5u || (unk_104302 & 0x80u) == 0u)
	{
		skip_horse_rider_action();
		return;
	}
	sprite_flags = (uint16_t)((sprite_flags & ~0xFFu) | (r79 & 0xFFu));
	horse_rider_approach_target(sprite_flags, horse_rider, target);
}

/* Checks whether the horse rider should charge the player: verifies the rider is valid and facing the
   right way, resets combat state, and plays a charge sound. */
uint32_t horse_rider_charge_check(uint32_t horse_rider, uint32_t player, uint32_t sound_data)
{
	uint32_t zero = 0;
	uint8_t sound_byte = 0;

	if (io_read8(horse_rider + 0x31u) >= 4u || (io_read8(horse_rider + 0x22u) & 0x80u) != 0u || (io_read8(horse_rider + 0x60u) & 0x80u) == 0u)
	{
		io_write8(horse_rider + 0x23u, io_read8(horse_rider + 0x23u) & 0xBFu);
		return sound_data;
	}
	zero = check_horse_rider_facing(horse_rider, player);
	if (zero == 0u || (io_read8(horse_rider + 0xEBu) & 0x40u) == 0u)
	{
		io_write8(horse_rider + 0x23u, io_read8(horse_rider + 0x23u) & 0xBFu);
		return sound_data;
	}
	if (io_read8(player + 0x20u) != 0xC1u && io_read8(player + 0x20u) != 0xC0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xEFu);
		io_write8(player + 0x31u, 0xFFu);
	}
	reset_object_combat(horse_rider);
	io_write8(horse_rider + 0x13u, 0u);
	sound_byte = 0x1Eu;
	sound_data = queue_or_play_sound(sound_byte, sound_data);
	io_write8(horse_rider + 0x37u, io_read8(horse_rider + 0x37u) | 0x40u);
	skip_horse_rider_action();
	return sound_data;
}

/* An empty function that does nothing. */
void skip_horse_rider_action(void)
{
}

/* Compares the horse rider's facing direction with the player's direction to decide whether the rider
   can shoot at the player, returning whether the shot is allowed. */
uint32_t check_horse_rider_facing(uint32_t horse_rider, uint32_t player)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d0 = 0;

	if (unk_104300 != 5u)
	{
		zero = (io_read8(horse_rider + 0xBu) & 0x10u) == 0u;
		return zero;
	}
	if ((io_read8(horse_rider + 0xBu) & 0x10u) != 0u)
	{
		d0 = io_read16(horse_rider + 0x50u);
		if (io_read16(player + 0x50u) <= d0)
		{
			zero = 1u;
			r65 = d0;
			return zero;
		}
		zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		r65 = d0;
		return zero;
	}
	d0 = io_read16(horse_rider + 0x50u);
	if (io_read16(player + 0x50u) <= d0)
	{
		zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		r65 = d0;
		return zero;
	}
	zero = 1u;
	r65 = d0;
	return zero;
}

/* Reads the boss's frame counter and either initializes the second wave or sets the horse animation
   sequence based on the frame index. */
void boss_handle_riding_frame(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t frame_index = *p_frame_index;
	uint32_t animation_index = *p_animation_index;
	uint32_t table = 0;

	frame_index = (frame_index & ~0xFFFFu) | io_read16(boss + 0xECu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(frame_index - 0x3Bu);
	if ((uint8_t)frame_index >= 4u)
		init_boss_second_wave(boss, &frame_index, &animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		animation_index = (animation_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		animation_index = animation_index & ~0xF8u;
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(animation_index - 8u);
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(0u - animation_index);
		io_write8(boss + 0xAu, animation_index);
		table = steve_scripts_29_ADDRESS;
		r67 = (r67 & ~0xFFu) | (animation_index & 0xFFu);
		set_horse_anim_sequence((uint16_t)frame_index, boss, table);
	}
	*p_frame_index = frame_index;
	*p_animation_index = animation_index;
}

/* Initializes the boss's second wave by calling boss_init_stage_two with the boss and its spawn
   parameters. */
void init_boss_second_wave(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;

	boss_init_stage_two(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
}

/* Reads the boss's frame counter in reverse and either initializes the second wave or sets the horse
   animation sequence based on the frame index. */
void boss_handle_riding_frame_reverse(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t frame_index = *p_frame_index;
	uint32_t animation_index = *p_animation_index;
	uint32_t table = 0;

	frame_index = (frame_index & ~0xFFFFu) | io_read16(boss + 0xECu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(frame_index - 0x3Eu);
	frame_index = (frame_index & ~0xFFFFu) | (uint16_t)(0u - frame_index);
	if ((uint16_t)frame_index >= 4u)
		init_boss_second_wave(boss, &frame_index, &animation_index, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	else
	{
		animation_index = (animation_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		animation_index = animation_index & ~0xF8u;
		animation_index = (animation_index & ~0xFFu) | (uint8_t)(animation_index + 1u);
		io_write8(boss + 0xAu, animation_index);
		table = steve_scripts_30_ADDRESS;
		r67 = (r67 & ~0xFFu) | (animation_index & 0xFFu);
		set_horse_anim_sequence((uint16_t)frame_index, boss, table);
	}
	*p_frame_index = frame_index;
	*p_animation_index = animation_index;
}

/* Sets the object's animation pointer at offset 0x48 from a table indexed by direction, and initialises
   the animation fields at offsets 0x64 through 0x6A. */
void set_horse_anim_sequence(uint16_t direction, uint32_t object, uint32_t table)
{
	direction = (uint16_t)(((direction + 1u) & 3u) << 2);
	io_write32(object + 0x48u, table + direction);
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
	r65 = direction;
}

/* Returns whether the object is facing right by testing bit 7 of the byte at offset 0xC0. */
uint32_t check_horse_facing_right(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	if ((io_read8(object + 0xC0u) & 0x80u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Clears the object's animation position and speed fields at offsets 0x78 through 0x7E, and resets the
   animation sequence fields at offsets 0x64 through 0x6A. */
void clear_horse_anim_fields(uint32_t object)
{
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
}

/* Sets the object's scroll position to the given x, y coordinates by writing four 16-bit values at
   offsets 0x64 through 0x6A. */
void set_object_scroll_position(uint32_t object)
{
	io_write16(object + 0x64u, 6u);
	io_write16(object + 0x66u, 0x15u);
	io_write16(object + 0x68u, 0u);
	io_write16(object + 0x6Au, 0u);
}

/* Handles the boss horse rider's action state, spawning groups facing left or right, ticking the
   dismount timer, resetting facing and velocities, and transitioning to the next phase. */
void boss_horse_rider_action(uint32_t boss, uint32_t *p_direction, uint32_t *p_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_timer, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t flags = *p_flags;
	uint32_t timer = *p_timer;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction = (direction & ~0xFFu) | 0x80u;
		clamp_horse_anim_frame((uint8_t)direction, boss);
		io_write8(boss + 0x12u, 5u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction = (direction & ~0xFFFFu) | io_read16(boss + 0x22u);
		flags = (flags & ~0xFFFFu) | (uint16_t)direction;
		r67 = flags;
		t1 = direction & 0xE804u;
		carry = 0u;
		direction = (direction & ~0xFFFFu) | t1;
		r65 = direction;
		if (t1 == 0u)
		{
			if ((flags & 0x10u) != 0u)
			{
				if ((flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 5u;
					if (t2 != 5u)
					{
						horse_rider_tick_if_dismounted(boss, &direction, &ignored_6, &ignored, p_sprite_flags, &timer, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						direction = (direction & ~0xFFFFu) | 0x14Fu;
						r65 = direction;
						spawn_boss_group_plain(boss, &direction, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
						direction = (direction & ~0xFFFFu) | 0x150u;
						r65 = direction;
						boss_group_spawn_facing_left(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						carry = reset_boss_rider_sprite(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((flags & 0x20u) != 0u)
				update_horse_rider_facing(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
			else
			{
				t3 = io_read8(boss + 0x12u);
				carry = t3 < 5u;
				if (t3 != 5u)
				{
					if ((flags & 8u) != 0u)
					{
						direction = (direction & ~0xFFFFu) | (uint16_t)flags;
						t4 = direction & 0x402u;
						direction = (direction & ~0xFFFFu) | t4;
						r65 = direction;
						if (t4 != 0u)
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							t5 = flags & 0x200u;
							carry = 0u;
							flags = (flags & ~0xFFFFu) | t5;
							r67 = flags;
							if (t5 == 0u)
							{
								io_write8(boss + 0xCCu, 0x80u);
								spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_count, p_object_slot);
								direction = 0x11A0107u;
								r65 = 0x11A0107u;
								boss_group_spawn_with_direction(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0x25u, 4u);
								carry = reset_object_facing(boss);
							}
						}
						else if ((flags & 0x200u) != 0u)
						{
							io_write16(boss + 0x7Au, 0u);
							io_write16(boss + 0x78u, 0u);
							carry = 0u;
							io_write16(boss + 0x7Eu, 0u);
							io_write16(boss + 0x7Cu, 0u);
						}
						else
						{
							spawn_boss_group_wrap_direction(boss, &direction, p_sprite_flags, p_sprite_count, p_object_slot);
							direction = (direction & ~0xFFFFu) | 0xECu;
							r65 = direction;
							boss_group_spawn_facing_left(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							io_write8(boss + 0x26u, 0x80u);
							io_write8(boss + 0x25u, 4u);
							io_write8(boss + 0xCCu, 0x80u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
							carry = reset_object_facing(boss);
							io_write16(boss + 0x7Au, 0u);
							io_write16(boss + 0x78u, 0u);
							carry = 0u;
							io_write16(boss + 0x7Eu, 0u);
							io_write16(boss + 0x7Cu, 0u);
						}
					}
					else if (io_read8(boss + 0x2Eu) != 0u)
					{
						if ((flags & 0x200u) != 0u)
							carry = reset_boss_rider_sprite(boss);
						else
						{
							if ((flags & 0x402u) != 0u)
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(boss, &count, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0xCCu, 0x80u);
								io_write8(boss + 0x25u, 4u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								direction = 0x2Eu;
								boss_spawn_followup_group(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							}
							else
							{
								clear_object_velocities(boss);
								sprite_index = 0x30u;
								boss_spawn_first_group(boss, &sprite_index, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
								boss_group_spawn_facing_right(boss, &direction, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
								io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
								io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 8u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x10u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								direction = (direction & ~0xFFu) | io_read8(boss + 0xBu);
								direction = (direction & ~0xFFu) | (uint8_t)(direction + 8u);
								direction = (direction & ~0xFFu) | (uint8_t)(direction << 3);
								io_write8(boss + 0x26u, direction);
								io_write8(boss + 0xCCu, direction);
								direction = (direction & ~0xFFu) | ((uint8_t)direction >> 5);
								io_write8(boss + 0x25u, direction);
							}
							io_write8(boss + 0x12u, 5u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
					}
					else if ((flags & 0x200u) != 0u)
					{
						t6 = flags & 0x402u;
						flags = (flags & ~0xFFFFu) | t6;
						r67 = flags;
						if (t6 != 0u)
						{
							io_write8(boss + 0x26u, 0x80u);
							io_write8(boss + 0x25u, 4u);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
						else
						{
							direction = (direction & ~0xFFu) | io_read8(boss + 0xBu);
							direction = (direction & ~0xFFu) | (uint8_t)(direction + 8u);
							direction = (direction & ~0xFFu) | (uint8_t)(direction << 3);
							io_write8(boss + 0x26u, direction);
							direction = (direction & ~0xFFu) | ((uint8_t)direction >> 5);
							io_write8(boss + 0x25u, direction);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
							carry = 0u;
							io_write8(boss + 0x32u, 0u);
						}
					}
					else if (io_read8(boss + 0x2Cu) != 0u)
					{
						t7 = flags & 0x402u;
						flags = (flags & ~0xFFFFu) | t7;
						r67 = flags;
						if (t7 != 0u)
						{
							if ((io_read8(boss + 0x22u) & 0x10u) != 0u)
							{
								io_write8(boss + 0x26u, 0x80u);
								io_write8(boss + 0x25u, 4u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
								carry = 0u;
								io_write8(boss + 0x32u, 0u);
							}
							else
							{
								count = 0x14u;
								r65 = 0x14u;
								spawn_boss_group_plain(boss, &count, &ignored_6, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
								direction = 0x76004Fu;
								r65 = 0x76004Fu;
								boss_group_spawn_with_direction(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								carry = reset_boss_rider_sprite(boss);
								horse_rider_tick_if_dismounted(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							}
						}
						else
							boss_spawn_phase_transition(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
					}
					else if ((flags & 0x402u) == 0u)
						boss_spawn_phase_transition(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
					else
					{
						count = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &count, &flags, &ignored, p_sprite_flags, p_sprite_count, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
						load_boss_sprites_set_state(boss, &direction, &flags, p_sprite_attributes, p_sprite_flags, &timer, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						set_object_scroll_position(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
						carry = 0u;
						io_write8(boss + 0x32u, 0u);
					}
				}
			}
		}
	}
	*p_direction = direction;
	*p_flags = flags;
	*p_timer = (*p_timer & 0xFFFF0000u) | (timer & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns the boss's second-phase members, sets the boss's sprite and animation state, adjusts its
   position, and ticks the horse rider. */
void boss_spawn_phase_transition(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0;

	io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
	spawn_boss_group_with_direction(boss, p_sprite_attributes, p_count, p_object_slot);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0xBu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	if ((io_read8(boss + 0x23u) & 1u) == 0u)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 1u);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x10u);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x10u);
	}
	if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
	{
		d0 = 0x1850182u;
		r65 = 0x1850182u;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		d0 = (d0 & ~0xFFu) | io_read8(boss + 0xBu);
		d0 = d0 & ~0xEFu;
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 8u);
		d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
	}
	else
	{
		d0 = 0x7D007Au;
		r65 = 0x7D007Au;
		boss_group_spawn_with_direction(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		d0 = (d0 & ~0xFFu) | 0x80u;
	}
	io_write8(boss + 0x26u, d0);
	io_write8(boss + 0xCCu, d0);
	d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 5);
	io_write8(boss + 0x25u, d0);
	horse_rider_tick_if_dismounted(boss, &d0, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	io_write8(boss + 0x12u, 5u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(boss + 0x32u, 0u);
	*p_sprite_index = d0;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Resets the object's animation frame, facing direction, and clears certain state flags, returning zero. */
uint32_t reset_boss_rider_sprite(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x26u, 0x80u);
	io_write8(object + 0xCCu, 0x80u);
	io_write8(object + 0x25u, 4u);
	io_write8(object + 0x12u, 5u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x180u);
	carry = 0u;
	io_write8(object + 0x32u, 0u);
	return carry;
}

/* Resets the object's facing direction and animation state to their initial values, returning zero. */
uint32_t reset_object_facing(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x12u, 5u);
	carry = 0u;
	io_write8(object + 0x32u, 0u);
	return carry;
}

/* Updates the boss's horse-rider facing direction, sets the mount animation and facing bit when right,
   or resets the facing state and spawns a group when left. */
void update_horse_rider_facing(uint32_t boss, uint32_t *p_frame_index, uint32_t *p_animation_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0x25u) != 4u)
		boss_handle_riding_frame_reverse(boss, p_frame_index, p_animation_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot);
	carry = check_horse_facing_right(boss);
	if (carry)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xA0u);
		carry = horse_rider_set_mount_anim(boss);
		boss_reset_and_spawn_group(boss, p_frame_index, p_animation_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	else
	{
		io_write16(boss + 0x7Cu, 0xFE80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write8(boss + 0x26u, 0x80u);
		io_write8(boss + 0xCCu, 0x80u);
		io_write8(boss + 0x25u, 4u);
		carry = 0u;
		io_write8(boss + 0x12u, 5u);
	}
	*p_carry = carry;
}

/* Updates the boss rider's combat state each frame, handling spawning of groups, projectiles, dismounts,
   and scrolling based on the boss's action flags and position. */
void boss_rider_combat_update(uint32_t boss, uint32_t *p_state_word, uint32_t *p_action_word, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state_word = *p_state_word;
	uint32_t action_word = *p_action_word;
	uint32_t carry = *p_carry;
	uint8_t expected_direction = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		state_word = (state_word & ~0xFFu) | 0x40u;
		clamp_horse_anim_frame((uint8_t)state_word, boss);
		io_write8(boss + 0x12u, 3u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		state_word = (state_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_word = (action_word & ~0xFFFFu) | (uint16_t)state_word;
		r67 = action_word;
		t1 = state_word & 0xE804u;
		carry = 0u;
		state_word = (state_word & ~0xFFFFu) | t1;
		r65 = state_word;
		if (t1 == 0u)
		{
			if ((action_word & 0x20u) != 0u)
			{
				io_write8(boss + 0x23u, io_read8(boss + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(boss + 0x7Cu, 0u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u && (io_read8(boss + 0xBu) & 0x10u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_word = (action_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
			}
			else if ((action_word & 8u) != 0u)
			{
				state_word = (state_word & ~0xFFFFu) | (uint16_t)action_word;
				if ((state_word & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 3u)
					{
						t2 = action_word & 0x200u;
						action_word = (action_word & ~0xFFFFu) | t2;
						r67 = action_word;
						if (t2 == 0u)
						{
							io_write8(boss + 0xCCu, 0x40u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							state_word = 0x1120101u;
							r65 = 0x1120101u;
							boss_group_spawn_with_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 3u);
						}
					}
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0x25u, 2u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 3u && (action_word & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x40u);
						spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						state_word = 0x1120101u;
						r65 = 0x1120101u;
						boss_group_spawn_with_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 3u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x40u);
					io_write8(boss + 0x25u, 2u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
				}
			}
			else
			{
				state_word = (state_word & ~0xFFFFu) | (uint16_t)action_word;
				t3 = state_word & 0x402u;
				carry = 0u;
				state_word = (state_word & ~0xFFFFu) | t3;
				r65 = state_word;
				if (t3 != 0u)
				{
					if (io_read8(boss + 0x12u) == 3u)
					{
						carry = horse_rider_update_x_position(boss);
						io_write8(boss + 0xBu, 0u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_two(boss);
					}
					else if ((action_word & 0x200u) != 0u)
					{
						carry = horse_rider_update_x_position(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
						io_write8(boss + 0x26u, 0x40u);
						carry = 0u;
						io_write8(boss + 0x25u, 2u);
					}
					else
					{
						state_word = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
						spawn_boss_group_6e_direction(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						carry = horse_rider_update_x_position(boss);
						io_write8(boss + 0xBu, 0u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_two(boss);
					}
				}
				else if ((action_word & 0x10u) != 0u)
				{
					if ((action_word & 0x200u) == 0u)
					{
						draw_scroll_or_find_sprite(boss, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, &carry);
						if (carry)
						{
							if ((io_read8(boss + 0x23u) & 0x80u) != 0u)
								horse_rider_reset_dismount_timer(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
							else
							{
								carry = reset_object_combat_state(boss);
								boss_spawn_rotating_group(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
								io_write16(boss + 0x78u, 0x100u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
								io_write8(boss + 0xBu, 0u);
								carry = advance_sprite_scroll(boss);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
								carry = set_object_direction_two(boss);
							}
						}
						else
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
							boss_reset_and_spawn_group(boss, &state_word, &action_word, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
						}
					}
				}
				else if ((action_word & 0x40u) != 0u)
				{
					state_word = 0x40u;
					r65 = 0x40u;
					boss_enter_state_two((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2, &carry);
				}
				else if (io_read8(boss + 0x12u) == 3u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
				else if ((action_word & 0x200u) != 0u)
				{
					r70 = 0u;
					expected_direction = 0u;
					*p_direction = check_direction_and_reset_timer(expected_direction, *p_direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x40u);
					carry = 0u;
					io_write8(boss + 0x25u, 2u);
				}
				else
				{
					action_word = (action_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &state_word, &action_word, p_direction, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_count, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					state_word = (state_word & ~0xFFFFu) | 0x180u;
					r65 = state_word;
					boss_projectile_and_vertical_step((uint8_t)state_word, boss, &action_word, p_direction, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_two(boss);
				}
			}
		}
	}
	*p_state_word = state_word;
	*p_action_word = action_word;
	*p_carry = carry;
}

/* Sets the object's facing direction and animation frame to a second variant, returning zero. */
uint32_t set_object_direction_two(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x12u, 3u);
	io_write8(object + 0x26u, 0x40u);
	carry = 0u;
	io_write8(object + 0x25u, 2u);
	return carry;
}

/* Reads the horse rider's x position and passes it through the clamped position setter to update its
   horizontal placement. */
uint32_t horse_rider_update_x_position(uint32_t horse_rider)
{
	uint16_t d0 = 0;

	d0 = io_read16(horse_rider + 0x78u);
	r65 = d0;
	return set_object_x_position(d0, horse_rider);
}

/* Sets the object's x position, clamping it to a maximum, but only if the object's timer at offset 0x35
   has not expired. */
uint32_t set_object_x_position(uint16_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x35u);
	carry = t1 < 0x1Fu;
	if (t1 == 0x1Fu)
		return carry;
	x_position = (uint16_t)(((x_position & ~0xFF00u) | (r65 & 0xFF00u)) + 0x60u);
	r65 = x_position;
	if ((int16_t)x_position > 0x200)
	{
		x_position = 0x200u;
		r65 = 0x200u;
	}
	carry = 0u;
	io_write16(object + 0x78u, x_position);
	return carry;
}

/* Transitions the boss to state 2, spawning its follow-up group and resetting its scroll and position if
   not already in that state. */
void boss_enter_state_two(uint8_t action_id, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_r65 = 0;

	saved_r65 = r65;
	if ((io_read8(boss + 0x22u) & 2u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		carry = 0u;
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		r65 = saved_r65;
	}
	else
	{
		if (io_read8(boss + 0x12u) != 3u)
		{
			stack = action_id;
			sprite_index = 9u;
			boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			sprite_index = 0xAu;
			boss_spawn_followup_group(boss, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, &carry);
			io_write16(boss + 0x64u, 6u);
			io_write16(boss + 0x66u, 0x15u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			*p_object_slot = io_read32(boss + 0xDCu);
			io_write16(boss + 0x78u, 0u - mem_read16(*p_object_slot + 0x78u) + 0x80u);
			carry = advance_sprite_scroll(boss);
			action_id = (uint8_t)stack;
		}
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
		io_write8(boss + 0x26u, action_id);
		io_write8(boss + 0xCCu, action_id);
		io_write8(boss + 0x25u, 2u);
		io_write8(boss + 0x12u, 3u);
		carry = 0u;
		io_write8(boss + 0xBu, 0u);
		r65 = saved_r65;
	}
	*p_carry = carry;
}

/* Runs the boss's state machine each frame, spawning groups, flipping direction, handling dismount, and
   firing projectiles based on the boss's current state and action flags. */
void boss_update_state_machine(uint32_t boss, uint32_t *p_direction, uint32_t *p_action_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t direction = *p_direction;
	uint32_t action_flags = *p_action_flags;
	uint32_t carry = *p_carry;
	uint8_t expected_direction = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction = (direction & ~0xFFu) | 0xC0u;
		clamp_horse_anim_frame((uint8_t)direction, boss);
		io_write8(boss + 0x12u, 7u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction = (direction & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)direction;
		r67 = action_flags;
		t1 = direction & 0xE804u;
		carry = 0u;
		direction = (direction & ~0xFFFFu) | t1;
		r65 = direction;
		if (t1 == 0u)
		{
			if ((action_flags & 0x20u) != 0u)
			{
				io_write8(boss + 0x23u, io_read8(boss + 0x23u) & 0x7Fu);
				carry = 0u;
				io_write16(boss + 0x7Cu, 0u);
				if ((io_read8(boss + 0x37u) & 0x40u) != 0u && (io_read8(boss + 0xBu) & 0x10u) == 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				direction = (direction & ~0xFFFFu) | (uint16_t)action_flags;
				if ((direction & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 7u)
					{
						t2 = action_flags & 0x200u;
						action_flags = (action_flags & ~0xFFFFu) | t2;
						r67 = action_flags;
						if (t2 == 0u)
						{
							io_write8(boss + 0xCCu, 0xC0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							direction = 0xF300E6u;
							r65 = 0xF300E6u;
							boss_group_spawn_with_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 7u);
						}
					}
					io_write8(boss + 0x26u, 0xC0u);
					io_write8(boss + 0x25u, 6u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 7u && (action_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xC0u);
						spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						direction = 0xF300E6u;
						r65 = 0xF300E6u;
						boss_group_spawn_with_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 7u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xC0u);
					io_write8(boss + 0x25u, 6u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
				}
			}
			else
			{
				direction = (direction & ~0xFFFFu) | (uint16_t)action_flags;
				t3 = direction & 0x402u;
				carry = 0u;
				direction = (direction & ~0xFFFFu) | t3;
				r65 = direction;
				if (t3 != 0u)
				{
					if (io_read8(boss + 0x12u) == 7u)
					{
						carry = flip_object_x_velocity(boss);
						io_write8(boss + 0xBu, 0x10u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_three(boss);
					}
					else if ((action_flags & 0x200u) != 0u)
					{
						carry = flip_object_x_velocity(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
						io_write8(boss + 0x26u, 0xC0u);
						carry = 0u;
						io_write8(boss + 0x25u, 6u);
					}
					else
					{
						direction = 0x14u;
						r65 = 0x14u;
						spawn_boss_group_plain(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
						spawn_boss_group_6e_direction(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						carry = flip_object_x_velocity(boss);
						io_write8(boss + 0xBu, 0x10u);
						carry = advance_sprite_scroll(boss);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						carry = set_object_direction_three(boss);
					}
				}
				else if ((action_flags & 0x10u) != 0u)
				{
					if ((action_flags & 0x200u) == 0u)
					{
						draw_scroll_or_find_sprite(boss, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_source_data, p_source_data_2, &carry);
						if (carry)
						{
							if ((io_read8(boss + 0x23u) & 0x80u) != 0u)
								horse_rider_reset_dismount_timer(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
							else
							{
								carry = reset_object_combat_state(boss);
								boss_spawn_rotating_group(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
								io_write16(boss + 0x78u, 0xFF00u);
								io_write16(boss + 0x64u, 6u);
								io_write16(boss + 0x66u, 0x15u);
								io_write16(boss + 0x68u, 0u);
								io_write16(boss + 0x6Au, 0u);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
								io_write8(boss + 0xBu, 0x10u);
								carry = advance_sprite_scroll(boss);
								io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
								carry = set_object_direction_three(boss);
							}
						}
						else
						{
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
							boss_reset_and_spawn_group(boss, &direction, &action_flags, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
						}
					}
				}
				else if ((action_flags & 0x40u) != 0u)
				{
					direction = (direction & ~0xFFu) | 0xC0u;
					boss_enter_state_six((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2, &carry);
				}
				else if (io_read8(boss + 0x12u) == 7u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
				else if ((action_flags & 0x200u) != 0u)
				{
					r70 = 0x10u;
					expected_direction = 0x10u;
					*p_sprite_index = check_direction_and_reset_timer(expected_direction, *p_sprite_index, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x40u);
					carry = 0u;
					io_write8(boss + 0x25u, 2u);
				}
				else
				{
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					spawn_boss_group_6e_phase(boss, &direction, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction = (direction & ~0xFFFFu) | 0xFE80u;
					r65 = direction;
					boss_projectile_and_vertical_step((uint8_t)direction, boss, &action_flags, p_sprite_index, p_sprite_flags, p_sprite_data, p_source_data_2, &carry);
					io_write8(boss + 0xBu, 0x10u);
					carry = advance_sprite_scroll(boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
					carry = set_object_direction_three(boss);
				}
			}
		}
	}
	*p_direction = direction;
	*p_action_flags = action_flags;
	*p_carry = carry;
}

/* Sets the object's facing direction and animation frame to a third variant, returning zero. */
uint32_t set_object_direction_three(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xC0u);
	io_write8(object + 0x12u, 7u);
	io_write8(object + 0x26u, 0xC0u);
	carry = 0u;
	io_write8(object + 0x25u, 6u);
	return carry;
}

/* Negates the object's x velocity at offset 0x78 and repositions it using the new velocity. */
uint32_t flip_object_x_velocity(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)(0u - io_read16(object + 0x78u));
	r65 = d0;
	carry = set_object_x_position(d0, object);
	t1 = io_read16(object + 0x78u);
	carry = t1 > 0u;
	io_write16(object + 0x78u, 0u - t1);
	return carry;
}

/* Transitions the boss to state 6, spawning its follow-up group and resetting its scroll and position if
   not already in that state. */
void boss_enter_state_six(uint8_t action_id, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;
	uint32_t stack = 0, saved_r65 = 0;

	saved_r65 = r65;
	if ((io_read8(boss + 0x22u) & 2u) != 0u)
	{
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		carry = 0u;
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		r65 = saved_r65;
	}
	else
	{
		if (io_read8(boss + 0x12u) != 7u)
		{
			stack = action_id;
			sprite_index = 9u;
			boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			sprite_index = 0xAu;
			boss_spawn_followup_group(boss, &sprite_index, p_sprite_index, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, &ignored_4, p_source_data_2, &carry);
			io_write16(boss + 0x64u, 6u);
			io_write16(boss + 0x66u, 0x15u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			*p_object_slot = io_read32(boss + 0xDCu);
			io_write16(boss + 0x78u, mem_read16(*p_object_slot + 0x78u) + 0x80u);
			carry = advance_sprite_scroll(boss);
			action_id = (uint8_t)stack;
		}
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
		io_write8(boss + 0x26u, action_id);
		io_write8(boss + 0xCCu, action_id);
		io_write8(boss + 0x25u, 6u);
		io_write8(boss + 0x12u, 7u);
		carry = 0u;
		io_write8(boss + 0xBu, 0x10u);
		r65 = saved_r65;
	}
	*p_carry = carry;
}

/* Reads the boss's timer field, adjusts it, then spawns a boss group facing right using the adjusted
   value as sprite data. */
void spawn_boss_group_from_timer(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = (uint16_t)(io_read16(boss + 0xECu) - 0x22u);
	if (d0 >= 6u)
		d0 = 0u;
	d0 = (uint16_t)(d0 + 0x22u);
	r65 = d0;
	spawn_boss_group_plain(boss, &d0, p_count_out, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	*p_sprite_data = d0;
	boss_group_spawn_facing_right(boss, p_sprite_data, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
}

/* Reads the boss's rotation angle, wraps it into a range, spawns two groups at offset angles, then
   spawns a group facing right. */
void boss_spawn_rotating_group(uint32_t boss, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t action_id = *p_action_id;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;
	uint32_t stack = 0;

	action_id = (action_id & ~0xFFFFu) | io_read16(boss + 0xECu);
	action_id = (action_id & ~0xFFFFu) | (uint16_t)(action_id - 0x22u);
	if ((uint16_t)action_id >= 6u)
		action_id = 0u;
	stack = action_id;
	sprite_index = 1u;
	boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	d0 = (stack & ~0xFFFFu) | (uint16_t)(stack + 0x22u);
	r65 = d0;
	*p_sprite_index = 6u;
	r67 = 6u;
	spawn_boss_group(boss, &d0, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	*p_action_id = d0;
	boss_group_spawn_facing_right(boss, p_action_id, p_followup_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
}

/* Updates the mounted boss each frame, handling dismount, group spawning, sprite loading, facing, and
   vertical movement based on its action flags. */
void boss_horse_rider_update(uint32_t boss, uint32_t *p_direction_flags, uint32_t *p_action_flags, uint32_t *p_facing_state, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t action_flags = *p_action_flags;
	uint32_t facing_state = *p_facing_state;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		direction_flags = (direction_flags & ~0xFFu) | 0xE0u;
		clamp_horse_anim_frame((uint8_t)direction_flags, boss);
		io_write8(boss + 0x12u, 8u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		direction_flags = (direction_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		action_flags = (action_flags & ~0xFFFFu) | (uint16_t)direction_flags;
		r67 = action_flags;
		t1 = direction_flags & 0xE804u;
		carry = 0u;
		direction_flags = (direction_flags & ~0xFFFFu) | t1;
		r65 = direction_flags;
		if (t1 == 0u)
		{
			if ((action_flags & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u)
					boss_turn_and_charge(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					direction_flags = 0u;
					boss_spawn_first_group(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, &ignored, &ignored_2, p_object_slot);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
					}
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
			}
			else if ((action_flags & 0x10u) != 0u)
			{
				if ((action_flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 8u;
					if (t2 != 8u)
					{
						horse_rider_tick_if_dismounted(boss, &direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, &sprite_data, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						direction_flags = (direction_flags & ~0xFFFFu) | 0x143u;
						r65 = direction_flags;
						spawn_boss_group_plain(boss, &direction_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_count_3, &ignored_5, &ignored, &ignored_2, p_object_slot);
						direction_flags = (direction_flags & ~0xFFFFu) | 0x144u;
						r65 = direction_flags;
						boss_group_spawn_facing_left(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_right(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((action_flags & 8u) != 0u)
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)action_flags;
				if ((direction_flags & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 8u)
					{
						t3 = action_flags & 0x200u;
						action_flags = (action_flags & ~0xFFFFu) | t3;
						r67 = action_flags;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0xE0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_attributes, p_count_3, p_object_slot);
							direction_flags = 0xF700E9u;
							r65 = 0xF700E9u;
							boss_group_spawn_with_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
							io_write8(boss + 0x12u, 8u);
						}
					}
					io_write8(boss + 0x26u, 0xE0u);
					io_write8(boss + 0x25u, 7u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 8u && (action_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xE0u);
						spawn_boss_group_from_direction(boss, p_sprite_attributes, p_count_3, p_object_slot);
						direction_flags = 0xF700E9u;
						r65 = 0xF700E9u;
						boss_group_spawn_with_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
						io_write8(boss + 0x12u, 8u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xE0u);
					io_write8(boss + 0x25u, 7u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
				}
			}
			else
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)action_flags;
				t4 = direction_flags & 0x402u;
				direction_flags = (direction_flags & ~0xFFFFu) | t4;
				r65 = direction_flags;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 8u)
						{
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_right(boss);
						}
						else if ((action_flags & 0x200u) != 0u)
						{
							carry = flip_object_x_velocity(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0xE0u);
							carry = 0u;
							io_write8(boss + 0x25u, 7u);
						}
						else
						{
							direction_flags = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							spawn_boss_group_6a_direction(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_right(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
						carry = flip_object_x_velocity(boss);
						carry = turn_object_to_face_right(boss);
					}
				}
				else if ((action_flags & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0x10u);
					direction_flags = (direction_flags & ~0xFFu) | 0xE0u;
					boss_enter_state_six((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
				}
				else if ((action_flags & 0x1000u) != 0u)
				{
					action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
				else if (io_read8(boss + 0x12u) == 8u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
				else if ((action_flags & 0x200u) != 0u)
				{
					facing_state = turn_object_to_face_right_check(facing_state, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0xE0u);
					carry = 0u;
					io_write8(boss + 0x25u, 7u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						action_flags = (action_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &direction_flags, &action_flags, &facing_state, p_sprite_attributes, &sprite_data, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
						facing_state = turn_object_to_face_right_check(facing_state, boss);
					}
					direction_flags = (direction_flags & ~0xFFFFu) | 0xFE80u;
					r65 = direction_flags;
					boss_projectile_and_vertical_step((uint8_t)direction_flags, boss, &action_flags, &facing_state, p_sprite_attributes, p_active_flag, p_object_slot, &carry);
					carry = turn_object_to_face_right(boss);
				}
			}
		}
	}
	*p_direction_flags = direction_flags;
	*p_action_flags = action_flags;
	*p_facing_state = facing_state;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face right. */
uint32_t turn_object_to_face_right(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	io_write8(object + 0xBu, 0x10u);
	return set_object_facing_right(object);
}

/* Sets the object to face right with its standing animation frame and sprite type. */
uint32_t set_object_facing_right(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xE0u);
	io_write8(object + 0x12u, 8u);
	io_write8(object + 0x26u, 0xE0u);
	carry = 0u;
	io_write8(object + 0x25u, 7u);
	return carry;
}

/* Checks whether the object's facing matches the rightward direction and resets its timer if it does
   not. */
uint32_t turn_object_to_face_right_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0x10u;
	expected_direction = 0x10u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Runs the boss's battle state machine, transitioning between dismount, fight, and retreat phases by
   spawning groups, loading sprites, and updating positions. */
void boss_battle_phase_handler(uint32_t boss, uint32_t *p_action_word, uint32_t *p_flags_word, uint32_t *p_direction, uint32_t *p_sprite_attributes, uint32_t *p_timer, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t action_word = *p_action_word;
	uint32_t flags_word = *p_flags_word;
	uint32_t direction = *p_direction;
	uint32_t timer = *p_timer;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		action_word = (action_word & ~0xFFu) | 0x20u;
		clamp_horse_anim_frame((uint8_t)action_word, boss);
		io_write8(boss + 0x12u, 2u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		action_word = (action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
		flags_word = (flags_word & ~0xFFFFu) | (uint16_t)action_word;
		r67 = flags_word;
		t1 = action_word & 0xE804u;
		carry = 0u;
		action_word = (action_word & ~0xFFFFu) | t1;
		r65 = action_word;
		if (t1 == 0u)
		{
			if ((flags_word & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u)
					boss_turn_and_charge(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_word = 0u;
					boss_spawn_first_group(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, &ignored, &ignored_2, p_object_slot);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
					}
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
			}
			else if ((flags_word & 0x10u) != 0u)
			{
				if ((flags_word & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 2u;
					if (t2 != 2u)
					{
						horse_rider_tick_if_dismounted(boss, &action_word, &ignored_3, &ignored_4, p_sprite_attributes, &timer, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						action_word = (action_word & ~0xFFFFu) | 0x143u;
						r65 = action_word;
						spawn_boss_group_plain(boss, &action_word, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_object_slot);
						action_word = (action_word & ~0xFFFFu) | 0x144u;
						r65 = action_word;
						boss_group_spawn_facing_left(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_left(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((flags_word & 8u) != 0u)
			{
				action_word = (action_word & ~0xFFFFu) | (uint16_t)flags_word;
				if ((action_word & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 2u)
					{
						t3 = flags_word & 0x200u;
						flags_word = (flags_word & ~0xFFFFu) | t3;
						r67 = flags_word;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0x20u);
							spawn_boss_group_with_wraparound(boss, p_sprite_attributes, p_active_flag, p_object_slot);
							action_word = 0x10E00FEu;
							r65 = 0x10E00FEu;
							boss_group_spawn_with_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
							io_write8(boss + 0x12u, 2u);
						}
					}
					io_write8(boss + 0x26u, 0x20u);
					io_write8(boss + 0x25u, 1u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 2u && (flags_word & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x20u);
						spawn_boss_group_from_direction(boss, p_sprite_attributes, p_active_flag, p_object_slot);
						action_word = 0x10E00FEu;
						r65 = 0x10E00FEu;
						boss_group_spawn_with_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
						io_write8(boss + 0x12u, 2u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x20u);
					io_write8(boss + 0x25u, 1u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
				}
			}
			else
			{
				action_word = (action_word & ~0xFFFFu) | (uint16_t)flags_word;
				t4 = action_word & 0x402u;
				action_word = (action_word & ~0xFFFFu) | t4;
				r65 = action_word;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 2u)
						{
							carry = horse_rider_update_x_position(boss);
							carry = turn_object_to_face_left(boss);
						}
						else if ((flags_word & 0x200u) != 0u)
						{
							carry = horse_rider_update_x_position(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0x20u);
							carry = 0u;
							io_write8(boss + 0x25u, 1u);
						}
						else
						{
							action_word = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &action_word, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
							spawn_boss_group_6a_direction(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = horse_rider_update_x_position(boss);
							carry = turn_object_to_face_left(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
						carry = horse_rider_update_x_position(boss);
						carry = turn_object_to_face_left(boss);
					}
				}
				else if ((flags_word & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0u);
					action_word = 0x20u;
					r65 = 0x20u;
					boss_enter_state_two((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot, &carry);
				}
				else if ((flags_word & 0x1000u) != 0u)
				{
					flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
				else if (io_read8(boss + 0x12u) == 2u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
				else if ((flags_word & 0x200u) != 0u)
				{
					direction = turn_object_to_face_left_check(direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x20u);
					carry = 0u;
					io_write8(boss + 0x25u, 1u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						flags_word = (flags_word & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						spawn_boss_group_6a_phase(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_word, &flags_word, &direction, p_sprite_attributes, &timer, p_active_flag, p_source_data, p_sprite_table, p_source_data_2, p_object_slot);
						direction = turn_object_to_face_left_check(direction, boss);
					}
					action_word = (action_word & ~0xFFFFu) | 0x180u;
					r65 = action_word;
					boss_projectile_and_vertical_step((uint8_t)action_word, boss, &flags_word, &direction, p_sprite_attributes, p_source_data, p_object_slot, &carry);
					carry = turn_object_to_face_left(boss);
				}
			}
		}
	}
	*p_action_word = action_word;
	*p_flags_word = flags_word;
	*p_direction = direction;
	*p_timer = (*p_timer & 0xFFFF0000u) | (timer & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, sets its animation frame, and turns
   it to face left. */
uint32_t turn_object_to_face_left(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	io_write8(object + 0xBu, 0u);
	return set_object_facing_left(object);
}

/* Sets the object to face left with its standing animation frame and sprite type. */
uint32_t set_object_facing_left(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x20u);
	io_write8(object + 0x12u, 2u);
	io_write8(object + 0x26u, 0x20u);
	carry = 0u;
	io_write8(object + 0x25u, 1u);
	return carry;
}

/* Checks whether the object's facing matches the leftward direction and resets its timer if it does not. */
uint32_t turn_object_to_face_left_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0u;
	expected_direction = 0u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Handles the boss's battle state each frame, dispatching on state flags to run dismount, mount, attack,
   and movement phases while spawning enemy groups and loading sprites. */
void boss_battle_state_handler(uint32_t boss, uint32_t *p_action_data, uint32_t *p_state_flags, uint32_t *p_direction, uint32_t *p_sprite_flags, uint32_t *p_projectile_data, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t action_data = *p_action_data;
	uint32_t state_flags = *p_state_flags;
	uint32_t direction = *p_direction;
	uint32_t projectile_data = *p_projectile_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		action_data = (action_data & ~0xFFu) | 0xA0u;
		clamp_horse_anim_frame((uint8_t)action_data, boss);
		io_write8(boss + 0x12u, 6u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		action_data = (action_data & ~0xFFFFu) | io_read16(boss + 0x22u);
		state_flags = (state_flags & ~0xFFFFu) | (uint16_t)action_data;
		r67 = state_flags;
		t1 = action_data & 0xE804u;
		carry = 0u;
		action_data = (action_data & ~0xFFFFu) | t1;
		r65 = action_data;
		if (t1 == 0u)
		{
			if ((state_flags & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) != 0u)
					update_horse_rider_facing(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					action_data = 0u;
					boss_spawn_first_group(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, p_source_data_2);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_up_with_check(direction, boss);
					}
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
			}
			else if ((state_flags & 0x10u) != 0u)
			{
				if ((state_flags & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 6u;
					if (t2 != 6u)
					{
						horse_rider_tick_if_dismounted(boss, &action_data, &ignored_3, &ignored_4, p_sprite_flags, &projectile_data, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						action_data = (action_data & ~0xFFFFu) | 0x14Bu;
						r65 = action_data;
						spawn_boss_group_plain(boss, &action_data, &ignored_3, &ignored_4, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored, &ignored_2, p_source_data_2);
						action_data = (action_data & ~0xFFFFu) | 0x14Cu;
						r65 = action_data;
						boss_group_spawn_facing_left(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = turn_object_to_face_left_wide(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((state_flags & 8u) != 0u)
			{
				action_data = (action_data & ~0xFFFFu) | (uint16_t)state_flags;
				if ((action_data & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 6u)
					{
						t3 = state_flags & 0x200u;
						state_flags = (state_flags & ~0xFFFFu) | t3;
						r67 = state_flags;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0xA0u);
							spawn_boss_group_with_wraparound(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							action_data = 0xEF00E3u;
							r65 = 0xEF00E3u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 6u);
						}
					}
					io_write8(boss + 0x26u, 0xA0u);
					io_write8(boss + 0x25u, 5u);
					io_write8(boss + 0x32u, 0u);
					carry = flip_object_x_velocity(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 6u && (state_flags & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0xA0u);
						if ((io_read8(boss + 0x23u) & 1u) != 0u)
						{
							spawn_boss_group_wrap_direction(boss, &ignored_6, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							action_data = 0x17F017Fu;
						}
						else
						{
							spawn_boss_group_from_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
							action_data = 0xEF00E3u;
						}
						r65 = action_data;
						boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 6u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0xA0u);
					io_write8(boss + 0x25u, 5u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
				}
			}
			else
			{
				action_data = (action_data & ~0xFFFFu) | (uint16_t)state_flags;
				t4 = action_data & 0x402u;
				action_data = (action_data & ~0xFFFFu) | t4;
				r65 = action_data;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 6u)
						{
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_left_wide(boss);
						}
						else if ((state_flags & 0x200u) != 0u)
						{
							carry = flip_object_x_velocity(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
						else
						{
							action_data = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
							spawn_boss_phase_group(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = flip_object_x_velocity(boss);
							carry = turn_object_to_face_left_wide(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_down_with_check(direction, boss);
						carry = flip_object_x_velocity(boss);
						carry = turn_object_to_face_left_wide(boss);
					}
				}
				else if ((state_flags & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0x10u);
					action_data = (action_data & ~0xFFu) | 0xA0u;
					boss_enter_state_six((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
				}
				else if ((state_flags & 1u) != 0u)
				{
					if ((state_flags & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
					}
					else if (io_read8(boss + 0x2Eu) == 0u)
					{
						io_write16(boss + 0x78u, 0u);
						spawn_boss_group_with_direction(boss, p_sprite_flags, p_sprite_attributes, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0xBu);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							action_data = 0x1850182u;
							r65 = 0x1850182u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0xC0u);
							io_write8(boss + 0x26u, 0xC0u);
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							action_data = 0x1780175u;
							r65 = 0x1780175u;
							boss_group_spawn_with_direction(boss, &action_data, &state_flags, &direction, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0xA0u);
							io_write8(boss + 0x26u, 0xA0u);
							io_write8(boss + 0x25u, 5u);
						}
						io_write8(boss + 0x12u, 6u);
						carry = 0u;
						io_write8(boss + 0xBu, 0x10u);
					}
					else
					{
						io_write8(boss + 0xBu, 0x10u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0xC0u);
							carry = 0u;
							io_write8(boss + 0x25u, 6u);
						}
						else
						{
							io_write8(boss + 0x26u, 0xA0u);
							carry = 0u;
							io_write8(boss + 0x25u, 5u);
						}
					}
				}
				else if ((state_flags & 0x1000u) != 0u)
				{
					state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
					spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
				else if (io_read8(boss + 0x12u) == 6u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
				else if ((state_flags & 0x200u) != 0u)
				{
					direction = set_direction_down_with_check(direction, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0xA0u);
					carry = 0u;
					io_write8(boss + 0x25u, 5u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						state_flags = (state_flags & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &action_data, &state_flags, &direction, p_sprite_flags, &projectile_data, p_sprite_attributes, p_sprite_count, p_active_flag, p_source_data, p_source_data_2);
						direction = set_direction_up_with_check(direction, boss);
					}
					action_data = (action_data & ~0xFFFFu) | 0xFE80u;
					r65 = action_data;
					boss_projectile_and_vertical_step((uint8_t)action_data, boss, &state_flags, &direction, p_sprite_flags, p_sprite_count, p_source_data_2, &carry);
					carry = turn_object_to_face_left_wide(boss);
				}
			}
		}
	}
	*p_action_data = action_data;
	*p_state_flags = state_flags;
	*p_direction = direction;
	*p_projectile_data = (*p_projectile_data & 0xFFFF0000u) | (projectile_data & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the object's sprite scroll, clears its animation flags, and turns it to face left with a wide
   sprite variant. */
uint32_t turn_object_to_face_left_wide(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	return set_object_facing_left_wide(object);
}

/* Sets the object to face left with a wide sprite variant and an extra field value. */
uint32_t set_object_facing_left_wide(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0xA0u);
	io_write8(object + 0x26u, 0xA0u);
	io_write8(object + 0x25u, 5u);
	io_write8(object + 0x12u, 6u);
	carry = 0u;
	io_write8(object + 0xBu, 0x10u);
	return carry;
}

/* Sets the direction to down and checks it against the object's facing, resetting the timer on a
   mismatch. */
uint32_t set_direction_down_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0x10u;
	expected_direction = 0x10u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Runs the boss phase state machine, dispatching on the action flags to spawn enemy groups, load
   sprites, update the horse rider, or transition between attack phases. */
void boss_phase_state_handler(uint32_t boss, uint32_t *p_flags, uint32_t *p_direction, uint32_t *p_state, uint32_t *p_colour, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_sound_data, uint32_t *p_sprite_table, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t flags = *p_flags;
	uint32_t direction = *p_direction;
	uint32_t state = *p_state;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	if (io_read8(boss + 0x2Cu) == 4u)
	{
		flags = (flags & ~0xFFu) | 0x60u;
		clamp_horse_anim_frame((uint8_t)flags, boss);
		io_write8(boss + 0x12u, 4u);
		io_write8(boss + 0x32u, 0u);
		carry = apply_scroll_speed_offset(boss);
	}
	else
	{
		flags = (flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		direction = (direction & ~0xFFFFu) | (uint16_t)flags;
		r67 = direction;
		t1 = flags & 0xE804u;
		carry = 0u;
		flags = (flags & ~0xFFFFu) | t1;
		r65 = flags;
		if (t1 == 0u)
		{
			if ((direction & 0x20u) != 0u)
			{
				if ((io_read8(boss + 0x37u) & 0x40u) == 0u || (io_read8(boss + 0xBu) & 0x10u) == 0u)
					update_horse_rider_facing(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x20u);
					flags = 0u;
					boss_spawn_first_group(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, &ignored, &ignored_2, p_source_data_2);
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						direction = (direction & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
					}
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
			}
			else if ((direction & 0x10u) != 0u)
			{
				if ((direction & 0x200u) == 0u)
				{
					t2 = io_read8(boss + 0x12u);
					carry = t2 < 4u;
					if (t2 != 4u)
					{
						horse_rider_tick_if_dismounted(boss, &flags, &ignored_3, &ignored_4, p_colour, &sprite_count, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2, &carry);
						io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
						flags = (flags & ~0xFFFFu) | 0x14Bu;
						r65 = flags;
						spawn_boss_group_plain(boss, &flags, &ignored_3, &ignored_4, p_colour, p_sprite_data, &ignored_5, &ignored, &ignored_2, p_source_data_2);
						flags = (flags & ~0xFFFFu) | 0x14Cu;
						r65 = flags;
						boss_group_spawn_facing_left(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
						carry = reset_scroll_and_face_right(boss);
						io_write16(boss + 0x7Au, 0u);
						io_write16(boss + 0x78u, 0u);
						carry = 0u;
						io_write16(boss + 0x7Eu, 0u);
						io_write16(boss + 0x7Cu, 0u);
					}
				}
			}
			else if ((direction & 8u) != 0u)
			{
				flags = (flags & ~0xFFFFu) | (uint16_t)direction;
				if ((flags & 0x402u) != 0u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					if (io_read8(boss + 0x12u) != 4u)
					{
						t3 = direction & 0x200u;
						direction = (direction & ~0xFFFFu) | t3;
						r67 = direction;
						if (t3 == 0u)
						{
							io_write8(boss + 0xCCu, 0x60u);
							spawn_boss_group_with_wraparound(boss, p_colour, p_sprite_data, p_source_data_2);
							flags = 0x1160104u;
							r65 = 0x1160104u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0x12u, 4u);
						}
					}
					io_write8(boss + 0x26u, 0x60u);
					io_write8(boss + 0x25u, 3u);
					io_write8(boss + 0x32u, 0u);
					carry = horse_rider_update_x_position(boss);
				}
				else
				{
					if (io_read8(boss + 0x12u) != 4u && (direction & 0x200u) == 0u)
					{
						io_write8(boss + 0xCCu, 0x60u);
						if ((io_read8(boss + 0x23u) & 1u) != 0u)
						{
							spawn_boss_group_wrap_direction(boss, &ignored_6, p_colour, p_sprite_data, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							flags = 0x17C017Cu;
						}
						else
						{
							spawn_boss_group_from_direction(boss, p_colour, p_sprite_data, p_source_data_2);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x101u);
							flags = 0x1160104u;
						}
						r65 = flags;
						boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
						io_write8(boss + 0x12u, 4u);
						io_write8(boss + 0x32u, 4u);
					}
					io_write8(boss + 0x26u, 0x60u);
					io_write8(boss + 0x25u, 3u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
				}
			}
			else
			{
				flags = (flags & ~0xFFFFu) | (uint16_t)direction;
				t4 = flags & 0x402u;
				flags = (flags & ~0xFFFFu) | t4;
				r65 = flags;
				if (t4 != 0u)
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						if (io_read8(boss + 0x12u) == 4u)
						{
							carry = horse_rider_update_x_position(boss);
							carry = reset_scroll_and_face_right(boss);
						}
						else if ((direction & 0x200u) != 0u)
						{
							carry = horse_rider_update_x_position(boss);
							io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 4u);
						}
						else
						{
							flags = 0x14u;
							r65 = 0x14u;
							spawn_boss_group_plain(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
							spawn_boss_phase_group(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
							io_write16(boss + 0x64u, 6u);
							io_write16(boss + 0x66u, 0x15u);
							io_write16(boss + 0x68u, 0u);
							io_write16(boss + 0x6Au, 0u);
							carry = horse_rider_update_x_position(boss);
							carry = reset_scroll_and_face_right(boss);
						}
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
						carry = horse_rider_update_x_position(boss);
						carry = reset_scroll_and_face_right(boss);
					}
				}
				else if ((direction & 0x40u) != 0u)
				{
					io_write8(boss + 0xBu, 0u);
					flags = 0x60u;
					r65 = 0x60u;
					boss_enter_state_two((uint8_t)flags, boss, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
				}
				else if ((direction & 1u) != 0u)
				{
					if ((direction & 0x200u) != 0u)
					{
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0x40u);
							carry = 0u;
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 3u);
						}
					}
					else if (io_read8(boss + 0x2Eu) == 0u)
					{
						io_write16(boss + 0x78u, 0u);
						spawn_boss_group_with_direction(boss, p_colour, p_sprite_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0xBu);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							flags = 0x1850182u;
							r65 = 0x1850182u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0x40u);
							io_write8(boss + 0x26u, 0x40u);
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							flags = 0x1780175u;
							r65 = 0x1780175u;
							boss_group_spawn_with_direction(boss, &flags, &direction, &state, p_colour, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2, &carry);
							io_write8(boss + 0xCCu, 0x60u);
							io_write8(boss + 0x26u, 0x60u);
							io_write8(boss + 0x25u, 3u);
						}
						io_write8(boss + 0x12u, 4u);
						carry = 0u;
						io_write8(boss + 0xBu, 0u);
					}
					else
					{
						io_write8(boss + 0xBu, 0u);
						if ((unk_104300 != 5u || (unk_1060AD & 1u) != 0u) && (io_read8(boss + 0x36u) & 8u) == 0u)
						{
							io_write8(boss + 0x26u, 0x40u);
							carry = 0u;
							io_write8(boss + 0x25u, 2u);
						}
						else
						{
							io_write8(boss + 0x26u, 0x60u);
							carry = 0u;
							io_write8(boss + 0x25u, 3u);
						}
					}
				}
				else if ((direction & 0x1000u) != 0u)
				{
					direction = (direction & ~0xFFu) | (r67 & 0xFFu);
					boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
					spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
					io_write16(boss + 0x64u, 6u);
					io_write16(boss + 0x66u, 0x15u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x32u, 4u);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
				else if (io_read8(boss + 0x12u) == 4u)
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
				else if ((direction & 0x200u) != 0u)
				{
					state = set_direction_up_with_check(state, boss);
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x100u);
					io_write8(boss + 0x26u, 0x60u);
					carry = 0u;
					io_write8(boss + 0x25u, 4u);
				}
				else
				{
					if (io_read8(boss + 0x2Cu) != 0u)
					{
						direction = (direction & ~0xFFu) | (r67 & 0xFFu);
						boss_load_sprites_or_spawn(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						spawn_boss_group_72_phase(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						io_write16(boss + 0x64u, 6u);
						io_write16(boss + 0x66u, 0x15u);
						io_write16(boss + 0x68u, 0u);
						io_write16(boss + 0x6Au, 0u);
						io_write8(boss + 0x32u, 4u);
						io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x80u);
					}
					else
					{
						load_boss_sprites_set_state(boss, &flags, &direction, &state, p_colour, &sprite_count, p_sprite_data, p_sound_data, p_sprite_table, p_source_data, p_source_data_2);
						state = set_direction_up_with_check(state, boss);
					}
					flags = (flags & ~0xFFFFu) | 0x180u;
					r65 = flags;
					boss_projectile_and_vertical_step((uint8_t)flags, boss, &direction, &state, p_colour, p_sound_data, p_source_data_2, &carry);
					carry = reset_scroll_and_face_right(boss);
				}
			}
		}
	}
	*p_flags = flags;
	*p_direction = direction;
	*p_state = state;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the sprite scroll, clears the object's animation flags, and sets it to face right with a wide
   sprite. */
uint32_t reset_scroll_and_face_right(uint32_t object)
{
	uint32_t carry = 0;

	carry = advance_sprite_scroll(object);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x101u);
	return set_object_facing_right_wide(object);
}

/* Sets the object to face right with a wide sprite variant and clears the extra field. */
uint32_t set_object_facing_right_wide(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xCCu, 0x60u);
	io_write8(object + 0x26u, 0x60u);
	io_write8(object + 0x25u, 3u);
	io_write8(object + 0x12u, 4u);
	carry = 0u;
	io_write8(object + 0xBu, 0u);
	return carry;
}

/* Sets the direction to up and checks it against the object's facing, resetting the timer on a mismatch. */
uint32_t set_direction_up_with_check(uint32_t direction, uint32_t object)
{
	uint8_t expected_direction = 0;

	r70 = 0u;
	expected_direction = 0u;
	direction = check_direction_and_reset_timer(expected_direction, direction, object);
	return direction;
}

/* Picks a sprite animation offset and row height from the sprite's flags and writes them back. */
void set_sprite_size_and_offset(uint32_t *p_animation_offset, uint32_t *p_size_and_flags)
{
	uint16_t animation_offset = (uint16_t)*p_animation_offset;
	uint16_t size_and_flags = 0;
	uint32_t d0 = 0;

	if ((animation_offset & 0x2000u) != 0u)
	{
		size_and_flags = 0x20u;
		d0 = 0u;
		r65 = 0u;
	}
	else if ((animation_offset & 1u) != 0u)
	{
		size_and_flags = 0x20u;
		d0 = 0x32u;
		r65 = 0x32u;
	}
	else if ((animation_offset & 0x402u) != 0u)
	{
		size_and_flags = 0x1Au;
		d0 = 0x34u;
		r65 = 0x34u;
	}
	else
	{
		size_and_flags = 0x20u;
		d0 = 0x2Fu;
		r65 = 0x2Fu;
	}
	*p_animation_offset = d0;
	*p_size_and_flags = (*p_size_and_flags & 0xFFFF0000u) | size_and_flags;
}

/* Steps the horse rider through its states, entering the scene, spawning its boss group, or
   transitioning phases based on the state flags. */
void horse_rider_advance_state(uint32_t horse_rider, uint32_t *p_state_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t state_flags = *p_state_flags;
	uint32_t animation_link = *p_animation_link;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	state_flags = (state_flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((state_flags & 0x2000u) != 0u)
		horse_rider_enter_state(horse_rider, &state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &animation_link, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, &carry);
	else
	{
		carry = 0u;
		if (io_read8(horse_rider + 0xAu) != 0u)
			r65 = state_flags;
		else
		{
			io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x300u);
			io_write8(horse_rider + 0x2Eu, 0u);
			io_write8(horse_rider + 0x2Cu, 0u);
			if ((state_flags & 1u) != 0u)
			{
				if ((io_read8(horse_rider + 0x70u) & 0xFu) != 8u)
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~1u);
					carry = advance_sprite_scroll(horse_rider);
					boss_spawn_with_facing(horse_rider, &state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data);
					horse_rider_load_sprites(horse_rider, &state_flags, &animation_link, &ignored, &ignored_2, p_spawn_data);
					select_boss_group_facing_direction(horse_rider, &state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
					io_write16(horse_rider + 0xD6u, 0x78u);
					io_write8(horse_rider + 0x75u, 0u);
					io_write8(horse_rider + 0x2Cu, 0u);
					carry = 0u;
					io_write8(horse_rider + 0x12u, 0u);
					skip_horse_rider_substate();
				}
				else
				{
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~1u);
					carry = advance_sprite_scroll(horse_rider);
					boss_spawn_phase_transition(horse_rider, &state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &animation_link, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, &carry);
				}
			}
			else if ((state_flags & 0x402u) == 0u)
			{
				io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~1u);
				carry = advance_sprite_scroll(horse_rider);
				boss_spawn_with_facing(horse_rider, &state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data);
				horse_rider_load_sprites(horse_rider, &state_flags, &animation_link, &ignored, &ignored_2, p_spawn_data);
				select_boss_group_facing_direction(horse_rider, &state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
				io_write16(horse_rider + 0xD6u, 0x78u);
				io_write8(horse_rider + 0x75u, 0u);
				io_write8(horse_rider + 0x2Cu, 0u);
				carry = 0u;
				io_write8(horse_rider + 0x12u, 0u);
				skip_horse_rider_substate();
			}
			else
			{
				boss_group_spawner(horse_rider, &state_flags, &ignored_3, &ignored_4, p_sprite_attributes, p_active_flag, &ignored_5, &ignored, &ignored_2, p_spawn_data, &carry);
				carry = advance_sprite_scroll(horse_rider);
				horse_rider_load_sprites(horse_rider, &state_flags, &animation_link, &ignored, &ignored_2, p_spawn_data);
				select_boss_group_facing_direction(horse_rider, &state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
				io_write16(horse_rider + 0xD6u, 0x78u);
				io_write8(horse_rider + 0x75u, 0u);
				io_write8(horse_rider + 0x2Cu, 0u);
				carry = 0u;
				io_write8(horse_rider + 0x12u, 0u);
				skip_horse_rider_substate();
			}
		}
	}
	*p_state_flags = state_flags;
	*p_animation_link = (*p_animation_link & 0xFFFF0000u) | (animation_link & 0xFFFFu);
	*p_carry = carry;
}

/* Enters the horse rider into the scene, clearing state flags, loading sprites, and spawning the boss
   group. */
void horse_rider_enter_state(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t spawn_result = *p_spawn_result;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x301u);
	io_write8(horse_rider + 0x2Eu, 0u);
	io_write8(horse_rider + 0x2Cu, 0u);
	horse_rider_load_sprites(horse_rider, p_sprite_index, &spawn_result, &ignored, &ignored_2, p_spawn_data);
	select_boss_group_facing_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
	io_write16(horse_rider + 0xD6u, 0x78u);
	io_write8(horse_rider + 0x75u, 0u);
	io_write8(horse_rider + 0x2Cu, 0u);
	carry = 0u;
	io_write8(horse_rider + 0x12u, 0u);
	skip_horse_rider_substate();
	*p_spawn_result = (*p_spawn_result & 0xFFFF0000u) | (spawn_result & 0xFFFFu);
	*p_carry = carry;
}

/* Updates the boss's phase timer, applies movement speed and direction to the sub-object, then spawns a
   boss group from the table or from a fixed data table depending on the phase flag. */
void boss_update_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0, t2 = 0;

	a1 = io_read32(boss + 0xDCu);
	t1 = mem_read8(a1 + 0x31u);
	carry = t1 < 2u;
	if (t1 == 2u)
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x200u);
		sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0xF5u);
		io_write8(boss + 0x26u, io_read8(boss + 0x26u) + sprite_index);
		t2 = io_read8(boss + 0xCCu);
		carry = (uint8_t)(t2 + sprite_index) < t2;
		extend = carry;
		io_write8(boss + 0xCCu, t2 + sprite_index);
		sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0xF3u);
		if ((uint8_t)sprite_index == io_read8(boss + 0xCCu))
			io_write8(boss + 0xF5u, 0u);
		sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0xCCu);
		mem_write8(a1 + 0x26u, sprite_index);
		mem_write8(a1 + 0xA6u, sprite_index);
		mem_write8(a1 + 0x126u, sprite_index);
		mem_write8(a1 + 0x13u, 0u);
		mem_write8(a1 + 0x16u, 0u);
		sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0xFFu);
		sprite_index = sprite_index & ~0xFFFCu;
		*p_y_position = m68k_shift(M68K_LSL, 1u, (uint8_t)sprite_index, extend, 8);
		mem_write8(a1 + 0x34u, *p_y_position);
		sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0x70u);
		if ((sprite_index & 0x10u) == 0u)
			spawn_boss_group_with_phase_data(boss, &sprite_index, p_y_position, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		else
		{
			mem_write8(a1 + 0x31u, mem_read8(a1 + 0x31u) + 1u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x200u);
			sprite_index = (sprite_index & ~0xFFu) | io_read8(boss + 0xCCu);
			sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 2);
			sprite_index = sprite_index & ~0xFFC3u;
			a1 = data_0546f8_ADDRESS + (uint16_t)sprite_index;
			sprite_index = (sprite_index & ~0xFFFFu) | DATA16(a1);
			set_sprite_flip_priority((uint16_t)sprite_index, boss);
			sprite_index = (sprite_index & ~0xFFFFu) | DATA16(a1 + 2u);
			boss_spawn_first_group(boss, &sprite_index, p_y_position, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			boss_group_spawn_facing_right(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
			io_write8(boss + 0x75u, io_read8(boss + 0x75u) + 1u);
			carry = 0u;
			io_write8(boss + 0x34u, 4u);
		}
	}
	*p_sprite_index = sprite_index;
	*p_carry = carry;
}

/* Advances a sprite's frame counter, reloading the animation offset when the frame expires. */
void update_sprite_frame_timer(uint32_t sprite, uint32_t *p_animation_offset, uint32_t *p_carry)
{
	uint32_t animation_offset = *p_animation_offset;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;
	uint8_t d0 = 0;
	uint16_t d0_2 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	carry = 0u;
	if (io_read8(sprite + 0xAu) == 0u)
	{
		io_write16(sprite + 0x22u, io_read16(sprite + 0x22u) & ~0x200u);
		a1 = io_read32(sprite + 0xDCu);
		t1 = mem_read8(a1 + 0x31u);
		carry = t1 < 2u;
		if (t1 == 2u)
		{
			d0 = io_read8(sprite + 0xF5u);
			io_write8(sprite + 0x26u, io_read8(sprite + 0x26u) + d0);
			t2 = io_read8(sprite + 0xCCu);
			carry = (uint8_t)(t2 + d0) < t2;
			extend = carry;
			io_write8(sprite + 0xCCu, t2 + d0);
			if (io_read8(sprite + 0xF3u) == io_read8(sprite + 0xCCu))
				io_write8(sprite + 0xF5u, 0u);
			d0 = io_read8(sprite + 0xCCu);
			mem_write8(a1 + 0x26u, d0);
			mem_write8(a1 + 0xA6u, d0);
			mem_write8(a1 + 0x126u, d0);
			mem_write8(a1 + 0x13u, 0u);
			mem_write8(a1 + 0x16u, 0u);
			d0_2 = io_read8(sprite + 0xFFu) & 3u;
			r65 = d0_2;
			animation_offset = m68k_shift(M68K_LSL, 1u, d0_2, extend, 8);
			r67 = animation_offset;
			mem_write8(a1 + 0x34u, animation_offset);
			t3 = io_read8(sprite + 0x34u);
			carry = t3 == 0u;
			io_write8(sprite + 0x34u, t3 - 1u);
			if (t3 == 1u)
			{
				t4 = io_read8(sprite + 0x75u);
				carry = t4 == 0u;
				io_write8(sprite + 0x75u, t4 - 1u);
			}
		}
	}
	*p_animation_offset = animation_offset;
	*p_carry = carry;
}

/* Resets a sprite's frame timer to forty-eight and its secondary timer to thirteen. */
void reset_sprite_frame_timers(uint32_t sprite)
{
	io_write8(sprite + 0x75u, 0xDu);
	io_write8(sprite + 0x34u, 0x30u);
}

/* Decrements a sprite's frame timer by one and reloads the secondary timer when it expires. */
void decrement_sprite_frame_timer(uint32_t sprite)
{
	uint8_t t1 = 0;

	t1 = io_read8(sprite + 0x34u);
	io_write8(sprite + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(sprite + 0x75u, io_read8(sprite + 0x75u) + 1u);
}

/* Sets a sprite's frame timer to sixteen and increments its secondary timer by one. */
void set_sprite_frame_timer_short(uint32_t sprite)
{
	io_write8(sprite + 0x34u, 0x10u);
	io_write8(sprite + 0x75u, io_read8(sprite + 0x75u) + 1u);
}

/* Decrements the boss's spawn countdown; when it reaches zero, spawns a new boss group facing right and
   advances the boss's group counter. */
void boss_group_spawn_next(uint32_t boss, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		set_player_default_state();
	else
	{
		io_write8(boss + 0x75u, io_read8(boss + 0x75u) + 1u);
		sprite_index = 0x35u;
		if (io_read8(boss + 0x20u) == 3u && unk_104300 == 4u)
			sprite_index = 0x76u;
		boss_spawn_first_group(boss, &sprite_index, p_y_position, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
		boss_group_spawn_facing_right(boss, &ignored_6, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_object_slot, &carry);
	}
}

/* Starts a countdown delay on the object by setting its timer, or resets to the default state if the
   object is already inactive. */
void start_object_delay(uint32_t object)
{
	if (io_read8(object + 0xAu) != 0u)
	{
		set_player_default_state();
		return;
	}
	io_write8(object + 0x34u, 0x20u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Decrements the object's countdown timer each frame and resets to the default state when it expires,
   setting a global flag on the last tick. */
void tick_rider_timer_countdown(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		set_player_default_state();
		return;
	}
	unk_104309 = 1u;
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	set_player_default_state();
}

/* Empty function; does nothing. */
void set_player_default_state(void)
{
}

/* Looks up a sound number from the object's direction byte using the player_sounds table and plays it. */
void play_player_sounds_table(uint32_t object)
{
	uint8_t sound_byte = 0;

	sound_byte = (uint8_t)TABLE16(player_sounds, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(object + 0x20u) << 1));
	queue_or_play_sound(sound_byte, 0u);
}

/* Reads the player's fire button from the input byte (or from the combined state when in a special mode)
   and calls the fire handler with the matching action table to process the fire input. */
void check_player_fire_input(uint32_t *p_buttons, uint32_t *p_fire_state, uint32_t *p_shot_data, uint32_t *p_extra, uint32_t *p_extra2, uint32_t *p_extra3, uint32_t *p_object, uint32_t *p_extra4, uint32_t *p_extra5)
{
	uint32_t buttons = *p_buttons;
	uint32_t object = *p_object;
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (io_read8(object + 0x35u) == 3u)
	{
		buttons = (buttons & ~0xFFu) | io_read8(object + 0x71u);
		if ((buttons & 0x20u) != 0u)
		{
			io_write8(object + 0x12u, 0u);
			io_write16(object + 0x22u, io_read16(object + 0x22u) & 0xB3FDu);
			if ((io_read8(object + 0x2Cu) != 4u && io_read8(object + 0x2Eu) == 0u) || (io_read8(object + 0x22u) & 2u) == 0u)
			{
				if ((io_read8(object + 0x23u) & 0x10u) == 0u)
				{
					if ((io_read8(object + 0x23u) & 0x20u) == 0u)
						action_table = code_table_054b66_ADDRESS;
					else
						action_table = code_table_054be6_ADDRESS;
				}
				else
					action_table = code_table_054ba6_ADDRESS;
				buttons = (buttons & ~0xFFu) | io_read8(object + 0x70u);
				run_object_action_dispatch(action_table, &buttons, p_fire_state, p_shot_data, p_extra, p_extra2, &ignored, p_extra3, &object, &ignored_2, p_extra4, p_extra5, &carry);
			}
		}
	}
	else
	{
		buttons = (buttons & ~0xFFFFu) | io_read16(object + 0x22u);
		t1 = buttons & 0xCC06u;
		buttons = (buttons & ~0xFFFFu) | t1;
		if (t1 == 0u && (unk_104302 & 0x80u) == 0u)
		{
			buttons = (buttons & ~0xFFu) | io_read8(object + 0x71u);
			if ((buttons & 0x20u) != 0u)
			{
				if ((io_read8(object + 0x2Cu) != 4u && io_read8(object + 0x2Eu) == 0u) || (io_read8(object + 0x22u) & 2u) == 0u)
				{
					if ((io_read8(object + 0x23u) & 0x10u) == 0u)
					{
						if ((io_read8(object + 0x23u) & 0x20u) == 0u)
							action_table = code_table_054b66_ADDRESS;
						else
							action_table = code_table_054be6_ADDRESS;
					}
					else
						action_table = code_table_054ba6_ADDRESS;
					buttons = (buttons & ~0xFFu) | io_read8(object + 0x70u);
					run_object_action_dispatch(action_table, &buttons, p_fire_state, p_shot_data, p_extra, p_extra2, &ignored, p_extra3, &object, &ignored_2, p_extra4, p_extra5, &carry);
				}
			}
		}
	}
	*p_buttons = buttons;
	*p_object = object;
}

/* Reads the object's action byte from the action table and dispatches to the matching handler, passing
   through the object, sprite data and carry. */
void run_object_action_dispatch(uint32_t action_table, uint32_t *p_state_word, uint32_t *p_action_word, uint32_t *p_scroll_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_object, uint32_t *p_object_slot, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t state_word = *p_state_word;
	uint32_t action_word = *p_action_word;
	uint32_t object = *p_object;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;

	for (;;)
	{
		state_word = state_word & ~0xFFF0u;
		carry = (uint16_t)state_word >> 14;
		extend = carry;
		state_word = (state_word & ~0xFFFFu) | (uint16_t)(state_word << 2);
		action_table = mem_read32(action_table + (uint16_t)state_word);
		switch (action_table)
		{
		case run_horse_rider_state_handler_ADDRESS:
			run_horse_rider_state_handler(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_update_state_ADDRESS:
			r65 = state_word;
			boss_update_state(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_group_entry_ADDRESS:
			boss_spawn_group_entry(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_boss_state_ADDRESS:
			r65 = state_word;
			update_boss_state(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_group_with_action_ADDRESS:
			action_word = r67 & 0xFFu;
			boss_spawn_group_with_action(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_first_group_with_action_ADDRESS:
			action_word = (action_word & ~0xFFu) | (r67 & 0xFFu);
			boss_spawn_first_group_with_action(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_mounted_or_foot_group_ADDRESS:
			boss_spawn_mounted_or_foot_group(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_secondary_group_ADDRESS:
			boss_spawn_secondary_group(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_enter_attack_state_ADDRESS:
			boss_enter_attack_state(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_horse_rider_mount_ADDRESS:
			r65 = state_word;
			update_horse_rider_mount(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_boss_group_with_screen_trigger_ADDRESS:
			r65 = state_word;
			update_boss_group_with_screen_trigger(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_boss_group_variant_with_linked_ADDRESS:
			update_boss_group_variant_with_linked(&state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case handle_horse_rider_frame_ADDRESS:
			handle_horse_rider_frame(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_update_state_ADDRESS:
			horse_rider_update_state(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_horse_rider_action_ADDRESS:
			boss_horse_rider_action(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_rider_combat_update_ADDRESS:
			boss_rider_combat_update(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_update_state_machine_ADDRESS:
			boss_update_state_machine(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_horse_rider_update_ADDRESS:
			boss_horse_rider_update(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_battle_phase_handler_ADDRESS:
			boss_battle_phase_handler(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_battle_state_handler_ADDRESS:
			boss_battle_state_handler(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_phase_state_handler_ADDRESS:
			boss_phase_state_handler(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_clear_active_flag_ADDRESS:
			r65 = state_word;
			horse_rider_clear_active_flag(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case clear_horse_rider_action_state_ADDRESS:
			r65 = state_word;
			clear_horse_rider_action_state();
			break;
		case horse_rider_update_if_idle_ADDRESS:
			r65 = state_word;
			horse_rider_update_if_idle(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_horse_rider_timers_ADDRESS:
			r65 = state_word;
			update_horse_rider_timers(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_process_state_ADDRESS:
			r65 = state_word;
			horse_rider_process_state(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_increment_wave_and_spawn_ADDRESS:
			r65 = state_word;
			boss_increment_wave_and_spawn(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_spawn_group_ADDRESS:
			r65 = state_word;
			horse_rider_spawn_group(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_wait_or_spawn_next_wave_ADDRESS:
			r65 = state_word;
			boss_wait_or_spawn_next_wave(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_transition_check_ADDRESS:
			r65 = state_word;
			horse_rider_transition_check(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_mount_rider_ADDRESS:
			r65 = state_word;
			horse_rider_mount_rider(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_enter_state_ADDRESS:
			boss_enter_state(object, extend, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case horse_rider_advance_state_ADDRESS:
			horse_rider_advance_state(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_update_phase_ADDRESS:
			r65 = state_word;
			boss_update_phase(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_sprite_frame_timer_ADDRESS:
			r65 = state_word;
			update_sprite_frame_timer(object, &action_word, &carry);
			break;
		case run_object_action_dispatch_ADDRESS:
			continue;
		case set_walk_state_with_action_ADDRESS:
			r65 = state_word;
			carry = set_walk_state_with_action(object);
			break;
		case horse_rider_spawn_dispatch_ADDRESS:
			r65 = state_word;
			horse_rider_spawn_dispatch(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_enter_right_no_scroll_ADDRESS:
			boss_enter_right_no_scroll(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_stage_enter_right_ADDRESS:
			r65 = state_word;
			boss_stage_enter_right(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case start_object_idle_state_ADDRESS:
			r65 = state_word;
			carry = start_object_idle_state(object);
			break;
		case boss_reappear_setup_group_ADDRESS:
			boss_reappear_setup_group(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_riders_if_ready_ADDRESS:
			r65 = state_word;
			boss_spawn_riders_if_ready(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_spawn_riders_with_flags_ADDRESS:
			boss_spawn_riders_with_flags(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case set_direction_two_and_spawn_ADDRESS:
			set_direction_two_and_spawn(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case set_facing_left_and_spawn_ADDRESS:
			set_facing_left_and_spawn(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case spawn_riders_with_direction_check_ADDRESS:
			spawn_riders_with_direction_check(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case set_direction_three_and_spawn_ADDRESS:
			set_direction_three_and_spawn(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case set_facing_right_and_spawn_ADDRESS:
			set_facing_right_and_spawn(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_check_right_reappear_ADDRESS:
			boss_check_right_reappear(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_face_right_enter_ADDRESS:
			boss_face_right_enter(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_check_left_reappear_ADDRESS:
			boss_check_left_reappear(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case boss_face_left_reappear_ADDRESS:
			boss_face_left_reappear(object, &state_word, &action_word, p_scroll_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_boss_sprite_and_movement_ADDRESS:
			r65 = state_word;
			update_boss_sprite_and_movement(&state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &object, p_object_slot, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case load_stage_scroll_sprite_ADDRESS:
			r65 = state_word;
			load_stage_scroll_sprite(object, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case clear_boss_records_on_end_ADDRESS:
			r65 = state_word;
			clear_boss_records_on_end(object, &state_word, &action_word, &carry);
			break;
		case update_scroll_object_position_ADDRESS:
			r65 = state_word;
			update_scroll_object_position(object, p_sprite_count, &carry);
			break;
		case update_stage_scroll_sprite_ADDRESS:
			update_stage_scroll_sprite(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_wave_object_state_ADDRESS:
			r65 = state_word;
			update_wave_object_state(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_data_table, p_tile_pattern_table, &carry);
			break;
		case update_boss_sprite_projectile_ADDRESS:
			r65 = state_word;
			update_boss_sprite_projectile(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &carry);
			break;
		case update_timed_boss_projectile_ADDRESS:
			r65 = state_word;
			update_timed_boss_projectile(object, &state_word, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_object_slot, &carry);
			break;
		case update_boss_sprite_child_ADDRESS:
			r65 = state_word;
			update_boss_sprite_child(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &carry);
			break;
		case update_boss_projectile_position_ADDRESS:
			r65 = state_word;
			update_boss_projectile_position(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_pattern_table, &carry);
			break;
		case update_boss_projectile_ADDRESS:
			r65 = state_word;
			update_boss_projectile(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, p_tile_pattern_table, &carry);
			break;
		case update_scaled_boss_projectile_ADDRESS:
			r65 = state_word;
			update_scaled_boss_projectile(object, &state_word, p_scroll_flags, p_sprite_index, p_sprite_flags, p_sprite_count, p_sprite_attributes, &carry);
			break;
		}
		break;
	}
	*p_state_word = state_word;
	*p_action_word = action_word;
	*p_object = object;
	*p_carry = carry;
}

/* Sets the object's state byte to 1 and its action byte to 0x19, putting the object into a walking or
   running state. */
uint32_t set_walk_state_with_action(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x13u, 1u);
	carry = 0u;
	io_write8(object + 0x35u, 0x19u);
	return carry;
}

/* Dispatches the horse rider's spawn: calls spawn_and_reset when the rider is busy, otherwise delegates
   to the next handler. */
void horse_rider_spawn_dispatch(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(horse_rider + 0x36u) & 2u) == 0u)
		boss_spawn_riders_if_ready(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	else
		boss_group_spawn_and_reset(horse_rider, p_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	*p_carry = carry;
}

/* If the boss is not busy, clears its throw state and spawns a group with scroll, resetting combat
   state; otherwise sets a long cooldown timer. */
void boss_group_spawn_and_reset(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 8u) == 0u)
	{
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
		{
			io_write8(boss + 0x6Du, 0u);
			io_write8(boss + 0x35u, 4u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x800u);
			io_write16(boss + 0x7Au, 0u);
			io_write16(boss + 0x78u, 0u);
			boss_group_spawn_and_scroll(boss, p_sprite_index, p_y_position, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_pattern, p_source_data, p_carry_data, p_sound_data);
			carry = reset_object_combat_state(boss);
		}
		else
		{
			carry = 0u;
			io_write8(boss + 0x35u, 0x1Bu);
		}
	}
	*p_carry = carry;
}

/* Clears specific bits in the object's state flags, resets the attack counter and related fields when
   the counter reaches zero, and clears the object's throw flag. */
uint32_t reset_object_combat_state(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0xEDFFu);
	t1 = io_read8(object + 0x2Eu) & 0x7Fu;
	io_write8(object + 0x2Eu, t1);
	if (t1 == 0u)
	{
		io_write8(object + 0x2Cu, 0u);
		io_write16(object + 0xC6u, 0u);
		io_write16(object + 0xC4u, 0u);
	}
	carry = 0u;
	io_write8(object + 0x75u, 0u);
	return carry;
}

/* Resets the scroll index to one and calls boss_enter_right to set the boss entering from the right. */
void boss_enter_right_no_scroll(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_index = 0u;
	r70 = (r70 & ~0xFFu) | 1u;
	boss_reappear_center_right(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Advances the boss's scroll and enters from the right, spawning a rider group when the boss is off
   screen, or re-entering from the left when the boss is on screen. */
void boss_stage_enter_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		io_write8(boss + 0x26u, 0x80u);
		io_write8(boss + 0x25u, 4u);
	}
	else if ((io_read8(boss + 0x22u) & 2u) == 0u)
	{
		carry = advance_sprite_scroll(boss);
		io_write8(boss + 0x26u, 0x80u);
		io_write8(boss + 0x25u, 4u);
	}
	t1 = unk_104300;
	carry = t1 < 3u;
	if ((t1 != 3u || (io_read8(boss + 0x36u) & 0x10u) == 0u) && (io_read8(boss + 0x36u) & 4u) == 0u)
	{
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
			boss_spawn_riders_if_ready(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		else if ((io_read8(boss + 0x22u) & 2u) == 0u)
			boss_enter_right(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		else
		{
			carry = 0u;
			io_write8(boss + 0x35u, 0x1Du);
		}
	}
	else
		boss_stage_enter_left(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Clears the boss's throw timers and enters from the left, spawning a rider group when the boss is off
   screen or re-entering from the right when it is on screen. */
void boss_stage_enter_left(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
		boss_spawn_riders_if_ready(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	else
	{
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
			boss_enter_left(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
		else
		{
			carry = 0u;
			io_write8(boss + 0x35u, 0x1Cu);
		}
	}
	*p_carry = carry;
}

/* Sets the boss's state for entering from the left, then calls boss_stage_enter_action and
   reset_object_combat_state. */
void boss_enter_left(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(boss + 0x35u, 8u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x4000u);
	io_write16(boss + 0xB4u, 0x300u);
	io_write16(boss + 0xACu, io_read16(boss + 0x54u) - 0x18u);
	io_write8(boss + 0xE5u, 1u);
	boss_stage_enter_action(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	carry = reset_object_combat_state(boss);
	*p_carry = carry;
}

/* Sets the object's state byte to 1 and its action byte to 0x17, putting the object into an idle or
   standing state. */
uint32_t start_object_idle_state(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0x13u, 1u);
	carry = 0u;
	io_write8(object + 0x35u, 0x17u);
	return carry;
}

/* Sets the object's direction count at offset 0x38 based on a flag bit, adjusts the object's size and
   flip flags at offsets 3 and 6 depending on another flag, and returns the size value. */
uint32_t set_object_direction_and_size(uint16_t flags, uint32_t object)
{
	uint8_t d6 = 0;
	uint32_t d0 = 0;

	d0 = 1u;
	if ((flags & 0x100u) != 0u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x38u, d0);
	io_write8(object + 3u, io_read8(object + 3u) & 0xCFu);
	d0 = 0x20u;
	d6 = 0x10u;
	if ((flags & 0x800u) != 0u)
	{
		d0 = 8u;
		d6 = 0x20u;
	}
	io_write8(object + 6u, d0);
	io_write8(object + 3u, io_read8(object + 3u) | d6);
	return d0;
}

/* Sets the boss's active flag, fetches the scroll tile line, sets direction and size, then resets the
   rider when the timer reaches one. */
void boss_fetch_scroll_and_reset_rider(uint32_t boss, uint32_t *p_size, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_tile_pattern_table)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, scroll_offset = 0;
	uint8_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	scroll_offset = 0u;
	d7 = io_read16(boss + 0xAEu);
	fetch_scroll_line_full_scroll_layer(boss, p_size, p_direction_word, p_sprite_attributes, p_tile_offset, &scroll_offset, &d7, &ignored, p_tile_pattern_table, &carry);
	if (carry)
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + d7);
	*p_direction_word = (*p_direction_word & ~0xFF00u) | (r74 & 0xFF00u);
	*p_size = set_object_direction_and_size((uint16_t)*p_direction_word, boss);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		return;
	}
	unk_106118 &= 0xEFu;
	clear_object_velocities(boss);
	boss_spawn_group_and_reset_rider(boss, p_size, p_spawn_flags, p_direction_word, p_sprite_attributes, p_tile_pattern_table);
}

/* Spawns the boss horse rider at the start of a stage, setting up its initial sprite group, scroll
   position, direction and size. */
void spawn_boss_rider_entry(uint32_t spawn_flags, uint32_t action_data, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_spawn_flags_out, uint32_t *p_sprite_attributes, uint32_t *p_count_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t spawn_flags_out = *p_spawn_flags_out;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t d3 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, scroll_flags = 0, scroll_offset = 0, sprite_index = 0;

	if ((unk_106119 & 0x20u) == 0u)
	{
		io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDF78u);
		clear_object_velocities(boss_rider);
		*p_spawn_flags_out = d3;
		boss_rider_simple_spawn(boss_rider, p_action_index, p_sprite_index, p_spawn_flags_out, p_sprite_attributes, p_source_data);
		return;
	}
	run_horse_rider_action_step(action_data, p_action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &spawn_flags, &boss_rider, &ignored);
	io_write8(boss_rider + 0xBu, 0x10u);
	io_write8(boss_rider + 0x25u, 6u);
	io_write8(boss_rider + 0x26u, 0xC0u);
	io_write8(boss_rider + 0xCCu, 0xC0u);
	carry = advance_sprite_scroll(boss_rider);
	sprite_index = 0u;
	boss_spawn_first_group(boss_rider, &sprite_index, p_sprite_index, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored);
	if (io_read8(boss_rider + 0x2Cu) == 0u)
	{
		sprite_index = 0x24u;
		boss_spawn_followup_group(boss_rider, &sprite_index, p_sprite_index, &d3, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data, &carry);
	}
	else
	{
		io_write8(boss_rider + 0x75u, 8u);
		boss_spawn_and_next_wave(boss_rider, &ignored_7, p_sprite_index, &d3, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data, &carry);
	}
	io_write16(boss_rider + 0x78u, 0xFE80u);
	io_write8(boss_rider + 0x35u, io_read8(boss_rider + 0x35u) + 1u);
	io_write8(boss_rider + 0x12u, 7u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) | 0x8080u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDEFEu);
	io_write16(boss_rider + 0x36u, io_read16(boss_rider + 0x36u) & 0x3FFFu);
	scroll_offset = 0u;
	r84 = 0u;
	d7 = io_read16(boss_rider + 0xAEu);
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(boss_rider, &scroll_flags, &d3, p_sprite_attributes, p_count_data, &scroll_offset, &d7, &ignored_6, p_source_data, &carry);
	if (carry)
	{
		io_write16(boss_rider + 0x54u, io_read16(boss_rider + 0x54u) + d7);
		d3 = d3 & ~0xF0u;
		if ((uint8_t)d3 == 1u)
			io_write8(boss_rider + 0x7Cu, io_read8(boss_rider + 0x78u));
	}
	d3 = (d3 & ~0xFF00u) | (r74 & 0xFF00u);
	*p_action_index = set_object_direction_and_size((uint16_t)d3, boss_rider);
	*p_spawn_flags_out = d3;
	*p_boss_rider = boss_rider;
}

/* Updates the boss horse rider's scroll position each frame, re-spawning it when off screen and
   dispatching its attack handler when on screen. */
void update_boss_rider_scroll(uint32_t spawn_flags, uint32_t action_data, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_spawn_flags_out, uint32_t *p_sprite_attributes, uint32_t *p_count_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t action_index = *p_action_index;
	uint32_t spawn_flags_out = *p_spawn_flags_out;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0, tile_position = 0;

	run_horse_rider_action_step(action_data, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &spawn_flags, &boss_rider, p_source_data);
	io_write16(boss_rider + 0x7Cu, 0u);
	if ((int16_t)io_read16(boss_rider + 0x50u) < 0 || io_read16(boss_rider + 0x50u) < 0xA0u)
	{
		boss_spawn_with_facing(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		clear_object_velocities(boss_rider);
		if ((unk_106119 & 0x20u) == 0u)
		{
			io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDF78u);
			clear_object_velocities(boss_rider);
			boss_rider_simple_spawn(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
		}
	}
	else
	{
		scroll_offset = 0xFFFFFFF8u;
		r84 = 0xFFFFFFF8u;
		tile_position = io_read16(boss_rider + 0xAEu);
		action_index &= ~0xFFu;
		fetch_scroll_line_full_scroll_layer(boss_rider, &action_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &scroll_offset, &tile_position, &action_data, p_source_data, &carry);
		if (carry == 0u)
		{
			update_boss_scroll_layer(&action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
			update_boss_rider_attack(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
			io_write8(boss_rider + 0x35u, 0x59u);
		}
		else
		{
			spawn_flags_out = spawn_flags_out & ~0xF0u;
			if ((uint8_t)spawn_flags_out == 3u)
			{
				boss_spawn_with_facing(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
				clear_object_velocities(boss_rider);
				if ((unk_106119 & 0x20u) == 0u)
				{
					io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDF78u);
					clear_object_velocities(boss_rider);
					boss_rider_simple_spawn(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
				}
			}
			else
			{
				scroll_offset = 0u;
				r84 = 0u;
				d7 = io_read16(boss_rider + 0xAEu);
				action_index &= ~0xFFu;
				fetch_scroll_line_full_scroll_layer(boss_rider, &action_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &scroll_offset, &d7, &action_data, p_source_data, &carry);
				if (carry == 0u)
				{
					update_boss_scroll_layer(&action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_count_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
					update_boss_rider_attack(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
					io_write8(boss_rider + 0x35u, 0x59u);
				}
				else
				{
					io_write16(boss_rider + 0x54u, io_read16(boss_rider + 0x54u) + d7);
					if ((uint8_t)spawn_flags_out == 1u)
						io_write8(boss_rider + 0x7Cu, io_read8(boss_rider + 0x78u));
					spawn_flags_out = (spawn_flags_out & ~0xFF00u) | (r74 & 0xFF00u);
					action_index = set_object_direction_and_size((uint16_t)spawn_flags_out, boss_rider);
					horse_rider_load_and_spawn(boss_rider, &action_index, &spawn_flags_out, p_sprite_attributes, p_count_data, p_source_data);
					io_write16(boss_rider + 0x78u, 0xFE80u);
					if (io_read16(boss_rider + 0x7Cu) == 0u)
					{
						if ((unk_106119 & 0x20u) == 0u)
						{
							io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDF78u);
							clear_object_velocities(boss_rider);
							boss_rider_simple_spawn(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
						}
					}
					else
					{
						io_write16(boss_rider + 0x7Cu, io_read16(boss_rider + 0x78u));
						if ((unk_106119 & 0x20u) == 0u)
						{
							io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDF78u);
							clear_object_velocities(boss_rider);
							boss_rider_simple_spawn(boss_rider, &action_index, p_sprite_index, &spawn_flags_out, p_sprite_attributes, p_source_data);
						}
					}
				}
			}
		}
	}
	*p_action_index = action_index;
	*p_spawn_flags_out = spawn_flags_out;
	*p_boss_rider = boss_rider;
}

/* Counts the object's timer byte down and, when it reaches one, clears its state flags and passes the
   object on to the sub-handler. */
void run_object_countdown_handler(uint16_t flags, uint32_t table, uint32_t *p_result_0, uint32_t *p_result_1, uint32_t *p_result_3, uint32_t *p_result_4, uint32_t *p_result_5, uint32_t *p_object, uint32_t *p_context)
{
	uint32_t object = *p_object;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x35u, 0x57u);
	io_write8(object + 0x12u, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0x9279u);
	*p_object = object;
	update_boss_rider_scroll(flags, table, p_result_0, p_result_1, p_result_3, p_result_4, p_result_5, p_object, p_context);
}

/* Computes the delta from the boss to the player, then aims and spawns a group toward the player or
   spawns facing right when the player is at index one. */
void boss_aim_at_player_and_spawn(uint32_t boss, uint32_t *p_size, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_object_slot)
{
	uint32_t x_speed = *p_x_speed;
	uint16_t d0 = 0, d6 = 0, d7 = 0;
	uint32_t d5 = 0;

	d0 = (uint16_t)((io_read8(boss + 0x20u) & 3u) << 2);
	d6 = data_067a06[d0 / 2u];
	d7 = rom_067A08[d0 / 2u];
	io_write16(boss + 0xACu, d7);
	x_speed = (x_speed & ~0xFFFFu) | io_read16(boss + 0x50u);
	d5 = io_read16(boss + 0x54u);
	d6 -= x_speed;
	r82 = d6;
	d7 -= d5;
	if (io_read8(boss + 0x20u) != 1u)
		boss_aim_and_spawn_group(d6, d7, boss, p_size, p_spawn_flags, p_direction_word, &x_speed, &d5, p_object_slot);
	else
	{
		io_write16(boss + 0x78u, 0xFF00u);
		io_write16(boss + 0x7Cu, 0x20u);
		boss_spawn_group_set_facing(boss, p_size, p_spawn_flags, p_direction_word, &x_speed, p_object_slot);
		r79 = d5;
	}
	*p_x_speed = x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Checks the boss's vertical position against a limit and when reached launches a wave of enemies from
   the boss entity. */
void boss_launch_group_at_position(uint32_t boss, uint32_t *p_y_position, uint32_t *p_group_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t ignored = 0, ignored_2 = 0;

	y_position = (y_position & ~0xFFFFu) | io_read16(boss + 0x54u);
	if (io_read16(boss + 0xACu) <= (uint16_t)y_position)
		boss_launch_group(boss, &y_position, p_group_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, &ignored, &ignored_2, p_wave_data);
	*p_y_position = y_position;
}

/* Clears the boss's velocities, spawns the first group and a facing-right group, then launches a wave of
   enemies from the boss entity. */
void boss_launch_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_group_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_wave_data)
{
	uint32_t carry = 0, extend = 0;
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	io_write8(boss + 0xBu, 0u);
	clear_object_velocities(boss);
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | 0x72u;
	boss_spawn_first_group(boss, p_sprite_index, p_group_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	boss_group_spawn_facing_right(boss, &ignored_7, p_sprite_flags, p_sprite_attributes, &ignored_2, p_source_data, &ignored_4, &ignored_5, &ignored_6, &carry);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	entity = boss;
	*p_wave_data = child_script_058418_ADDRESS;
	spawn_wave_from_entity(entity, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, &ignored_2, p_source_data, &ignored_4, p_object_slot, p_wave_data, &extend);
}

/* When the enemy counter at offset 0x31 of the shared state is at least four, spawns a boss group facing
   left and sets the state byte at offset 0x35. */
void spawn_boss_group_when_enemies_ready(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_source_data)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 0x31u) < 4u)
		return;
	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x45u;
	r65 = sprite_flags;
	spawn_boss_group_plain(boss, &sprite_flags, &ignored, &ignored_2, p_spawn_data_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x172u;
	r65 = sprite_flags;
	boss_group_spawn_facing_left(boss, &sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	io_write8(boss + 0x35u, 0x1Bu);
	*p_sprite_flags = sprite_flags;
}

/* Resolves the boss or horse rider's state byte and dispatches to the matching state handler for
   spawning, movement, or combat. */
void dispatch_rider_state_from_script(uint16_t random_seed, uint32_t script_data, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object, uint32_t *p_object_slot)
{
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	*p_animation_link = LINKED(*p_animation_link, io_read16(*p_object + 0x22u));
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | (uint16_t)*p_animation_link;
	r67 = *p_sprite_flags;
	t1 = *p_animation_link & 0x7E26u;
	*p_animation_link = LINKED(*p_animation_link, t1);
	if (t1 != 0u)
	{
		skip_boss_state_noop();
		return;
	}
	*p_animation_link = IN_PAGE(*p_animation_link, io_read8(*p_object + 0xCDu));
	*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0x7Fu);
	*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link << 2));
	jump_target = code_table_05846a[(uint16_t)*p_animation_link / 4u];
	switch (jump_target)
	{
	case horse_rider_aim_and_spawn_group_ADDRESS:
		horse_rider_aim_and_spawn_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_aim_and_spawn_rider_group_ADDRESS:
		boss_aim_and_spawn_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_group_mount_horse_ADDRESS:
		boss_group_mount_horse(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_enter_stage_fight_ADDRESS:
		boss_enter_stage_fight(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_countdown_spawn_riders_ADDRESS:
		boss_countdown_spawn_riders(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_followup_group_phase_five_ADDRESS:
		spawn_followup_group_phase_five(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case advance_rider_phase_ADDRESS:
		advance_rider_phase(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_group_phase_nine_ADDRESS:
		spawn_rider_group_phase_nine(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_spawn_projectile_or_horse_ADDRESS:
		boss_spawn_projectile_or_horse(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_horse_rider_timer_tick_ADDRESS:
		boss_horse_rider_timer_tick(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_spawn_death_explosion_ADDRESS:
		boss_spawn_death_explosion(*p_object, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_horse_rider_enter_check_ADDRESS:
		boss_horse_rider_enter_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_horse_rider_reinforce_ADDRESS:
		boss_horse_rider_reinforce(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_rider_boss_ADDRESS:
		spawn_rider_boss(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_spawn_wave_by_timer_ADDRESS:
		boss_spawn_wave_by_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_duel_or_advance_ADDRESS:
		check_rider_duel_or_advance(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_duel_if_flagged_ADDRESS:
		spawn_duel_if_flagged(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_facing_right_ADDRESS:
		spawn_boss_group_facing_right(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_horse_rider_group_ADDRESS:
		update_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_update_and_spawn_next_ADDRESS:
		boss_update_and_spawn_next(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_respawn_from_parent_ADDRESS:
		boss_respawn_from_parent(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object, p_object_slot);
		return;
	case check_rider_vertical_entry_ADDRESS:
		check_rider_vertical_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_rider_horizontal_entry_ADDRESS:
		check_rider_horizontal_entry(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case decrement_group_spawn_counter_ADDRESS:
		decrement_group_spawn_counter(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case reset_object_counter_ADDRESS:
		reset_object_counter();
		return;
	case spawn_boss_rider_if_needed_ADDRESS:
		spawn_boss_rider_if_needed(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_aim_at_scroll_position_ADDRESS:
		boss_rider_aim_at_scroll_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_respawn_clear_flag_ADDRESS:
		boss_respawn_clear_flag(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case skip_rider_state_noop_ADDRESS:
		skip_rider_state_noop();
		return;
	case boss_spawn_with_rider_source_ADDRESS:
		boss_spawn_with_rider_source(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_on_approach_ADDRESS:
		spawn_boss_group_on_approach(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_on_countdown_ADDRESS:
		spawn_boss_group_on_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_countdown_and_spawn_ADDRESS:
		horse_rider_countdown_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_rider_group_ADDRESS:
		spawn_boss_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_transition_timer_ADDRESS:
		boss_rider_transition_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case decrement_object_counter_ADDRESS:
		decrement_object_counter(*p_object);
		return;
	case boss_position_check_spawn_ADDRESS:
		boss_position_check_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case check_group_position_threshold_ADDRESS:
		check_group_position_threshold(*p_object);
		return;
	case advance_boss_rider_timer_ADDRESS:
		advance_boss_rider_timer(*p_object);
		return;
	case enter_boss_rider_attack_state_ADDRESS:
		enter_boss_rider_attack_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case update_boss_rider_countdown_ADDRESS:
		update_boss_rider_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_step_ADDRESS:
		horse_rider_step(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_countdown_spawn_reset_ADDRESS:
		boss_countdown_spawn_reset(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_prepare_group_ADDRESS:
		boss_rider_prepare_group(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_rider_update_state_ADDRESS:
		boss_rider_update_state(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_boss_rider_combat_ADDRESS:
		update_boss_rider_combat(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_then_spawn_riders_ADDRESS:
		countdown_then_spawn_riders(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_rider_timer_and_spawn_ADDRESS:
		update_rider_timer_and_spawn(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_set_state_spawn_ADDRESS:
		countdown_set_state_spawn(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_clear_flags_advance_ADDRESS:
		countdown_clear_flags_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case spawn_boss_rider_with_random_ADDRESS:
		spawn_boss_rider_with_random(random_seed, *p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case initialize_boss_rider_spawn_ADDRESS:
		initialize_boss_rider_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_check_distance_ADDRESS:
		boss_rider_check_distance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_launch_group_after_delay_ADDRESS:
		boss_launch_group_after_delay(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_charge_forward_ADDRESS:
		boss_charge_forward(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_group_on_vertical_match_ADDRESS:
		spawn_boss_group_on_vertical_match(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_tick_step_timer_ADDRESS:
		boss_rider_tick_step_timer(*p_object);
		return;
	case boss_scroll_charge_ADDRESS:
		boss_scroll_charge(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_range_check_ADDRESS:
		spawn_boss_group_range_check(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_slide_scroll_ADDRESS:
		boss_slide_scroll(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_timer_on_threshold_ADDRESS:
		set_timer_on_threshold(*p_object);
		return;
	case update_boss_rider_phases_ADDRESS:
		update_boss_rider_phases(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case set_object_position_from_table_ADDRESS:
		set_object_position_from_table(*p_object);
		return;
	case set_flag_and_run_shared_handler_ADDRESS:
		set_flag_and_run_shared_handler(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_countdown_then_spawn_ADDRESS:
		boss_rider_countdown_then_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_charge_timer_ADDRESS:
		boss_rider_charge_timer(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_spawn_group_while_moving_ADDRESS:
		boss_spawn_group_while_moving(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_group_spawn_when_stage_ready_ADDRESS:
		boss_group_spawn_when_stage_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_rider_spawn_group_ADDRESS:
		boss_rider_spawn_group(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_draw_scroll_layer_ADDRESS:
		boss_draw_scroll_layer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case apply_group_speed_with_flag_ADDRESS:
		*p_sprite_index = apply_group_speed_with_flag(*p_sprite_index, *p_object);
		return;
	case boss_rider_spawn_or_charge_ADDRESS:
		boss_rider_spawn_or_charge(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_reset_rider_on_timer_ADDRESS:
		boss_reset_rider_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_upward_movement_ADDRESS:
		handle_upward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_downward_movement_ADDRESS:
		handle_downward_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case boss_rider_spawn_with_sound_ADDRESS:
		boss_rider_spawn_with_sound(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_rider_charge_only_ADDRESS:
		boss_rider_charge_only(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_incremental_group_spawn_ADDRESS:
		boss_incremental_group_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case set_object_active_flag_ADDRESS:
		set_object_active_flag(*p_object);
		return;
	case horse_rider_scroll_and_direction_ADDRESS:
		horse_rider_scroll_and_direction(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_fetch_scroll_and_reset_rider_ADDRESS:
		boss_fetch_scroll_and_reset_rider(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_rider_entry_ADDRESS:
		spawn_boss_rider_entry(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_boss_rider_scroll_ADDRESS:
		update_boss_rider_scroll(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case run_object_countdown_handler_ADDRESS:
		run_object_countdown_handler(random_seed, script_data, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_aim_at_player_and_spawn_ADDRESS:
		boss_aim_at_player_and_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_launch_group_at_position_ADDRESS:
		boss_launch_group_at_position(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_group_when_enemies_ready_ADDRESS:
		spawn_boss_group_when_enemies_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_enter_boss_state_ADDRESS:
		horse_rider_enter_boss_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case increment_object_counter_ADDRESS:
		increment_object_counter(*p_object);
		return;
	case update_object_sprite_timing_ADDRESS:
		update_object_sprite_timing(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case spawn_boss_group_when_ready_ADDRESS:
		spawn_boss_group_when_ready(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case handle_horse_rider_movement_ADDRESS:
		handle_horse_rider_movement(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case boss_update_phase_timer_ADDRESS:
		boss_update_phase_timer(*p_object, p_animation_link, p_object_slot);
		return;
	case skip_boss_state_noop_ADDRESS:
		skip_boss_state_noop();
		return;
	case update_projectile_countdown_ADDRESS:
		update_projectile_countdown(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_update_scroll_timer_ADDRESS:
		boss_update_scroll_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case tick_boss_spawn_countdown_ADDRESS:
		tick_boss_spawn_countdown(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	case horse_rider_spawn_facing_left_ADDRESS:
		horse_rider_spawn_facing_left(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_load_group_ADDRESS:
		horse_rider_load_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case reset_object_state_if_stopped_ADDRESS:
		reset_object_state_if_stopped(*p_object);
		return;
	case horse_rider_face_direction_ADDRESS:
		horse_rider_face_direction(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_horse_rider_group_ADDRESS:
		spawn_horse_rider_group(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case advance_boss_phase_ADDRESS:
		*p_animation_link = advance_boss_phase(*p_object);
		return;
	case spawn_child_wave_on_timer_ADDRESS:
		spawn_child_wave_on_timer(*p_object, p_animation_link, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_state_ADDRESS:
		horse_rider_charge_sound_on_state(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_charge_sound_on_timer_ADDRESS:
		horse_rider_charge_sound_on_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case tick_horse_rider_spawn_timer_ADDRESS:
		tick_horse_rider_spawn_timer(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_countdown_spawn_ADDRESS:
		horse_rider_countdown_spawn(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case horse_rider_spawn_next_wave_ADDRESS:
		horse_rider_spawn_next_wave(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot);
		return;
	case spawn_boss_on_first_activation_ADDRESS:
		spawn_boss_on_first_activation(*p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
		return;
	}
}

/* Resets the horse rider's animations, sets its direction and speed bytes, and either idles it or spawns
   its boss group. */
void horse_rider_enter_boss_state(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t direction_byte = *p_direction_byte;
	uint32_t speed_byte = *p_speed_byte;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	horse_rider_reset_animations(horse_rider);
	io_write8(horse_rider + 0x70u, 0u);
	io_write8(horse_rider + 0x71u, 0u);
	direction_byte = (direction_byte & ~0xFFu) | io_read8(horse_rider + 0xBu);
	direction_byte = direction_byte & ~0xEFu;
	speed_byte = (speed_byte & ~0xFFu) | (uint8_t)direction_byte;
	direction_byte = (direction_byte & ~0xFFu) | (uint8_t)(direction_byte << 3);
	direction_byte = (direction_byte & ~0xFFu) | (uint8_t)(direction_byte + 0x40u);
	io_write8(horse_rider + 0x26u, direction_byte);
	speed_byte = (speed_byte & ~0xFFu) | ((uint8_t)speed_byte >> 2);
	speed_byte = (speed_byte & ~0xFFu) | (uint8_t)(speed_byte + 2u);
	io_write8(horse_rider + 0x25u, speed_byte);
	if ((io_read8(horse_rider + 0x23u) & 0x10u) != 0u)
	{
		carry = start_object_idle_state(horse_rider);
		carry = reset_object_combat_state(horse_rider);
	}
	else
	{
		carry = advance_sprite_scroll(horse_rider);
		if (unk_104300 == 5u)
		{
			io_write8(horse_rider + 0x75u, 0u);
			boss_spawn_with_facing(horse_rider, &direction_byte, &speed_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 2u);
		}
		else if (io_read8(horse_rider + 0x75u) != 0u)
		{
			direction_byte = 1u;
			r65 = 1u;
			spawn_boss_group_plain(horse_rider, &direction_byte, &speed_byte, &ignored_5, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
			spawn_boss_group_with_position(horse_rider, &direction_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		}
		else
			boss_spawn_with_facing(horse_rider, &direction_byte, &speed_byte, p_sprite_index, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x81u);
		clear_object_velocities(horse_rider);
		unk_106157 = 1u;
		io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	}
	*p_direction_byte = direction_byte;
	*p_speed_byte = speed_byte;
}

/* Increments the object's counter byte at offset 0xCD when the game mode is not 7 and the object's byte
   at 0x2C is zero. */
void increment_object_counter(uint32_t object)
{
	if (unk_104300 != 7u && io_read8(object + 0x2Cu) == 0u)
		io_write8(object + 0xCDu, io_read8(object + 0xCDu) + 1u);
}

/* Checks the object's state flags to optionally run a sub-handler, then updates the sprite timing
   counter and direction flag based on the game state and sprite slot availability. */
void update_object_sprite_timing(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t speed_word = *p_speed_word;
	uint32_t sub_speed = *p_sub_speed;
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((io_read8(object + 3u) & 0x20u) != 0u)
		boss_stage_enter_left(object, &speed_word, &sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	if (unk_104300 != 4u || io_read8(object + 0x20u) != 3u)
		io_write8(object + 0xCDu, io_read8(object + 0xCDu) + 1u);
	else
	{
		speed_word = 0u;
		a1 = get_next_sprite_slot(object);
		sub_speed = (sub_speed & ~0xFFFFu) | io_read16(object + 0x50u);
		if (io_read16(a1 + 0x50u) <= (uint16_t)sub_speed)
			speed_word = 0x10u;
		io_write8(object + 0xBu, speed_word);
		speed_word = (uint8_t)(speed_word << 3);
		speed_word = (uint8_t)(speed_word + 0x40u);
		io_write8(object + 0x26u, speed_word);
		io_write8(object + 0xCCu, speed_word);
		io_write8(object + 0xCDu, 0xAu);
	}
	*p_speed_word = speed_word;
	*p_sub_speed = sub_speed;
}

/* Returns the next free sprite slot address starting from the base, scanning forward; resets to base if
   the current slot is taken or the object's byte at 0x20 is not 0x2C. */
uint32_t get_next_sprite_slot(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0xC00u;
	if (io_read8(SPRITES_180C02) == 0u || io_read8(object + 0x20u) != 0x2Cu)
	{
		do
		{
			a1 += 0x80u;
		} while (a1 < SPRITE_RAM + 0x1C80u);
	}
	return a1;
}

/* Spawns a boss group for the object's facing direction when the spawn-ready flag is clear and the game
   state allows it. */
void spawn_boss_group_when_ready(uint32_t object, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if (io_read8(object + 0x75u) == 0u && (unk_104300 != 5u || mem_read8(unk_10615C + 0x73u) >= 2u))
		boss_spawn_group_for_direction(object, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
}

/* Looks up the vertical speed for the boss's facing and animation frame, spawns a positioned group, and
   spawns a follow-up group when the vertical range check passes. */
void boss_spawn_group_for_direction(uint32_t boss, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t vertical_result = *p_vertical_result;
	uint32_t carry = 0;
	uint32_t d0 = 0, d6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	vertical_result = IN_PAGE(vertical_result, unk_104300);
	vertical_result = LINKED(vertical_result, (uint16_t)(int8_t)vertical_result);
	vertical_result = LINKED(vertical_result, (uint16_t)(vertical_result << 2));
	*p_source_data = TABLE32(data_05866c, (uint32_t)(int16_t)vertical_result);
	vertical_result = IN_PAGE(vertical_result, io_read8(boss + 0x20u));
	vertical_result = LINKED(vertical_result, vertical_result & 3u);
	vertical_result = LINKED(vertical_result, (uint16_t)(vertical_result << 1));
	d6 = mem_read16(*p_source_data + (uint16_t)vertical_result);
	d6 = adjust_vertical_speed(d6);
	vertical_result = IN_PAGE(vertical_result, io_read8(boss + 0x35u));
	stack = vertical_result;
	r82 = d6;
	spawn_boss_group_positioned((uint16_t)d6, boss, &vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
	d0 = stack;
	io_write8(boss + 0x35u, d0);
	io_write8(boss + 0xCDu, io_read8(boss + 0xCDu) + 1u);
	check_vertical_range(boss, &d0, &carry);
	if (carry)
		horse_rider_spawn_followup_group(boss, &d0, p_spawn_flags, p_direction_word, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
	*p_vertical_result = d0;
}

/* Adjusts the vertical speed value by negating and adding an offset when the game mode is 5 and a
   threshold check on the object fails. */
uint32_t adjust_vertical_speed(uint32_t speed)
{
	if (unk_104300 == 5u && mem_read16(unk_10615C + 0x50u) < 0x100u)
	{
		speed = (uint16_t)(speed - 0x1A0u);
		speed = (uint16_t)(0u - speed);
		speed = (uint16_t)(speed + 0x60u);
	}
	return speed;
}

/* Checks the vertical range to spawn a follow-up group, otherwise fetches a scroll line and runs the
   movement handler, then sets the vertical speed and clears the animation state. */
void handle_horse_rider_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	check_vertical_range(object, p_speed_word, &carry);
	if (carry)
	{
		horse_rider_spawn_followup_group(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, p_source_data);
		return;
	}
	fetch_scroll_line_with_direction(object, p_direction, p_animation_state, p_scroll_offset, p_source_data, &carry);
	if (carry)
	{
		return;
	}
	update_boss_rider_attack(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, p_source_data);
	*p_speed_word = (*p_speed_word & ~0xFFFFu) | 0x200u;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		*p_speed_word = (*p_speed_word & ~0xFFFFu) | (uint16_t)(0u - *p_speed_word);
	io_write8(object + 0x35u, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0xDE7Du);
	io_write16(object + 0x78u, *p_speed_word);
	io_write8(object + 0xCDu, 8u);
}

/* Clears the horse rider's velocities, spawns its boss group with facing, and sets its vertical state. */
void horse_rider_spawn_followup_group(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;

	clear_object_velocities(horse_rider);
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
	boss_spawn_with_facing(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_source_data, &ignored, &ignored_2, p_object_slot, p_source_data_2);
	*p_direction_byte = set_object_vertical_state(*p_direction_byte, horse_rider);
}

/* Sets the object's byte at 0xB and the counter at 0xCD to 5, returning early in game mode 5; otherwise
   checks a threshold at offset 0x50 to choose between 0 and 0x10. */
uint32_t set_object_vertical_state(uint32_t value, uint32_t object)
{
	if (unk_104300 == 5u)
	{
		io_write8(object + 0xCDu, 0xDu);
		return value;
	}
	value = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) >= 0x120u)
	{
		value = 0x10u;
		r65 = 0x10u;
	}
	io_write8(object + 0xBu, value);
	io_write8(object + 0xCDu, 5u);
	return value;
}

/* Reads the object's position at offset 0x50 minus the target at 0xAC plus 2, stores the low word in the
   result and sets the carry flag when the value is less than 4. */
void check_vertical_range(uint32_t object, uint32_t *p_result, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t result = 0;

	result = (uint16_t)(io_read16(object + 0x50u) - io_read16(object + 0xACu) + 2u);
	carry = result < 4u;
	*p_result = (*p_result & 0xFFFF0000u) | result;
	*p_carry = carry;
}

/* Advances the boss's phase timer and queues a sound effect when the phase completion flag is set. */
void boss_update_phase_timer(uint32_t boss, uint32_t *p_timer_result, uint32_t *p_sound_data)
{
	uint8_t sound_byte = 0;

	if (unk_105830 != 0u)
	{
		*p_timer_result = advance_boss_phase_timer(boss);
		if (io_read8(boss + 0xC1u) != 0u)
		{
			sound_byte = 0x84u;
			*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
			unk_105830 += 2u;
			io_write8(boss + 0x75u, 0xCu);
		}
		io_write8(boss + 0xCDu, 6u);
		skip_boss_state_noop();
	}
}

/* Empty function body that performs no operations, likely a placeholder or stub for future use. */
void skip_boss_state_noop(void)
{
}

/* Increments the boss's phase timer based on the current phase flags and sprite states, setting a
   completion flag when the timer reaches the phase's target count. */
uint32_t advance_boss_phase_timer(uint32_t boss_object)
{
	uint32_t d0 = 0;

	d0 = 0u;
	if ((unk_105810 & 1u) != 0u)
	{
		d0 = (uint8_t)(d0 + 1u);
		if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
			io_write8(boss_object + 0xC1u, 1u);
		return d0;
	}
	if ((unk_105810 & 2u) != 0u)
	{
		d0 = (uint8_t)(d0 + 1u);
		d0 = (uint8_t)(d0 + 1u);
		if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
			io_write8(boss_object + 0xC1u, 1u);
		return d0;
	}
	if ((unk_105810 & 4u) == 0u)
	{
		if ((unk_105810 & 8u) != 0u)
			d0 = (uint8_t)(d0 + 1u);
		else
		{
			if (io_read8(SPRITES_181C82) != 0u)
			{
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
					io_write8(boss_object + 0xC1u, 1u);
				return d0;
			}
			if (io_read8(SPRITES_181F82) != 0u)
			{
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
					io_write8(boss_object + 0xC1u, 1u);
				return d0;
			}
			if (io_read8(SPRITES_182282) == 0u)
			{
				if (io_read8(SPRITES_182582) == 0u)
				{
					io_write8(boss_object + 0xCDu, 6u);
					skip_boss_state_noop();
					return d0;
				}
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
					io_write8(boss_object + 0xC1u, 1u);
				return d0;
			}
		}
	}
	d0 = (uint8_t)(d0 + 1u);
	d0 = (uint8_t)(d0 + 1u);
	d0 = (uint8_t)(d0 + 1u);
	if ((uint8_t)(io_read8(boss_object + 0xFFu) + 1u) == d0)
		io_write8(boss_object + 0xC1u, 1u);
	return d0;
}

/* Counts down the projectile's fuse; when it expires, increments the explosion counter, updates the
   projectile's position and clears its movement flags. */
void update_projectile_countdown(uint32_t *p_unused_param, uint32_t *p_unused_param_2, uint32_t *p_unused_param_3, uint32_t *p_unused_param_4, uint32_t *p_unused_param_5, uint32_t *p_projectile, uint32_t *p_unused_param_6)
{
	uint32_t projectile = *p_projectile;
	uint8_t t1 = 0;

	t1 = io_read8(projectile + 0x34u);
	io_write8(projectile + 0x34u, t1 - 1u);
	if (t1 != 1u)
		skip_boss_state_noop();
	else
	{
		io_write8(projectile + 0xCDu, io_read8(projectile + 0xCDu) + 1u);
		spawn_riders_and_advance(p_unused_param, p_unused_param_2, p_unused_param_3, p_unused_param_4, p_unused_param_5, &projectile, p_unused_param_6);
		io_write8(projectile + 0x35u, 0u);
		io_write16(projectile + 0x22u, io_read16(projectile + 0x22u) & 0xDFFDu);
	}
	*p_projectile = projectile;
}

/* Adds the scroll speed to the boss's scroll timer and when it goes negative either clamps the timer or
   spawns a horse rider with sound and resets the spawn state. */
void boss_update_scroll_timer(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	*p_scroll_speed = (*p_scroll_speed & ~0xFFFFu) | io_read16(boss + 0x7Eu);
	io_write16(boss + 0x7Cu, io_read16(boss + 0x7Cu) + *p_scroll_speed);
	if ((int16_t)io_read16(boss + 0x7Cu) >= 0)
	{
		skip_boss_state_noop();
		return;
	}
	clamp_object_timer(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) == 0u)
	{
		skip_boss_state_noop();
		return;
	}
	io_write8(boss + 0xCDu, io_read8(boss + 0xCDu) + 1u);
	spawn_horse_rider_with_sound(boss, p_scroll_speed, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
	io_write8(boss + 0x35u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDFFDu);
}

/* Decrements the boss's spawn countdown and when it reaches one, clears its state and calls
   boss_spawn_with_facing and boss_spawn_group_for_direction to spawn the boss. */
void tick_boss_spawn_countdown(uint32_t boss, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_direction_word, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0xCDu, 3u);
	boss_spawn_with_facing(boss, p_vertical_result, &ignored, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x93FDu);
	boss_spawn_group_for_direction(boss, p_vertical_result, p_spawn_flags, p_direction_word, p_sprite_attributes, p_source_data);
}

/* Loads the horse rider's sprites, spawns a boss group facing left, and increments the counter at offset
   0xCD. */
void horse_rider_spawn_facing_left(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_sprite_index, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	horse_rider_load_sprites(horse_rider, &ignored, &sprite_index, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_flags = 0x49u;
	r65 = 0x49u;
	boss_group_spawn_facing_left(horse_rider, p_sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data);
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the horse rider's sprites, spawns its follow-up group through boss_spawn_followup_group, and
   clears its action and state flags. */
void horse_rider_load_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(horse_rider + 0xD4u) == 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_sprite_index = 0x2Du;
	boss_spawn_followup_group(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
	io_write8(horse_rider + 0x2Cu, 0u);
	io_write8(horse_rider + 0x75u, 0u);
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Resets the object's state byte at offset 0xCD to 3 when its byte at offset 0x17 is zero. */
void reset_object_state_if_stopped(uint32_t object)
{
	if (io_read8(object + 0x17u) == 0u)
		io_write8(object + 0xCDu, 3u);
}

/* Loads the horse rider's sprites, spawns the next wave if needed, then sets its facing direction and
   speed based on a position comparison. */
void horse_rider_face_direction(uint32_t horse_rider, uint32_t *p_position_x, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t position_x = *p_position_x;
	uint32_t speed_byte = *p_speed_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(horse_rider + 0x2Cu) == 0u)
	{
		horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
		position_x = 0x11u;
		boss_spawn_next_wave(horse_rider, &position_x, &speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
	}
	a1 = unk_10615C;
	position_x = (position_x & ~0xFFFFu) | io_read16(horse_rider + 0x50u);
	io_write8(horse_rider + 0xBu, 0u);
	speed_byte = (speed_byte & ~0xFFu) | 0x40u;
	if (mem_read16(a1 + 0x50u) <= (uint16_t)position_x)
	{
		speed_byte = (speed_byte & ~0xFFu) | (uint8_t)(0u - speed_byte);
		io_write8(horse_rider + 0xBu, 0x10u);
	}
	io_write8(horse_rider + 0x26u, speed_byte);
	io_write8(horse_rider + 0xCCu, speed_byte);
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_position_x = position_x;
	*p_speed_byte = speed_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a horse rider's boss group when the rider's state is zero, loads its sprites, and increments
   the animation counter. */
void spawn_horse_rider_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_a, uint32_t *p_count_b, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t animation_state = *p_animation_state;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(horse_rider + 0x17u) != 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, &animation_state, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_index = 0x6E0000u;
	r65 = 0x6E0000u;
	boss_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count_a, p_count_b, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data, &carry);
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_animation_state = (*p_animation_state & 0xFFFF0000u) | (animation_state & 0xFFFFu);
}

/* Advances the boss's phase timer, resets its countdown if a phase flag is set, and increments the
   boss's sub-frame counter. */
uint32_t advance_boss_phase(uint32_t boss)
{
	uint32_t d0 = 0;

	d0 = advance_boss_phase_timer(boss);
	if (io_read8(boss + 0xC1u) != 0u)
		io_write8(boss + 0x34u, 0x40u);
	io_write8(boss + 0xCDu, io_read8(boss + 0xCDu) + 1u);
	return d0;
}

/* Counts down an entity's spawn timer and, when it reaches one, spawns a wave of children from a child
   script and advances the timer. */
void spawn_child_wave_on_timer(uint32_t entity, uint32_t *p_spawn_count, uint32_t *p_wave_state, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_next_script)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t extend = 0;
	uint32_t entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	if (io_read8(entity + 0xC1u) == 0u)
		io_write8(entity + 0xCDu, io_read8(entity + 0xCDu) + 1u);
	else
	{
		t1 = io_read8(entity + 0x34u);
		io_write8(entity + 0x34u, t1 - 1u);
		if (t1 == 1u)
		{
			entity_2 = unk_10615C;
			*p_next_script = child_script_05892e_ADDRESS;
			spawn_wave_from_entity(entity_2, p_spawn_count, &wave_state, p_speed_x, p_speed_y, &ignored, &ignored_2, &ignored_3, &ignored_4, p_next_script, &extend);
			io_write8(entity + 0xCDu, io_read8(entity + 0xCDu) + 1u);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
}

/* When the rider's state is four, sets the direction byte to the charge value and plays the charge sound
   with a mirrored follow-up group. */
void horse_rider_charge_sound_on_state(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint8_t sound_number = 0;

	if (unk_106158 == 0u || mem_read8(unk_106158 + 0x31u) != 4u)
		return;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | 0x42u;
	sound_number = 0x44u;
	horse_rider_play_sound_charge(sound_number, horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &sprite_count, p_object_slot);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Decrements the horse rider's timer and, when it reaches one, sets the direction byte to the charge
   value and plays the charge sound with a mirrored follow-up group. */
void horse_rider_charge_sound_on_timer(uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint8_t sound_number = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_direction_byte = (*p_direction_byte & ~0xFFu) | 0x48u;
	sound_number = 0x46u;
	horse_rider_play_sound_charge(sound_number, horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &sprite_count, p_object_slot);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Plays a sound command, loads the horse rider's sprites, and spawns a mirrored follow-up boss group
   when the charge flag is set. */
void horse_rider_play_sound_charge(uint8_t sound_number, uint32_t horse_rider, uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t direction_byte = *p_direction_byte;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(horse_rider + 0x34u, direction_byte);
	if (io_read8(horse_rider + 0xC1u) != 0u)
	{
		queue_or_play_sound(sound_number, *p_object_slot);
		horse_rider_load_sprites(horse_rider, &direction_byte, &sprite_count, &ignored, &ignored_2, &ignored_3);
		direction_byte = (direction_byte & ~0xFFFFu) | 0x756Bu;
		boss_spawn_followup_mirrored(horse_rider, &direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_4, &ignored, p_object_slot);
	}
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_direction_byte = direction_byte;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Decrements the horse rider's spawn timer and, when it reaches one, resets it and spawns the rider's
   boss group. */
void tick_horse_rider_spawn_timer(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_a, uint32_t *p_count_b, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t animation_state = *p_animation_state;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(horse_rider + 0x34u, 0x40u);
	horse_rider_load_sprites(horse_rider, &ignored, &animation_state, &ignored_2, &ignored_3, p_source_data);
	*p_sprite_index = 0x6E0000u;
	r65 = 0x6E0000u;
	boss_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count_a, p_count_b, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_source_data, &carry);
	io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
	*p_animation_state = (*p_animation_state & 0xFFFF0000u) | (animation_state & 0xFFFFu);
}

/* Decrements the horse rider's countdown timer and when it reaches one, loads sprites and spawns the
   next wave, setting a flag on the level data if present. */
void horse_rider_countdown_spawn(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		if (unk_10615C != 0u)
			mem_write8(unk_10615C + 0x40u, 1u);
		horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
		if (io_read8(horse_rider + 0x20u) >= 2u)
		{
			*p_state_byte = 0x13u;
			boss_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
			io_write8(horse_rider + 0xCDu, 0x16u);
		}
		else
		{
			*p_state_byte = 0x12u;
			boss_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
			io_write8(horse_rider + 0xCDu, io_read8(horse_rider + 0xCDu) + 1u);
		}
	}
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Loads the horse rider's sprites and spawns the next wave unless the rider is already busy, then resets
   the spawn counter. */
void horse_rider_spawn_next_wave(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(horse_rider + 0x17u) != 0u)
		return;
	horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_state_byte = 0x13u;
	boss_spawn_next_wave(horse_rider, p_state_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
	io_write8(horse_rider + 0xCDu, 0x16u);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns the boss on its first activation by clearing its active flag and calling
   boss_spawn_with_facing, then optionally plays a sound and sets its animation state. */
void spawn_boss_on_first_activation(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sound_data)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (io_read8(boss + 0x17u) == 0u)
	{
		io_write8(boss + 0x2Cu, 0u);
		boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
		if (io_read8(boss + 0xC1u) != 0u)
		{
			sound_byte = 0x84u;
			*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
			unk_105830 += 2u;
			io_write8(boss + 0x75u, 0xCu);
		}
		io_write8(boss + 0xCDu, 6u);
		skip_boss_state_noop();
	}
}

/* Empty function that does nothing. */
void skip_mount_update(void)
{
}
