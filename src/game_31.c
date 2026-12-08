/**
 *    Name:        game_31.c
 *    Description: the game's functions, part 31 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* Loops over all boss projectiles, updating each one's sprite, position, size and scroll offset,
   removing off-screen or expired ones. */
void update_boss_projectiles(uint32_t count, uint32_t priority_flags, uint32_t sprite_index, uint32_t sprite_flags, uint32_t base_y, uint32_t final_y, uint32_t unused)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a0 = SPRITE_RAM + 0x2880u;
	count = (count & ~0xFFFFu) | 0x1Fu;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			stack = count;
			if (io_read8(a0 + 0x1Au) != 5u)
			{
				if (io_read8(a0 + 0x22u) != 0u)
				{
					update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
					t1 = io_read8(a0 + 0x72u);
					priority_flags = (priority_flags & ~0xFFu) | t1;
					if (t1 == 0u)
						priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
				}
				else
				{
					dispatch_boss_projectile(count, &priority_flags, &sprite_index, &sprite_flags, &base_y, &final_y, &a0, &unused);
					if (io_read8(a0 + 2u) != 0u)
					{
						load_next_boss_sprite_frame(a0, &sprite_index, &sprite_flags);
						io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
						io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
						scale_object_size(a0);
						apply_group_speed_offset(final_y, a0);
						final_y = update_entity_scroll_position(a0);
						d0 = io_read16(a0 + 0x50u);
						if (io_read16(a0 + 0x78u) == 0u || (d0 >= 0x60 && d0 <= 0x18F))
						{
							if (io_read16(a0 + 0x7Cu) == 0u)
							{
								update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
								t1 = io_read8(a0 + 0x72u);
								priority_flags = (priority_flags & ~0xFFu) | t1;
								if (t1 == 0u)
									priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
							}
							else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
							{
								if (io_read16(a0 + 0x54u) < 0x10u)
									clear_object_records(a0, &ignored, &priority_flags, &carry);
								else
								{
									update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
									t1 = io_read8(a0 + 0x72u);
									priority_flags = (priority_flags & ~0xFFu) | t1;
									if (t1 == 0u)
										priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
									priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
									r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
									io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
								}
							}
							else if (io_read16(a0 + 0x54u) >= 0xF0u)
								clear_object_records(a0, &ignored, &priority_flags, &carry);
							else
							{
								update_single_projectile_position(a0, &ignored, &base_y, &ignored_2, &final_y);
								t1 = io_read8(a0 + 0x72u);
								priority_flags = (priority_flags & ~0xFFu) | t1;
								if (t1 == 0u)
									priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
								priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
								r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
							}
						}
						else
							clear_object_records(a0, &ignored, &priority_flags, &carry);
					}
				}
			}
			else
			{
				update_timed_boss_projectile(a0, &ignored, &base_y, &ignored_2, &final_y, &ignored_3, &carry);
				if (carry)
				{
					io_write16(a0, 0u);
					io_write16(a0 + 2u, 0u);
					io_write16(a0 + 0x60u, 0u);
					io_write16(a0 + 6u, 0u);
					io_write8(a0 + 0x1Au, 0u);
				}
				else
				{
					t1 = io_read8(a0 + 0x72u);
					priority_flags = (priority_flags & ~0xFFu) | t1;
					if (t1 == 0u)
						priority_flags = (priority_flags & ~0xFFu) | io_read8(a0 + 0x38u);
					priority_flags = (priority_flags & ~0xFFu) | (uint8_t)(priority_flags << 5);
					r67 = (r67 & ~0xFFu) | (priority_flags & 0xFFu);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | priority_flags);
				}
			}
			count = stack;
		}
		a0 += 0x80u;
		t2 = count - 1u;
		count = (count & ~0xFFFFu) | t2;
	} while (t2 != 0xFFFFu);
}

/* Clears a chain of object records, reads a pointer from offset 0x44 of the first record, and returns
   the remaining count and a carry flag. */
void clear_object_records(uint32_t object, uint32_t *p_pointer, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, a2 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a2 = object;
	count = io_read8(object + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a2, 0u);
		io_write16(a2 + 2u, 0u);
		io_write16(a2 + 0x60u, 0u);
		io_write16(a2 + 6u, 0u);
		io_write8(a2 + 0x22u, 0u);
		a1 = io_read32(object + 0x44u);
		carry = 0u;
		*p_pointer = a1;
		r65 = *p_pointer;
		if (a1 != 0u)
		{
			t1 = mem_read8(a1 + 0x16u);
			carry = t1 == 0u;
			mem_write8(a1 + 0x16u, t1 - 1u);
		}
		t2 = count - 1u;
		count = t2;
		a2 += 0x80u;
	} while (t2 != 0xFFFFu);
	r50 = a2;
	r67 = count & 0xFFu;
	*p_count = count;
	*p_carry = carry;
}

/* Returns whether bit 0 of the object's byte at offset 0x60 is clear. */
uint32_t check_object_bit_clear(uint32_t object)
{
	uint32_t zero = 0;

	zero = (io_read8(object + 0x60u) & 1u) == 0u;
	return zero;
}

/* Decrements the boss's sprite timer and, when it reaches zero, loads the next sprite command data to
   update the boss's attributes and position. */
void load_next_boss_sprite_frame(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data_source = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x17u);
	io_write8(boss + 0x17u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(boss + 0x1Bu, 0u);
		return;
	}
	sprite_data_source = io_read32(boss + 0x1Cu);
	load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Reads a sprite command stream from the source data to configure the boss's attributes, speed, and
   position, returning the new sprite index and flags. */
void load_boss_sprite_data(uint32_t boss_object, uint32_t sprite_data_source, uint32_t *p_updated_sprite_index, uint32_t *p_sprite_flags)
{
	uint16_t updated_sprite_index = (uint16_t)*p_updated_sprite_index;
	uint8_t d0 = 0, d1 = 0, d3 = 0;
	uint16_t d0_2 = 0;
	uint32_t a6 = 0, d3_2 = 0, sprite_data = 0;

	for (;;)
	{
		d0 = mem_read8(sprite_data_source);
		sprite_data_source++;
		d1 = mem_read8(sprite_data_source);
		sprite_data_source++;
		if (d0 == 0xFFu)
		{
			io_write8(boss_object + 0x1Bu, 0xFFu);
			r67 = d1;
			return;
		}
		if (d0 != 0x80u)
			break;
		sprite_data_source = mem_read32(sprite_data_source);
	}
	io_write8(boss_object + 0x17u, d1);
	sprite_data = boss_object;
	a6 = sprite_data_source;
	d3 = mem_read8(a6);
	d0 = (uint8_t)d3;
	io_write8(boss_object, (io_read8(boss_object) & ~0xFu & (d3 >> 2) & 0x30u) | (d0 & 0xFu) | (d0 & 0x30u));
	*p_sprite_flags = 0u;
	a6++;
	set_sprite_attributes(boss_object, sprite_data, &d3_2, p_sprite_flags, &a6);
	io_write16(boss_object + 0x5Cu, (int8_t)mem_read8(a6));
	a6++;
	d0_2 = (uint16_t)(int8_t)mem_read8(a6);
	io_write16(boss_object + 0x5Eu, d0_2);
	io_write32(boss_object + 0x1Cu, a6 + 1u);
	io_write8(boss_object + 0x1Bu, 0u);
	r65 = d0_2;
	r67 = d1;
	*p_updated_sprite_index = (*p_updated_sprite_index & 0xFFFF0000u) | (d3_2 & 0xFFFFu);
}

/* Looks up a scale factor from the object's byte at offset 0xF and writes it to the object's size fields
   at offsets 0x10 and 0x14. */
uint32_t scale_object_size(uint32_t object)
{
	uint32_t a6 = 0;

	a6 = scale_table_ADDRESS;
	io_write16(object + 0x10u, scale_table[io_read8(object + 0xFu)]);
	io_write16(object + 0x14u, io_read16(object + 0x10u));
	return a6;
}

/* Reads the projectile's type byte and dispatches it to the appropriate per-type update routine through
   the jump table. */
void dispatch_boss_projectile(uint32_t count, uint32_t *p_priority_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_unused)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	count = (count & ~0xFFu) | io_read8(*p_projectile + 0x31u);
	action_table = code_table_058bce_ADDRESS;
	run_object_action_dispatch(action_table, &count, p_priority_flags, p_sprite_index, p_sprite_flags, p_base_y, &ignored, p_final_y, p_projectile, &ignored_2, p_unused, &ignored_3, &carry);
}

/* Updates the boss's sprite state and movement each frame, loading sprite data, refreshing the scroll
   line, and computing the movement vector. */
void update_boss_sprite_and_movement(uint32_t *p_scroll_offset, uint32_t *p_sprite_flags, uint32_t *p_updated_sprite_index, uint32_t *p_updated_speed, uint32_t *p_updated_x_velocity, uint32_t *p_updated_y_velocity, uint32_t *p_boss_object, uint32_t *p_data_pointer, uint32_t *p_tile_pattern_table, uint32_t *p_vector_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t boss_object = *p_boss_object;
	uint32_t data_pointer = *p_data_pointer;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d2_2 = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, d0 = 0, sprite_data_source = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(boss_object + 0x44u);
	a2 = a1;
	r50 = a2;
	if ((mem_read8(a1 + 0x22u) & 2u) != 0u)
	{
		find_next_object_in_memory(p_updated_x_velocity, &a1, &zero);
		if (zero == 0u)
		{
			io_write8(boss_object + 2u, io_read8(boss_object + 2u) & 0x7Fu);
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a2 + 0x50u);
			d1 = 8u;
			if ((mem_read8(a2 + 0xBu) & 0x10u) != 0u)
				d1 = (uint16_t)(0u - d1);
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + d1);
			d1 = 8u;
			if (io_read16(boss_object + 4u) != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a1 + 0xCu);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + io_read16(boss_object + 0x40u));
				d1 = 8u;
				io_write8(boss_object + 2u, io_read8(boss_object + 2u) | 0x80u);
			}
			io_write16(boss_object + 0x64u, d1);
			io_write16(boss_object + 0x50u, scroll_offset);
			scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a2 + 0x54u);
			d1 = 0x10u;
			r67 = 0x10u;
			d2 = 8u;
			r70 = 8u;
			if ((mem_read8(a2 + 0x23u) & 1u) != 0u)
			{
				d1 = 0xEu;
				r67 = 0xEu;
				d2 = 4u;
				r70 = 4u;
			}
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + d1);
			r65 = scroll_offset;
			if (io_read16(boss_object + 4u) != 0u)
			{
				scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a1 + 8u);
				scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset + io_read16(boss_object + 0x42u));
				r65 = scroll_offset;
				d2 = 8u;
				r70 = d2;
			}
			io_write16(boss_object + 0x54u, scroll_offset);
			io_write16(boss_object + 0x64u, d2);
		}
	}
	refresh_scroll_object_line(boss_object, p_sprite_flags, p_updated_sprite_index, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_tile_pattern_table, p_vector_table);
	if (io_read8(boss_object + 0x60u) != 0u)
	{
		t1 = io_read8(boss_object + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
		{
			if (io_read8(boss_object + 0x31u) == 4u)
			{
				d0 = (((io_read8(boss_object + 0x26u) | (r65 & 0xFF00u)) >> 5) & 7u) * 0xAu;
				a1 = data_058f9a_ADDRESS + d0;
				d0 = DATA8(a1);
				stack = a1 + 1u;
				a1 = sprite_stream_0677ca_ADDRESS;
				if ((mem_read8(io_read32(boss_object + 0x44u) + 0x27u) & 1u) != 0u)
					a1 = sprite_stream_067892_ADDRESS;
				stack_8 = a1;
				io_write8(boss_object, io_read8(boss_object) & 0xCFu);
				io_write8(boss_object, io_read8(boss_object) | d0);
				io_write8(boss_object + 0xFu, 0x10u);
				load_boss_sprite_data(boss_object, a1, p_sprite_flags, p_updated_sprite_index);
				a1 = stack_8;
				data_pointer = stack;
				d0 = DATA8(data_pointer);
				io_write8(boss_object + 0x80u, io_read8(boss_object + 0x80u) & 0xCFu);
				io_write8(boss_object + 0x80u, io_read8(boss_object + 0x80u) | d0);
				a2 = io_read32(boss_object + 0x44u);
				data_pointer++;
				if (io_read8(boss_object + 0x23u) == 0u)
				{
					mem_write16(a2 + 0xF6u, io_read16(boss_object + 0x50u));
					mem_write16(a2 + 0xF8u, io_read16(boss_object + 0x54u));
				}
				else
				{
					io_write16(boss_object + 0x50u, mem_read16(a2 + 0xF6u));
					io_write16(boss_object + 0x54u, mem_read16(a2 + 0xF8u));
				}
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = io_read8(boss_object + 0x26u);
							d0 = d0 >> 5;
							d2_2 = (uint8_t)d0;
							r70 = (r70 & ~0xFFu) | d2_2;
							d0 = (uint16_t)(d0 << 2);
							data_pointer = data_058fea_ADDRESS + d0;
							d0 = DATA16(data_pointer);
							data_pointer += 2u;
							if ((d2_2 == 0u || d2_2 == 4u) && (mem_read8(a2 + 0xBu) & 0x10u) != 0u)
								d0 = (uint16_t)(0u - d0);
							io_write16(boss_object + 0x50u, io_read16(boss_object + 0x50u) + d0);
							d0 = DATA16(data_pointer);
							io_write16(boss_object + 0x54u, io_read16(boss_object + 0x54u) + d0);
						}
					}
				}
				io_write16(boss_object + 0xD0u, io_read16(boss_object + 0x50u));
				io_write16(boss_object + 0xD4u, io_read16(boss_object + 0x54u));
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & 9u;
						if (d0 != 9u)
						{
							d0 = io_read8(boss_object + 0x26u);
							d0 = d0 >> 5;
							r70 = (r70 & ~0xFFu) | d0;
							d0 = (uint16_t)(d0 << 4);
							d0 = (uint16_t)(d0 + ((io_read8(boss_object + 0x23u) & 3u) << 2));
							data_pointer = data_05900a_ADDRESS + d0;
						}
					}
				}
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0x50u, io_read16(boss_object + 0x50u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0x3Cu, d0);
				data_pointer += 2u;
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0x54u, io_read16(boss_object + 0x54u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0x3Eu, d0);
				data_pointer += 2u;
				d0 = DATA16(data_pointer);
				io_write16(boss_object + 0xD0u, io_read16(boss_object + 0xD0u) + d0);
				d0 = (uint16_t)(d0 << 4);
				io_write16(boss_object + 0xBCu, d0);
				data_pointer += 2u;
				scroll_offset = DATA16(data_pointer);
				io_write16(boss_object + 0xD4u, io_read16(boss_object + 0xD4u) + scroll_offset);
				scroll_offset = (uint16_t)(scroll_offset << 4);
				r65 = scroll_offset;
				io_write16(boss_object + 0xBEu, scroll_offset);
				io_write8(boss_object + 0x30u, 1u);
				io_write16(boss_object + 0x64u, 2u);
				io_write16(boss_object + 0x66u, 2u);
				data_pointer += 2u;
				stack = a1;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &carry);
				sprite_data_source = stack;
				io_write8(boss_object + 0x80u, io_read8(boss_object));
				stack = boss_object;
				boss_object += 0x80u;
				io_write8(boss_object + 0xFu, 0x10u);
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				boss_object = stack;
				io_write16(boss_object + 0xF8u, io_read16(boss_object + 0x78u));
				io_write16(boss_object + 0xFCu, io_read16(boss_object + 0x7Cu));
				io_write16(boss_object + 0xE4u, 2u);
				io_write16(boss_object + 0xE6u, 2u);
				io_write8(boss_object + 0xB1u, 5u);
				io_write8(boss_object + 0xB0u, 1u);
				io_write8(boss_object + 0x82u, io_read8(boss_object + 0x82u) | 0x80u);
				io_write8(boss_object + 0xE0u, io_read8(boss_object + 0x60u));
				io_write8(boss_object + 0x21u, 1u);
				io_write8(boss_object + 0xA2u, 0u);
				io_write8(boss_object + 0xA1u, 1u);
				io_write16(boss_object + 0x84u, io_read16(boss_object + 4u));
				carry = 0u;
				io_write8(boss_object + 0x99u, io_read8(boss_object + 0x19u));
				r50 = a2;
			}
			else
			{
				a2 = sprite_stream_table_058eda_ADDRESS;
				if ((mem_read8(io_read32(boss_object + 0x44u) + 0x27u) & 1u) != 0u)
					a2 = sprite_stream_table_058f3a_ADDRESS;
				d0 = (((io_read8(boss_object + 0x26u) | (r65 & 0xFF00u)) >> 4) & 0xFu) * 6u;
				a1 = a2 + d0;
				scroll_offset = DATA16(a1);
				r65 = scroll_offset;
				sprite_data_source = DATA32(a1 + 2u);
				io_write8(boss_object, io_read8(boss_object) & 0xCFu);
				io_write8(boss_object, io_read8(boss_object) | scroll_offset);
				load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
				io_write16(boss_object + 0x64u, 2u);
				io_write16(boss_object + 0x66u, 2u);
				r50 = a2;
				update_boss_movement_vector(boss_object, p_updated_speed, p_updated_x_velocity, p_updated_y_velocity, p_vector_table, &carry);
			}
		}
	}
	else
	{
		io_write8(boss_object + 0x31u, io_read8(boss_object + 0x31u) + 1u);
		sprite_data_source = sprite_stream_067752_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, p_sprite_flags, p_updated_sprite_index);
		carry = reset_object_counters(boss_object);
	}
	*p_scroll_offset = scroll_offset;
	*p_boss_object = boss_object;
	*p_data_pointer = data_pointer;
	*p_carry = carry;
}

/* Computes the boss's movement vector from its direction and speed, updates its velocity fields, and
   increments the movement timer. */
void update_boss_movement_vector(uint32_t boss_object, uint32_t *p_updated_speed, uint32_t *p_x_velocity, uint32_t *p_y_velocity, uint32_t *p_vector_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t direction = 0;
	uint16_t updated_speed = 0;
	uint32_t d6 = 0;
	uint8_t t1 = 0;

	direction = io_read8(boss_object + 0x26u);
	updated_speed = io_read16(boss_object + 0x74u);
	r79 = updated_speed;
	updated_speed = (uint16_t)((updated_speed & ~0xFFu) | (r79 & 0xFFu));
	compute_direction_vector(direction, updated_speed, &d6, p_y_velocity, p_vector_table);
	r82 = d6;
	r84 = d6;
	io_write16(boss_object + 0x78u, (d6 & ~0xFFu) | (r82 & 0xFFu));
	io_write16(boss_object + 0x7Cu, *p_y_velocity);
	t1 = io_read8(boss_object + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(boss_object + 0x31u, t1 + 1u);
	*p_updated_speed = (*p_updated_speed & 0xFFFF0000u) | updated_speed;
	*p_x_velocity = d6;
	*p_carry = carry;
}

/* Fetches the scroll tile line for the object, then loads the appropriate sprite stream based on its
   state flags and resets its counters. */
void load_stage_scroll_sprite(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint32_t d7 = 0, sprite_data_source = 0;

	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, &d7, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = sprite_stream_067774_ADDRESS;
		load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		carry = reset_object_counters(object);
	}
	else
	{
		d0 = io_read16(object + 0x36u);
		r65 = d0;
		d1 = (uint8_t)d0;
		carry = 0u;
		if ((d0 & 0x30u) != 0u)
		{
			sprite_data_source = sprite_stream_067752_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
		else if ((d1 & 0x40u) == 0u)
			r67 = d1;
		else if ((d1 & 7u) == 4u)
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0674a8_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
		else
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_067486_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			carry = reset_object_counters(object);
		}
	}
	*p_tile_position = d7;
	*p_carry = carry;
}

/* Clears the object's counters at offsets 0x78, 0x7C and 0x60, then increments the byte at offset 0x31
   and returns whether it overflowed. */
uint32_t reset_object_counters(uint32_t object)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x60u, 0u);
	t1 = io_read8(object + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(object + 0x31u, t1 + 1u);
	return carry;
}

/* Clears the boss's object records if its state byte indicates the end of the sequence, otherwise leaves
   the records unchanged. */
void clear_boss_records_on_end(uint32_t boss_object, uint32_t *p_updated_pointer, uint32_t *p_updated_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	t1 = io_read8(boss_object + 0x1Bu);
	carry = t1 < 0xFFu;
	if (t1 == 0xFFu)
		clear_object_records(boss_object, p_updated_pointer, p_updated_count, &carry);
	*p_carry = carry;
}

/* Finds the next object in the chain and updates the scroll object's position from it, then decrements a
   timer and handles wrap-around when it reaches one. */
void update_scroll_object_position(uint32_t object, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(object + 0x44u);
	find_next_object_in_memory(p_count, &a1, &zero);
	if (zero == 0u)
	{
		io_write16(object + 0x50u, mem_read16(a1 + 0xCu) + io_read16(object + 0x40u));
		d0 = (uint16_t)(mem_read16(a1 + 8u) + io_read16(object + 0x42u));
		r65 = d0;
		io_write16(object + 0x54u, d0);
	}
	t1 = io_read8(object + 0x30u);
	carry = t1 == 0u;
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 2u, 0x81u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 3u);
		carry = 0u;
		io_write8(object + 0x60u, 0x80u);
	}
	*p_carry = carry;
}

/* Counts the object's timer down, fetches the scroll tile line, then loads the matching sprite stream
   and moves the object by its speed. */
void update_stage_scroll_sprite(uint32_t object, uint32_t *p_speed_flags, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t speed_flags = *p_speed_flags;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint8_t d1 = 0;
	uint32_t d7 = 0, sprite_data_source = 0;
	uint8_t t1 = 0, t5 = 0;
	uint16_t t4 = 0;
	uint32_t t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x30u, 1u);
		if (io_read8(object + 0xFu) < 0x20u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
			t2 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)io_read16(object + 0x3Cu) << 8);
			io_write16(object + 0x52u, t2);
			io_write16(object + 0x50u, t2 >> 16);
			speed_flags = (uint32_t)(int16_t)io_read16(object + 0x3Eu) << 8;
			t3 = io_read32(object + 0x54u) + speed_flags;
			io_write16(object + 0x56u, t3);
			io_write16(object + 0x54u, t3 >> 16);
			speed_flags |= io_read8(object + 0xFu);
			speed_flags = speed_flags & ~0xFF00u;
			speed_flags = (speed_flags & ~0xFFFFu) | ((uint16_t)speed_flags >> 3);
			io_write16(object + 0x64u, speed_flags);
			io_write16(object + 0x66u, speed_flags);
		}
	}
	fetch_scroll_line_with_speed(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, &d7, p_tile_data_table, p_tile_pattern_table);
	zero = check_object_bit_clear(object);
	if (zero == 0u)
	{
		sprite_data_source = sprite_stream_067774_ADDRESS;
		load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
		io_write8(object + 0xFu, 0x20u);
		carry = reset_object_counters(object);
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
		io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
		speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
		t4 = io_read16(object + 0x54u);
		carry = (uint16_t)(t4 + speed_flags) < t4;
		io_write16(object + 0x54u, t4 + speed_flags);
		r65 = speed_flags;
	}
	else
	{
		speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x36u);
		r65 = speed_flags;
		d1 = (uint8_t)speed_flags;
		t5 = speed_flags & 0x30u;
		carry = 0u;
		speed_flags = (speed_flags & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			sprite_data_source = sprite_stream_06781a_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
		else if ((d1 & 0x40u) == 0u)
			r67 = d1;
		else if ((d1 & 7u) == 4u)
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0674a8_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
		else
		{
			d7 = horse_rider_adjust_speed(d7, object);
			sprite_data_source = sprite_stream_0677e0_ADDRESS;
			load_boss_sprite_data(object, sprite_data_source, p_scroll_flags, p_map_base);
			io_write8(object + 0xFu, 0x20u);
			carry = reset_object_counters(object);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x48u);
			io_write16(object + 0x50u, io_read16(object + 0x50u) + speed_flags);
			speed_flags = (speed_flags & ~0xFFFFu) | io_read16(object + 0x4Au);
			speed_flags = (speed_flags & ~0xFFFFu) | (uint16_t)(speed_flags + 4u);
			t4 = io_read16(object + 0x54u);
			carry = (uint16_t)(t4 + speed_flags) < t4;
			io_write16(object + 0x54u, t4 + speed_flags);
			r65 = speed_flags;
		}
	}
	*p_speed_flags = speed_flags;
	*p_tile_position = d7;
	*p_carry = carry;
}

/* Fetches the scroll layer's tile line for the object and updates its animation state when the fetch
   succeeds. */
void fetch_scroll_layer_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_scroll_offset, uint32_t *p_tile_data, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t d7 = 0, scroll_flags = 0;

	*p_scroll_offset = 0u;
	r84 = 0u;
	d7 = 0xFFF4u;
	io_write16(scroll_object + 0x36u, 0u);
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(scroll_object, &scroll_flags, p_scroll_flags, p_map_base, p_tile_index, p_scroll_offset, &d7, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
		set_object_anim_value((uint8_t)*p_scroll_flags, (uint16_t)d7, scroll_object);
	io_write16(scroll_object + 0x36u, io_read16(scroll_object + 0x36u) | (*p_scroll_flags & ~0xFF00u) | (r74 & 0xFF00u));
	if (unk_104300 == 2u)
	{
		d0 = io_read16(scroll_object + 0x62u);
		r65 = d0;
		if (io_read16(scroll_object + 0x54u) <= d0)
			io_write8(scroll_object + 0x37u, io_read8(scroll_object + 0x37u) | 0x40u);
	}
	*p_tile_data = (*p_tile_data & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

/* Reads the scroll object's speed values and fetches the scroll tile line with those offsets, updating
   the animation on success. */
void fetch_scroll_line_with_speed(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint32_t tile_line = 0, tile_position = 0;

	tile_line = 4u;
	r84 = 4u;
	if (io_read16(scroll_object + 0x78u) == 0u)
	{
		tile_line = 0u;
		r84 = 0u;
	}
	else if ((int16_t)io_read16(scroll_object + 0x78u) < 0)
		tile_line = (uint16_t)(0u - tile_line);
	tile_position = 8u;
	if (io_read16(scroll_object + 0x7Cu) == 0u)
		tile_position = 0u;
	else if ((int16_t)io_read16(scroll_object + 0x7Cu) < 0)
		tile_position = (uint16_t)(0u - tile_position);
	io_write16(scroll_object + 0x36u, 0u);
	scroll_flags = 0u;
	fetch_scroll_line_full(scroll_flags, scroll_object, p_scroll_flags, p_map_base, p_tile_index, &tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	if (carry)
		set_object_anim_value((uint8_t)*p_scroll_flags, (uint16_t)tile_position, scroll_object);
	io_write16(scroll_object + 0x36u, io_read16(scroll_object + 0x36u) | (*p_scroll_flags & ~0xFF00u) | (r74 & 0xFF00u));
	*p_tile_line = tile_line;
	*p_tile_position = tile_position;
}

/* Sets the object's animation state and value, and when the state is 3 also sets additional flags in the
   object. */
void set_object_anim_value(uint8_t state_and_flags, uint16_t animation_value, uint32_t object)
{
	uint8_t d4 = 0;

	d4 = state_and_flags & 0xFu;
	if (d4 == 3u)
	{
		io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x30u);
		r76 = d4;
		return;
	}
	io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x40u);
	io_write16(object + 0x76u, animation_value);
	r76 = d4;
}

/* Spawns a boss projectile, choosing the animation table by the boss's state flags and optionally
   spawning a split shot. */
void spawn_boss_projectile_by_state(uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t direction = 0;
	uint16_t d0 = 0;
	uint32_t animation_table = 0, d3 = 0, speed_x = 0, sprite_data_source = 0;

	sprite_data_source = sprite_stream_table_067364_ADDRESS;
	if ((io_read8(boss + 0x23u) & 0x10u) != 0u)
	{
		animation_table = player_offset_table_067fc6_ADDRESS;
		speed_x = 0u;
		direction = 0u;
		spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
	}
	else
	{
		animation_table = player_offset_table_067aa6_ADDRESS;
		if ((io_read8(boss + 0x27u) & 2u) == 0u)
		{
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
		}
		else
		{
			animation_table = player_offset_table_067d36_ADDRESS;
			speed_x = 0u;
			direction = 0u;
			spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, p_projectile);
			d0 = io_read16(boss + 0x22u) & 9u;
			r65 = d0;
			if (d0 != 9u)
			{
				direction = 2u;
				spawn_boss_projectile_shot(direction, boss, spawn_offset, &speed_x, &d3, p_speed_y, p_count, p_projectile);
			}
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a projectile from the boss, choosing the sprite stream and horizontal speed by facing and
   state, and marks the projectile for split behaviour when the boss has not yet been hit. */
void spawn_boss_projectile_shot(uint8_t direction, uint32_t boss, uint32_t spawn_offset, uint32_t *p_speed_x, uint32_t *p_wave_state, uint32_t *p_speed_y, uint32_t *p_count, uint32_t *p_projectile)
{
	uint8_t d0 = 0;
	uint32_t animation_table = 0, d3 = 0, projectile = 0, speed_x = 0, sprite_data_source = 0;

	projectile = spawn_offset;
	sprite_data_source = sprite_stream_table_067384_ADDRESS;
	animation_table = player_offset_table_068096_ADDRESS;
	d0 = io_read8(boss + 0xCCu);
	speed_x = 0x10u;
	if (d0 < 0x90u)
		speed_x = (uint8_t)(0u - speed_x);
	if ((d0 == 0u || d0 == 0x80u) && (io_read8(boss + 0xBu) & 0x10u) != 0u)
		speed_x = (uint8_t)(0u - speed_x);
	if (io_read8(boss + 0x2Du) == 2u)
	{
		sprite_data_source = sprite_stream_table_067364_ADDRESS;
		speed_x = 0u;
	}
	spawn_boss_projectile_child((uint8_t)speed_x, direction, boss, sprite_data_source, animation_table, &d3, p_speed_y, p_count, &projectile);
	if (io_read8(boss + 0x20u) < 2u)
	{
		io_write8(projectile + 2u, 1u);
		io_write8(projectile + 0x31u, io_read8(projectile + 0x31u) + 3u);
		io_write8(projectile + 0x30u, 2u);
		io_write8(projectile + 0x60u, 0u);
	}
	*p_speed_x = speed_x;
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_projectile = projectile;
}

/* Spawns a projectile from the boss, loading its sprite data and setting up the projectile's position,
   velocity and animation fields, including the split child case. */
void spawn_boss_projectile_child(uint8_t speed_x, uint8_t direction, uint32_t boss, uint32_t sprite_data_source, uint32_t animation_table, uint32_t *p_x_position, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t projectile = *p_projectile;
	uint8_t d2 = 0;
	uint16_t d0 = 0, d1 = 0, d2_2 = 0, x_position = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, boss_object = 0, ignored = 0, object_record = 0;
	uint32_t stack = 0;

	if (io_read8(boss + 0x2Du) == 2u)
		projectile -= 0x80u;
	io_write8(projectile + 0x60u, 0x80u);
	io_write8(projectile + 0x23u, direction);
	d2 = io_read8(boss + 0xCCu);
	io_write8(projectile + 0x26u, speed_x + d2);
	sprite_data_source = mem_read32(sprite_data_source + ((uint8_t)((d2 >> 3) + 2u) & 0x1Cu));
	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data_source, &ignored, &sprite_flags);
	a0 = stack;
	io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
	io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
	find_next_object_in_io(a0, p_count, &object_record);
	r52 = object_record;
	d0 = mem_read16(((object_record & ~0xFFFFu) | (r52 & 0xFFFFu)) + 0xCu);
	d1 = mem_read16(((object_record & ~0xFFFFu) | (r52 & 0xFFFFu)) + 8u);
	d2_2 = io_read8(a0 + 0xCCu);
	d2_2 = d2_2 >> 3;
	d2_2 = (uint8_t)(d2_2 + 2u) >> 2;
	io_write8(projectile + 0x25u, (uint8_t)d2_2);
	if ((io_read8(a0 + 0x23u) & 1u) != 0u)
	{
		d2_2 -= 2u;
		if (d2_2 < 5u)
			d2_2 += 8u;
	}
	d2_2 = (uint16_t)(d2_2 * 6u);
	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		animation_table += 0x148u;
	a2 = mem_read32(animation_table + (int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 2));
	x_position = mem_read16(a2 + (int16_t)d2_2);
	sprite_flags = (sprite_flags & ~0xFFFFu) | mem_read16(a2 + 2u + (int16_t)d2_2);
	d2 = mem_read8(a2 + 4u + (int16_t)d2_2);
	if ((io_read8(a0 + 0xCCu) == 0u || io_read8(a0 + 0xCCu) == 0x80u) && (io_read8(a0 + 0xBu) & 0x10u) != 0u)
	{
		x_position = (uint16_t)(0u - x_position);
		d2 ^= 0x10u;
	}
	io_write16(projectile + 0x40u, x_position);
	io_write16(projectile + 0x42u, sprite_flags);
	d1 += sprite_flags;
	io_write16(projectile + 0x50u, d0 + x_position);
	io_write16(projectile + 0x52u, 0u);
	io_write16(projectile + 0x54u, d1);
	io_write16(projectile + 0x56u, 0u);
	io_write8(projectile, io_read8(projectile) | d2);
	io_write8(projectile + 0x31u, 0u);
	io_write8(projectile + 2u, 0x81u);
	io_write16(projectile + 0x48u, 0u);
	io_write16(projectile + 0x4Au, 0xFFFCu);
	io_write32(projectile + 0x44u, a0);
	io_write8(projectile + 0xFu, 0x20u);
	io_write16(projectile + 0x10u, 0x40u);
	io_write16(projectile + 0x14u, 0x40u);
	io_write16(projectile + 0x78u, 0u);
	io_write16(projectile + 0x7Cu, 0u);
	io_write8(projectile + 0x6Eu, 1u);
	io_write8(projectile + 6u, 0x40u);
	if ((io_read8(a0 + 0x23u) & 8u) == 0u)
		io_write8(projectile + 2u, io_read8(projectile + 2u) | 0x10u);
	d0 = 0x600u;
	if ((io_read8(a0 + 0x27u) & 1u) != 0u)
		d0 = 0x7C0u;
	io_write16(projectile + 0x74u, d0);
	io_write16(projectile + 0x64u, 8u);
	io_write16(projectile + 0x66u, 8u);
	io_write8(projectile + 0x38u, 1u);
	if (io_read8(a0 + 0x2Du) == 2u)
	{
		io_write8(projectile + 0x20u, 2u);
		io_write8(projectile + 0x21u, 2u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) + 2u);
		io_write8(projectile + 0x31u, io_read8(projectile + 0x31u) + 4u);
		a1 = projectile + 0x80u;
		io_write8(a1 + 0x23u, io_read8(projectile + 0x23u));
		io_write8(a1 + 0x23u, io_read8(a1 + 0x23u) + 1u);
		io_write8(a1 + 0x31u, 0u);
		io_write8(a1 + 2u, io_read8(projectile + 2u));
		io_write8(a1 + 2u, io_read8(a1 + 2u) & 0x7Fu);
		io_write8(a1 + 0xFu, 0x20u);
		io_write16(a1 + 0x10u, 0x40u);
		io_write16(a1 + 0x14u, 0x40u);
		io_write16(a1 + 0x78u, 0u);
		io_write16(a1 + 0x7Cu, 0u);
		io_write8(a1 + 0x6Eu, 1u);
		io_write8(a1 + 6u, 0x40u);
		io_write16(a1 + 0x64u, 8u);
		io_write16(a1 + 0x66u, 8u);
		io_write8(a1 + 0x38u, 1u);
		io_write8(a1 + 0x22u, 1u);
		io_write8(a1 + 0x20u, 2u);
		io_write8(a1 + 0x21u, 0u);
		io_write16(a1 + 0x58u, 0u);
		io_write16(a1 + 0x5Au, 0u);
		io_write8(a1 + 0x26u, io_read8(projectile + 0x26u));
		io_write32(a1 + 0x44u, a0);
		r50 = a2;
		r65 = d0;
		r67 = d1 & 0xFFu;
		r70 = d2;
		r74 = x_position;
		r76 = sprite_flags;
	}
	else
	{
		io_write8(projectile + 0x21u, 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) + 1u);
		r50 = a2;
		r65 = d0;
		r67 = d1 & 0xFFu;
		r70 = d2;
		r74 = x_position;
		r76 = sprite_flags;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_sprite_flags = sprite_flags;
	*p_projectile = projectile;
}

/* Sets the scroll object's refresh flag and fetches its scroll line with speed when the scroll offset is
   non-zero, then clears the animation counter if the object is scrolling. */
void refresh_scroll_object_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	io_write8(scroll_object + 0x37u, io_read8(scroll_object + 0x37u) | 0x80u);
	if (io_read16(scroll_object + 4u) != 0u)
	{
		fetch_scroll_line_with_speed(scroll_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		if ((io_read8(scroll_object + 0x37u) & 0x30u) != 0u)
			io_write8(scroll_object + 0x60u, 0u);
	}
}

/* Searches through a chain of object records in memory, advancing by 0x80 bytes each step, to find the
   next object whose byte at offset 0x74 is nonzero or until a count limit is reached. */
void find_next_object_in_memory(uint32_t *p_count, uint32_t *p_object_record, uint32_t *p_zero)
{
	uint32_t count = *p_count;
	uint32_t object_record = *p_object_record;
	uint32_t zero = *p_zero;
	uint32_t negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	count = (count & ~0xFFFFu) | mem_read16(object_record + 0x22u);
	count = count & ~0xFFF6u;
	r82 = count;
	if ((uint16_t)count == 1u)
	{
		t1 = mem_read8(object_record + 0x20u);
		zero = (uint8_t)(t1 - 1u) == 0u;
		if (t1 == 1u)
		{
			zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
			object_record += 0x80u;
		}
	}
	else
	{
		count = 5u;
		r82 = 5u;
		r84 = 5u;
		for (;;)
		{
			t2 = mem_read8(object_record + 0x74u);
			zero = t2 == 0u;
			if (t2 != 0u)
				break;
			t3 = count - 1u;
			count = t3;
			r82 = count;
			object_record += 0x80u;
			if (t3 == 0xFFFFu)
			{
				zero = 1u;
				r82 = 0u;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_record;
	*p_zero = zero;
}

/* Same search as find_next_object_in_memory but reads object fields through the I/O bus, advancing by
   0x80 bytes to locate the next object with a nonzero byte at offset 0x74. */
void find_next_object_in_io(uint32_t object, uint32_t *p_count, uint32_t *p_object_record)
{
	uint32_t count = *p_count;
	uint32_t object_record = 0;
	uint16_t t1 = 0;

	object_record = object;
	count = (count & ~0xFFFFu) | io_read16(object + 0x22u);
	count = count & ~0xFFF6u;
	r82 = count;
	if ((uint16_t)count == 1u)
	{
		if (io_read8(object + 0x20u) == 1u)
			object_record += 0x80u;
	}
	else
	{
		count = 5u;
		r82 = 5u;
		r84 = 5u;
		while (io_read8(object_record + 0x74u) == 0u)
		{
			t1 = count - 1u;
			count = t1;
			r82 = count;
			object_record += 0x80u;
			if (t1 == 0xFFFFu)
			{
				object_record = object;
				break;
			}
		}
	}
	*p_count = count;
	*p_object_record = object_record;
}

/* Reads the object's byte at offset 0x16 (plus one more if a flag bit is set at offset 0x27) and returns
   whether it is less than the value at offset 0x1B, negated. */
uint32_t check_object_below_threshold(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d1 = 0;

	d1 = io_read8(object + 0x16u);
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		d1++;
	carry = d1 < io_read8(object + 0x1Bu);
	carry = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) ^ 1u) & 1u;
	return carry;
}

/* Checks for sprite collisions by scanning rows of the object's sprite data, comparing against another
   sprite's position, and returns a collision flag. */
void check_sprite_row_collisions(uint32_t object, uint32_t *p_scan_pointer, uint32_t *p_row_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0;

	*p_row_pointer = io_read32(object + 0x1Cu);
	count = 7u;
	if (io_read8(object + 0x2Du) != 1u)
		count = 6u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(*p_row_pointer + 2u) != 0u)
		{
			*p_row_pointer += 0x80u;
			t1 = count - 1u;
			count = t1;
			if (t1 != 0xFFFFu)
				continue;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
		if (io_read8(object + 0x2Du) != 1u)
		{
			*p_row_pointer += 0x80u;
			carry = 0u;
			if (mem_read8(*p_row_pointer + 2u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		if ((io_read8(object + 0x27u) & 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
		*p_scan_pointer = *p_row_pointer + 0x80u;
		t2 = count - 1u;
		carry = (uint8_t)count == 0u;
		count = (uint16_t)((count & ~0xFFu) | t2);
		if ((int8_t)t2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			*p_carry = carry;
			return;
		}
		if (io_read8(object + 0x2Du) != 1u)
		{
			t3 = count - 1u;
			carry = (uint8_t)count == 0u;
			count = (uint16_t)((count & ~0xFFu) | t3);
			if ((int8_t)t3 < 0)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				*p_carry = carry;
				return;
			}
		}
		for (;;)
		{
			carry = 0u;
			if (mem_read8(*p_scan_pointer + 2u) == 0u)
			{
				if (io_read8(object + 0x2Du) == 1u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				*p_scan_pointer += 0x80u;
				carry = 0u;
				if (mem_read8(*p_scan_pointer + 2u) == 0u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
			*p_scan_pointer += 0x80u;
			t4 = count - 1u;
			count = t4;
			if (t4 == 0xFFFFu)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		break;
	}
	*p_carry = carry;
}

/* Unused: Checks for sprite collisions by scanning rows of the object's sprite data, but is never
   called. */
void unreached_05965c(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if ((mem_read8(object + 0x27u) & 1u) == 0u || mem_read8(object + 0xFDu) != 0u)
		return;
	a6 = mem_read32(object + 0x1Cu);
	count = 7u;
	d7 = 3u;
	if ((mem_read8(object + 0x27u) & 2u) != 0u)
		d7 += 3u;
	do
	{
		if (mem_read8(a6 + 2u) == 0u)
		{
			a6 += 0x80u;
			t1 = d7;
			d7 = (uint8_t)(t1 - 1u);
			if (t1 == 1u)
				return;
		}
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

/* Fetches the scroll layer line when the object has not transitioned and is moving left, then triggers a
   boss sprite reload and plays a sound on the transition condition. */
void handle_scroll_layer_transition(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t tile_position = *p_tile_position;
	uint16_t d0 = 0;
	uint32_t sprite_data_source = 0;

	if (io_read8(scroll_object + 0x31u) == 0u && (int16_t)io_read16(scroll_object + 0x7Cu) < 0)
	{
		fetch_scroll_layer_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table);
		scroll_flags = scroll_flags & ~0xF8u;
		if ((uint8_t)scroll_flags == 3u || (io_read8(scroll_object + 0x37u) & 0x40u) != 0u)
		{
			d0 = io_read16(scroll_object + 0x76u);
			r65 = d0;
			io_write16(scroll_object + 0x54u, io_read16(scroll_object + 0x54u) + d0);
			io_write8(scroll_object + 0x31u, io_read8(scroll_object + 0x31u) + 1u);
			clear_object_velocities(scroll_object);
			sprite_data_source = sprite_stream_0675ae_ADDRESS;
			load_boss_sprite_data(scroll_object, sprite_data_source, &scroll_flags, p_map_base);
			tile_position = 0x3Bu;
			*p_tile_pattern_table = queue_or_play_sound((uint8_t)tile_position, *p_tile_pattern_table);
		}
	}
	*p_scroll_flags = scroll_flags;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Advances the boss's sprite phase counter when it reaches the target phase, then loads the next sprite
   command stream to update the boss's animation state. */
void advance_boss_sprite_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t d0 = 0;
	uint32_t sprite_data_source = 0;

	if ((int16_t)io_read16(boss + 0x78u) >= 0)
		io_write16(boss + 0x7Au, 0u);
	if (io_read8(boss + 0x31u) != 0u)
		return;
	d0 = io_read16(boss + 0x62u);
	r65 = d0;
	if (d0 < io_read16(boss + 0x54u))
		return;
	io_write16(boss + 0x54u, d0);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	io_write16(boss + 0x7Cu, 0u);
	sprite_data_source = sprite_stream_0677a8_ADDRESS;
	load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Updates a wave object's scroll layer, boss sprite frame, and projectile screen position each tick, or
   clears the carry flag when the object is inactive. */
void update_wave_object_state(uint32_t wave_object, uint32_t *p_screen_x, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(wave_object + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		handle_scroll_layer_transition(wave_object, p_scroll_flags, p_map_base, p_tile_index, p_tile_line, p_tile_position, p_tile_data_table, p_tile_pattern_table);
		load_next_boss_sprite_frame(wave_object, p_scroll_flags, p_map_base);
		t1 = io_read8(wave_object + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(wave_object + 0x58u, io_read16(wave_object + 0x5Cu));
			io_write16(wave_object + 0x5Au, io_read16(wave_object + 0x5Eu));
			update_boss_projectile_screen_pos(wave_object, p_screen_x, p_tile_index, p_tile_line, p_tile_position, &carry);
		}
	}
	*p_carry = carry;
}

/* Advances the boss sprite phase and loads the next frame, copies the sprite position, and updates the
   projectile's screen position, flagging removal when the sprite data is exhausted. */
void update_boss_sprite_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		advance_boss_sprite_phase(projectile, &wave_state, p_sprite_flags);
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		t1 = io_read8(projectile + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Counts down the projectile's fuse and, when it is still active, computes the sprite position, copies
   it, and updates the screen position, flagging removal when the fuse expires. */
void update_timed_boss_projectile(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_sprite_position, uint32_t *p_carry)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t dest = 0, source = 0;
	uint16_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		t1 = io_read16(projectile + 0x30u);
		carry = t1 == 0u;
		io_write16(projectile + 0x30u, t1 - 1u);
		if (t1 == 1u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			source = io_read32(projectile + 0x44u);
			r50 = projectile;
			dest = r50;
			*p_sprite_position = compute_sprite_position(source, dest);
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Loads the next boss sprite frame and updates the projectile's screen position, flagging removal when
   the sprite data reaches its end marker. */
void update_boss_sprite_child(uint32_t projectile, uint32_t *p_scroll_x, uint32_t *p_wave_state, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t wave_state = *p_wave_state;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(projectile + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		load_next_boss_sprite_frame(projectile, &wave_state, p_sprite_flags);
		t1 = io_read8(projectile + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(projectile + 0x58u, io_read16(projectile + 0x5Cu));
			io_write16(projectile + 0x5Au, io_read16(projectile + 0x5Eu));
			update_boss_projectile_screen_pos(projectile, p_scroll_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_wave_state = (*p_wave_state & 0xFFFF0000u) | (wave_state & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a boss projectile's position from its sprite data when the boss is active, or clears the carry
   flag when inactive. */
void update_boss_projectile_position(uint32_t boss, uint32_t *p_projectile_count, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_projectile, uint32_t *p_carry)
{
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t final_y = *p_final_y;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		spawn_boss_projectile_on_frame_change(boss, p_tile_value, p_sprite_flags, &base_x, &final_y, p_projectile);
		load_next_boss_sprite_frame(boss, p_tile_value, p_sprite_flags);
		a1 = io_read32(boss + 0x44u);
		io_write16(boss + 0x50u, mem_read16(a1 + 0x50u) - io_read16(boss + 0x40u));
		io_write16(boss + 0x54u, mem_read16(a1 + 0x54u) - io_read16(boss + 0x42u));
		io_write16(boss + 0x58u, io_read16(boss + 0x5Cu));
		io_write16(boss + 0x5Au, io_read16(boss + 0x5Eu));
		update_single_projectile_position(boss, p_projectile_count, &base_y, &base_x, &final_y);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
	*p_carry = carry;
}

/* Checks whether the boss's frame has changed and, if so, spawns a projectile of type A or B depending
   on the boss state. */
void spawn_boss_projectile_on_frame_change(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint8_t d1 = 0;
	uint32_t a1 = 0, ignored = 0;

	a1 = io_read32(boss + 0x44u);
	d1 = mem_read8(a1 + 0x37u) & 0xFu;
	r67 = (r67 & ~0xFFu) | d1;
	if (d1 != (mem_read16(a1 + 0xEAu) & 0xFu))
	{
		a1 = boss;
		boss = io_read32(boss + 0x44u);
		if (io_read8(a1 + 0x1Au) == 6u)
			spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
		else
			spawn_boss_projectile_type_b(boss, p_tile_value, p_sprite_flags, &ignored, &screen_y, &offset, p_projectile);
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Advances the boss projectile's spawn state and sprite frame, copies the boss position, and updates the
   projectile's screen position. */
void update_boss_projectile(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_scale_value, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		update_boss_spawn_state(boss, &sprite_index, p_sprite_flags, p_scale_value);
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		io_write16(boss + 0x58u, io_read16(boss + 0x5Cu));
		io_write16(boss + 0x5Au, io_read16(boss + 0x5Eu));
		update_boss_projectile_screen_pos(boss, p_screen_x, &base_y, &base_x, p_final_y, &carry);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Advances the boss spawn sequence through its states, loading sprite data and scaling the boss on the
   first step, ticking a countdown on the second, and cycling animation frames on the remaining steps. */
void update_boss_spawn_state(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_scale_value)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data_source = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	if (io_read8(boss + 0x35u) != 0u)
	{
		if (io_read8(boss + 0x35u) == 1u)
		{
			sprite_data_source = sprite_stream_0678ec_ADDRESS;
			load_boss_sprite_data(boss, sprite_data_source, &sprite_index, p_sprite_flags);
			io_write8(boss + 0xFu, 8u);
			*p_scale_value = scale_object_size(boss);
			io_write8(boss + 0x34u, 0x20u);
			io_write8(boss + 6u, 0x40u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else if (io_read8(boss + 0x35u) == 3u)
		{
			t1 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(boss + 0x1Au, 0u);
				io_write16(boss + 2u, 0u);
			}
		}
		else
		{
			t2 = io_read32(boss + 0x54u) + pose_008000_ADDRESS;
			io_write16(boss + 0x56u, t2);
			io_write16(boss + 0x54u, t2 >> 16);
			io_write8(boss + 0xFu, io_read8(boss + 0xFu) + 1u);
			*p_scale_value = scale_object_size(boss);
			t3 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t3 - 1u);
			if (t3 == 1u)
			{
				io_write8(boss + 0x34u, 0x10u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
		}
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the next boss sprite frame, scales the projectile position by velocity ratios from the boss, and
   updates its screen position. */
void update_scaled_boss_projectile(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t screen_x = *p_screen_x;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t d0 = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(boss + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		load_next_boss_sprite_frame(boss, &sprite_index, p_sprite_flags);
		t1 = io_read8(boss + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			d0 = (int16_t)(int16_t)io_read16(boss + 0x5Cu) * 0x40u;
			d1 = io_read16(boss + 0x14u);
			d0 = d1 == 0u ? d0 : m68k_divs(d0, d1);
			if (d1 == 0u)
				halt_forever();
			io_write16(boss + 0x58u, d0);
			screen_x = (int16_t)(int16_t)io_read16(boss + 0x5Eu) * 0x40u;
			d1 = io_read16(boss + 0x10u);
			screen_x = d1 == 0u ? screen_x : m68k_divs(screen_x, d1);
			if (d1 == 0u)
				halt_forever();
			io_write16(boss + 0x5Au, screen_x);
			r67 = (r67 & ~0xFFu) | (d1 & 0xFFu);
			update_boss_projectile_screen_pos(boss, &screen_x, &base_y, &base_x, p_final_y, &carry);
		}
	}
	*p_screen_x = screen_x;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Updates a boss projectile's screen position by adding its scroll velocity, then checks whether it has
   left the visible area and sets the carry flag to signal removal. */
void update_boss_projectile_screen_pos(uint32_t projectile, uint32_t *p_x_position, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t base_y = *p_base_y;
	uint32_t base_x = *p_base_x;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t final_y = 0;

	apply_group_speed_offset(final_y, projectile);
	*p_final_y = update_entity_scroll_position(projectile);
	if (io_read8(projectile + 0x1Au) == 5u)
	{
		update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		x_position = (x_position & ~0xFFFFu) | io_read16(projectile + 0x50u);
		x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x60u);
		carry = (uint16_t)x_position < 0x130u;
		if ((uint16_t)x_position >= 0x130u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			r65 = x_position;
		}
		else
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(projectile + 0x54u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - 0x10u);
			carry = (uint16_t)x_position < 0xE0u;
			if ((uint16_t)x_position >= 0xE0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r65 = x_position;
			}
			else
			{
				update_single_projectile_position(projectile, &x_position, &base_y, &base_x, p_final_y);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
		}
	}
	*p_x_position = x_position;
	*p_base_y = (*p_base_y & 0xFFFF0000u) | (base_y & 0xFFFFu);
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_carry = carry;
}

/* Clears the explosion object at offset 0x280 from the player by resetting its state and sprite data
   when it is in the explosion state. */
void clear_explosion_object(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = object + 0x280u;
	if (io_read8(a1 + 0x1Au) == 6u)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
		}
	}
}

/* Clears the projectile object at offset 0x180 from the player by resetting its state and sprite data
   when it is in the active projectile state. */
void clear_projectile_object(uint32_t object)
{
	uint32_t a1 = 0;

	a1 = object + 0x180u;
	if (io_read8(a1 + 0x1Au) == 8u && io_read8(a1 + 2u) != 0u)
	{
		io_write8(a1 + 0x1Au, 0u);
		io_write16(a1 + 2u, 0u);
	}
}

/* Finds a free slot in the boss's projectile group, loads sprite data into it, positions it relative to
   the boss with a directional offset, and initialises its state as a new projectile. */
void spawn_boss_projectile_attack(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_0674da_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 8u;
		r70 = 8u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 1u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile = a6;
}

/* When the boss state is below six, clears a projectile slot, checks the screen boundary, and positions
   a boss projectile relative to the boss. */
void spawn_boss_projectile_type_a(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t tile_value = *p_tile_value;
	uint32_t threshold = *p_threshold;
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t projectile = *p_projectile;
	uint32_t carry = 0;
	uint32_t sprite_data = 0;

	if (io_read8(boss + 0x21u) < 6u)
	{
		projectile = boss + 0x280u;
		clear_word_array(projectile);
		io_write16(projectile + 0x10u, 0x40u);
		io_write16(projectile + 0x14u, 0x40u);
		io_write8(projectile + 0x1Au, 6u);
		screen_y = 0u;
		r82 = 0u;
		offset = io_read16(boss + 0xAEu);
		check_screen_boundary(boss, &tile_value, &threshold, &screen_y, &offset, &carry);
		r74 = tile_value;
		if (carry)
		{
			io_write16(boss + 0xEAu, (tile_value & ~0xFF00u) | (r74 & 0xFF00u));
			io_write16(boss + 0x36u, (tile_value & ~0xFF00u) | (r74 & 0xFF00u));
			io_write16(projectile + 0x40u, 0u);
			io_write16(projectile + 0x42u, 0x18u);
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, &tile_value, p_sprite_flags);
		}
		else
		{
			io_write16(projectile + 0x40u, 0x28u);
			io_write16(projectile + 0x42u, 0x18u);
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, &tile_value, p_sprite_flags);
		}
	}
	*p_tile_value = tile_value;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
	*p_projectile = projectile;
}

/* When the boss state is below four, clears a projectile slot with larger dimensions, checks the screen
   boundary, and positions a boss projectile relative to the boss. */
void spawn_boss_projectile_type_b(uint32_t boss, uint32_t *p_tile_value, uint32_t *p_sprite_flags, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_projectile)
{
	uint32_t threshold = *p_threshold;
	uint32_t screen_y = *p_screen_y;
	uint32_t offset = *p_offset;
	uint32_t projectile = *p_projectile;
	uint32_t carry = 0;
	uint32_t sprite_data = 0;

	if (io_read8(boss + 0x21u) < 4u)
	{
		projectile = boss + 0x180u;
		clear_word_array(projectile);
		io_write8(projectile + 0x1Au, 8u);
		screen_y = 0u;
		r82 = 0u;
		offset = 0xFFE7u;
		check_screen_boundary(boss, p_tile_value, &threshold, &screen_y, &offset, &carry);
		r74 = *p_tile_value;
		if (carry)
		{
			io_write16(projectile + 0x40u, 0u);
			io_write16(projectile + 0x42u, 0xBu);
			io_write16(projectile + 0x10u, 0x50u);
			io_write16(projectile + 0x14u, 0x50u);
			sprite_data = sprite_stream_0678a8_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, p_tile_value, p_sprite_flags);
		}
		else
		{
			io_write16(projectile + 0x40u, 4u);
			io_write16(projectile + 0x42u, 0xBu);
			io_write16(projectile + 0x10u, 0x40u);
			io_write16(projectile + 0x14u, 0x40u);
			sprite_data = sprite_stream_0676cc_ADDRESS;
			position_boss_projectile_relative(boss, sprite_data, projectile, p_tile_value, p_sprite_flags);
		}
	}
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
	*p_projectile = projectile;
}

/* Loads sprite data into a projectile slot and positions it relative to the boss's current coordinates,
   then sets its state and links it back to the boss object. */
void position_boss_projectile_relative(uint32_t boss, uint32_t sprite_data, uint32_t projectile, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0 = 0, boss_object = 0;
	uint32_t stack = 0;

	stack = boss;
	boss_object = projectile;
	load_boss_sprite_data(boss_object, sprite_data, &sprite_index, p_sprite_flags);
	a0 = stack;
	d0 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(projectile + 0x40u));
	d1 = (uint16_t)(io_read16(a0 + 0x54u) - io_read16(projectile + 0x42u));
	io_write16(projectile + 0x50u, d0);
	io_write16(projectile + 0x54u, d1);
	io_write8(projectile + 2u, 0x81u);
	io_write8(projectile + 0x21u, 1u);
	io_write8(projectile + 6u, io_read8(a0 + 6u));
	io_write32(projectile + 0x44u, a0);
	r65 = d0;
	r67 = d1 & 0xFFu;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss projectile at the boss's position, loads its sprite data, offsets its position by the
   facing direction, and sets it active. */
void spawn_boss_projectile(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		io_write16(a6 + 0x54u, (y_high_byte & ~0xFFu) | (r67 & 0xFFu));
		io_write16(a6 + 0x10u, x_high_byte | (r65 & 0xFF00u));
		io_write16(a6 + 0x14u, x_high_byte | (r65 & 0xFF00u));
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_0674fc_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 4u;
		r70 = 4u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		d0 += d2;
		r65 = d0;
		io_write16(a6 + 0x50u, d0);
		d1 += io_read16(a0 + 0xAEu);
		r67 = d1;
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + d1);
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 2u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
}

/* Spawns a second type of boss projectile, copying the boss's direction byte, loading its sprite data,
   and offsetting its position by the facing direction. */
void spawn_boss_projectile_type2(uint8_t x_high_byte, uint16_t y_high_byte, uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, p_count, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		io_write8(a6, io_read8(boss + 0xBu));
		io_write16(a6 + 0x54u, y_high_byte);
		io_write16(a6 + 0x10u, x_high_byte | (r65 & 0xFF00u));
		io_write16(a6 + 0x14u, x_high_byte | (r65 & 0xFF00u));
		stack = boss;
		boss_object = a6;
		sprite_data_source = sprite_stream_067546_ADDRESS;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 0xCu;
		r70 = 0xCu;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
		}
		d0 += d2;
		r65 = d0;
		io_write16(a6 + 0x50u, d0);
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + (d1 + io_read16(a0 + 0xAEu)));
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 3u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
}

/* Scans a group of 2 slots for one with a non-zero flag byte, returning the slot address and remaining
   count. */
void find_active_slot_in_group(uint32_t group, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t count = 0, found_slot = 0;
	uint16_t t1 = 0;

	count = 2u;
	found_slot = group + 0x280u;
	for (;;)
	{
		carry = 0u;
		if (io_read8(found_slot + 2u) == 0u)
			break;
		found_slot -= 0x80u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_count = count;
	*p_found_slot = found_slot;
	*p_carry = carry;
}

/* Spawns a boss explosion effect at the boss's position, choosing the sprite stream by the boss's facing
   direction, and sets its velocity and position offsets. */
void spawn_boss_explosion(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, ignored_2 = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(boss, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = boss;
		sprite_data_source = sprite_stream_067568_ADDRESS;
		if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
			sprite_data_source = 0x67598u;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &ignored_2, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = 0x14u;
		r70 = 0x14u;
		sprite_index = 0xFC00u;
		r74 = 0xFC00u;
		if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			r70 = d2;
			sprite_index = (uint16_t)(0u - sprite_index);
			r74 = sprite_index;
		}
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1 + 0x17u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, sprite_index);
		io_write16(a6 + 0x7Eu, 0xFFC0u);
		io_write16(a6 + 0x7Cu, 0x200u);
		io_write16(a6 + 0x62u, io_read16(a0 + 0x54u) - 0x21u);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | sprite_index;
	*p_explosion_slot = a6;
}

/* Finds a free projectile slot in the boss group, loads the boss sprite data into it, sets its position
   below the boss, plays a sound, and returns the slot. */
void spawn_boss_projectile_slot(uint32_t boss_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_projectile_slot, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0, stack_8 = 0;

	find_active_slot_in_group(boss_object, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack_8 = boss_object;
		stack = a6;
		sprite_data_source = sprite_stream_067878_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		sound_byte = 0x3Bu;
		queue_or_play_sound(sound_byte, a6);
		a0 = stack_8;
		a6 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 + 0x18u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write8(a6 + 0x31u, 1u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_projectile_slot = a6;
	*p_carry = carry;
}

/* Spawns a boss horse sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_boss_horse(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_067796_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d0 = io_read16(a0 + 0x50u);
		d1 = io_read16(a0 + 0x54u);
		d2 = (uint16_t)(d1 - 0x1Cu);
		io_write16(a6 + 0x62u, d2);
		io_write16(a6 + 0x50u, d0 - 8u);
		io_write16(a6 + 0x54u, d1 + 0xEu);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 7u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, 0xFF00u);
		io_write16(a6 + 0x7Au, 0x10u);
		io_write16(a6 + 0x7Cu, 0xFA00u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		r70 = d2 & 0xFFu;
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
	*p_carry = carry;
}

/* Spawns a boss rider sprite from its stream, positions it relative to the group object, and sets its
   animation and size. */
void spawn_boss_rider(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678ce_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Spawns a second boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_variant(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678d8_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Spawns a third boss rider sprite variant from its stream, positions it relative to the group object,
   and sets its animation and size. */
void spawn_boss_rider_third(uint32_t group, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0 = 0, a6 = 0, boss_object = 0, ignored = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	find_active_slot_in_group(group, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		clear_word_array(a6);
		stack = group;
		sprite_data_source = sprite_stream_0678e2_ADDRESS;
		boss_object = a6;
		load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
		a0 = stack;
		d1 = io_read16(a0 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 0xAu);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0 + 6u));
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
	*p_spawned_object = a6;
}

/* Checks the state byte of a group slot; if state 9, clears the slot's flag and counter, if state 10,
   sets the slot's action byte. */
void clear_or_flag_group_slot(uint32_t group)
{
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	count = 2u;
	for (;;)
	{
		a1 = group + 0x280u;
		if (io_read8(a1 + 0x1Au) == 9u)
		{
			if (io_read8(a1 + 2u) == 0u)
				return;
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
			return;
		}
		if (io_read8(a1 + 0x1Au) == 0xAu)
			break;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
			return;
	}
	if (io_read8(a1 + 2u) == 0u)
		return;
	io_write8(a1 + 0x35u, 1u);
}

/* Checks a group slot's state byte; if state 5, clears the slot and exits, otherwise carries the sub-5
   comparison result. */
void check_group_slot_state(uint32_t group, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	count = 2u;
	for (;;)
	{
		a1 = group + 0x280u;
		t1 = io_read8(a1 + 0x1Au);
		carry = t1 < 5u;
		if (t1 == 5u)
		{
			carry = 0u;
			if (io_read8(a1 + 2u) != 0u)
			{
				io_write8(a1 + 0x1Au, 0u);
				carry = 0u;
				io_write16(a1 + 2u, 0u);
			}
			r65 = count;
			break;
		}
		t2 = count - 1u;
		count = t2;
		if (t2 == 0xFFFFu)
		{
			r65 = count;
			break;
		}
	}
	*p_count = count;
	*p_carry = carry;
}

/* Checks the boss's variant flag to pick a projectile or sprite group, finds a free slot, and spawns a
   boss variant sprite into it. */
void spawn_boss_attack_variant(uint32_t boss_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t a6 = 0;

	if ((io_read8(boss_object + 0x23u) & 8u) != 0u)
	{
		find_active_slot_in_projectile_group(boss_object, p_slot_count, &a6, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, a6, &sprite_index, p_sprite_flags);
	}
	else
	{
		find_active_slot_in_group(boss_object, p_slot_count, &a6, &carry);
		if (carry == 0u)
			spawn_boss_variant_sprite(boss_object, a6, &sprite_index, p_sprite_flags);
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Spawns a boss variant sprite selected by two 2-bit fields from the source, computes its position, and
   sets its animation and size. */
void spawn_boss_variant_sprite(uint32_t source_object, uint32_t target_object, uint32_t *p_sprite_index, uint32_t *p_sprite_flags)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t a0 = 0, boss_object = 0, dest = 0, source = 0, sprite_data_source = 0;
	uint32_t stack = 0;

	clear_word_array(target_object);
	stack = source_object;
	sprite_data_source = sprite_stream_table_0673a4[(io_read8(source_object + 0xFFu) & 3u) * 4u + (io_read8(source_object + 0x20u) & 3u)];
	boss_object = target_object;
	load_boss_sprite_data(boss_object, sprite_data_source, &sprite_index, p_sprite_flags);
	a0 = stack;
	source = a0;
	r50 = target_object;
	dest = r50;
	compute_sprite_position(source, dest);
	io_write8(target_object + 2u, 0x91u);
	io_write8(target_object + 0xFu, 0x20u);
	io_write16(target_object + 0x10u, 0x40u);
	io_write16(target_object + 0x14u, 0x40u);
	io_write8(target_object + 0x1Au, 5u);
	io_write8(target_object + 0x21u, 1u);
	io_write8(target_object + 6u, 0x40u);
	io_write16(target_object + 0x30u, 0x78u);
	io_write32(target_object + 0x44u, a0);
	io_write8(target_object + 3u, io_read8(target_object + 3u) & 0x7Fu);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Scans a group of 7 slots starting from the object's pointer plus offset, finding one with a non-zero
   flag byte. */
void find_active_slot_in_projectile_group(uint32_t object, uint32_t *p_count, uint32_t *p_found_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t count = 0, found_slot = 0;
	uint16_t t1 = 0;

	found_slot = io_read32(object + 0x1Cu) + 0x380u;
	count = 7u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(found_slot + 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
		found_slot -= 0x80u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_count = count;
	*p_found_slot = found_slot;
	*p_carry = carry;
}

/* Reads position and frame from a source record, adds a table-based offset selected by a flag, and
   writes the result to a destination. */
uint32_t compute_sprite_position(uint32_t source, uint32_t dest)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a3 = 0;

	d0 = io_read16(source + 0x50u);
	d1 = io_read16(source + 0x54u);
	d2 = (uint16_t)((uint32_t)io_read8(source + 0xFFu) << 2);
	a3 = offset_pairs_059fb2_ADDRESS;
	if ((io_read8(source + 0x23u) & 8u) != 0u)
		a3 = 0x59FC2u;
	d1 += DATA16(a3 + 2u + d2);
	io_write16(dest + 0x50u, d0 + DATA16(a3 + d2));
	io_write16(dest + 0x54u, d1);
	r67 = d1 & 0xFFu;
	r70 = d2 & 0xFFu;
	return a3;
}

/* Zeros 32 consecutive pairs of 16-bit words starting at the given address. */
void clear_word_array(uint32_t array)
{
	for (uint32_t repeat = 0; repeat < 31u; repeat++)
	{
		io_write16(array + 2u, 0u);
		io_write16(array, 0u);
		array += 4u;
	}
	io_write16(array + 2u, 0u);
	io_write16(array, 0u);
}

/* Sets the layer type to scroll and fetches the scroll tile line for the background layer. */
void fetch_scroll_line_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 8u;
	scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, &ignored, p_map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to scroll and fetches the scroll tile line with full condition flags for the
   background layer. */
void fetch_scroll_line_full_scroll_layer(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	r67 = 8u;
	fetch_scroll_tile_line(scroll_object, &scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to map and fetches the map tile line for the overlay layer. */
void fetch_scroll_line_map_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 0x10u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the layer type to map and fetches the map tile line with full condition flags for the overlay
   layer. */
void fetch_scroll_line_full_map_layer(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t ignored = 0;

	r67 = 0x10u;
	scroll_offset = (scroll_offset & ~0xFFu) | (r82 & 0xFFu);
	fetch_scroll_tile_line(scroll_object, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets the tile size to 32 pixels and fetches the scroll tile attributes for the current line using the
   full fetch routine. */
void fetch_scroll_line_full(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t ignored = 0;

	r67 = 0x20u;
	fetch_scroll_tile_line(scroll_object, &scroll_flags, &ignored, p_map_base, p_tile_index, p_tile_offset, &tile_line, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the scroll offset and tile position from the scroll object, then fetches the tile attributes
   for the current scroll line. */
void fetch_scroll_tile_line(uint32_t scroll_object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t tile_mask = 0;
	uint16_t t1 = 0;

	scroll_flags = (uint8_t)(scroll_flags | 0x80u);
	scroll_offset = (uint16_t)(scroll_offset + io_read16(scroll_object + 0x50u) - 0x60u);
	r82 = scroll_offset;
	t1 = io_read16(scroll_object + 0x54u);
	carry = (uint16_t)(tile_position + t1) < (uint16_t)tile_position;
	extend = carry;
	tile_position = (uint16_t)(tile_position + t1);
	tile_mask = (uint8_t)(r67 & 0xFFu);
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets the tile size to 32 pixels and fetches the scroll tile attributes for the current line using the
   simple fetch routine. */
void fetch_scroll_line_simple(uint8_t scroll_flags, uint32_t tile_position, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	r67 = 0x20u;
	fetch_scroll_tile_line_simple(scroll_flags, scroll_object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, &ignored, &carry);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_carry = carry;
}

/* Computes the scroll offset and tile position from the scroll object and fetches the tile attributes
   for the current line. */
void fetch_scroll_tile_line_simple(uint32_t scroll_flags, uint32_t scroll_object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t tile_position = *p_tile_position;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t tile_mask = 0;

	scroll_offset = (uint16_t)(scroll_offset + io_read16(scroll_object + 0x50u) - 0x60u);
	r82 = scroll_offset;
	tile_position = (uint16_t)(tile_position + io_read16(scroll_object + 0x54u));
	tile_mask = (uint8_t)(r67 & 0xFFu);
	fetch_scroll_tile_attributes(tile_mask, &scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, &zero, &negative, &overflow, &carry, &extend);
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_carry = carry;
}

/* Fetches the tile attributes for the current scroll position by adjusting the scroll, looking up the
   metatile and tile pattern, and storing the result in the tile cache registers. */
void fetch_scroll_tile_attributes(uint8_t tile_mask, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_speed, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t map_base = *p_map_base;
	uint32_t tile_index = *p_tile_index;
	uint32_t tile_offset = *p_tile_offset;
	uint32_t tile_line = *p_tile_line;
	uint16_t scroll_speed = (uint16_t)*p_scroll_speed;
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t d6 = 0;
	uint16_t a4 = 0, d7 = 0;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint8_t t2 = 0, t4 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0, t3 = 0, t5 = 0, t6 = 0;

	unk_106106 = (scroll_speed & ~0xFFu) | (r82 & 0xFFu);
	unk_106108 = scroll_offset;
	if (unk_104300 != 1u || (scroll_flags & 1u) == 0u)
	{
		set_scroll_layer_parameters(&scroll_flags, &tile_index, &tile_offset, &tile_line, p_tile_data_table, p_tile_pattern_table);
		unk_106160 = tile_line;
		map_base = LINKED(map_base, r70 & 0xFFFFu);
		scroll_speed = (uint16_t)((scroll_speed & ~0xFFu) | (r82 & 0xFFu));
		adjust_scroll_position((uint16_t)map_base, scroll_speed, &scroll_flags, &tile_index, &tile_offset, &tile_line, &scroll_offset);
		if ((scroll_flags & 0x40u) == 0u)
		{
			tile_offset = LINKED(tile_offset, (uint16_t)(0u - tile_offset));
			tile_line = (tile_line & ~0xFFFFu) | (uint16_t)(tile_line - 0x100u);
			tile_line = (tile_line & ~0xFFFFu) | (uint16_t)(tile_line + tile_offset);
			scroll_offset = (uint16_t)(scroll_offset + tile_line);
			tile_line = (tile_line & ~0xFFFFu) | unk_105818;
			unk_105818 = scroll_offset + tile_line;
			a2 = 0x106800u + (int16_t)io_read16(PROTECTION_1C0800);
			r50 = a2;
			tile_offset = IN_PAGE(tile_offset, mem_read8(a2));
		}
		else if ((scroll_flags & 0x20u) == 0u)
		{
			map_base = ((uint16_t)tile_index >> 3) & 3u;
			r70 = map_base;
			tile_index = LINKED(tile_index, (uint16_t)tile_index >> 5);
			tile_line = ((uint16_t)tile_offset >> 3) & 3u;
			tile_offset = (uint16_t)tile_offset >> 5;
			d6 = (uint8_t)tile_offset;
			tile_offset = (tile_offset >> 3) * ((uint16_t)scroll_offset >> 8);
			if ((scroll_flags & 4u) != 0u)
			{
				stack = tile_index;
				tile_offset = mem_read8(*p_tile_pattern_table + (int16_t)(((uint16_t)tile_index >> 3) + tile_offset));
				tile_offset = (uint16_t)(tile_offset - 1u);
				tile_index = stack & ~0xFFF8u;
			}
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 3));
			tile_offset = (uint16_t)(tile_offset << 6);
			tile_offset = (uint16_t)(tile_offset + (d6 & 7u));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + tile_offset));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 1));
			tile_offset = mem_read16(*p_tile_data_table + (int16_t)tile_index);
			tile_index = LINKED(tile_index, tile_offset) << 7;
			tile_index = (tile_index << 16) | (tile_index >> 16);
			tile_index = LINKED(tile_index, tile_index & 0x7Fu);
			tile_index = LINKED(tile_index, (uint16_t)(tile_index << 4));
			scroll_speed = (uint16_t)(map_base << 2);
			r82 = scroll_speed;
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + scroll_speed));
			tile_index = LINKED(tile_index, (uint16_t)(tile_index + tile_line));
			tile_offset = IN_PAGE(tile_offset, metatile_attributes_05e1da[(uint16_t)tile_index]);
		}
		a4 = 0xE9DAu;
		tile_offset = LINKED(tile_offset, tile_offset & 0xFFu);
		tile_offset = LINKED(tile_offset, (uint16_t)(tile_offset << 1));
		tile_offset = LINKED(tile_offset, attribute_words_05e9da[(uint16_t)tile_offset / 2u]);
		tile_index = LINKED(tile_index, (uint16_t)tile_offset);
		tile_line = (tile_line & ~0xFFFFu) | (uint16_t)tile_offset;
		tile_line = tile_line & ~0xFFF8u;
		tile_index = LINKED(tile_index, (uint16_t)(tile_index << 2));
		tile_index = LINKED(tile_index, tile_index & 0xF00u);
		tile_index = LINKED(tile_index, (uint16_t)(tile_index | tile_line));
		d7 = unk_106108;
		t1 = unk_106160;
		carry = (uint16_t)(d7 + t1) < d7;
		extend = carry;
		d7 = (d7 + t1) & 7u;
		t2 = tile_offset & tile_mask;
		tile_offset = IN_PAGE(tile_offset, t2);
		if (t2 == 0u)
		{
			t3 = 0u - d7;
			overflow = 0u - d7 != (uint32_t)(int16_t)(0u - d7);
			negative = t3 >> 15;
			zero = t3 == 0u;
			scroll_offset = t3;
			t4 = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xEEu;
			extend = t4 >> 4;
			negative = t4 >> 3;
			zero = (t4 >> 2) & 1u;
			overflow = (t4 >> 1) & 1u;
			carry = t4 & 1u;
			r52 = a4;
			r74 = tile_index;
			r76 = tile_offset;
			r79 = tile_line;
		}
		else
		{
			t5 = d7 ^ 7u;
			negative = t5 >> 15;
			overflow = 0u;
			carry = 0u;
			scroll_offset = t5;
			zero = (scroll_flags & 0x10u) == 0u;
			if ((scroll_flags & 0x10u) != 0u)
			{
				zero = (scroll_flags & 0x40u) == 0u;
				if ((scroll_flags & 0x40u) == 0u)
				{
					tile_offset = LINKED(tile_offset, (uint16_t)tile_index);
					tile_offset = (tile_offset & ~0xFFu) | (uint8_t)(tile_offset - 1u);
					if ((uint8_t)tile_offset < 2u)
					{
						map_base = LINKED(map_base, (uint16_t)(unk_106012 >> 16u));
						map_base = LINKED(map_base, (uint16_t)(map_base + unk_106106));
						map_base = LINKED(map_base, map_base & 7u);
						if ((uint8_t)tile_offset != 0u)
							map_base = LINKED(map_base, (uint16_t)(map_base ^ 7u));
						map_base = LINKED(map_base, (uint16_t)(map_base - 8u));
						r70 = map_base;
						t6 = scroll_offset + map_base;
						carry = (uint16_t)(scroll_offset + map_base) < scroll_offset;
						overflow = scroll_offset + (int16_t)map_base != (uint32_t)(int16_t)(scroll_offset + map_base);
						extend = carry;
						negative = t6 >> 15;
						zero = t6 == 0u;
						scroll_offset = t6;
					}
					else
					{
						a2 = r50 - 0x40u;
						r50 = a2;
						if (a2 < 0x106800u)
						{
							a2 = a2 - 0x106800u + unk_107000_ADDRESS;
							r50 = a2;
						}
						map_base = IN_PAGE(map_base, mem_read8(a2));
						a4 = 0xE9DAu;
						map_base = LINKED(map_base, map_base & 0xFFu);
						carry = (uint16_t)map_base >> 15;
						extend = carry;
						map_base = LINKED(map_base, (uint16_t)(map_base << 1));
						map_base = LINKED(map_base, attribute_words_05e9da[(uint16_t)map_base / 2u]);
						tile_offset = LINKED(tile_offset, (uint16_t)map_base);
						t7 = map_base & tile_mask;
						negative = t7 >> 7;
						zero = t7 == 0u;
						overflow = 0u;
						carry = 0u;
						r70 = IN_PAGE(map_base, t7);
						if (t7 != 0u)
						{
							map_base = LINKED(map_base, (uint16_t)tile_offset);
							r70 = map_base;
							tile_offset = LINKED(tile_offset, tile_offset & 7u);
							carry = (uint8_t)tile_offset == 0u;
							extend = carry;
							tile_offset = (tile_offset & ~0xFFu) | (uint8_t)(tile_offset - 1u);
							t8 = tile_offset - 2u;
							carry = (uint8_t)tile_offset < 2u;
							overflow = (int8_t)tile_offset - 2u != (uint32_t)(int8_t)(tile_offset - 2u);
							negative = t8 >> 7;
							zero = t8 == 0u;
							if ((uint8_t)tile_offset < 2u)
							{
								tile_index = LINKED(tile_index, tile_index & 0xFC00u);
								tile_index = LINKED(tile_index, (uint16_t)(tile_index | tile_offset));
								tile_index = (tile_index & ~0xFFu) | (uint8_t)(tile_index + 1u);
								map_base = LINKED(map_base, (uint16_t)(map_base << 2));
								map_base = LINKED(map_base, map_base & 0xF00u);
								tile_index = LINKED(tile_index, (uint16_t)(tile_index | map_base));
								scroll_offset = (uint16_t)(scroll_offset + 8u);
								map_base = LINKED(map_base, (uint16_t)(unk_106012 >> 16u));
								map_base = LINKED(map_base, (uint16_t)(map_base + unk_106106));
								map_base = LINKED(map_base, map_base & 7u);
								if ((uint8_t)tile_offset != 0u)
									map_base = LINKED(map_base, (uint16_t)(map_base ^ 7u));
								map_base = LINKED(map_base, (uint16_t)(map_base - 8u));
								r70 = map_base;
								t6 = scroll_offset + map_base;
								carry = (uint16_t)(scroll_offset + map_base) < scroll_offset;
								overflow = scroll_offset + (int16_t)map_base != (uint32_t)(int16_t)(scroll_offset + map_base);
								extend = carry;
								negative = t6 >> 15;
								zero = t6 == 0u;
								scroll_offset = t6;
							}
						}
					}
				}
			}
			t9 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
			extend = t9 >> 4;
			negative = (t9 >> 3) & 1u;
			zero = (t9 >> 2) & 1u;
			overflow = (t9 >> 1) & 1u;
			carry = t9 & 1u;
			r52 = a4;
			r74 = tile_index;
			r76 = tile_offset;
			r79 = tile_line;
		}
	}
	else
	{
		negative = 0u;
		zero = 0u == 0u;
		overflow = 0u;
		carry = 0u;
		tile_index = 0u;
		r74 = 0u;
		t10 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
		extend = t10 >> 4;
		negative = (t10 >> 3) & 1u;
		zero = (t10 >> 2) & 1u;
		overflow = (t10 >> 1) & 1u;
		carry = t10 & 1u;
	}
	*p_scroll_flags = (*p_scroll_flags & 0xFFFFFF00u) | (scroll_flags & 0xFFu);
	*p_map_base = map_base;
	*p_tile_index = tile_index;
	*p_tile_offset = tile_offset;
	*p_tile_line = tile_line;
	*p_scroll_speed = (*p_scroll_speed & 0xFFFF0000u) | scroll_speed;
	*p_scroll_offset = (*p_scroll_offset & 0xFFFF0000u) | (scroll_offset & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

/* Sets scroll layer parameters (scroll positions, tile and palette bases, map data) from the active
   configuration selected by the flag bit. */
void set_scroll_layer_parameters(uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_tile_base, uint32_t *p_palette_base)
{
	uint32_t flags = *p_flags;
	uint32_t scroll_x = *p_scroll_x;
	uint32_t scroll_y = *p_scroll_y;
	uint8_t low_byte = 0;
	uint16_t map_base = 0;

	if ((flags & 1u) != 0u)
	{
		scroll_x = (scroll_x & ~0xFFu) | unk_106008;
		scroll_x = (scroll_x & ~0xFFu) | ((uint8_t)scroll_x >> 4);
		scroll_x = scroll_x & ~0xF9u;
		scroll_x = scroll_x | 0x80u;
		flags = combine_byte_pair(flags, (uint8_t)scroll_x);
		scroll_x = (scroll_x & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D0 >> 16u) < 0)
			scroll_x += 0xFF00u;
		scroll_x = (scroll_x << 16) | (scroll_x >> 16);
		scroll_y = (scroll_y & ~0xFFFFu) | (uint16_t)(unk_10601E >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D4 >> 16u) < 0)
			scroll_y += 0xFF00u;
		scroll_y = (scroll_y << 16) | (scroll_y >> 16);
		r70 = unk_10600E;
		map_base = unk_106010;
		*p_tile_base = unk_1060F2;
		*p_palette_base = unk_1060EA;
		unk_106100 = unk_1060FC;
		unk_106101 = unk_1060FD;
		unk_106102 = unk_1060FE;
		unk_106103 = unk_1060FF;
	}
	else
	{
		low_byte = unk_106008 & 6u;
		flags = combine_byte_pair(flags, low_byte);
		scroll_x = unk_106012;
		if ((int16_t)(((uint32_t)unk_1040C8 << 8u) | unk_1040C9) < 0)
			scroll_x += 0xFF00u;
		scroll_x = (scroll_x << 16) | (scroll_x >> 16);
		scroll_y = unk_106016;
		if ((int16_t)(uint16_t)(unk_1040CC >> 16u) < 0)
			scroll_y += 0xFF00u;
		scroll_y = (scroll_y << 16) | (scroll_y >> 16);
		r70 = unk_10600A;
		map_base = AT16(unk_10600C, -1);
		*p_tile_base = unk_1060EE;
		*p_palette_base = unk_1060E6;
		unk_106100 = unk_1060F8;
		unk_106101 = unk_1060F9;
		unk_106102 = unk_1060FA;
		unk_106103 = unk_1060FB;
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | map_base;
	*p_scroll_x = scroll_x;
	*p_scroll_y = scroll_y;
}

/* Packs a byte into the low half of a word taken from the high byte of a value shifted right by three. */
uint32_t combine_byte_pair(uint32_t value, uint8_t low_byte)
{
	value = (value & ~0xFFu) | ((uint8_t)value >> 3);
	value = value | (uint8_t)low_byte;
	return value;
}

/* Adjusts the scroll position by the speed, wrapping the map base and tile index when the offset goes
   out of range. */
void adjust_scroll_position(uint16_t screen_width, uint16_t scroll_speed, uint32_t *p_flags, uint32_t *p_map_base, uint32_t *p_scroll_x, uint32_t *p_scroll_y, uint32_t *p_new_offset)
{
	uint32_t flags = *p_flags;
	uint32_t map_base = *p_map_base;
	uint32_t scroll_x = *p_scroll_x;
	uint32_t scroll_y = *p_scroll_y;
	uint32_t new_offset = *p_new_offset;
	uint32_t carry = 0;
	uint8_t t1 = 0, t2 = 0;

	set_screen_offset((uint16_t)scroll_x, (uint16_t)scroll_y, scroll_speed, &flags, &new_offset, &carry);
	if (carry)
	{
		subtract_and_check_range(&flags, &map_base, &scroll_x, &scroll_y, &new_offset, &carry);
		if (carry == 0u)
		{
			scroll_x = (uint16_t)(scroll_x - 0x160u + scroll_speed);
			if ((int16_t)scroll_x < 0)
			{
				t1 = unk_106103;
				scroll_x = (scroll_x & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = 0u;
			}
			else if ((uint16_t)screen_width <= scroll_x)
			{
				t2 = unk_106102;
				scroll_x = (scroll_x & ~0xFFu) | t2;
				if (t2 == 0u)
				{
					map_base = (map_base & ~0xFFu) | (uint8_t)scroll_x;
					flags = (uint8_t)(flags | 0x20u);
				}
				else
					scroll_x = (uint16_t)(screen_width - 8u);
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | (flags & 0xFFu);
	*p_map_base = (*p_map_base & 0xFFFF0000u) | (map_base & 0xFFFFu);
	*p_scroll_x = (*p_scroll_x & 0xFFFF0000u) | (scroll_x & 0xFFFFu);
	*p_scroll_y = (*p_scroll_y & 0xFFFF0000u) | (scroll_y & 0xFFFFu);
	*p_new_offset = (*p_new_offset & 0xFFFF0000u) | (new_offset & 0xFFFFu);
}

/* Subtracts a value from a base and stores the result, setting a flag byte when the result goes out of
   range. */
void subtract_and_check_range(uint32_t *p_flags, uint32_t *p_low_result, uint32_t *p_low_byte, uint32_t *p_difference, uint32_t *p_old_value, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t low_result = (uint16_t)*p_low_result;
	uint8_t low_byte = (uint8_t)*p_low_byte;
	uint16_t difference = (uint16_t)*p_difference;
	uint16_t old_value = (uint16_t)*p_old_value;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t t1 = 0;

	difference = (uint16_t)(difference - 0xF8u + old_value);
	old_value = (uint16_t)low_result;
	if ((int16_t)difference < 0)
	{
		low_byte = unk_106101;
		low_result = (uint16_t)((low_result & ~0xFFu) | low_byte);
		carry = 0u;
		flags |= 0x20u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		t1 = low_result - 0x21u;
		carry = t1 < difference;
		low_result = (uint16_t)(t1 - difference);
		if (t1 < difference)
		{
			low_byte = unk_106100;
			low_result = (uint16_t)((low_result & ~0xFFu) | low_byte);
			carry = 0u;
			flags |= 0x20u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_low_result = (*p_low_result & 0xFFFF0000u) | low_result;
	*p_low_byte = (*p_low_byte & 0xFFFFFF00u) | low_byte;
	*p_difference = (*p_difference & 0xFFFF0000u) | difference;
	*p_old_value = (*p_old_value & 0xFFFF0000u) | old_value;
	*p_carry = carry;
}

/* Stores screen offset values and sets a flag byte when the offset exceeds a threshold or a scroll
   position is too large. */
void set_screen_offset(uint16_t x_value, uint16_t y_value, uint16_t scroll_pos, uint32_t *p_flags, uint32_t *p_new_offset, uint32_t *p_carry)
{
	uint8_t flags = (uint8_t)*p_flags;
	uint16_t new_offset = (uint16_t)*p_new_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	unk_105818 = x_value;
	unk_105A0A = y_value;
	new_offset -= 0x10u;
	if ((flags & 0x80u) != 0u)
	{
		unk_105CB0 = scroll_pos;
		unk_105806 = new_offset;
		unk_1058FC = 0x8ABCu;
		carry = 0u;
		flags |= 0x40u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		unk_105CB0 = scroll_pos;
		if (new_offset >= 0xE0u)
		{
			unk_105806 = new_offset;
			unk_1058FC = 0x8ABCu;
			carry = 0u;
			flags |= 0x40u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			unk_105806 = new_offset;
			if (scroll_pos >= 0x160u)
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				flags |= 0x40u;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				flags = (uint8_t)flags;
			}
		}
	}
	*p_flags = (*p_flags & 0xFFFFFF00u) | flags;
	*p_new_offset = (*p_new_offset & 0xFFFF0000u) | new_offset;
	*p_carry = carry;
}

/* Checks whether an object's position is within screen boundaries using a tile offset, updating the
   position and a tile value when out of range. */
void check_screen_boundary(uint32_t object, uint32_t *p_tile_value, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_offset, uint32_t *p_carry)
{
	uint16_t threshold = (uint16_t)*p_threshold;
	uint16_t screen_y = (uint16_t)*p_screen_y;
	uint16_t offset = (uint16_t)*p_offset;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d4 = 0;
	uint32_t tile_value = 0;

	tile_value = 0u;
	if (unk_104300 != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		d4 = (uint16_t)((uint16_t)(unk_106012 >> 16u) - 0x160u);
		screen_y = (uint16_t)((r82 & 0xFFu) + io_read16(object + 0x50u) - 0x60u + d4);
		carry = screen_y < 0x24C0u;
		if (screen_y < 0x24C0u)
		{
			if (screen_y < 0x2000u)
				tile_value = 0x100u;
			offset += io_read16(object + 0x54u);
			carry = offset < 0x58u;
			if (offset < 0x58u)
			{
				threshold = 0x2420u;
				r79 = 0x2420u;
				if (offset < 0x40u)
				{
					threshold += 0x10u;
					r79 = threshold;
					if (offset < 0x30u)
					{
						threshold += 0x20u;
						r79 = threshold;
					}
				}
				carry = screen_y < threshold;
				if (screen_y < threshold)
				{
					carry = (uint8_t)(tile_value + 4u) < (uint8_t)tile_value;
					tile_value |= (uint8_t)(tile_value + 4u);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u) & 1u;
				}
			}
		}
		r76 = d4;
		r82 = screen_y;
	}
	*p_tile_value = tile_value;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | threshold;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | screen_y;
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
	*p_carry = carry;
}

/* Sets the layer priorities, clears the scroll tile RAM, initialises the scroll state, loads display
   commands from the protection maps, and fills tile RAM with a colour pattern. */
void init_scroll_layer_display(uint16_t row_count, uint32_t *p_scroll_index, uint32_t *p_tile_data, uint32_t *p_tile_pattern)
{
	uint16_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, command_stream = 0, ignored = 0;
	uint32_t stack = 0, stack_8 = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	stack = row_count;
	clear_scroll_layer_tiles(row_count);
	init_scroll_state(p_scroll_index, &ignored);
	unk_105A0A = stack;
	unk_1058FC = 0x6003u;
	d7 = (uint16_t)(io_read16(PROTECTION_1C0800) * 0xCu);
	stack = protection_maps_ADDRESS + (int16_t)d7;
	clear_tile_ram_region((uint8_t)d7);
	a6 = stack;
	a4 = DATA32(a6);
	a6 += 4u;
	*p_tile_data = DATA32(a6);
	command_stream = DATA32(a6 + 4u);
	stack_8 = a4;
	stack = *p_tile_data;
	dispatch_display_command(command_stream);
	command_stream = stack_8;
	dispatch_display_command(command_stream);
	command_stream = stack;
	dispatch_display_command(command_stream);
	a6 = init_tile_ram_pattern();
	unk_1060AC = 0u;
	*p_tile_pattern = a6;
}

/* Fills the entire sprite RAM with zeros, clearing all sprites on screen. */
void clear_all_sprite_ram(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d0 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0xFFFu;
	d0 = 0u;
	do
	{
		io_write32(a6, d0);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	r82 = count;
}

/* Initializes a wave stage scene by loading object data from a table, setting scroll layers and
   priorities, processing display commands, and dispatching the scene setup routine. */
void setup_wave_stage_scene(uint16_t wave_count, uint32_t *p_scroll_accumulators, uint32_t *p_fill_mask, uint32_t *p_command_stream)
{
	uint8_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a4 = 0, a6 = 0, command_stream = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;
	uint32_t jump_target = 0;

	stack = wave_count;
	if (wave_count != 0x13u)
		clear_all_sprite_ram();
	clear_scroll_layer_tiles(wave_count);
	init_scroll_state(&ignored, &ignored_2);
	r70 = 0u;
	reset_stage_counters();
	unk_106012 &= 0xFFFF0000u;
	unk_10601A &= 0xFFFF0000u;
	unk_106186 &= 0xFFFF0000u;
	unk_10618A &= 0xFFFF0000u;
	unk_1040F8 = 0u;
	unk_104100 = 0u;
	unk_1040FC = 0u;
	unk_104104 = 0u;
	unk_105A0A = stack;
	unk_1058FC = 0x6004u;
	a6 = 0x5A938u + (int16_t)(io_read16(PROTECTION_1C0800) * 0x18u);
	unk_106012 = (unk_106012 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106186 = (unk_106186 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10618A = (unk_10618A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	d0 = DATA8(a6);
	d1 = d0 & 0x80u;
	io_write8(PRIORITY_5C0709, d0 & 0x7Fu);
	a6++;
	d0 = DATA8(a6);
	d2 = d0 & 0x80u;
	r70 = (r70 & ~0xFFu) | d2;
	io_write8(PRIORITY_5C0707, d0 & 0x7Fu);
	a6++;
	io_write8(TILES_603B00, DATA8(a6));
	a6++;
	io_write8(TILES_603E00, DATA8(a6));
	a6++;
	a4 = DATA32(a6);
	r52 = a4;
	a6 += 4u;
	*p_fill_mask = DATA32(a6);
	stack_10 = d1;
	stack_C = d2 | (r70 & 0xFF00u);
	stack_8 = *p_fill_mask;
	stack = a6 + 4u;
	*p_scroll_accumulators = update_scroll_accumulators();
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603018, (uint8_t)(unk_1040CC >> 16u));
	io_write8(TILES_603403, (uint8_t)(unk_1040D0 >> 24u));
	io_write8(TILES_603401, (uint8_t)(unk_1040D0 >> 16u));
	io_write8(TILES_603019, (uint8_t)(unk_1040D4 >> 16u));
	command_stream = a4;
	r67 = stack_10;
	process_display_command(command_stream, p_scroll_accumulators, p_fill_mask);
	r67 = stack_C;
	a6 = stack_8;
	process_display_command(a6, p_scroll_accumulators, p_fill_mask);
	jump_target = DATA32(stack);
	switch (jump_target)
	{
	case set_video_mode_reset_ADDRESS:
		set_video_mode_reset();
		break;
	case load_palette_and_clear_screen_ADDRESS:
		load_palette_and_clear_screen(p_fill_mask, &a6);
		break;
	case set_pose_table_pointers_ADDRESS:
		set_pose_table_pointers();
		break;
	case parse_picture_block_fc_ADDRESS:
		parse_picture_block_fc(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case parse_picture_block_fd_ADDRESS:
		parse_picture_block_fd(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case clear_and_parse_picture_block_ADDRESS:
		clear_and_parse_picture_block(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_first_object_batch_ADDRESS:
		load_first_object_batch(p_fill_mask, &a6);
		break;
	case load_second_object_batch_ADDRESS:
		load_second_object_batch(p_fill_mask, &a6);
		break;
	case load_picture_script_with_palette_clear_ADDRESS:
		load_picture_script_with_palette_clear(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_third_object_batch_ADDRESS:
		load_third_object_batch(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_fourth_object_batch_ADDRESS:
		load_fourth_object_batch(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case load_picture_script_ADDRESS:
		load_picture_script(p_scroll_accumulators, p_fill_mask, &a6);
		break;
	case init_scroll_layer_state_ADDRESS:
		init_scroll_layer_state();
		break;
	case clear_background_color_ADDRESS:
		clear_background_color();
		break;
	case init_wave_stage_scene_ADDRESS:
		init_wave_stage_scene(p_fill_mask, &a6);
		break;
	case init_sprite_ram_batch_ADDRESS:
		init_sprite_ram_batch(p_fill_mask, &a6);
		break;
	}
	unk_1060AC = 0u;
	*p_command_stream = a6;
}

/* Reads a display command header and either dispatches it or, when the high flag is set, fills tile RAM
   layers and stores the tile RAM address and source data back. */
void process_display_command(uint32_t command_stream, uint32_t *p_tile_ram_address, uint32_t *p_source_data)
{
	uint16_t count = 0, d2 = 0, row_stride = 0;
	uint32_t a4 = 0, d0 = 0;

	if (command_stream == 0xFFFFFFFFu)
		return;
	if ((r67 & 0x80u) == 0u)
	{
		dispatch_display_command(command_stream);
		return;
	}
	a4 = mem_read32(command_stream);
	command_stream += 4u;
	d0 = mem_read32(command_stream);
	r64 = d0;
	r65 = d0;
	command_stream += 4u;
	*p_source_data = mem_read32(command_stream);
	r70 = 0u;
	command_stream += 4u;
	d2 = mem_read8(command_stream);
	command_stream++;
	count = mem_read8(command_stream);
	command_stream++;
	row_stride = mem_read16(command_stream);
	command_stream = mem_read32(command_stream + 2u);
	d0 = (((d0 & ~0xFFu) | (r64 & 0xFFu)) & ~0xFF00u) | (r65 & 0xFF00u);
	d2 = (uint16_t)d2;
	r52 = a4;
	r67 = 0u;
	fill_tile_ram_layers(d0, count, d2, row_stride, a4, *p_source_data, command_stream);
	*p_tile_ram_address = d0;
}

/* Fills tile RAM planes with data from the source, reading row commands from a stream, then resets the
   video mode. */
void fill_tile_ram_layers(uint32_t tile_ram_limit, uint16_t count, uint16_t rows_per_plane, uint32_t row_stride, uint32_t tile_ram_address, uint32_t source_data, uint32_t command_stream)
{
	uint16_t count_2 = 0, d6 = 0;
	uint32_t count_3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint16_t t9 = 0, t10 = 0, t11 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	row_stride = (int16_t)row_stride;
	count = (uint8_t)(count - 1u);
	rows_per_plane = (uint8_t)(rows_per_plane - 1u);
	do
	{
		count_2 = (uint16_t)rows_per_plane;
		stack = (tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu);
		do
		{
			d6 = mem_read8(command_stream);
			command_stream++;
			stack_8 = source_data;
			source_data += (uint16_t)((uint32_t)d6 << 5);
			count_3 = 3u;
			do
			{
				t1 = (tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu);
				tile_ram_address = ((tile_ram_address & ~0xFFFFu) | (r52 & 0xFFFFu)) + 1u;
				mem_write8(t1, mem_read8(source_data));
				source_data++;
				t2 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t2, mem_read8(source_data));
				source_data++;
				t3 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t3, mem_read8(source_data));
				source_data++;
				t4 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t4, mem_read8(source_data));
				source_data++;
				t5 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t5, mem_read8(source_data));
				source_data++;
				t6 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t6, mem_read8(source_data));
				source_data++;
				t7 = tile_ram_address;
				tile_ram_address++;
				mem_write8(t7, mem_read8(source_data));
				source_data++;
				t8 = tile_ram_address;
				mem_write8(t8, mem_read8(source_data));
				tile_ram_address += 0x79u;
				r52 = tile_ram_address;
				t9 = count_3 - 1u;
				count_3 = t9;
				source_data++;
			} while (t9 != 0xFFFFu);
			source_data = stack_8;
			tile_ram_address -= 0x1F8u;
			r52 = tile_ram_address;
			t10 = count_2 - 1u;
			count_2 = t10;
		} while (t10 != 0xFFFFu);
		tile_ram_address = stack + 0x200u;
		r52 = tile_ram_address;
		if (tile_ram_limit <= tile_ram_address)
		{
			tile_ram_address -= 0x1000u;
			r52 = tile_ram_address;
		}
		command_stream += row_stride;
		t11 = ((count & ~0xFF00u) | (r67 & 0xFF00u)) - 1u;
		count = t11;
		r67 = count;
	} while (t11 != 0xFFFFu);
	r70 = rows_per_plane;
	r74 = row_stride;
	r79 = count_2;
	r82 = count_3;
	r84 = count_3;
	set_video_mode_reset();
}

/* Resets the video hardware to its default state during initialization. */
void set_video_mode_reset(void)
{
}

/* Copies the palette from the stored record and fills the screen tile background with the loaded palette
   colours. */
void load_palette_and_clear_screen(uint32_t *p_fill_mask, uint32_t *p_record_base)
{
	uint8_t clear_flags = 0;
	uint32_t ignored = 0, ignored_2 = 0, record = 0;

	record = palette_record_06d82c_ADDRESS;
	copy_palette_from_record(record, &ignored, &ignored_2, p_fill_mask);
	clear_flags = 0x81u;
	*p_record_base = fill_screen_tile_background(clear_flags);
	unk_1061AB = 0u;
}

/* Sets two work RAM pointers to the pose table at 0x8000. */
void set_pose_table_pointers(void)
{
	unk_104100 = pose_008000_ADDRESS;
	unk_104104 = pose_008000_ADDRESS;
}

/* Parses a map block command from the picture script at the first command stream address. */
void parse_picture_block_fc(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcb6_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Parses a map block command from the picture script at the second command stream address. */
void parse_picture_block_fd(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	*p_command_stream = picture_script_06fcc0_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Clears the palette RAM and then parses a map block command from the picture script at the third
   command stream address. */
void clear_and_parse_picture_block(uint32_t *p_map_block_result, uint32_t *p_record_base, uint32_t *p_command_stream)
{
	clear_palette_ram();
	*p_command_stream = picture_script_06fcd2_ADDRESS;
	parse_map_block_command(p_map_block_result, p_record_base, p_command_stream);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the first batch table. */
void load_first_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070bf0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the sprite RAM base and object count, then loads the stage objects from the second batch table. */
void load_second_object_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_070c12_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette RAM, sets the script pointer to the picture script, and parses the first map block
   command from the stream. */
void load_picture_script_with_palette_clear(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	clear_palette_ram();
	*p_script_pointer = picture_script_06fd00_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the third batch table. */
void load_third_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	unk_10400C = 4u;
	unk_10400D = 0u;
	command_stream = picture_script_06fd1c_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070c4e_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Clears the palette, sets the scene flags, parses the map block command from the picture script, then
   loads the stage objects from the fourth batch table. */
void load_fourth_object_batch(uint32_t *p_map_block_result, uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t command_stream = 0, ignored = 0, object_table = 0;

	clear_palette_ram();
	unk_10400C = 0x1Eu;
	unk_10400D = 0u;
	command_stream = picture_script_06fd52_ADDRESS;
	parse_map_block_command(p_map_block_result, &ignored, &command_stream);
	object_table = object_list_070cc0_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
}

/* Sets the script pointer to the picture script and parses the first map block command from the stream. */
void load_picture_script(uint32_t *p_command_stream, uint32_t *p_record_base, uint32_t *p_script_pointer)
{
	*p_script_pointer = picture_script_06fd88_ADDRESS;
	parse_map_block_command(p_command_stream, p_record_base, p_script_pointer);
}

/* Resets the scroll layer control register and initialises its layer state variables to defaults. */
void init_scroll_layer_state(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612E = 0u;
	unk_106130 = 0u;
	unk_106121 = 0x13u;
	unk_106163 = 1u;
	unk_1040F8 = 0x60000u;
	unk_10612A = 0x100u;
	unk_10612C = 0x300u;
}

/* Clears the background colour registers to black for the current scene. */
void clear_background_color(void)
{
}

/* Loads a batch of stage objects from a table, configures the tile layer, and initialises the wave scene
   variables. */
void init_wave_stage_scene(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_table = 0;

	object_table = object_list_069bc2_ADDRESS;
	load_stage_object_batch_setup(object_table, p_speed_result, p_data_pointer);
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612A = 0u;
	unk_10612C = 0u;
	unk_106121 = 7u;
	unk_106163 = 7u;
	unk_10611A = 4u;
	unk_10619E = 2u;
	unk_10611C = 4u;
	unk_106114 = 0x40u;
	unk_1061A0 = 0x20u;
	unk_106116 = 0x40u;
}

/* Loads stage objects into sprite RAM at offset 0x180, sets their sprite attributes, and initialises all
   scroll layer speeds. */
void init_sprite_ram_batch(uint32_t *p_speed_result, uint32_t *p_data_pointer)
{
	uint32_t object_ram_base = 0, object_table = 0;

	object_table = object_list_069da6_ADDRESS;
	object_ram_base = SPRITE_RAM + 0x180u;
	r84 = 4u;
	r52 = SPRITE_RAM + 0x180u;
	r82 = 4u;
	load_stage_object_batch(object_table, object_ram_base, p_speed_result, p_data_pointer);
	io_write8(SPRITES_18000F, 0xA0u);
	io_write8(SPRITES_18008F, 0xA0u);
	io_write8(SPRITES_18010F, 0xA0u);
	io_write16(SPRITES_180070, 0xFF00u);
	io_write16(SPRITES_180072, 0xD0u);
	io_write8(SPRITES_18018F, 0xA0u);
	io_write8(SPRITES_18020F, 0xA0u);
	io_write8(SPRITES_18028F, 0xA0u);
	io_write16(SPRITES_1801F0, 0xFF80u);
	io_write16(SPRITES_1801F2, 0xE0u);
	io_write8(SPRITES_18030F, 0xA0u);
	io_write8(SPRITES_18038F, 0xA0u);
	io_write8(SPRITES_18040F, 0xA0u);
	io_write16(SPRITES_180370, 0x80u);
	io_write16(SPRITES_180372, 0xF0u);
	io_write8(SPRITES_18048F, 0xA0u);
	io_write8(SPRITES_18050F, 0xA0u);
	io_write8(SPRITES_18058F, 0xA0u);
	io_write16(SPRITES_1804F0, 0x100u);
	io_write16(SPRITES_1804F2, 0x100u);
	set_all_scroll_speeds();
	r64 = 0xA0u;
}

/* Clears a section of palette RAM to black and fills the remaining entries with white. */
void clear_palette_ram(void)
{
	uint16_t count = 0;
	uint32_t a4 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = 0x7FFF7FFFu;
	d7 = 0u;
	a4 = PALETTE_RAM + 0xC00u;
	count = 0xFu;
	do
	{
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	count = 7u;
	do
	{
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		t2 = count - 1u;
		count = t2;
		a4 += 4u;
	} while (t2 != 0xFFFFu);
}

/* Fills the screen's tile background, clearing a region when flags are set or filling tile RAM with
   alternating colour pairs otherwise. */
uint32_t fill_screen_tile_background(uint8_t clear_flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if (clear_flags != 0u)
		return clear_tile_ram_region(clear_flags);
	count = 0x1Bu;
	r84 = 0x1Bu;
	r79 = 0x27u;
	tile_ram_address = TILE_RAM + 0x118u;
	r64 = 0u;
	r67 = 0x90u;
	first_value = 0u;
	second_value = 0x90u;
	pair_count = 0x27u;
	r82 = 0x1Bu;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Fills a region of tile RAM with alternating pairs of two byte values, choosing the start and row count
   from the flags. */
uint32_t clear_tile_ram_region(uint8_t flags)
{
	uint8_t first_value = 0, second_value = 0;
	uint16_t count = 0, pair_count = 0;
	uint32_t tile_ram_address = 0;

	if ((flags & 0x80u) != 0u)
	{
		count = 0x1Bu;
		r84 = 0x1Bu;
		r79 = 0x23u;
		tile_ram_address = TILE_RAM + 0x11Cu;
		r64 = 0u;
		r67 = 0x10u;
		first_value = 0u;
		second_value = 0x10u;
		pair_count = 0x23u;
		r82 = 0x1Bu;
		return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
	}
	count = 0x17u;
	r84 = 0x17u;
	r79 = 0x23u;
	tile_ram_address = TILE_RAM + 0x21Cu;
	r64 = 0u;
	r67 = 0x10u;
	first_value = 0u;
	second_value = 0x10u;
	pair_count = 0x23u;
	r82 = 0x17u;
	return fill_tile_ram_pairs(first_value, second_value, pair_count, count, tile_ram_address);
}

/* Fills tile RAM with alternating pairs of two byte values, stepping through rows and decrementing a
   counter. */
uint32_t fill_tile_ram_pairs(uint8_t first_value, uint8_t second_value, uint16_t pair_count, uint16_t count, uint32_t tile_ram_address)
{
	uint16_t count_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	do
	{
		count_2 = (uint16_t)pair_count;
		do
		{
			io_write8(tile_ram_address, first_value);
			tile_ram_address++;
			io_write8(tile_ram_address, second_value);
			t1 = count_2 - 1u;
			count_2 = t1;
			tile_ram_address++;
		} while (t1 != 0xFFFFu);
		tile_ram_address += (int16_t)((0u - (pair_count - 0x3Fu)) << 1);
		t2 = ((count & ~0xFFu) | (r82 & 0xFFu)) - 1u;
		count = t2;
		r82 = count;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
	return tile_ram_address;
}

/* Sets the display-init flag, copies the palette from the record, resets priority and scroll layers,
   fills tile RAM with a pattern, and dispatches the display command. */
void init_stage_display(uint32_t fill_mask, uint32_t *p_scroll_index, uint32_t *p_first_entry, uint32_t *p_command_stream)
{
	uint32_t command_stream = 0, ignored = 0, ignored_2 = 0, record = 0;

	unk_1060AC = 1u;
	record = palette_record_00e084_ADDRESS;
	copy_palette_from_record(record, &ignored, &fill_mask, p_first_entry);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles((uint16_t)fill_mask);
	init_scroll_state(p_scroll_index, &ignored_2);
	init_tile_ram_pattern();
	command_stream = tile_map_0a60da_ADDRESS;
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Unused: Writes a fixed pattern of tile data into tile RAM starting at offset 0x120, building a grid of
   two-byte tile entries with bit-manipulated high bytes. */
void unreached_05ac64(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, count_2 = 0, d0 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = TILE_RAM + 0x120u;
	d0 = 0x446u;
	count = 0x1Bu;
	do
	{
		count_2 = 0xFu;
		do
		{
			d1 = (uint8_t)(d0 >> 8);
			io_write8(a6, (d1 & 3u) | ((d1 & 4u) << 2) | ((d1 & 0x18u) >> 1));
			a6++;
			io_write8(a6, (uint8_t)d0);
			d0++;
			t1 = count_2 - 1u;
			count_2 = t1;
			a6++;
		} while (t1 != 0xFFFFu);
		a6 += 0x60u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
}

/* Decompresses a tile data block from a compressed table, writing decoded bytes and tile attributes into
   work RAM and returning the address past the end marker. */
uint32_t decompress_tile_data(uint16_t compressed_index)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0;

	compressed_index = (uint16_t)((uint32_t)compressed_index << 2);
	if ((compressed_index & 0x200u) != 0u)
	{
		a6 = TABLE32(data_019ad2, compressed_index & 0x1FFu);
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			d6 = mem_read8(a6);
			a6++;
			for (;;)
			{
				d7 = mem_read8(a6);
				a6++;
				if (d7 == 0x7Eu)
				{
					r52 = a4;
					r82 = d6;
					return a6;
				}
				if (d7 == 0x7Fu)
					break;
				mem_write8(a4, d6);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(data_019ad2, compressed_index);
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d6 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d7 = mem_read8(a6);
			a6++;
			if (d7 == 0x7Eu)
			{
				r52 = a4;
				r82 = d6;
				return a6;
			}
			if (d7 == 0x7Fu)
				break;
			mem_write8(a4, d6);
			a4++;
			mem_write8(a4, d7 - 0x30u);
			a4++;
		}
	}
	unreachable();
}

/* Unused: An empty function body with no operations. */
void unreached_05acfa(void)
{
}

/* Sets layer priorities, clears the scroll layer tiles, initialises the scroll state and tile RAM
   pattern, then dispatches the stage's display scripts and stores the resulting command stream. */
void init_display_for_stage(uint16_t count, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint32_t command_stream = 0, ignored = 0;

	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x32u);
	clear_scroll_layer_tiles(count);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	command_stream = tile_map_0a56a4_ADDRESS;
	dispatch_display_command(command_stream);
	command_stream = tile_map_0a59f0_ADDRESS;
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Sets layer priorities, reads tile values from the protection map, clears the scroll tiles, initialises
   the scroll state, then dispatches the display script and stores the command stream. */
void init_display_with_protection(uint16_t protection_index, uint32_t *p_scroll_index, uint32_t *p_command_stream)
{
	uint16_t d7 = 0;
	uint32_t a1 = 0, command_stream = 0, ignored = 0;
	uint32_t stack = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	unk_105A0A = protection_index;
	unk_1058FC = 0x6000u;
	d7 = (uint16_t)(io_read16(PROTECTION_1C0800) * 6u);
	a1 = protection_map_records_ADDRESS + (int16_t)d7;
	io_write8(TILES_603B00, DATA8(a1));
	a1++;
	io_write8(TILES_603E00, DATA8(a1));
	stack = a1 + 1u;
	clear_scroll_layer_tiles(d7);
	init_scroll_state(p_scroll_index, &ignored);
	init_tile_ram_pattern();
	command_stream = DATA32(stack);
	command_stream = dispatch_display_command(command_stream);
	unk_1060AC = 0u;
	*p_command_stream = command_stream;
}

/* Writes a wave value into the buffer at the current pointer and flags the buffer as dirty. */
void queue_scroll_wave_data(uint16_t wave_value)
{
	wave_value += 0x1400u;
	advance_wave_buffer(wave_value);
	unk_1060AC = 1u;
}

/* Unused: Writes a wave value into the buffer at the current pointer and flags the buffer as dirty. */
void unreached_05adce(uint16_t wave_value)
{
	wave_value += 0x1800u;
	advance_wave_buffer(wave_value);
	unk_1060AC = 1u;
}
