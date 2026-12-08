/**
 *    Name:        game_28.c
 *    Description: the game's functions, part 28 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a southwest-facing mounted
   rider. */
void horse_rider_sw_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4037u;
	screen_base = 0xF300E6u;
	r70 = 0xF300E6u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a mid-distance mounted
   rider. */
void horse_rider_md_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4D44u;
	screen_base = 0x10E00FEu;
	r70 = 0x10E00FEu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the horse rider's sprite attributes and delegates to horse_rider_phase_action_b for the stand
   phase. */
void horse_rider_stand_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4138u;
	screen_base = 0xF700E9u;
	r70 = 0xF700E9u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Chooses a walk sprite set based on the horse rider's facing direction and delegates to
   horse_rider_phase_action_b. */
void horse_rider_walk_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t d2 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x4F46u;
	d2 = 0x1160104u;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0x1160004u | (d2 & 0xFF00u);
		horse_rider_phase_action_b(d2, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x6E6Eu;
		screen_base = 0x17C017Cu;
		r70 = 0x17C017Cu;
		horse_rider_phase_action_b(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Chooses a run sprite set based on the horse rider's facing direction and delegates to
   horse_rider_phase_action_b. */
void horse_rider_run_phase_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x3F36u;
	screen_base = 0xEF00E3u;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0xEF00E3u;
		horse_rider_phase_action_b(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x6F6Fu;
		screen_base = 0x17F017Fu;
		r70 = 0x17F017Fu;
		horse_rider_phase_action_b(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Like the first horse rider phase action but copies the rider's facing byte to offset 0xCC and loads
   sprites instead of spawning a mounted group when no condition triggers. */
void horse_rider_phase_action_b(uint32_t screen_base, uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t spawn_index = *p_spawn_index;
	uint32_t sprite_data = *p_sprite_data;
	uint8_t facing_flag = (uint8_t)*p_facing_flag;
	uint32_t spawn_offset = *p_spawn_offset;
	uint32_t carry = *p_carry;
	uint32_t a5 = 0, d0 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if (facing_flag != 0u)
	{
		stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
		horse_rider_load_sprites(horse_rider, &ignored, &sprite_data, &ignored_2, &ignored_3, p_source_data_2);
		d0 = stack;
		r65 = d0;
		boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
		horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
	}
	else
	{
		io_write8(horse_rider + 0xCCu, io_read8(horse_rider + 0x26u));
		carry = check_object_below_threshold(horse_rider);
		if (carry)
		{
			stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
			horse_rider_load_sprites(horse_rider, &ignored, &sprite_data, &ignored_2, &ignored_3, p_source_data_2);
			d0 = stack;
			r65 = d0;
			boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
			horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
		}
		else
		{
			check_sprite_row_collisions(horse_rider, &spawn_offset, p_source_data_2, &carry);
			if (carry)
			{
				stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
				horse_rider_load_sprites(horse_rider, &ignored, &sprite_data, &ignored_2, &ignored_3, p_source_data_2);
				d0 = stack;
				r65 = d0;
				boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
				horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
			}
			else
			{
				stack_C = spawn_index;
				stack_8 = spawn_offset;
				stack = *p_source_data_2;
				horse_rider_load_sprites(horse_rider, &ignored, &sprite_data, &ignored_2, &ignored_3, &ignored_4);
				play_player_sounds_table(horse_rider);
				d0 = stack_C;
				io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
				io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x200u);
				boss_spawn_followup_mirrored(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &d7, p_object_slot, &ignored_4);
				trigger_sprite_effect(horse_rider);
				a5 = stack_8;
				*p_source_data_2 = stack;
				spawn_boss_projectile_by_state(horse_rider, a5, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, p_source_data_2, &carry);
				clear_horse_rider_action_state();
			}
		}
	}
	*p_spawn_index = d0;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_facing_flag = d7;
	*p_spawn_offset = a5;
	*p_carry = carry;
}

/* Called by the game loop but does nothing, leaving every value it could touch unchanged. */
void clear_horse_rider_action_state(void)
{
}

/* Sets the horse rider's spawn index and position for the 0x54 attack, then delegates to the shared
   spawn-or-attack routine. */
void horse_rider_attack_54(uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;

	*p_spawn_index = 0x54u;
	*p_sprite_attributes = 0x140u;
	r70 = 0x13Fu;
	horse_rider_spawn_or_attack(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the horse rider's spawn index and position for the 0x58 attack, then delegates to the shared
   spawn-or-attack routine. */
void horse_rider_attack_58(uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;

	*p_spawn_index = 0x58u;
	*p_sprite_attributes = 0x150u;
	r70 = 0x14Fu;
	horse_rider_spawn_or_attack(horse_rider, p_spawn_index, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the state and animation link for horse rider attack variant A and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_a(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	*p_state_byte = 0x56u;
	*p_animation_link = 0x148u;
	r70 = 0x147u;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the state and animation link for horse rider attack variant B and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_b(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	*p_state_byte = 0x55u;
	*p_animation_link = 0x144u;
	r70 = 0x143u;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the state and animation link for horse rider attack variant C and delegates to
   horse_rider_spawn_or_attack. */
void horse_rider_attack_variant_c(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	*p_state_byte = 0x57u;
	*p_animation_link = 0x14Cu;
	r70 = 0x14Bu;
	horse_rider_spawn_or_attack(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a boss group and updates the horse rider if the object is below its threshold or a row
   collision is detected, otherwise spawns a projectile, plays a sound, and triggers a follow-up group. */
void horse_rider_spawn_or_attack(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t state_byte = *p_state_byte;
	uint16_t animation_link = (uint16_t)*p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t source_data = *p_source_data_2;
	uint32_t carry = *p_carry;
	uint32_t a5 = 0, d0 = 0, d3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	io_write8(horse_rider + 0xCCu, io_read8(horse_rider + 0x26u));
	io_write16(horse_rider + 0x78u, 0u);
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
	carry = check_object_below_threshold(horse_rider);
	if (carry)
	{
		d0 = animation_link;
		stack = d0;
		d0 = (uint16_t)r70;
		r65 = d0;
		spawn_boss_group_plain(horse_rider, &d0, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
		d0 = stack;
		r65 = d0;
		boss_group_spawn_facing_left(horse_rider, &d0, p_sprite_index, &d3, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, &a5, p_carry_flag);
		horse_rider_update(horse_rider, &d0, p_sprite_index, &d3, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, &a5, p_carry_flag, &carry);
	}
	else
	{
		check_sprite_row_collisions(horse_rider, &source_data, p_carry_flag, &carry);
		if (carry)
		{
			d0 = animation_link;
			stack = d0;
			d0 = (uint16_t)r70;
			r65 = d0;
			spawn_boss_group_plain(horse_rider, &d0, &ignored_6, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, p_carry_flag);
			d0 = stack;
			r65 = d0;
			boss_group_spawn_facing_left(horse_rider, &d0, p_sprite_index, &d3, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, &a5, p_carry_flag);
			horse_rider_update(horse_rider, &d0, p_sprite_index, &d3, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, &a5, p_carry_flag, &carry);
		}
		else
		{
			stack_C = state_byte;
			stack_8 = source_data;
			stack = *p_carry_flag;
			d0 = (uint16_t)r70;
			r65 = d0;
			spawn_boss_group_plain(horse_rider, &d0, p_sprite_index, &ignored, p_sprite_flags, p_source_data, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			play_player_sounds_table(horse_rider);
			d0 = stack_C;
			io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
			io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x200u);
			boss_spawn_followup_group(horse_rider, &d0, p_sprite_index, &d3, p_sprite_flags, p_source_data, p_sprite_table, p_sprite_data, &ignored_4, &ignored_5, &carry);
			trigger_sprite_effect(horse_rider);
			a5 = stack_8;
			*p_carry_flag = stack;
			spawn_boss_projectile_by_state(horse_rider, a5, p_sprite_index, &d3, p_sprite_flags, p_source_data, p_carry_flag, &carry);
		}
	}
	*p_state_byte = d0;
	*p_animation_link = d3;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_source_data_2 = a5;
	*p_carry = carry;
}

/* Sets the object's effect counter to three when the object is active and the effect counter is not
   already running. */
void trigger_sprite_effect(uint32_t object)
{
	if ((io_read8(object + 0x27u) & 1u) != 0u && io_read8(object + 0xFDu) == 0u)
		io_write8(object + 0xFDu, 3u);
}

/* Calls horse_rider_update only when the horse rider's byte at offset 0x17 is zero, passing through all
   sprite pointers. */
void horse_rider_update_if_idle(uint32_t horse_rider, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) == 0u)
		horse_rider_update(horse_rider, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, &sprite_count, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, p_carry_flag, &carry);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Updates the horse rider's animation and resets its state when it has dismounted or is not active. */
void horse_rider_update(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;

	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEDFFu);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u)
		io_write8(horse_rider + 0x12u, 0u);
	horse_rider_update_animation(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &sprite_count, p_count_3, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2);
	if ((io_read8(horse_rider + 0x27u) & 1u) == 0u || (io_read8(horse_rider + 0x22u) & 0x80u) != 0u || io_read8(horse_rider + 0x13u) != 0u)
		carry = reset_sprite_state(horse_rider);
	else
	{
		io_write16(horse_rider + 0xD6u, 1u);
		carry = 0u;
		io_write8(horse_rider + 0x75u, 3u);
	}
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Ticks the horse rider's delay counter and when it expires resets its sprite state or spawns the boss
   with facing, clearing the rider's active flag. */
void update_horse_rider_timers(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
		horse_rider_check_spawn_or_advance(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
	else
	{
		t1 = io_read16(horse_rider + 0xD6u);
		carry = t1 == 0u;
		io_write16(horse_rider + 0xD6u, t1 - 1u);
		if (t1 == 1u)
		{
			if (io_read8(horse_rider + 0xFDu) == 0u)
			{
				sprite_index = (sprite_index & ~0xFFu) | io_read8(horse_rider + 0x70u);
				if ((sprite_index & 0x10u) == 0u)
					carry = reset_sprite_state(horse_rider);
				else
				{
					if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u && (io_read8(horse_rider + 0x23u) & 1u) == 0u && io_read8(horse_rider + 0xCCu) != 0u)
						boss_spawn_with_facing(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag);
					io_write8(horse_rider + 0x17u, 0u);
					carry = 0u;
					io_write8(horse_rider + 0x75u, 1u);
				}
			}
			else
			{
				t2 = io_read8(horse_rider + 0xFDu);
				io_write8(horse_rider + 0xFDu, t2 - 1u);
				if (t2 != 1u)
				{
					if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u && (io_read8(horse_rider + 0x23u) & 1u) == 0u && io_read8(horse_rider + 0xCCu) != 0u)
						boss_spawn_with_facing(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag);
					io_write8(horse_rider + 0x17u, 0u);
					carry = 0u;
					io_write8(horse_rider + 0x75u, 1u);
				}
				else
				{
					sprite_index = (sprite_index & ~0xFFu) | io_read8(horse_rider + 0x70u);
					if ((sprite_index & 0x10u) == 0u)
						carry = reset_sprite_state(horse_rider);
					else
					{
						if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u && (io_read8(horse_rider + 0x23u) & 1u) == 0u && io_read8(horse_rider + 0xCCu) != 0u)
							boss_spawn_with_facing(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag);
						io_write8(horse_rider + 0x17u, 0u);
						carry = 0u;
						io_write8(horse_rider + 0x75u, 1u);
					}
				}
			}
		}
	}
	*p_sprite_index = sprite_index;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Resets the object's effect counters, clears a flag, resets the timer, and sets the object's animation
   state to four. */
uint32_t reset_sprite_state(uint32_t object)
{
	uint32_t carry = 0;

	io_write8(object + 0xFCu, 0u);
	io_write8(object + 0xFDu, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0xEDFFu);
	if ((io_read8(object + 0x23u) & 0x40u) != 0u)
		io_write8(object + 0x12u, 0u);
	io_write16(object + 0xD6u, 0x78u);
	carry = 0u;
	io_write8(object + 0x75u, 4u);
	return carry;
}

/* Processes the horse rider's state: checks spawn or advance, counts down a timer, and loads sprites and
   spawns the next wave when the timer expires. */
void horse_rider_process_state(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t flags = *p_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t3 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((unk_104302 & 0x80u) != 0u)
	{
		if ((io_read8(horse_rider + 0x36u) & 0x10u) == 0u)
			horse_rider_check_spawn_or_advance(horse_rider, &flags, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_count, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	else if (io_read8(horse_rider + 0x25u) == 2u)
	{
		flags = (flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
		t1 = flags & 0xAC7Fu;
		carry = 0u;
		flags = (flags & ~0xFFFFu) | t1;
		r65 = flags;
		if (t1 == 0u)
		{
			t2 = io_read16(horse_rider + 0xD6u);
			carry = t2 == 0u;
			io_write16(horse_rider + 0xD6u, t2 - 1u);
			if (t2 == 1u)
			{
				io_write8(horse_rider + 0xFCu, 0u);
				io_write8(horse_rider + 0xFDu, 0u);
				io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
				horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
				boss_spawn_and_next_wave(horse_rider, &flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
			}
		}
	}
	else
	{
		t3 = io_read8(horse_rider + 0x25u);
		carry = t3 < 6u;
		if (t3 == 6u)
		{
			flags = (flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
			t1 = flags & 0xAC7Fu;
			carry = 0u;
			flags = (flags & ~0xFFFFu) | t1;
			r65 = flags;
			if (t1 == 0u)
			{
				t2 = io_read16(horse_rider + 0xD6u);
				carry = t2 == 0u;
				io_write16(horse_rider + 0xD6u, t2 - 1u);
				if (t2 == 1u)
				{
					io_write8(horse_rider + 0xFCu, 0u);
					io_write8(horse_rider + 0xFDu, 0u);
					io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
					horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
					boss_spawn_and_next_wave(horse_rider, &flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
				}
			}
		}
	}
	*p_flags = flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns the boss with facing, then checks the boss's state and health to choose the next wave and
   delegates to boss_spawn_next_wave. */
void boss_spawn_and_next_wave(uint32_t boss, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((io_read8(boss + 0x23u) & 1u) == 0u)
	{
		if (io_read8(boss + 0xCCu) == 0u)
		{
			io_write8(boss + 0x26u, 0x40u);
			io_write8(boss + 0xCCu, 0x40u);
			io_write8(boss + 0xBu, 0u);
			io_write8(boss + 0x25u, 2u);
			carry = advance_sprite_scroll(boss);
			boss_spawn_with_facing(boss, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
	}
	else
	{
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~1u);
		if ((unk_104302 & 0x80u) == 0u)
		{
			carry = advance_sprite_scroll(boss);
			boss_spawn_with_facing(boss, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
		else
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			carry = advance_sprite_scroll(boss);
			boss_spawn_with_facing(boss, &ignored, p_sprite_index, &ignored_2, p_sprite_flags, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
	}
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xEDFFu);
	if (io_read8(boss + 0x75u) == 8u || io_read8(boss + 0x20u) < 2u)
	{
		io_write8(boss + 0x75u, 5u);
		*p_state_byte = 0x12u;
		boss_spawn_next_wave(boss, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_d6, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	else
	{
		io_write8(boss + 0x75u, 6u);
		*p_state_byte = 0x13u;
		boss_spawn_next_wave(boss, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_d6, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_carry = carry;
}

/* Clears the horse rider's facing and spawn flags, loads its sprites, and calls boss_spawn_and_next_wave
   to advance. */
void horse_rider_check_spawn_or_advance(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_d6, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	t1 = sprite_flags & 0x2C7Fu;
	carry = 0u;
	sprite_flags = (sprite_flags & ~0xFFFFu) | t1;
	r65 = sprite_flags;
	if (t1 == 0u)
	{
		io_write8(horse_rider + 0xFCu, 0u);
		io_write8(horse_rider + 0xFDu, 0u);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		horse_rider_load_sprites(horse_rider, &ignored, &source_data, &ignored_2, &ignored_3, &ignored_4);
		boss_spawn_and_next_wave(horse_rider, &sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_d6, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Checks the horse rider's facing and spawn flags, then either spawns with facing or calls
   check_spawn_or_advance. */
void horse_rider_face_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(horse_rider + 0x22u);
	sprite_index = (sprite_index & ~0xFFFFu) | d0;
	if ((d0 & 0x87Cu) == 0u)
	{
		t1 = sprite_index & 1u;
		sprite_index = (sprite_index & ~0xFFFFu) | t1;
		if (t1 == 0u)
			horse_rider_check_spawn_or_advance(horse_rider, &ignored, &sprite_index, p_sprite_attributes, p_sprite_data, &sprite_count, &ignored_2, p_object_slot, &ignored_3, p_source_data_2, p_state, &carry);
		else
		{
			io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~1u);
			carry = advance_sprite_scroll(horse_rider);
			boss_spawn_with_facing(horse_rider, &ignored, &sprite_index, p_sprite_attributes, p_sprite_data, &ignored_2, p_object_slot, &ignored_3, p_source_data_2, p_state);
		}
	}
	*p_sprite_index = sprite_index;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Increments the boss's wave counter, loads sprites, and spawns the next wave when the boss's ready flag
   is clear. */
void boss_increment_wave_and_spawn(uint32_t boss, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(boss + 0x17u) == 0u)
	{
		io_write8(boss + 0x75u, io_read8(boss + 0x75u) + 1u);
		horse_rider_load_sprites(boss, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
		*p_state_byte = 0x13u;
		boss_spawn_next_wave(boss, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a boss group for the horse rider, loading sprites and selecting the facing direction based on
   the boss state. */
void horse_rider_spawn_group(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t spawn_result = *p_spawn_result;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) != 0u)
		skip_horse_rider_substate();
	else
	{
		horse_rider_load_sprites(horse_rider, p_sprite_index, &spawn_result, &ignored, &ignored_2, p_spawn_data);
		select_boss_group_facing_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data);
		io_write16(horse_rider + 0xD6u, 0x78u);
		io_write8(horse_rider + 0x75u, 0u);
		io_write8(horse_rider + 0x2Cu, 0u);
		carry = 0u;
		io_write8(horse_rider + 0x12u, 0u);
		skip_horse_rider_substate();
	}
	*p_spawn_result = (*p_spawn_result & 0xFFFF0000u) | (spawn_result & 0xFFFFu);
	*p_carry = carry;
}

/* Runs an empty handler with no body. */
void skip_horse_rider_substate(void)
{
}

/* Waits while the boss's ready flag is set, otherwise copies the ready value, increments the wave
   counter, sets a sprite flag, loads sprites, and spawns the next wave. */
void boss_wait_or_spawn_next_wave(uint32_t boss, uint32_t *p_state_byte, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry_value, uint32_t *p_carry)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(boss + 0x17u) != 0u)
		skip_horse_rider_substate();
	else
	{
		io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
		io_write8(boss + 0x75u, io_read8(boss + 0x75u) + 1u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x1000u);
		horse_rider_load_sprites(boss, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
		*p_state_byte = 0x11u;
		boss_spawn_next_wave(boss, p_state_byte, p_sprite_index, p_animation_link, p_sprite_flags, p_source_data, p_active_flag, p_source_data_2, p_object_slot, p_carry_value, &carry);
	}
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
	*p_carry = carry;
}

/* Checks the horse rider's state byte; if not set, clears flags, loads sprites, and calls
   boss_spawn_and_next_wave. */
void horse_rider_transition_check(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_state, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) != 0u)
		skip_horse_rider_substate();
	else
	{
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		io_write8(horse_rider + 0xFCu, 0u);
		io_write8(horse_rider + 0xFDu, 0u);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		horse_rider_load_sprites(horse_rider, &ignored, &source_data, &ignored_2, &ignored_3, &ignored_4);
		boss_spawn_and_next_wave(horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, p_active_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_state, &carry);
	}
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Spawns a mounted horse rider group, loads sprites, and spawns the boss group with the correct
   direction. */
void horse_rider_mount_rider(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_spawn_result, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_data, uint32_t *p_carry)
{
	uint32_t spawn_result = *p_spawn_result;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) != 0u)
		skip_horse_rider_substate();
	else
	{
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		horse_rider_spawn_mounted(horse_rider, &ignored, p_count_3, &spawn_result, p_active_flag, p_spawn_data);
		*p_sprite_index = animation_pairs_055b30[io_read8(horse_rider + 0x25u)];
		r65 = *p_sprite_index;
		boss_group_spawn_with_direction(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_data, &carry);
		carry = reset_sprite_state(horse_rider);
	}
	*p_spawn_result = (*p_spawn_result & 0xFFFF0000u) | (spawn_result & 0xFFFFu);
	*p_carry = carry;
}

/* Sets up the boss's position and facing direction, then enters the horse rider into the scene or spawns
   the first group. */
void boss_enter_state(uint32_t boss, uint32_t extend, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_facing_direction, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_index & 0x2000u) != 0u)
	{
		r65 = sprite_index;
		setup_boss_first_group(boss, extend, &sprite_index, &ignored, &ignored_2, p_sprite_attributes, p_facing_direction, p_active_flag, &ignored_3, &ignored_4, &ignored_5, p_carry_data, &carry);
		horse_rider_enter_state(boss, &sprite_index, p_sprite_flags, p_count_3, p_sprite_attributes, p_facing_direction, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry_data, &carry);
	}
	else
	{
		carry = 0u;
		if (io_read8(boss + 0xAu) != 0u)
			r65 = sprite_index;
		else
		{
			r65 = sprite_index;
			setup_boss_first_group(boss, extend, &sprite_index, p_sprite_flags, p_count_3, p_sprite_attributes, p_facing_direction, p_active_flag, p_source_data, p_source_data_2, p_object_slot, p_carry_data, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_carry = carry;
}

/* Sets up the boss's position, sprite size, facing direction and scroll coordinates, then calls
   boss_spawn_first_group if a sprite index is present. */
void setup_boss_first_group(uint32_t boss, uint32_t extend, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_facing_direction, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, d1 = 0, d2 = 0, facing_direction = 0, y_position = 0;
	uint8_t t1 = 0;

	a1 = io_read32(boss + 0xC4u);
	sprite_attributes = (sprite_attributes & ~0xFFu) | io_read8(boss + 0xFFu);
	sprite_attributes = sprite_attributes & ~0xFFFCu;
	d1 = m68k_shift(M68K_LSL, 1u, (uint8_t)sprite_attributes, extend, 8);
	mem_write8(a1 + 0x61u, mem_read8(a1 + 0x61u) & ~0xFu);
	mem_write8(a1 + 0x61u, mem_read8(a1 + 0x61u) | d1);
	mem_write8(a1 + 0x31u, 3u);
	facing_direction = 0x40u;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | 0x300u;
	r76 = sprite_attributes;
	sprite_index = (sprite_index & ~0xFF00u) | (r65 & 0xFF00u);
	set_sprite_size_and_offset(&sprite_index, &d2);
	y_position = 0xFFEEu;
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
	{
		facing_direction = (uint8_t)(0u - facing_direction);
		sprite_attributes = (sprite_attributes & ~0xFFFFu) | (uint16_t)(0u - sprite_attributes);
		r76 = sprite_attributes;
		y_position = (uint16_t)(0u - y_position);
	}
	y_position = (uint16_t)(y_position + io_read16(boss + 0x50u));
	r67 = y_position;
	d2 = (uint16_t)(d2 + io_read16(boss + 0x54u));
	r70 = d2;
	mem_write16(a1 + 0x50u, y_position);
	mem_write16(a1 + 0x54u, d2);
	mem_write8(a1 + 0x26u, facing_direction);
	mem_write16(a1 + 0x7Au, 0u);
	mem_write16(a1 + 0x7Eu, 0xFFC0u);
	mem_write16(a1 + 0x78u, sprite_attributes);
	mem_write16(a1 + 0x7Cu, 0x400u);
	io_write8(boss + 0x2Eu, io_read8(boss + 0x2Eu) | 0x80u);
	if (sprite_index != 0u)
		boss_spawn_first_group(boss, &sprite_index, &y_position, p_sprite_flags, &sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	t1 = io_read8(boss + 0x75u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(boss + 0x75u, t1 + 1u);
	r79 = facing_direction;
	*p_sprite_index = sprite_index;
	*p_y_position = y_position;
	*p_sprite_attributes = sprite_attributes;
	*p_facing_direction = facing_direction;
	*p_carry = carry;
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

/* Updates the horse rider's animation based on its state flags, loading sprite sequences and spawning
   boss groups when the rider is in the correct state. */
void horse_rider_update_animation(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_d6, uint32_t *p_source_data, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(horse_rider + 0x27u) & 2u) != 0u && (io_read8(horse_rider + 0x23u) & 0x10u) == 0u)
	{
		if ((io_read8(horse_rider + 0x23u) & 8u) != 0u)
		{
			sprite_index = (sprite_index & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
			r65 = sprite_index;
			if ((sprite_index & 1u) == 0u)
			{
				if ((sprite_index & 0x402u) != 0u)
				{
					d0 = io_read16(horse_rider + 0xECu);
					d1 = (uint16_t)(d0 - 0xCBu);
					if (d1 < 2u)
						d0 = (uint16_t)(d1 + 0x12Du);
					r67 = io_read8(horse_rider + 0xAu);
					r65 = d0;
					spawn_boss_group(horse_rider, &d0, &ignored_4, p_sprite_attributes, p_d6, &ignored_5, &ignored_2, &ignored_3, p_source_data_2);
				}
				else
				{
					d0 = io_read16(horse_rider + 0xECu);
					d1 = (uint16_t)(d0 - 0xCDu);
					if (d1 < 8u)
						d0 = (uint16_t)(d1 + 0x12Fu);
					r67 = io_read8(horse_rider + 0xAu);
					r65 = d0;
					spawn_boss_group(horse_rider, &d0, &ignored_4, p_sprite_attributes, p_d6, &ignored_5, &ignored_2, &ignored_3, p_source_data_2);
					io_write32(horse_rider + 0x48u, steve_scripts_81_ADDRESS + (uint16_t)(((io_read16(horse_rider + 0xECu) - 0x12Fu + 1u) & 7u) << 2));
				}
				sprite_index = data_055b8c[io_read8(horse_rider + 0x25u)];
				r65 = sprite_index;
				boss_group_spawn_with_direction(horse_rider, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_d6, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &carry);
			}
		}
		else if ((io_read8(horse_rider + 0x23u) & 1u) != 0u)
		{
			horse_rider_load_sprites(horse_rider, &sprite_index, &sprite_count, p_sprite_table, p_sprite_data, p_source_data_2);
			animation_link = IN_PAGE(animation_link, io_read8(horse_rider + 0x25u));
			animation_link = LINKED(animation_link, animation_link & 0xFFu);
			animation_link = LINKED(animation_link, (uint16_t)(animation_link - 2u));
			r67 = animation_link;
			if ((uint16_t)animation_link < 5u)
			{
				sprite_index = TABLE32(animation_pairs_055b50, (uint32_t)(int16_t)(animation_link << 2));
				r65 = sprite_index;
				boss_group_spawn_with_direction(horse_rider, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_d6, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &carry);
			}
		}
		else
		{
			horse_rider_load_sprites(horse_rider, &ignored, &sprite_count, &ignored_2, &ignored_3, p_source_data_2);
			sprite_index = animation_pairs_055b30[io_read8(horse_rider + 0x25u)];
			r65 = sprite_index;
			boss_group_spawn_with_direction(horse_rider, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_d6, p_source_data, p_sprite_table, p_sprite_data, p_source_data_2, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Checks whether the horse rider is idle and ready to dismount, loading frame data and then stepping
   down or dismounting. */
void horse_rider_dismount_check(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint32_t flags = *p_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint16_t t1 = 0;

	flags = (flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	*p_sprite_index = (uint16_t)flags;
	t1 = flags & 0xAA74u;
	flags = (flags & ~0xFFFFu) | t1;
	if (t1 == 0u && (io_read8(horse_rider + 0x27u) & 1u) != 0u)
	{
		flags = (flags & ~0xFFu) | io_read8(horse_rider + 0x70u);
		if ((flags & 0x10u) != 0u && io_read8(horse_rider + 0x2Eu) == 0u)
		{
			load_object_frame_data((uint8_t)flags, horse_rider);
			if (io_read8(horse_rider + 0x2Cu) != 0u)
				horse_rider_step_down(horse_rider, &flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data_2, p_state);
			else
				horse_rider_dismount_or_step_down(horse_rider, &flags, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_count, p_object_slot, p_source_data_2, p_state);
		}
	}
	*p_flags = flags;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Loads the object's frame data (sprite, colour, flags) from a table indexed by frame_index, or sets a
   default state when frame_index is zero. */
void load_object_frame_data(uint8_t frame_index, uint32_t object)
{
	uint8_t d0_2 = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	a1 = 0x54916u;
	t1 = frame_index & 0xFu;
	d0 = t1;
	if (t1 != 0u)
	{
		a1 += (uint16_t)((uint32_t)d0 << 2);
		io_write8(object + 0x26u, DATA8(a1));
		a1++;
		io_write8(object + 0xCCu, DATA8(a1));
		a1++;
		d0_2 = DATA8(a1);
		a1++;
		if ((d0_2 & 0x80u) == 0u)
			io_write8(object + 0xBu, d0_2);
		io_write8(object + 0x25u, DATA8(a1));
		return;
	}
	d0_2 = (uint8_t)(((io_read8(object + 0xBu) & 0x10u) >> 3) + 4u);
	io_write8(object + 0x25u, d0_2);
	d0_2 = (uint8_t)((uint32_t)d0_2 << 5);
	io_write8(object + 0x26u, d0_2);
	io_write8(object + 0xCCu, d0_2);
}

/* Checks whether the horse rider should spawn or dismount based on its state and flags, delegating to
   the appropriate spawn or step-down function. */
void horse_rider_init_spawn_check(uint32_t horse_rider, uint32_t *p_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_state)
{
	uint32_t flags = *p_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	flags = (flags & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)flags;
	r67 = sprite_index;
	t1 = flags & 0xEA24u;
	flags = (flags & ~0xFFFFu) | t1;
	if (t1 == 0u && (unk_104302 & 0x80u) == 0u && io_read8(horse_rider + 0x2Cu) != 4u && io_read8(horse_rider + 0x13u) == 0u)
	{
		flags = (flags & ~0xFFu) | io_read8(horse_rider + 0x71u);
		if ((flags & 0x10u) != 0u)
		{
			if (io_read8(horse_rider + 0x2Eu) != 0u)
				select_sprite_index_and_spawn_boss_groups(horse_rider, &flags, &sprite_index, p_sprite_attributes, p_sprite_data, &ignored, p_object_slot, &ignored_2, p_source_data_2, p_state, &carry);
			else if (io_read8(horse_rider + 0x2Cu) != 0u)
				horse_rider_step_down(horse_rider, &flags, &sprite_index, p_sprite_attributes, p_sprite_data, p_object_slot, p_source_data_2, p_state);
			else
				horse_rider_dismount_or_step_down(horse_rider, &flags, &sprite_index, p_sprite_attributes, p_sprite_data, &sprite_count, p_object_slot, p_source_data_2, p_state);
		}
	}
	*p_flags = flags;
	*p_sprite_index = sprite_index;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Handles the horse rider's dismount or step-down transition, spawning the dismount group or stepping
   down, or loading the next wave of sprites. */
void horse_rider_dismount_or_step_down(uint32_t horse_rider, uint32_t *p_state_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t animation_link = *p_animation_link;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u)
	{
		io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
		io_write8(horse_rider + 0x17u, 0u);
		io_write8(horse_rider + 0x75u, 1u);
		horse_rider_spawn_dismount(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
	}
	else if ((io_read8(horse_rider + 0x23u) & 0x10u) != 0u)
	{
		io_write8(horse_rider + 0x2Cu, io_read8(horse_rider + 0x2Du));
		horse_rider_step_down(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
	}
	else
	{
		if ((io_read8(horse_rider + 0x22u) & 0x10u) == 0u)
			boss_load_sprites_next_wave(horse_rider, p_state_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &animation_link, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		io_write8(horse_rider + 0x75u, 1u);
	}
	*p_animation_link = (*p_animation_link & 0xFFFF0000u) | (animation_link & 0xFFFFu);
}

/* Clears the rider's active flag and spawns the dismount group when the rider has the dismount flag set. */
void horse_rider_step_down(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	io_write8(horse_rider + 0x17u, 0u);
	io_write8(horse_rider + 0x75u, 1u);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) != 0u && (io_read8(horse_rider + 0x23u) & 0x10u) == 0u)
		horse_rider_spawn_dismount(horse_rider, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_source_data, p_source_data_2);
}

/* Spawns a dismounting horse rider group with the appropriate sprite index, clearing the facing-left
   flag and spawning the correct group based on the dismount state. */
void horse_rider_spawn_dismount(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((io_read8(horse_rider + 0x23u) & 1u) != 0u)
		return;
	if ((io_read16(horse_rider + 0x22u) & 0x402u) != 0u)
	{
		*p_sprite_index = 0x14u;
		r65 = 0x14u;
		if (io_read8(horse_rider + 0xCCu) != 0u)
		{
			spawn_boss_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
			return;
		}
		*p_sprite_index = 0x46u;
		r65 = 0x46u;
		spawn_boss_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		return;
	}
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
	io_write8(horse_rider + 0x12u, 0u);
	*p_sprite_index = 1u;
	r65 = 1u;
	if (io_read8(horse_rider + 0xCCu) != 0u)
	{
		spawn_boss_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_index = 0x45u;
	r65 = 0x45u;
	spawn_boss_group_plain(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
}

/* Selects a sprite index based on the boss action word, spawns the first and facing-right groups, then
   marks the boss as spawned and clears its throw flag. */
void select_sprite_index_and_spawn_boss_groups(uint32_t boss, uint32_t *p_action_type, uint32_t *p_sprite_word, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t sprite_word = *p_sprite_word;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	sprite_index = 0x20u;
	sprite_word = (sprite_word & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_word & 1u) == 0u)
	{
		if ((sprite_word & 0x402u) == 0u)
		{
			io_write16(boss + 0x7Au, 0u);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
		}
		else
			sprite_index = 0x33u;
	}
	else
	{
		sprite_index = 0x31u;
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
	}
	boss_spawn_first_group(boss, &sprite_index, &sprite_word, &ignored, p_sprite_flags, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	boss_group_spawn_facing_right(boss, p_action_type, p_y_position, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x200u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	carry = 0u;
	io_write8(boss + 0x75u, 0xAu);
	*p_sprite_word = sprite_word;
	*p_carry = carry;
}

/* Loads the boss's sprite sequence and spawns the next wave of members, then sets the boss's facing
   flags. */
void boss_load_sprites_next_wave(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	horse_rider_load_sprites(boss, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_sprite_index = 0x11u;
	boss_spawn_next_wave(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x1200u);
	io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a mounted horse rider group, loading sprites when the rider is already mounted or spawning the
   dismount group and clearing the facing-left flag otherwise. */
void horse_rider_spawn_mounted(uint32_t horse_rider, uint32_t *p_animation_link, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(horse_rider + 0xCCu) != 0u)
		horse_rider_load_sprites(horse_rider, &ignored_5, &sprite_count, &ignored_3, &ignored_4, p_source_data_2);
	else
	{
		if ((io_read16(horse_rider + 0x22u) & 0x402u) != 0u)
		{
			count = 0x46u;
			r65 = 0x46u;
		}
		else
		{
			count = 0x45u;
			r65 = 0x45u;
		}
		spawn_boss_group_plain(horse_rider, &count, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & ~0x80u);
	}
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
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

/* Sets the boss's state for entering from the right, then calls boss_stage_enter_action and
   reset_object_combat_state. */
void boss_enter_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(boss + 0x35u, 0x11u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x4000u);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xEFFFu);
	io_write16(boss + 0xB4u, 0x280u);
	io_write16(boss + 0xACu, io_read16(boss + 0x54u) + 8u);
	boss_stage_enter_action(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	carry = reset_object_combat_state(boss);
	*p_carry = carry;
}

/* Clears the sprite index and animation link, sets the scroll index to two, and calls
   boss_reappear_with_group to reposition the boss and spawn a group. */
void boss_reappear_setup_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_index = 0u;
	*p_animation_link = 0u;
	r70 = (r70 & ~0xFFu) | 2u;
	boss_reappear_with_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Spawns a rider group around the boss only when the boss is not already in the process of spawning one. */
void boss_spawn_riders_if_ready(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 0x20u) == 0u)
	{
		*p_sprite_index = 0u;
		r65 = 0u;
		boss_spawn_rider_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_carry = carry;
}

/* Sets the spawn flags from the carry value and calls boss_spawn_rider_group, clearing the flags when
   the boss is off screen and no special spawn condition is met. */
void boss_spawn_riders_with_flags(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;

	spawn_flags = (spawn_flags & ~0xFFFFu) | 0x200u;
	r65 = spawn_flags;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) != 0u || io_read32(boss + 0x54u) < 0xC90000u)
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		spawn_flags &= ~0xFFFFu;
		r65 = spawn_flags;
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Sets the boss's facing to a second direction variant and then spawns its rider group. */
void set_direction_two_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_direction_two(boss);
	clear_state_and_spawn_riders(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face left and then spawns its rider group. */
void set_facing_left_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_left(boss);
	clear_state_and_spawn_riders(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Clears the boss's byte at offset 0xB, sets the spawn flags to 0x200, and then spawns its rider group. */
void clear_state_and_spawn_riders(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_spawn_flags = 0x200u;
	io_write8(boss + 0xBu, 0u);
	r70 = (r70 & ~0xFFu) | 1u;
	boss_reappear_center_right(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets a direction flag in the spawn data, checks a game state condition and the boss's timer, and then
   spawns the rider group with the appropriate direction. */
void spawn_riders_with_direction_check(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;

	spawn_flags = (spawn_flags & ~0xFFFFu) | 0xFE00u;
	r65 = spawn_flags;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) == 0u || io_read32(boss + 0x54u) < 0xC90000u)
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		spawn_flags &= ~0xFFFFu;
		r65 = spawn_flags;
		boss_spawn_rider_group(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Spawns a group of riders or guards around the boss, resetting its scroll and throw state, playing a
   sound, and firing a projectile when facing right. */
void boss_spawn_rider_group(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t carry = *p_carry;
	bool L_054F7E = false;
	uint8_t sound_byte = 0;
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;

	clear_object_walk_counter(boss);
	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		io_write16(boss + 0x78u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write16(boss + 0x7Au, 0u);
		io_write8(boss + 0x32u, 0u);
		if ((io_read8(boss + 0x23u) & 1u) != 0u)
		{
			d1 = 0x107u;
			a1 = data_05506a_ADDRESS;
			d2 = 0x11Au;
			r70 = 0x11Au;
			a2 = data_05509a_ADDRESS;
			r50 = data_05509a_ADDRESS;
			d0 = (uint16_t)(io_read16(boss + 0x62u) - 0xECu);
			L_054F7E = d0 < 3u;
			if (!L_054F7E)
			{
				d1 = 0x104u;
				a1 = data_05505a_ADDRESS;
				d2 = 0x116u;
				r70 = 0x116u;
				a2 = data_05508a_ADDRESS;
				r50 = data_05508a_ADDRESS;
				d0 -= 0x90u;
				L_054F7E = d0 < 3u;
				if (!L_054F7E)
				{
					d1 = 0xE3u;
					a1 = data_05504a_ADDRESS;
					d2 = 0xEFu;
					r70 = 0xEFu;
					a2 = data_05507a_ADDRESS;
					r50 = data_05507a_ADDRESS;
					d0 -= 3u;
					L_054F7E = d0 < 3u;
				}
			}
			if (L_054F7E)
			{
				if ((io_read8(boss + 0x27u) & 2u) != 0u)
				{
					d1 = (uint16_t)d2;
					a1 = a2;
				}
				stack_8 = d1;
				stack = a1;
				stack_10 = (uint16_t)(d0 + d1);
				stack_C = io_read8(boss + 0x17u);
				spawn_boss_group_from_direction(boss, p_sprite_attributes, p_active_flag, p_carry_data);
				d0_2 = stack_10;
				r65 = d0_2;
				r67 = stack_C;
				spawn_boss_group_continuation(boss, &d0_2, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_carry_data, &carry);
				d1 = (uint16_t)stack_8;
				a1 = stack;
				if (io_read8(boss + 0x17u) != 0u)
				{
					d0 = (uint16_t)(io_read16(boss + 0x62u) - d1);
					d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
					if ((uint8_t)d0 == 3u)
						d0 = 0u;
					io_write32(boss + 0xC8u, DATA32(a1 + (uint16_t)((io_read8(boss + 0x20u) & 3u) << 2)) + (int16_t)((uint32_t)d0 << 2));
				}
			}
		}
		sound_byte = 0x1Cu;
		*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
		io_write8(boss + 0x35u, 0x16u);
		io_write16(boss + 0x7Cu, 0x480u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		io_write32(boss + 0xE0u, io_read32(boss + 0x54u));
		io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
		spawn_flags = 0x12D00CBu;
		r65 = 0x12D00CBu;
		spawn_boss_group_with_special_flip(boss, &spawn_flags, p_sprite_flags, p_sprite_attributes, p_active_flag, p_carry_data);
		spawn_boss_group_with_position(boss, &spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data);
		clear_explosion_object(boss);
		boss_fire_projectile(boss, p_sprite_index, p_sprite_attributes, p_count, p_carry_data);
		io_write16(boss + 0x64u, 0xAu);
		io_write16(boss + 0x66u, 0xAu);
		io_write16(boss + 0x68u, 0xFFF8u);
		carry = 0u;
		io_write16(boss + 0x6Au, 0x2Au);
	}
	else if ((io_read8(boss + 0x23u) & 1u) == 0u || (io_read8(boss + 0x22u) & 2u) == 0u)
	{
		io_write16(boss + 0x78u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write8(boss + 0x32u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
		io_write8(boss + 0x35u, 1u);
		boss_spawn_group_with_sound(boss, &spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	}
	else
	{
		io_write16(boss + 0xB2u, (spawn_flags & ~0xFF00u) | (r65 & 0xFF00u));
		io_write8(boss + 0x13u, 1u);
		carry = 0u;
		io_write8(boss + 0x35u, 0x1Au);
	}
	*p_spawn_flags = spawn_flags;
	*p_carry = carry;
}

/* Sets the boss's facing to a third direction variant and then spawns its rider group. */
void set_direction_three_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_direction_three(boss);
	boss_face_right_reappear(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face right and then spawns its rider group. */
void set_facing_right_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_right(boss);
	boss_face_right_reappear(boss, p_spawn_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Sets the boss to face right, places it at the right edge of the screen, and reappears it with a group. */
void boss_face_right_reappear(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_x_position = 0xFE00u;
	io_write8(boss + 0xBu, 0x10u);
	r70 = (r70 & ~0xFFu) | 1u;
	boss_reappear_center_right(boss, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Resets the object's walk or action counter at offset 0x2C to zero if it equals four. */
void clear_object_walk_counter(uint32_t object)
{
	if (io_read8(object + 0x2Cu) == 4u)
		io_write8(object + 0x2Cu, 0u);
}

/* Unused: Initializes a horse rider's sprite state and calls horse_rider_spawn_facing_right to spawn it. */
void unreached_054e80(uint32_t sprite_attributes, uint32_t horse_rider)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	mem_write16(horse_rider + 0x7Au, 0u);
	mem_write16(horse_rider + 0x78u, 0u);
	mem_write8(horse_rider + 0x32u, 0u);
	mem_write16(horse_rider + 0x22u, mem_read16(horse_rider + 0x22u) | 0x2002u);
	mem_write16(horse_rider + 0x22u, mem_read16(horse_rider + 0x22u) & ~0x181u);
	mem_write8(horse_rider + 0x35u, 1u);
	mem_write8(horse_rider + 0x34u, 2u);
	mem_write16(horse_rider + 0xB4u, 0x600u);
	mem_write16(horse_rider + 0x7Eu, 0xFFC0u);
	mem_write16(horse_rider + 0x7Cu, 0u);
	mem_write32(horse_rider + 0xE0u, mem_read32(horse_rider + 0x54u));
	mem_write16(horse_rider + 0xB6u, mem_read16(horse_rider + 0x36u));
	horse_rider_spawn_facing_right(horse_rider, &ignored, &ignored_2, &ignored_3, &sprite_attributes, &ignored_4, &ignored_5, &ignored_6);
}

/* Spawns a horse rider group facing right, setting the sprite index based on the rider state and
   configuring the scroll position and animation timers. */
void horse_rider_spawn_facing_right(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	count = 0x12u;
	r65 = 0x12u;
	if (io_read8(horse_rider + 0x20u) == 3u && unk_104300 == 4u && io_read8(horse_rider + 0xCDu) != 0u)
	{
		count = 0x68u;
		r65 = 0x68u;
	}
	spawn_boss_group_plain(horse_rider, &count, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	io_write8(horse_rider + 0x73u, io_read8(horse_rider + 0x17u));
	boss_group_spawn_facing_right(horse_rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data, p_source_data_2, &carry);
	carry = advance_sprite_scroll(horse_rider);
	io_write16(horse_rider + 0x64u, 6u);
	io_write16(horse_rider + 0x66u, 0xBu);
	io_write16(horse_rider + 0x68u, 0u);
	io_write16(horse_rider + 0x6Au, 0u);
}

/* Sets the boss's position to the screen centre and reappears it with a group of riders or guards. */
void boss_reappear_center_right(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_y_position = 0x600u;
	boss_reappear_with_group(boss, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Repositions the boss on screen, sets its state for re-entry, and spawns a group of riders or guards
   with a sound. */
void boss_reappear_with_group(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_spawn_offset, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint16_t spawn_flags = (uint16_t)*p_spawn_flags;
	uint16_t spawn_offset = (uint16_t)*p_spawn_offset;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, d1 = 0;

	io_write16(boss + 0xB4u, spawn_offset);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) | r70);
	io_write16(boss + 0xB2u, spawn_flags);
	io_write8(boss + 0x32u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x1A1u);
	io_write8(boss + 0x35u, 1u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write32(boss + 0xE0u, io_read32(boss + 0x54u));
	*p_spawn_flags = d0;
	*p_spawn_offset = d1;
	boss_spawn_group_with_sound(boss, p_spawn_flags, p_spawn_offset, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Checks whether the boss has reached the right side of the screen and triggers its reappear with a
   group when it does. */
void boss_check_right_reappear(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t carry = *p_carry;
	uint16_t t1 = 0;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
		boss_spawn_riders_with_flags(boss, &x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		x_position = (x_position & ~0xFFFFu) | io_read16(boss + 0x36u);
		t1 = x_position & 0x4010u;
		carry = 0u;
		x_position = (x_position & ~0xFFFFu) | t1;
		if (t1 != 0u)
			r65 = x_position;
		else
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(boss + 0x36u);
			x_position = x_position & ~0xFFF0u;
			carry = (uint16_t)x_position == 0u;
			if ((uint16_t)x_position == 1u)
				r65 = x_position;
			else
			{
				x_position = (x_position & ~0xFFFFu) | 0x400u;
				r65 = x_position;
				r70 = 0u;
				boss_spawn_group_or_advance(boss, &x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
			}
		}
	}
	*p_x_position = x_position;
	*p_carry = carry;
}

/* Sets the boss to face right, places it at the left edge of the screen, and reappears it with a group. */
void boss_face_right_enter(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_right_wide(boss);
	*p_x_position = 0x200u;
	*p_y_position = 0u;
	r70 = (r70 & ~0xFFu) | 2u;
	boss_reappear_with_group(boss, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Checks whether the boss has reached the left side of the screen and triggers its reappear with a group
   when it does. */
void boss_check_left_reappear(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t x_position = *p_x_position;
	uint32_t carry = *p_carry;
	uint16_t t1 = 0;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
		spawn_riders_with_direction_check(boss, &x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	else
	{
		x_position = (x_position & ~0xFFFFu) | io_read16(boss + 0x36u);
		t1 = x_position & 0x8020u;
		carry = 0u;
		x_position = (x_position & ~0xFFFFu) | t1;
		if (t1 != 0u)
			r65 = x_position;
		else
		{
			x_position = (x_position & ~0xFFFFu) | io_read16(boss + 0x36u);
			x_position = x_position & ~0xFFF0u;
			carry = (uint16_t)x_position < 2u;
			if ((uint16_t)x_position == 2u)
				r65 = x_position;
			else
			{
				x_position = (x_position & ~0xFFFFu) | 0xFC00u;
				r65 = x_position;
				r70 = 0x10u;
				boss_spawn_group_or_advance(boss, &x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
			}
		}
	}
	*p_x_position = x_position;
	*p_carry = carry;
}

/* Resets the walk counter and spawns a group with speed, or advances the boss's action counter when the
   group flags are set. */
void boss_spawn_group_or_advance(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_scroll_flags, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t carry = *p_carry;
	uint8_t d2 = 0;
	uint16_t t1 = 0;

	clear_object_walk_counter(boss);
	scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
	t1 = scroll_flags & 0x48u;
	carry = 0u;
	scroll_flags = (scroll_flags & ~0xFFFFu) | t1;
	r67 = scroll_flags;
	if (t1 == 0u)
	{
		if ((io_read8(boss + 0x22u) & 2u) == 0u)
			boss_spawn_group_with_speed(boss, p_sprite_index, &scroll_flags, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_pattern, p_source_data, p_source_data_2, p_carry_data, &carry);
		else
		{
			d2 = (uint8_t)(r70 + 1u);
			io_write8(boss + 0x13u, d2);
			io_write16(boss + 0xB2u, (*p_sprite_index & ~0xFF00u) | (r65 & 0xFF00u));
			carry = 0u;
			io_write8(boss + 0x35u, 0x1Eu);
			r70 = (r70 & ~0xFFu) | d2;
		}
	}
	*p_scroll_flags = scroll_flags;
	*p_carry = carry;
}

/* Resets the boss's scroll and throw state, sets its vertical speed, plays a sound, spawns the first and
   facing-right groups, then resets combat state. */
void boss_spawn_group_with_speed(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_vertical_speed, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data, uint32_t *p_carry)
{
	uint16_t sprite_index = (uint16_t)*p_sprite_index;
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;
	uint32_t d0 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sound_data = 0;

	io_write8(boss + 0x32u, 0u);
	io_write8(boss + 0x34u, 0xCu);
	io_write8(boss + 0xBu, r70);
	sprite_index = (uint16_t)((sprite_index & ~0xFF00u) | (r65 & 0xFF00u));
	*p_vertical_speed = set_group_vertical_speed(sprite_index, *p_vertical_speed, boss);
	carry = advance_sprite_scroll(boss);
	sound_byte = 2u;
	queue_or_play_sound(sound_byte, sound_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 4u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
	io_write8(boss + 0x35u, 0xAu);
	d0 = 4u;
	boss_spawn_first_group(boss, &d0, p_vertical_speed, &ignored, p_tile_offset, p_scroll_offset, &ignored_2, &ignored_3, &ignored_4, p_sound_data);
	boss_group_spawn_facing_right(boss, &d0_2, p_tile_data, p_tile_offset, p_scroll_offset, p_tile_pattern, p_source_data, p_carry_data, p_sound_data, &carry);
	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 0xEu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	carry = reset_object_combat_state(boss);
	*p_sprite_index = d0_2;
	*p_carry = carry;
}

/* Sets the boss to face left, places it at the left edge of the screen, and reappears it with a group. */
void boss_face_left_reappear(uint32_t boss, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = set_object_facing_left_wide(boss);
	*p_x_position = 0xFE00u;
	*p_y_position = 0u;
	r70 = (r70 & ~0xFFu) | 2u;
	boss_reappear_with_group(boss, p_x_position, p_y_position, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_source_data, p_object_slot, p_carry_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's first group, swapping the sprite index bytes when the boss's mirror flag is set. */
void boss_spawn_group_mirrored(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(boss + 0x27u) & 2u) == 0u)
	{
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | ((uint16_t)*p_sprite_index >> 8);
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Spawns the boss's first group, reversing the sprite index bytes when the mirror flag is set or a
   special condition holds. */
void boss_spawn_group_reversed(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(boss + 0x27u) & 2u) != 0u || (io_read8(boss + 0x2Du) == 2u && io_read8(boss + 0xCCu) == 0xE0u))
	{
		*p_sprite_index = *p_sprite_index >> 8;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_flags, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Reads the boss's first sprite word, sets up the action data and pointers, then calls
   spawn_boss_group_with_action. */
void boss_spawn_first_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t a2 = 0, action_data = 0;

	io_write8(boss + 0x21u, 0u);
	a2 = read_sprite_ram_word((uint8_t)*p_sprite_index, boss);
	io_write32(boss + 0x48u, a2);
	action_data = boss + 0xAu;
	r50 = boss + 0x48u;
	*p_source_data = boss + 0xECu;
	*p_source_data_2 = boss;
	*p_active_flag = 0u;
	spawn_boss_group_with_action(boss, action_data, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
}

/* Spawns the boss's follow-up group, swapping the sprite index bytes when the boss's mirror flag is set. */
void boss_spawn_followup_mirrored(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((io_read8(boss + 0x27u) & 2u) == 0u)
	{
		boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, p_source_data, &ignored_2, p_object_slot, &carry);
		return;
	}
	*p_sprite_index = (*p_sprite_index & ~0xFFFFu) | ((uint16_t)*p_sprite_index >> 8);
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, p_source_data, &ignored_2, p_object_slot, &carry);
}

/* Spawns the boss's next wave of members, advancing the sprite index by nine when the boss's follow-up
   flag is set. */
void boss_spawn_next_wave(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x27u) & 2u) == 0u)
		boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	else
	{
		*p_sprite_index = (uint8_t)(*p_sprite_index + 9u);
		boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	}
	*p_carry = carry;
}

/* Reads the boss's follow-up sprite word, sets up the action data and pointers, then calls
   spawn_boss_group_with_action. */
void boss_spawn_followup_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a2 = 0, action_data = 0;

	a2 = read_sprite_ram_word((uint8_t)*p_sprite_index, boss);
	io_write32(boss + 0xC8u, a2);
	action_data = boss + 0x17u;
	r50 = boss + 0xC8u;
	*p_source_data = boss + 0x62u;
	*p_source_data_2 = io_read32(boss + 0xA8u);
	*p_active_flag = 1u;
	spawn_boss_group_with_action(boss, action_data, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	*p_carry = carry;
}

/* Reads a word from the sprite RAM through the object's pointer at offset 0xA4, indexed by the given
   index. */
uint32_t read_sprite_ram_word(uint8_t index, uint32_t object)
{
	uint32_t a2 = 0;

	a2 = mem_read32(io_read32(object + 0xA4u) + (uint16_t)((index & 0xFFu) << 2));
	return a2;
}

/* Sets up the boss's spawn state for a wave group, then walks the boss's member slots clearing any that
   are inactive or were not filled by the spawn step. */
void boss_spawn_wave_group(uint32_t spawn_index, uint32_t wave_byte, uint32_t boss, uint32_t *p_flags_ptr, uint32_t *p_attributes_ptr, uint32_t *p_count_ptr, uint32_t *p_active_flag_ptr, uint32_t *p_source_data_ptr, uint32_t *p_extra_data_ptr, uint32_t *p_object_slot_ptr)
{
	uint32_t carry = 0;
	uint32_t a0 = 0, active_flag_out = 0, count = 0, d0 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	io_write8(boss + 0x21u, 0u);
	boss_spawn_wave_a(boss, &spawn_index, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, p_object_slot_ptr);
	boss_spawn_wave_b(spawn_index, boss, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, &active_flag_out, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr);
	d0 = io_read8(boss + 0x21u);
	wave_byte = (wave_byte & ~0xFFu) | io_read8(boss + 0x3Bu);
	wave_byte = (wave_byte & ~0xFFu) | (uint8_t)(wave_byte + 1u);
	r67 = (r67 & ~0xFFu) | (wave_byte & 0xFFu);
	d0 = (uint8_t)(d0 - wave_byte);
	d0 = (uint8_t)(0u - d0);
	t1 = d0 - 1u;
	count = t1;
	if ((int8_t)t1 >= 0)
	{
		a0 = io_read32(boss + 0xA8u);
		do
		{
			if (mem_read8(a0 + 0x1Au) == 0u)
			{
				mem_write16(a0, 0u);
				mem_write16(a0 + 2u, 0u);
				mem_write8(a0 + 0x74u, 0u);
				mem_write8(a0 + 0x1Au, 0u);
				mem_write8(a0 + 6u, 0u);
				mem_write8(a0 + 7u, 0u);
			}
			else
			{
				stack = count;
				boss_spawn_member_check(count, &wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, &active_flag_out, &a0, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr, &carry);
				count = stack;
				if (carry)
				{
					mem_write16(a0, 0u);
					mem_write16(a0 + 2u, 0u);
					mem_write8(a0 + 0x74u, 0u);
					mem_write8(a0 + 0x1Au, 0u);
					mem_write8(a0 + 6u, 0u);
					mem_write8(a0 + 7u, 0u);
				}
			}
			t2 = count - 1u;
			count = t2;
			a0 += 0x80u;
		} while (t2 != 0xFFFFu);
	}
}

/* Loads the horse rider's sprite sequence, or clears its animation when facing left, and updates the
   sprite count. */
void horse_rider_load_sprites(uint32_t horse_rider, uint32_t *p_direction, uint32_t *p_sprite_count, uint32_t *p_sprite_table, uint32_t *p_sprite_data, uint32_t *p_source_data)
{
	uint32_t sprite_count = *p_sprite_count;

	io_write8(horse_rider + 0x21u, 0u);
	*p_sprite_table = horse_rider + 0xECu;
	*p_sprite_data = horse_rider;
	if ((int8_t)io_read8(horse_rider + 0xAu) < 0)
		io_write32(horse_rider + 0xA8u, *p_sprite_data);
	else
		load_sprite_sequence(horse_rider, *p_sprite_table, p_direction, &sprite_count, p_sprite_data, p_source_data);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Sets up the boss's spawn state for one wave and steps the spawn sequence from the boss's member table. */
void boss_spawn_wave_a(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_object_slot)
{
	uint32_t count = *p_count;
	uint32_t active_flag = 0, source_data = 0, source_data_2 = 0, spawn_counter = 0;

	spawn_counter = boss + 0xAu;
	r50 = boss + 0x48u;
	source_data = boss + 0xECu;
	source_data_2 = boss;
	active_flag = 0u;
	boss_step_spawn_sequence(boss, spawn_counter, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &count, p_active_flag, &active_flag, &source_data, &source_data_2, p_object_slot);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Sets up the boss's spawn state for another wave from a different member table and steps the spawn
   sequence. */
void boss_spawn_wave_b(uint32_t sprite_index, uint32_t boss, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_active_flag, uint32_t *p_active_flag_out, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t count = *p_count;
	uint32_t spawn_counter = 0;

	spawn_counter = boss + 0x17u;
	r50 = boss + 0xC8u;
	*p_source_data = boss + 0x62u;
	*p_source_data_2 = io_read32(boss + 0xA8u);
	*p_active_flag_out = 1u;
	boss_step_spawn_sequence(boss, spawn_counter, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &count, p_active_flag, p_active_flag_out, p_source_data, p_source_data_2, p_object_slot);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Steps the boss's spawn sequence by decrementing a counter and loading sprite sequences, or spawns the
   boss group when the counter reaches one. */
void boss_step_spawn_sequence(uint32_t boss, uint32_t spawn_counter, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t animation_link = *p_animation_link;
	uint32_t count = *p_count;
	uint32_t source_data = *p_source_data;
	uint32_t carry = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(spawn_counter);
	animation_link = (animation_link & ~0xFFu) | t1;
	if ((int8_t)t1 < 0)
		io_write32(boss + 0xA8u, *p_source_data_2);
	else if (io_read8(spawn_counter) == 0u)
	{
		io_write8(spawn_counter, animation_link);
		load_sprite_sequence(boss, source_data, &sprite_index, &count, p_source_data_2, p_object_slot);
	}
	else
	{
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
		sprite_index = sprite_index & ~0xFF5Fu;
		if ((uint16_t)sprite_index == 0x20u)
			load_sprite_sequence(boss, source_data, &sprite_index, &count, p_source_data_2, p_object_slot);
		else
		{
			t2 = animation_link;
			animation_link = (animation_link & ~0xFFu) | (uint8_t)(t2 - 1u);
			if (t2 != 1u)
			{
				io_write8(spawn_counter, animation_link);
				load_sprite_sequence(boss, source_data, &sprite_index, &count, p_source_data_2, p_object_slot);
			}
			else
				spawn_boss_group_with_action(boss, spawn_counter, &sprite_index, &animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, &source_data, p_source_data_2, p_object_slot, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_animation_link = animation_link;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_source_data = source_data;
}

/* Reads the action word and index from the source table, dispatches the action, then spawns the boss
   group members and advances the boss's spawn counter. */
void spawn_boss_group_with_action(uint32_t boss, uint32_t action_data, uint32_t *p_action_word, uint32_t *p_action_index, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t action_word = *p_action_word;
	uint32_t action_index = *p_action_index;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0;
	uint32_t t1 = 0, t2 = 0;

	a6 = io_read32(r50);
	t1 = a6;
	a6 += 2u;
	action_word = (action_word & ~0xFFFFu) | mem_read16(t1);
	r65 = action_word;
	t2 = a6;
	a6 += 2u;
	action_index = (action_index & ~0xFFFFu) | mem_read16(t2);
	memory_sp = memory_sp - 4u;
	dispatch_object_action(boss, &action_word, &action_index, p_active_flag, &action_data, p_source_data, p_object_slot, &a6);
	r67 = (r67 & ~0xFFu) | (action_index & 0xFFu);
	if ((r67 & 0x40u) != 0u)
	{
		a6 = mem_read32(a6);
		r67 = r67 & ~0xC0u;
	}
	mem_write32(r50, a6);
	r49 = action_data;
	spawn_group_members((uint8_t)*p_active_flag, boss, *p_source_data, &action_word, p_count_2, p_sprite_attributes, p_count_3, p_object_slot, &a6, &carry);
	io_write8(boss + 0x21u, io_read8(boss + 0x21u) + r70);
	if (io_read8(boss + 0x21u) >= 7u)
		io_write8(boss + 0x21u, 6u);
	carry = 0u;
	io_write32(boss + 0xA8u, *p_object_slot);
	memory_sp = memory_sp + 4u;
	*p_action_word = action_word;
	*p_action_index = action_index;
	*p_result_carry = a6;
	*p_carry = carry;
}

/* Reads a sprite sequence from a table for the object, splitting it across frames when it exceeds the
   per-frame limit, and stores the updated sprite pointer and count. */
void load_sprite_sequence(uint32_t object, uint32_t sprite_table, uint32_t *p_direction, uint32_t *p_count, uint32_t *p_sprite_data, uint32_t *p_source_data)
{
	uint32_t direction = *p_direction;
	uint32_t sprite_data = *p_sprite_data;
	bool L_0553A2 = false;
	uint16_t count = 0, d2 = 0;
	uint32_t source_data = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t5 = 0;
	uint32_t t4 = 0;

	direction = (direction & ~0xFFFFu) | io_read16(sprite_table);
	direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 2);
	r65 = direction;
	source_data = mem_read32(io_read32(object + 0x4Cu) + (int16_t)direction);
	d2 = mem_read16(source_data);
	count = (uint16_t)d2;
	io_write8(object + 0x21u, io_read8(object + 0x21u) + (d2 + 1u));
	t1 = io_read8(object + 0x21u);
	d2 = (uint8_t)(t1 - 6u);
	source_data += 2u;
	do
	{
		if (L_0553A2 || (int8_t)t1 <= 6)
		{
			do
			{
				L_0553A2 = false;
				source_data += 4u;
				source_data = read_sprite_offsets(object, sprite_data, source_data);
				sprite_data += 0x80u;
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
		}
		else
		{
			d2 = (uint16_t)d2;
			io_write8(object + 0x21u, 6u);
			t3 = count & 0xFFu;
			count = (uint16_t)(t3 - d2);
			if (d2 <= t3)
			{
				t4 = sprite_data;
				direction = t4 - object;
				r65 = direction;
				if (object <= t4)
				{
					direction = 0x80u == 0u ? direction : direction / 0x80u;
					if (0x80u == 0u)
						halt_forever();
					t5 = direction;
					direction = (direction & ~0xFFFFu) | (uint16_t)(t5 - 6u);
					r65 = direction;
					if (t5 < 6u)
					{
						direction = (direction & ~0xFFFFu) | (uint16_t)(0u - direction);
						direction = (direction & ~0xFFFFu) | (uint16_t)(direction - 1u);
						r65 = direction;
						L_0553A2 = count <= (uint16_t)direction;
					}
				}
			}
		}
	} while (L_0553A2);
	io_write32(object + 0xA8u, sprite_data);
	r70 = d2;
	r79 = count;
	*p_direction = direction;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_sprite_data = sprite_data;
	*p_source_data = source_data;
}

/* Checks the member slot's state byte and, if it is below the spawn limit, runs the spawn step for it;
   sets the cleared flag when the slot was cleared. */
void boss_spawn_member_check(uint32_t count, uint32_t *p_wave_byte, uint32_t *p_flags_ptr, uint32_t *p_attributes_ptr, uint32_t *p_count_ptr, uint32_t *p_active_flag_ptr, uint32_t *p_active_flag_out, uint32_t *p_member_slot_ptr, uint32_t *p_source_data_ptr, uint32_t *p_extra_data_ptr, uint32_t *p_object_slot_ptr, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t action_table = 0;

	count = (count & ~0xFFu) | mem_read8(*p_member_slot_ptr + 0x1Au);
	carry = (uint8_t)count < 0xBu;
	if ((uint8_t)count < 0xBu)
	{
		action_table = 0x553CAu;
		run_object_action_dispatch(action_table, &count, p_wave_byte, p_flags_ptr, p_attributes_ptr, p_count_ptr, p_active_flag_ptr, p_active_flag_out, p_member_slot_ptr, p_source_data_ptr, p_extra_data_ptr, p_object_slot_ptr, &carry);
	}
	*p_carry = carry;
}

/* Dispatches an object action by index, resetting state or playing the matching sound, and restores the
   saved registers afterwards. */
void dispatch_object_action(uint32_t object, uint32_t *p_action_word, uint32_t *p_action_index, uint32_t *p_saved_d7, uint32_t *p_saved_a1, uint32_t *p_saved_a3, uint32_t *p_saved_a5, uint32_t *p_saved_a6)
{
	uint32_t action_word = *p_action_word;
	uint32_t action_index = *p_action_index;

	memory_sp = memory_sp - 4u;
	mem_write32(memory_sp - 0x20u, (action_word & ~0xFF00u) | (r65 & 0xFF00u));
	mem_write32(memory_sp - 0x1Cu, action_index);
	mem_write32(memory_sp - 0x18u, *p_saved_d7);
	mem_write32(memory_sp - 0x14u, *p_saved_a1);
	mem_write32(memory_sp - 0x10u, r50);
	mem_write32(memory_sp - 0xCu, *p_saved_a3);
	mem_write32(memory_sp - 8u, *p_saved_a5);
	mem_write32(memory_sp - 4u, *p_saved_a6);
	action_index = LINKED(action_index, (uint16_t)action_index >> 6);
	action_index = LINKED(action_index, action_index & 0x3FCu);
	memory_sp = memory_sp - 0x20u;
	if ((uint16_t)action_index < 0x2Cu)
	{
		switch ((uint16_t)action_index)
		{
		case 0:
			clear_object_action_flag();
			break;
		case 4:
			set_object_flags_and_reset_state(object);
			break;
		case 8:
			clear_object_state_byte(object);
			break;
		case 12:
			play_sound_fifteen();
			break;
		case 16:
			play_sound_twenty_seven();
			break;
		case 20:
			play_hit_or_death_sound(object);
			break;
		case 24:
			play_item_pickup_sound();
			break;
		case 28:
			play_jump_sound();
			break;
		case 32:
			play_coin_drop_sound();
			break;
		case 36:
			play_coin_pickup_sound();
			break;
		case 40:
			play_explosion_sound();
			break;
		}
		action_word = mem_read32(memory_sp);
		r65 = action_word;
		action_index = mem_read32(memory_sp + 4u);
		*p_saved_d7 = mem_read32(memory_sp + 8u);
		*p_saved_a1 = mem_read32(memory_sp + 0xCu);
		r50 = mem_read32(memory_sp + 0x10u);
		*p_saved_a3 = mem_read32(memory_sp + 0x14u);
		*p_saved_a5 = mem_read32(memory_sp + 0x18u);
		*p_saved_a6 = mem_read32(memory_sp + 0x1Cu);
		memory_sp = memory_sp + 0x20u;
	}
	memory_sp = memory_sp + 4u;
	*p_action_word = action_word;
	*p_action_index = action_index;
}

/* Sets the object's flag byte at offset 0xB to a fixed value and then resets its state. */
void set_object_flags_and_reset_state(uint32_t object)
{
	io_write8(object + 0xBu, 0x30u);
	clear_object_action_flag();
}

/* Resets the object's state by clearing its flag byte. */
void clear_object_action_flag(void)
{
}

/* Clears the byte at offset 0x0B of the object, resetting a state or direction flag. */
void clear_object_state_byte(uint32_t object)
{
	io_write8(object + 0xBu, 0u);
}

/* Plays sound command fifteen. */
void play_sound_fifteen(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0xFu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays sound command twenty-seven. */
void play_sound_twenty_seven(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x1Bu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the death sound when the object's state is 4, otherwise plays the hit sound. */
void play_hit_or_death_sound(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((io_read8(object + 0x37u) & 0xFu) == 4u)
	{
		sound_byte = 0x14u;
		queue_or_play_sound(sound_byte, 0u);
		return;
	}
	sound_byte = 0x1Fu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the item pickup sound. */
void play_item_pickup_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x19u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the jump sound. */
void play_jump_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the coin drop sound. */
void play_coin_drop_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x6Bu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the coin pickup sound. */
void play_coin_pickup_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x6Cu;
	queue_or_play_sound(sound_byte, 0u);
}

/* Plays the explosion sound. */
void play_explosion_sound(void)
{
	uint8_t sound_byte = 0;

	sound_byte = 0x17u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Spawns a boss group with the direction word in the high byte of the first count and the member count
   starting at zero. */
void spawn_boss_group_with_direction(uint32_t boss, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	count = 0u;
	r65 = 0u;
	r67 = 0xFFu;
	spawn_boss_group(boss, &count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
}

/* Spawns a boss group with a zero member count and zeroed direction word, passing all output pointers
   through. */
void spawn_boss_group_plain(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_count_4, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	*p_count_2 = 0u;
	r67 = 0u;
	spawn_boss_group(boss, p_count, p_count_4, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Spawns a boss group, swapping the halves of the direction word when the boss's facing flag is set. */
void spawn_boss_group_with_flip(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t t1 = 0;

	*p_count_2 = 0u;
	r67 = 0u;
	if ((io_read8(boss + 0x27u) & 2u) == 0u)
	{
		spawn_boss_group(boss, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
		return;
	}
	t1 = (*p_count & ~0xFF00u) | (r65 & 0xFF00u);
	*p_count = (t1 << 16) | (t1 >> 16);
	r65 = *p_count;
	spawn_boss_group(boss, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
}

/* Spawns a boss group, swapping the halves of the direction word when the boss faces left or is in a
   special state. */
void spawn_boss_group_with_special_flip(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t t1 = 0;

	*p_count_2 = 0u;
	r67 = 0u;
	if ((io_read8(boss + 0x27u) & 2u) != 0u || (io_read8(boss + 0x2Du) == 2u && io_read8(boss + 0xCCu) == 0xE0u))
	{
		t1 = *p_count | (r65 & 0xFF00u);
		*p_count = (t1 << 16) | (t1 >> 16);
		r65 = *p_count;
		spawn_boss_group(boss, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
		return;
	}
	spawn_boss_group(boss, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
}

/* Initializes the boss object and spawns its first group of members through spawn_group_members. */
void spawn_boss_group(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;

	io_write8(boss + 0x21u, 0u);
	*p_source_data = boss + 0xECu;
	*p_object_slot = boss;
	*p_active_flag = 0u;
	r49 = boss + 0xAu;
	spawn_group_members((uint8_t)*p_active_flag, boss, *p_source_data, p_count, p_count_2, p_sprite_attributes, p_count_3, p_object_slot, p_source_data_2, &carry);
	io_write32(boss + 0xA8u, *p_object_slot);
}

/* Sets the direction word from the boss's stored position and byte from its facing, then spawns the boss
   group continuation. */
void spawn_boss_group_with_position(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t count = *p_count;
	uint32_t carry = 0;

	count = (count & ~0xFFFFu) | io_read16(boss + 0x62u);
	r65 = count;
	r67 = io_read8(boss + 0x17u);
	spawn_boss_group_continuation(boss, &count, p_count_2, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	*p_count = count;
}
