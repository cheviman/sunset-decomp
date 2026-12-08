/**
 *    Name:        bosses/horse_rider.c
 *    Description: the boss who fights on horseback
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Initialises the boss attack layer on the object, either through initialise_boss_attack_layer or by
   writing state bytes and calling setup_boss_attack_layer depending on the variant flag. */
void initialise_boss_attack_variant(uint8_t variant_flag, uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t sprite_flags_out = *p_sprite_flags_out;

	if (variant_flag == 0u)
		initialise_boss_attack_layer(object, source_data, &tile_index, p_sprite_flags, &sprite_flags_out, p_slot_count);
	else
	{
		io_write8(object + 0x25u, 6u);
		io_write8(object + 0x26u, 0xC0u);
		io_write8(object + 0xCCu, 0xC0u);
		io_write8(object + 0x12u, 7u);
		io_write8(object + 0xBu, 0x10u);
		sprite_flags_out = r79 & 0xFFu;
		setup_boss_attack_layer((uint16_t)sprite_flags_out, object, source_data, &tile_index, p_sprite_flags, p_slot_count);
	}
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (tile_index & 0xFFFFu);
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Writes the object's state bytes, merges the current scroll flags, and calls setup_boss_attack_layer to
   initialise the boss attack sprite layer. */
void initialise_boss_attack_layer(uint32_t object, uint32_t source_data, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_slot_count)
{
	uint32_t tile_index = *p_tile_index;
	uint16_t sprite_flags_out = (uint16_t)*p_sprite_flags_out;

	io_write8(object + 0x25u, 2u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x12u, 3u);
	sprite_flags_out = (uint16_t)((sprite_flags_out & ~0xFFu) | (r79 & 0xFFu));
	setup_boss_attack_layer(sprite_flags_out, object, source_data, &tile_index, p_sprite_flags, p_slot_count);
	*p_tile_index = (*p_tile_index & 0xFFFF0000u) | (tile_index & 0xFFFFu);
	*p_sprite_flags_out = (*p_sprite_flags_out & 0xFFFFFF00u) | (sprite_flags_out & 0xFFu);
}

/* Writes the K053245 register values from the source data into the object, sets the priority flags, and
   spawns a boss attack variant. */
void setup_boss_attack_layer(uint16_t word_value, uint32_t object, uint32_t source_data, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_slot_count)
{
	uint32_t sprite_index = *p_sprite_index;

	io_write16(object + 0x22u, word_value);
	io_write32(object + 0x1Cu, mem_read32(source_data));
	source_data += 4u;
	io_write32(object + 0x28u, mem_read32(source_data));
	source_data += 4u;
	io_write32(object + 0xA0u, mem_read32(source_data));
	io_write32(object + 0xE6u, r50);
	source_data += 4u;
	io_write32(object + 0x4Cu, mem_read32(source_data));
	io_write32(object + 0xA4u, mem_read32(source_data + 4u));
	mem_write8(r50 + 0x10u, 0x81u);
	io_write16(object + 0x10u, 0x40u);
	io_write16(object + 0x14u, 0x40u);
	io_write8(object + 0x38u, 1u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x11u);
	io_write8(object + 0x3Bu, 5u);
	io_write16(object + 0xAEu, 0xFFDFu);
	io_write16(object + 0xB0u, 8u);
	set_sprite_priority_flags(object);
	spawn_boss_attack_variant(object, &sprite_index, p_sprite_flags, p_slot_count);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Writes a fixed priority byte into the object and sets its priority flags through
   set_object_priority_flags. */
void set_sprite_priority_flags(uint32_t object)
{
	io_write8(object + 0x39u, 0xB4u);
	set_object_priority_flags(object);
}

/* Sets the high bit of six flag bytes spread through the object and clears the byte at offset 0x60. */
void set_object_priority_flags(uint32_t object)
{
	io_write8(object + 3u, io_read8(object + 3u) | 0x80u);
	io_write8(object + 0x83u, io_read8(object + 0x83u) | 0x80u);
	io_write8(object + 0x103u, io_read8(object + 0x103u) | 0x80u);
	io_write8(object + 0x183u, io_read8(object + 0x183u) | 0x80u);
	io_write8(object + 0x203u, io_read8(object + 0x203u) | 0x80u);
	io_write8(object + 0x283u, io_read8(object + 0x283u) | 0x80u);
	io_write8(object + 0x60u, 0u);
}

/* Clears 191 consecutive word pairs starting at offset 0 of the object, then saves the original byte at
   offset 0x16. */
uint32_t clear_object_word_fields(uint32_t object)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	a6 = object;
	d1 = io_read8(object + 0x16u);
	count = 0xBFu;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6, 0u);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x16u, d1);
	r67 = d1;
	r79 = count;
	return count;
}

/* Applies the mount speeds, processes the sprite batch, and draws the resulting sprites. */
void update_mounts_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t d0 = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	update_horse_rider_boss_slots(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	update_boss_projectiles(d0, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
	skip_mount_update();
}

/* Applies the mount speeds, processes the sprite batch, checks riding and spawns bosses, calculates
   camera scroll bounds, and draws the sprites. */
void update_riding_and_draw(uint32_t mount_data, uint32_t scroll_state, uint32_t sprite_flags, uint32_t scroll_limit, uint32_t camera_state, uint32_t mount_record)
{
	uint32_t d0 = 0;

	mount_record = apply_all_mount_speeds(mount_record);
	process_four_sprite_groups(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	check_riding_and_spawn_boss(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state, &mount_record);
	sprite_flags = (sprite_flags & ~0xFFFFu) | (r76 & 0xFFFFu);
	calculate_camera_scroll_bounds(&d0, &mount_data, &scroll_state, &sprite_flags, &scroll_limit, &camera_state);
	update_boss_projectiles(d0, mount_data, scroll_state, sprite_flags, scroll_limit, camera_state, mount_record);
}

/* Checks whether any of the four riding sprites are still active, advances their animation counters when
   they are, and spawns entry groups for all four when none are. */
void check_riding_and_spawn_boss(uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_result_flags, uint32_t *p_sprite_attributes, uint32_t *p_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite)
{
	uint32_t distance = *p_distance;
	uint32_t carry = 0;
	uint32_t boss = 0, object = 0;

	if ((unk_106118 & 0x20u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					find_nearest_riding_sprite(object, p_result_flags, &distance, p_result_slot, p_found_sprite, &carry);
					if (carry == 0u)
					{
						io_write8(SPRITES_181CB5, io_read8(SPRITES_181CB5) + 1u);
						io_write8(SPRITES_181FB5, io_read8(SPRITES_181FB5) + 1u);
						io_write8(SPRITES_1822B5, io_read8(SPRITES_1822B5) + 1u);
						io_write8(SPRITES_1825B5, io_read8(SPRITES_1825B5) + 1u);
					}
				}
			}
		}
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		object = SPRITE_RAM + 0x1C80u;
		carry = check_object_state_active(object);
		if (carry == 0u)
		{
			object = SPRITE_RAM + 0x1F80u;
			carry = check_object_state_active(object);
			if (carry == 0u)
			{
				object = SPRITE_RAM + 0x2280u;
				carry = check_object_state_active(object);
				if (carry == 0u)
				{
					object = SPRITE_RAM + 0x2580u;
					carry = check_object_state_active(object);
					if (carry == 0u)
					{
						boss = SPRITE_RAM + 0x1C80u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x1F80u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x2280u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						boss = SPRITE_RAM + 0x2580u;
						boss_spawn_entry_group(boss, p_action_id, p_sprite_index, p_result_flags, p_sprite_attributes, p_result_slot, p_found_sprite);
						unk_1060AE = 0x10000u;
						unk_1060B2 = 0x10000u;
					}
				}
			}
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
}

/* Spawns the boss's entry group of sprites when the boss is active, resetting its animation timer and
   scroll position first. */
void boss_spawn_entry_group(uint32_t boss, uint32_t *p_action_id, uint32_t *p_sprite_index, uint32_t *p_followup_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	if (io_read8(boss + 2u) == 0u)
		return;
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write8(boss + 0xBu, 0u);
	io_write16(boss + 0x78u, 0x200u);
	sprite_index = 0xAu;
	boss_spawn_first_group(boss, &sprite_index, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_action_id = 9u;
	boss_spawn_followup_group(boss, p_action_id, p_sprite_index, p_followup_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, &ignored_6, &carry);
}

/* Checks the object's state and, when ready, searches for the closest sprite to a fixed point using
   find_closest_sprite_to_point, storing the found sprite slot and distance if within range. */
void find_nearest_riding_sprite(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_result_slot, uint32_t *p_found_sprite, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t result_distance = *p_result_distance;
	uint16_t result_slot = (uint16_t)*p_result_slot;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, target_x = 0;
	uint8_t t1 = 0, t2 = 0;

	if (io_read8(object + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		t1 = io_read8(object + 0x31u);
		carry = t1 < 5u;
		if (t1 != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			t2 = io_read8(object + 0x35u);
			carry = t2 < 0x44u;
			if (t2 != 0x44u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = 0u;
				if (unk_1040F8 != 0u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					target_x = 0xFFF0u;
					result_slot = 8u;
					find_closest_sprite_to_point(target_x, result_slot, object, &result_flags, &result_distance, p_found_sprite, &carry);
					if (carry == 0u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					else
					{
						result_flags = result_flags & ~0xF0u;
						carry = (uint8_t)result_flags < 0xAu;
						if ((uint8_t)result_flags != 0xAu)
							carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						else
						{
							d0 = (uint16_t)(io_read16(*p_found_sprite + 0xCu) - 0x12Cu);
							carry = d0 < 3u;
							if (d0 >= 3u)
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
							else
							{
								io_write32(object + 0xDCu, *p_found_sprite);
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
							}
						}
					}
				}
			}
		}
	}
	*p_result_flags = result_flags;
	*p_result_distance = (*p_result_distance & 0xFFFF0000u) | (result_distance & 0xFFFFu);
	*p_result_slot = (*p_result_slot & 0xFFFF0000u) | result_slot;
	*p_carry = carry;
}

/* Returns whether the object is in an active state, checking a global counter, the object's flag at
   offset 2, and a timer or frame counter at offsets 0x31 and 0x35. */
uint32_t check_object_state_active(uint32_t object)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0;

	t1 = unk_106032;
	carry = t1 < 0xC20u;
	if (t1 >= 0xC20u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	if (io_read8(object + 2u) == 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	t2 = io_read8(object + 0x31u);
	carry = t2 < 5u;
	if (t2 == 5u)
	{
		t3 = io_read8(object + 0x35u);
		carry = t3 < 0x54u;
		if (t3 == 0x54u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			return carry;
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

/* Applies the mount's speed deltas to four consecutive mount objects in sprite RAM, chaining the
   results. */
uint32_t apply_all_mount_speeds(uint32_t mount_record)
{
	uint32_t object = 0;

	object = SPRITE_RAM + 0x1C80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x1F80u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2280u;
	mount_record = apply_mount_speed_delta(object, mount_record);
	object = SPRITE_RAM + 0x2580u;
	return apply_mount_speed_delta(object, mount_record);
}

/* Applies the mount's speed deltas to the object's horizontal and vertical speed when the mount is
   riding it. */
uint32_t apply_mount_speed_delta(uint32_t object, uint32_t mount_record)
{
	uint32_t zero = 0, negative = 0;
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(object + 2u) == 0u || ((unk_104300 != 3u || (io_read8(object + 0x23u) & 0x10u) == 0u) && (io_read8(object + 0x36u) & 0x10u) == 0u))
		return mount_record;
	io_write16(object + 0x36u, io_read16(object + 0x36u) & 0xEFFFu);
	mount_record = io_read32(object + 0xDCu);
	t1 = (uint32_t)(int16_t)mem_read16(mount_record + 0x40u) << 8;
	negative = t1 >> 31;
	d0 = t1;
	zero = check_object_direction_bit(object, negative);
	if (zero == 0u)
	{
		t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(mount_record + 0x42u) << 8);
		io_write16(object + 0x56u, t2);
		io_write16(object + 0x54u, t2 >> 16);
		return mount_record;
	}
	if (unk_105852 != 0u)
	{
		d0 = unk_104110;
		d0 = (d0 << 16) | (d0 >> 16);
	}
	t3 = io_read32(object + 0x50u) + d0;
	io_write16(object + 0x52u, t3);
	io_write16(object + 0x50u, t3 >> 16);
	t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(mount_record + 0x42u) << 8);
	io_write16(object + 0x56u, t2);
	io_write16(object + 0x54u, t2 >> 16);
	return mount_record;
}

/* Tests bit 7 or bit 6 of the object's byte at offset 0x36 depending on the direction flag and returns
   whether it is clear. */
uint32_t check_object_direction_bit(uint32_t object, uint32_t negative)
{
	uint32_t zero = 0;

	if (negative)
	{
		zero = (io_read8(object + 0x36u) & 0x80u) == 0u;
		return zero;
	}
	zero = (io_read8(object + 0x36u) & 0x40u) == 0u;
	return zero;
}

/* Processes four consecutive sprite groups in sprite RAM by calling the group processor for each one. */
void process_four_sprite_groups(uint32_t *p_last_group_index, uint32_t *p_count, uint32_t *p_scroll_state, uint32_t *p_sprite_flags, uint32_t *p_scroll_limit, uint32_t *p_camera_state, uint32_t *p_mount_record)
{
	uint32_t boss = 0, spawn_flag = 0;

	boss = SPRITE_RAM + 0x1C80u;
	spawn_flag = 0u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x1F80u;
	spawn_flag = 1u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x2280u;
	spawn_flag = 2u;
	update_mounted_boss(boss, &spawn_flag, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
	boss = SPRITE_RAM + 0x2580u;
	spawn_flag = 3u;
	*p_last_group_index = spawn_flag;
	update_mounted_boss(boss, p_last_group_index, p_count, p_scroll_state, p_sprite_flags, p_scroll_limit, p_camera_state, p_mount_record);
}

/* Updates the mounted boss each frame by applying its velocity and then initialising the boss attack
   layer and spawning its groups. */
void update_mounted_boss(uint32_t boss, uint32_t *p_spawn_flag, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_flags_out, uint32_t *p_scroll_flags, uint32_t *p_velocity, uint32_t *p_source_data)
{
	uint32_t spawn_flag = *p_spawn_flag;
	uint32_t carry = 0;
	uint16_t count_3 = 0, d1_2 = 0, d6_2 = 0, d7 = 0;
	uint32_t a1 = 0, a2 = 0, a6 = 0, action_table = 0, count = 0, d0 = 0, d5 = 0, d6 = 0, ignored = 0, ignored_10 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, source_data = 0, sprite_index = 0, y_result = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0;

	if (io_read8(boss + 2u) != 0u)
	{
		if ((io_read8(boss + 0x83u) & 1u) != 0u)
		{
			io_write8(boss + 0x83u, io_read8(boss + 0x83u) & ~8u);
			io_write8(boss + 0x103u, io_read8(boss + 0x103u) & ~8u);
			io_write8(boss + 0x183u, io_read8(boss + 0x183u) & ~8u);
			io_write8(boss + 0x203u, io_read8(boss + 0x203u) & ~8u);
			io_write8(boss + 0x283u, io_read8(boss + 0x283u) & ~8u);
			io_write8(boss + 6u, io_read8(boss + 0x86u));
		}
		horse_rider_update_dismount_timer(boss);
		if (unk_105852 != 0u && (io_read16(boss + 0x78u) == 0u || (unk_104302 & 0x80u) == 0u))
		{
			spawn_flag = io_read16(boss + 0x22u);
			if ((spawn_flag & 0x4000u) != 0u && (unk_104302 & 0x80u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((spawn_flag & 0x2000u) != 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((spawn_flag & 0x402u) != 0u)
			{
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			if ((io_read8(boss + 0x23u) & 0x80u) == 0u)
			{
				*p_velocity = apply_object_x_velocity(*p_velocity, boss);
				*p_velocity = apply_object_y_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
		}
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 2u) & 2u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((int16_t)unk_104110 < 0)
		{
			if ((io_read8(boss + 0x36u) & 0x80u) != 0u)
			{
				*p_velocity = apply_object_y_velocity(*p_velocity, boss);
				spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
				action_table = code_table_04fd84_ADDRESS;
				*p_spawn_flag = spawn_flag;
				run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
				return;
			}
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 0x36u) & 0x40u) != 0u)
		{
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) != 0u)
		{
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
			*p_velocity = apply_object_y_velocity(*p_velocity, boss);
			spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
			action_table = code_table_04fd84_ADDRESS;
			*p_spawn_flag = spawn_flag;
			run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((io_read8(boss + 0x36u) & 0x80u) == 0u)
			*p_velocity = apply_object_x_velocity(*p_velocity, boss);
		*p_velocity = apply_object_y_velocity(*p_velocity, boss);
		spawn_flag = IN_PAGE(spawn_flag, io_read8(boss + 0x31u));
		action_table = code_table_04fd84_ADDRESS;
		*p_spawn_flag = spawn_flag;
		run_object_action_dispatch(action_table, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_3, p_velocity, &boss, &ignored_4, p_source_data, &ignored_5, &carry);
		return;
	}
	if ((unk_104173 & shl32(1u, (int)(spawn_flag))) == 0u || unk_1061A2 != 0u)
		return;
	if ((unk_106118 & 0x10u) != 0u)
	{
		a2 = SPRITE_RAM + 0x1C80u;
		r50 = SPRITE_RAM + 0x1C80u;
		*p_count = 3u;
		r67 = 3u;
		do
		{
			if (boss != a2 && io_read8(a2 + 2u) != 0u)
			{
				return;
			}
			a2 += 0x300u;
			r50 = a2;
			t1 = *p_count - 1u;
			*p_count = t1;
			r67 = *p_count;
		} while (t1 != 0xFFFFu);
	}
	if ((unk_104300 == 1u || unk_104300 == 6u) && unk_1060AD == 0u && (unk_104302 & 0x80u) != 0u && (int8_t)unk_10611E < 0)
	{
		return;
	}
	d5 = clear_object_word_fields(boss);
	unk_104173 &= ~shl32(1u, (int)(spawn_flag));
	io_write8(boss + 0xFFu, spawn_flag);
	spawn_flag = (uint16_t)(spawn_flag << 2);
	a1 = player_records[spawn_flag / 4u];
	a2 = mem_read32(a1);
	r50 = a2;
	a1 += 4u;
	d7 = mem_read16(a1);
	a1 += 2u;
	d6 = mem_read16(a1);
	a1 += 2u;
	d0 = mem_read8(a1);
	a1++;
	d5 = IN_PAGE(d5, mem_read8(a1));
	io_write8(boss + 0x20u, d0);
	io_write8(boss + 0x2Du, d5);
	d5 = IN_PAGE(d5, unk_104300);
	d5 = (uint16_t)(int8_t)d5;
	d5 = (uint16_t)(d5 << 1);
	*p_scroll_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)d5);
	t2 = mem_read8(a2 + 0x10u);
	spawn_flag = t2;
	a1++;
	if ((int8_t)t2 >= 0)
		mem_write8(a2 + 0x14u, 4u);
	io_write8(boss + 0x1Bu, mem_read8(a2 + 0x14u));
	io_write8(boss + 0x27u, mem_read8(a2 + 0x11u));
	if (unk_106157 != 0u)
	{
		io_write8(boss + 0x31u, 5u);
		*p_scroll_flags = *p_scroll_flags & ~8u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		set_mount_vertical_speed(boss);
		io_write8(boss + 6u, 0x20u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8100u);
		d0 = unk_104300;
		if (d0 == 2u)
		{
			io_write8(boss + 0xBu, 0u);
			if (io_read16(boss + 0x50u) >= 0x100u)
				io_write8(boss + 0xBu, 0x10u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			d0 = IN_PAGE(d0, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(boss + 0x35u, d0);
				*p_spawn_flag = d0;
				return;
			}
			d0 = IN_PAGE(d0, 0x23u);
			io_write8(boss + 0x35u, d0);
			*p_spawn_flag = d0;
			return;
		}
		if (d0 == 3u)
		{
			d0 = io_read8(boss + 0x20u);
			d0 = d0 & 3u;
			d0 = (uint16_t)(d0 << 2);
			io_write16(boss + 0x50u, data_067a06[d0 / 2u]);
			io_write16(boss + 0x54u, rom_067A08[d0 / 2u]);
			if (unk_106158 == 0u || mem_read8(unk_106158 + 0x31u) < 4u)
			{
				io_write8(boss + 0x35u, 0x5Cu);
				*p_spawn_flag = d0;
				boss_launch_group(boss, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity, p_source_data, &ignored_5);
				return;
			}
			io_write8(boss + 0x35u, 0x1Bu);
			spawn_flag = 0x45u;
			r65 = spawn_flag;
			spawn_boss_group_plain(boss, &spawn_flag, &ignored_9, &ignored, p_sprite_flags_out, &ignored_3, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			spawn_flag = LINKED(spawn_flag, 0x172u);
			r65 = spawn_flag;
			*p_spawn_flag = spawn_flag;
			boss_group_spawn_facing_left(boss, p_spawn_flag, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			return;
		}
		if (d0 != 6u)
		{
			io_write8(boss + 0xBu, 0u);
			if (io_read16(boss + 0x50u) >= 0x100u)
				io_write8(boss + 0xBu, 0x10u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			d0 = IN_PAGE(d0, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(boss + 0x35u, d0);
				*p_spawn_flag = d0;
				return;
			}
			d0 = IN_PAGE(d0, 0x23u);
			io_write8(boss + 0x35u, d0);
			*p_spawn_flag = d0;
			return;
		}
		a6 = data_057d6a_ADDRESS;
		io_write16(boss + 0x50u, data_057d6a[io_read8(boss + 0x20u) & 3u]);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
		io_write16(boss + 0xAEu, 0xFFF3u);
		count = 0x21u;
		r65 = 0x21u;
		spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &a6);
		boss_group_spawn_facing_right(boss, &d0, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &a6, &carry);
		io_write8(boss + 0x35u, 0x41u);
		*p_spawn_flag = d0;
		return;
	}
	t3 = *p_scroll_flags & 8u;
	*p_scroll_flags = t3;
	if (t3 != 0u)
	{
		io_write8(boss + 6u, 8u);
		io_write16(boss + 0x50u, 0x38u);
		d7 = (uint16_t)(0u - (d7 - 0x3Cu));
		io_write16(boss + 0x50u, io_read16(boss + 0x50u) + d7);
		io_write16(boss + 0xF0u, d7);
		io_write16(boss + 0x78u, 0x400u);
		io_write16(boss + 0xEEu, d6);
		d6 = (uint16_t)(d6 + 0x58u);
		io_write16(boss + 0x54u, d6);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		if ((unk_1060AD & 1u) != 0u)
		{
			io_write8(boss + 0x35u, 0x19u);
			io_write8(boss + 0x31u, 5u);
			io_write8(boss + 0x6Cu, 0u);
			stack_C = *p_scroll_flags;
			stack_8 = a1;
			stack = a2;
			set_object_scroll_base(boss, p_sprite_flags_out, &ignored_6, &ignored_7);
			r76 = *p_sprite_flags_out;
			source_data = stack_8;
			r50 = stack;
			*p_scroll_flags = stack_C & ~8u;
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			count = 0x153u;
			r65 = 0x153u;
			spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
			*p_spawn_flag = d0;
			boss_group_spawn_facing_right(boss, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) == 0u)
		{
			io_write8(boss + 0x6Cu, 0u);
			if (unk_1040F8 != 0u)
			{
				r79 = *p_scroll_flags;
				initialise_boss_attack_layer(boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
				*p_spawn_flag = spawn_flag;
				return;
			}
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			io_write16(boss + 0x50u, 0xB8u);
			io_write16(boss + 0x50u, io_read16(boss + 0x50u) + io_read16(boss + 0xF0u));
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
			*p_spawn_flag = spawn_flag;
			return;
		}
		if ((int8_t)unk_10611E >= 0)
		{
			io_write8(boss + 0x6Cu, 0u);
			io_write8(boss + 0x31u, 5u);
			io_write8(boss + 0x35u, 0xDu);
			set_object_default_direction(boss);
			*p_scroll_flags = *p_scroll_flags | 0x8000u;
			r79 = *p_scroll_flags;
			initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
			initialize_object_position(boss);
			sprite_index = 0x513Eu;
			boss_spawn_group_mirrored(boss, &sprite_index, p_count, p_sprite_flags_out, &ignored_5);
			d0 = 0x1120101u;
			r65 = 0x1120101u;
			boss_group_spawn_with_direction(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x50u, io_read16(boss + 0xE0u));
			*p_spawn_flag = d0;
			return;
		}
		io_write8(boss + 0x6Cu, 0u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x35u, 0x2Du);
		set_object_default_direction(boss);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		*p_scroll_flags = *p_scroll_flags & ~8u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, a1, &ignored, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		io_write16(boss + 0xB0u, 8u);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x54u, 0x38u);
		stack = r49;
		d0 = IN_PAGE(d0, io_read8(boss + 0x20u));
		d0 = LINKED(d0, d0 & 3u);
		d0 = LINKED(d0, (uint16_t)(d0 << 1));
		d0 = LINKED(d0, io_read16(stack + (uint16_t)d0));
		io_write16(boss + 0x50u, d0);
		*p_spawn_flag = d0;
		return;
	}
	if (unk_104300 == 3u)
	{
		io_write8(boss + 6u, 8u);
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		io_write8(boss + 0x35u, 0x19u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x6Cu, 0u);
		stack_C = *p_scroll_flags;
		stack_8 = a1;
		stack = a2;
		set_object_scroll_base(boss, p_sprite_flags_out, &ignored_6, &ignored_7);
		r76 = *p_sprite_flags_out;
		source_data = stack_8;
		r50 = stack;
		*p_scroll_flags = stack_C & ~8u;
		*p_scroll_flags = *p_scroll_flags | 0x8000u;
		r79 = *p_scroll_flags;
		initialise_boss_attack_layer(boss, source_data, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, &ignored_2);
		count = 0x153u;
		r65 = 0x153u;
		spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_flags_out, &d6, &ignored_2, &ignored_4, &ignored_8, &ignored_5);
		*p_spawn_flag = d0;
		boss_group_spawn_facing_right(boss, p_spawn_flag, p_sprite_flags, p_sprite_flags_out, &d6, p_velocity, &ignored_4, p_source_data, &ignored_5, &carry);
		return;
	}
	d6_2 = 0xE0u;
	io_write8(boss + 0x6Cu, 1u);
	io_write8(boss + 6u, 0x10u);
	if (unk_1060AD != 0u || unk_105852 == 0u)
	{
		d7 += 0x38u;
		spawn_flag = 0u;
		if ((unk_106009 & 1u) != 0u)
		{
			d7 = (uint16_t)(0u - (d7 - 0x138u));
			spawn_flag = (uint8_t)(spawn_flag + 1u);
		}
		d7 += 0x60u;
	}
	else
	{
		a6 = unk_105852;
		*p_source_data = data_04f8ee_ADDRESS;
		d7 = (uint16_t)((int8_t)TABLE8(data_04f8ee, (uint32_t)(int16_t)IN_PAGE(d7, io_read8(boss + 0x20u))) + mem_read16(a6 + 0x50u));
		t4 = mem_read16(a6 + 0x54u) + 0x20u;
		d6_2 = t4;
		if ((int16_t)t4 < 0 || d6_2 < 0x20u)
			d6_2 = 0xE0u;
	}
	io_write16(boss + 0x50u, d7);
	io_write16(boss + 0x54u, d6_2);
	io_write8(boss + 0x31u, 2u);
	io_write8(boss + 0x13u, 1u);
	io_write8(boss + 0x32u, 0x28u);
	io_write8(boss + 0x24u, 1u);
	io_write16(boss + 0xD6u, 0x78u);
	r79 = *p_scroll_flags;
	initialise_boss_attack_variant((uint8_t)spawn_flag, boss, a1, p_sprite_flags, p_sprite_flags_out, p_scroll_flags, p_velocity);
	if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
		{
			r79 = *p_scroll_flags;
			*p_spawn_flag = spawn_flag;
			return;
		}
		io_write8(boss + 0x13u, 0u);
		reset_boss_after_spawn(boss, &ignored_10, p_count, &ignored, p_sprite_flags_out, &ignored_2, &ignored_8, &ignored_5);
		compute_direction_table_values(boss, &ignored_10, &y_result);
		io_write16(boss + 0x50u, y_result);
		set_horse_walk_speed(boss);
		spawn_mounted_boss_group_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, p_velocity, p_source_data, &ignored_5);
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0xAEu, 0xFFDFu);
		io_write16(boss + 0xB0u, 8u);
		io_write8(boss + 0x35u, 0x18u);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		a1 = unk_10615C;
		io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 3) + mem_read16(a1 + 0x50u) - 0x20u);
		io_write16(boss + 0x54u, mem_read16(a1 + 0x54u) - 0x28u);
		io_write8(boss + 0xFAu, 2u);
		io_write8(boss + 0x31u, 5u);
		io_write8(boss + 0x35u, 0x54u);
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
		io_write8(boss + 0x12u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x9379u);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	if ((unk_106118 & 0x20u) == 0u)
	{
		r79 = *p_scroll_flags;
		*p_spawn_flag = spawn_flag;
		return;
	}
	if (unk_1040F8 == 0u)
	{
		a1 = SPRITE_RAM + 0x1C80u;
		count_3 = 3u;
		for (;;)
		{
			if (a1 == boss || io_read8(a1 + 2u) == 0u || io_read8(a1 + 0x31u) != 5u || io_read8(a1 + 0x35u) < 0x44u)
			{
				t5 = count_3 - 1u;
				count_3 = t5;
				a1 += 0x300u;
				if (t5 == 0xFFFFu)
					break;
				continue;
			}
			io_write8(boss + 0xFAu, 1u);
			io_write8(boss + 0x31u, 5u);
			if (io_read8(a1 + 0x35u) < 0x46u)
			{
				io_write8(boss + 0x35u, io_read8(a1 + 0x35u));
				io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x668u - unk_106032 + 0x1A0u);
				io_write16(boss + 0x54u, 0x58u);
				io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
				boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
				r79 = *p_scroll_flags;
				*p_spawn_flag = d0;
				return;
			}
			if (io_read8(a1 + 0x35u) >= 0x48u)
			{
				io_write16(boss + 0x50u, ((uint32_t)(int8_t)(io_read8(boss + 0x20u) - io_read8(a1 + 0x20u)) << 4) + io_read16(a1 + 0x50u));
				io_write16(boss + 0x54u, io_read16(a1 + 0x54u));
				a2 = io_read32(a1 + 0xDCu);
				io_write8(boss + 0xC2u, io_read16(boss + 0x50u) - mem_read16(a2 + 0xCu));
				io_write8(boss + 0xC3u, io_read16(boss + 0x54u) - mem_read16(a2 + 8u));
			}
			else
			{
				a2 = io_read32(a1 + 0xDCu);
				io_write16(boss + 0x54u, mem_read16(a2 + 8u) + 0x21u);
				io_write8(boss + 0xC3u, 0x21u);
				d1_2 = (uint16_t)(((io_read8(boss + 0x20u) & 3u) << 4) - 0x10u);
				io_write16(boss + 0x50u, mem_read16(a2 + 0xCu) + d1_2);
				io_write8(boss + 0xC2u, (uint8_t)d1_2);
			}
			io_write32(boss + 0xDCu, a2);
			io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
			io_write8(boss + 0x35u, 0x49u);
			boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
			r50 = a2;
			r79 = *p_scroll_flags;
			*p_spawn_flag = d0;
			return;
		}
		io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
		io_write16(boss + 0x54u, 0x58u);
		io_write8(boss + 0xFAu, 1u);
		boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
		r79 = *p_scroll_flags;
		*p_spawn_flag = d0;
		return;
	}
	io_write16(boss + 0x50u, ((io_read8(boss + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
	io_write16(boss + 0x54u, 0x58u);
	io_write8(boss + 0xFAu, 1u);
	boss_spawn_with_facing(boss, &d0, p_count, p_sprite_flags, p_sprite_flags_out, &ignored_3, p_velocity, &ignored_4, p_source_data, &ignored_5);
	r79 = *p_scroll_flags;
	*p_spawn_flag = d0;
}

/* Adds a signed velocity delta to the object's x-position at offset 0x50, choosing the table entry by
   the facing direction at offset 2. */
uint32_t apply_object_x_velocity(uint32_t delta, uint32_t object)
{
	if ((io_read8(object + 2u) & 0x10u) == 0u)
		return delta;
	if ((io_read8(object + 2u) & 0x20u) == 0u)
	{
		delta = (delta & ~0xFFFFu) | unk_104110;
		delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
		io_write16(object + 0x50u, io_read16(object + 0x50u) + delta);
		return delta;
	}
	delta = (delta & ~0xFFFFu) | unk_104114;
	delta = (delta & ~0xFFFFu) | (uint16_t)(0u - delta);
	io_write16(object + 0x50u, io_read16(object + 0x50u) + delta);
	return delta;
}

/* Adds a velocity delta to the object's y-position at offset 0x54, choosing the table entry by the
   facing direction at offset 2. */
uint32_t apply_object_y_velocity(uint32_t delta, uint32_t object)
{
	if ((io_read8(object + 2u) & 0x10u) == 0u)
		return delta;
	if ((io_read8(object + 2u) & 0x20u) != 0u)
	{
		delta = (delta & ~0xFFFFu) | unk_104116;
		io_write16(object + 0x54u, io_read16(object + 0x54u) + delta);
		return delta;
	}
	delta = (delta & ~0xFFFFu) | unk_104112;
	io_write16(object + 0x54u, io_read16(object + 0x54u) + delta);
	return delta;
}

/* Updates four horse rider boss sprite slots by calling the per-slot update routine for each one. */
void update_horse_rider_boss_slots(uint32_t *p_slot_count, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t slot_index = 0, sprite_slot = 0;

	sprite_slot = SPRITE_RAM + 0x1C80u;
	slot_index = 0u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x1F80u;
	slot_index = 1u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2280u;
	slot_index = 2u;
	update_horse_rider_slot(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
	sprite_slot = SPRITE_RAM + 0x2580u;
	slot_index = 3u;
	*p_slot_count = slot_index;
	update_horse_rider_slot(sprite_slot, p_slot_count, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_speed, p_object_slot);
}

/* Updates one horse rider boss sprite slot, either advancing an active rider or initialising a new one
   from the player record and spawning its boss group. */
void update_horse_rider_slot(uint32_t sprite_slot, uint32_t *p_slot_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t slot_index = *p_slot_index;
	uint32_t animation_flags = *p_animation_flags;
	uint32_t carry = 0;
	uint8_t d0 = 0;
	uint32_t a1 = 0, a2 = 0, action_table = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(sprite_slot + 3u) & 1u) == 0u)
	{
		if (io_read8(sprite_slot + 2u) != 0u)
		{
			horse_rider_update_dismount_timer(sprite_slot);
			*p_speed = apply_object_x_velocity(*p_speed, sprite_slot);
			*p_speed = apply_object_y_velocity(*p_speed, sprite_slot);
			slot_index = io_read8(sprite_slot + 0x31u);
			action_table = code_table_04ff40_ADDRESS;
			*p_slot_index = slot_index;
			*p_animation_flags = animation_flags;
			run_object_action_dispatch(action_table, p_slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, &ignored_3, p_speed, &sprite_slot, &ignored_4, p_object_slot, &ignored_5, &carry);
			return;
		}
		animation_flags = clear_object_word_fields(sprite_slot);
		if ((unk_104173 & shl32(1u, (int)(slot_index))) != 0u && unk_1061A2 == 0u)
		{
			io_write8(sprite_slot + 0xFFu, slot_index);
			a2 = data_04ff14[slot_index & 0x3FFFu];
			if (mem_read8(a2 + 0x10u) == 0u)
			{
				mem_write8(a2 + 0x10u, 0x81u);
				mem_write8(a2 + 0x14u, 4u);
			}
			unk_104173 &= ~shl32(1u, (int)(slot_index));
			a1 = player_records[slot_index & 0x3FFFu];
			a2 = mem_read32(a1);
			r50 = a2;
			a1 += 8u;
			d0 = mem_read8(a1);
			a1++;
			animation_flags = IN_PAGE(animation_flags, mem_read8(a1));
			io_write8(sprite_slot + 0x20u, d0);
			io_write8(sprite_slot + 0x2Du, animation_flags);
			animation_flags = IN_PAGE(animation_flags, unk_104300);
			animation_flags = (uint16_t)(int8_t)animation_flags;
			animation_flags = (uint16_t)(animation_flags << 1);
			animation_flags = TABLE16(area_words_06796e, (uint32_t)(int16_t)animation_flags);
			r79 = animation_flags;
			a1++;
			if ((int8_t)mem_read8(a2 + 0x10u) >= 0)
				mem_write8(a2 + 0x14u, 4u);
			io_write8(sprite_slot + 0x1Bu, mem_read8(a2 + 0x14u));
			io_write8(sprite_slot + 0x27u, mem_read8(a2 + 0x11u));
			io_write8(sprite_slot + 0x31u, 3u);
			initialise_boss_attack_layer(sprite_slot, a1, &ignored, p_animation_link, &animation_flags, &ignored_2);
			set_mount_vertical_speed(sprite_slot);
			boss_spawn_with_facing(sprite_slot, &slot_index, p_sprite_index, p_sprite_attributes, p_animation_link, &ignored_3, p_speed, &ignored_4, p_object_slot, &ignored_5);
			io_write8(sprite_slot + 6u, 0x20u);
			io_write16(sprite_slot + 0x22u, io_read16(sprite_slot + 0x22u) | 0x8100u);
			slot_index = set_object_vertical_state(slot_index, sprite_slot);
			horse_rider_reset_animations(sprite_slot);
		}
	}
	*p_slot_index = slot_index;
	*p_animation_flags = animation_flags;
}

/* Sets the object's vertical speed from a direction-indexed table and applies the mount's walk speed. */
void set_mount_vertical_speed(uint32_t object)
{
	uint32_t d6 = 0;

	d6 = mem_read16(data_05866c[unk_104300] + (uint16_t)((io_read8(object + 0x20u) & 3u) << 1));
	d6 = adjust_vertical_speed(d6);
	io_write16(object + 0x50u, d6);
	set_horse_walk_speed(object);
}

/* Dispatches the horse rider boss to the handler for its current state read from offset 0x35, or to a
   special handler when the alternate mode flag is set. */
void run_horse_rider_state_handler(uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_object, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state = *p_state;
	uint32_t object = *p_object;
	uint32_t carry = *p_carry;

	if (unk_10611E != 0u)
		boss_spawn_attack_group(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
	else
	{
		state = IN_PAGE(state, io_read8(object + 0x35u));
		state = LINKED(state, (uint16_t)(state << 2));
		switch ((uint16_t)state)
		{
		case 4:
			reset_horse_rider_speeds(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 8:
			dismount_horse_rider(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 12:
			boss_update_or_spawn_group(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 16:
			r65 = state;
			boss_entrance_sequence(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 20:
			r65 = state;
			boss_group_countdown(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		case 0:
			boss_entrance_screen_check(&state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, &object, p_source_data, p_object_slot, p_source_data_2, &carry);
			break;
		}
	}
	*p_state = state;
	*p_object = object;
	*p_carry = carry;
}

/* Clears the horse rider's motion fields at offsets 0x78 through 0x7F and continues with the next state
   handler. */
void reset_horse_rider_speeds(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	boss_spawn_group_and_update(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_source_data, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Counts down the dismount timer; when it reaches one the rider dismounts, resets animations, spawns the
   dismounted sprite groups, and advances to the next state. */
void dismount_horse_rider(uint32_t object, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_animation_link, uint32_t *p_animation_flags, uint32_t *p_carry_value, uint32_t *p_speed, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t state = *p_state;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		boss_spawn_wave_group(state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
		*p_state = d0;
		update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, &carry);
		*p_carry = carry;
		return;
	}
	horse_rider_reset_animations(object);
	state = (state & ~0xFFFFu) | 0x5B5Du;
	boss_spawn_group_mirrored(object, &state, p_sprite_index, p_animation_link, &ignored);
	state = (state & ~0xFFFFu) | 0x5C48u;
	if (unk_104300 == 6u)
		state = (state & ~0xFFFFu) | 0x7473u;
	boss_spawn_followup_mirrored(object, &state, p_sprite_index, p_sprite_attributes, p_animation_link, p_speed, &ignored_2, p_source_data_2);
	io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	boss_spawn_wave_group(state, *p_sprite_index, object, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_source_data, p_object_slot, p_source_data_2);
	*p_state = d0;
	update_object_screen_x_clamped(object, p_state, p_sprite_index, p_sprite_attributes, p_animation_link, p_animation_flags, p_carry_value, p_speed, p_object_slot, &carry);
	*p_carry = carry;
}

/* Updates the boss when its group is already active, otherwise spawns the boss group first and then
   updates it. */
void boss_update_or_spawn_group(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(boss + 0xAu) != 0u)
	{
		boss_spawn_wave_group(*p_screen_x, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	}
	else
		boss_spawn_group_and_update(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_camera_table, p_sprite_data, p_source_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's sprite groups with direction and mirror, sets the group timer, then updates the
   boss's screen position. */
void boss_spawn_group_and_update(uint32_t boss, uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(boss + 0x34u, 0x18u);
	count = 0x12C00CAu;
	r65 = 0x12C00CAu;
	spawn_boss_group_with_flip(boss, &count, &ignored, p_sprite_attributes, p_source_data);
	d0 = 0x1120101u;
	if (unk_104300 == 6u)
		d0 = 0x190018Fu;
	r65 = d0;
	boss_group_spawn_with_direction(boss, &d0, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, p_speed_offset, &ignored_2, &ignored_3, p_source_data, &carry);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	boss_spawn_wave_group(d0, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	*p_screen_x = d0;
	update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	*p_carry = carry;
}

/* Checks the boss group timer and sprite slots; when the group is ready, spawns the boss entrance, sets
   the camera, and updates the boss. */
void boss_entrance_sequence(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, register_address = 0, sprite_index = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if (io_read8(boss + 0x34u) != 0u)
	{
		t1 = io_read8(boss + 0x34u);
		io_write8(boss + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			update_boss_scroll_layer(p_screen_x, &sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
			boss_spawn_wave_group(*p_screen_x, sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			*p_sprite_flags = d1;
			update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
	}
	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	r65 = 3u;
	do
	{
		if (a1 != boss && io_read8(a1 + 2u) != 0u && io_read8(a1 + 0x31u) == 0u && (io_read8(a1 + 0x35u) < 4u || (io_read8(a1 + 0x35u) == 4u && io_read8(a1 + 0x34u) != 0u)))
		{
			update_boss_scroll_layer(&count, &sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
			boss_spawn_wave_group(count, sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
			*p_sprite_flags = d1;
			update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
			*p_boss = boss;
			*p_carry = carry;
			return;
		}
		t2 = count - 1u;
		count = t2;
		r65 = count;
		a1 += 0x300u;
	} while (t2 != 0xFFFFu);
	set_sprite_priority_flags(boss);
	sprite_index = 0x4B3Du;
	boss_spawn_group_mirrored(boss, &sprite_index, &sprite_flags, p_sprite_attributes, p_source_data);
	*p_screen_x = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(boss, p_screen_x, &ignored, p_tile_value, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored_2, p_source_data);
	register_address = unk_106118_ADDRESS;
	d1 = 0u;
	set_camera_axis_table((uint8_t)d1, register_address);
	if (unk_104300 == 6u)
	{
		register_address = unk_106119_ADDRESS;
		d1 = 1u;
		set_camera_axis_table((uint8_t)d1, register_address);
	}
	io_write8(boss + 0x34u, 0x30u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0xAEu, 0xFFDFu);
	io_write16(boss + 0xB0u, 0x18u);
	io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
	update_boss_scroll_layer(p_screen_x, &d1, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored_3, &ignored_4, p_source_data, &carry);
	boss_spawn_wave_group(*p_screen_x, d1, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
	*p_sprite_flags = d1;
	update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Decrements the boss group timer; while it is positive the boss is updated, and when it reaches one the
   boss group is re-initialised. */
void boss_group_countdown(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		update_boss_scroll_layer(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, &ignored, &ignored_2, p_source_data, &carry);
		boss_spawn_wave_group(*p_screen_x, *p_sprite_flags, boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_camera_table, p_sprite_data, p_source_data);
		update_object_screen_x_clamped(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, p_sprite_data, &carry);
	}
	else
	{
		io_write8(boss + 0x35u, 0u);
		boss_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, p_camera_table, p_sprite_data, p_source_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Checks the boss's screen boundary and a free sprite slot; when both pass, spawns the boss entrance
   group, sets the camera, and updates the boss. */
void boss_entrance_screen_check(uint32_t *p_screen_x, uint32_t *p_sprite_flags, uint32_t *p_tile_value, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_speed_offset, uint32_t *p_boss, uint32_t *p_camera_table, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_index = 0;

	*p_screen_y = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_speed_offset = (*p_speed_offset & ~0xFFFFu) | io_read16(boss + 0xAEu);
	check_screen_boundary(boss, p_tile_value, p_threshold, p_screen_y, p_speed_offset, &carry);
	r74 = *p_tile_value;
	io_write16(boss + 0x36u, (*p_tile_value & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_slot_free(boss, p_screen_x, &carry);
	if (carry == 0u)
	{
		sprite_index = 0x513Eu;
		boss_spawn_group_mirrored(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
		*p_screen_x = 0x1120101u;
		r65 = 0x1120101u;
		boss_group_spawn_with_direction(boss, p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_screen_y, &ignored, &ignored_2, &ignored_3, p_source_data, &carry);
		spawn_boss_projectile_type_a(boss, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, &ignored, p_source_data);
		io_write16(boss + 0xAEu, 0xFFDFu);
		io_write16(boss + 0xB0u, 0x18u);
		io_write8(boss + 0x2Cu, io_read8(boss + 0x2Du));
		unk_1040F8 = 0x40000u;
		boss_set_entry_window(p_screen_x, p_sprite_flags, p_tile_value, p_sprite_attributes, p_threshold, p_screen_y, p_speed_offset, &boss, p_camera_table, p_sprite_data, p_source_data, &carry);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Sets the boss's sprite window and animation step, runs its pre-entry update, then clamps its screen X. */
void boss_set_entry_window(uint32_t *p_scroll_x, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_boss, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write16(boss + 0x64u, 8u);
	io_write16(boss + 0x66u, 6u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0x2Cu);
	io_write16(boss + 0xE0u, io_read16(boss + 0x54u));
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	update_boss_scroll_layer(p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, &boss, &ignored, &ignored_2, p_source_data, &carry);
	boss_spawn_wave_group(*p_scroll_x, *p_screen_x, boss, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
	update_object_screen_x_clamped(boss, p_scroll_x, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, p_linked_object, &carry);
	*p_boss = boss;
	*p_carry = carry;
}

/* Scans sprite RAM slots from offset 0x1C80 for a free one matching the object, returning the slot count
   and a carry flag. */
void check_sprite_slot_free(uint32_t object, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	for (;;)
	{
		if (a1 != object && io_read8(object + 0x31u) == 0u)
		{
			carry = 0u;
			if (io_read8(object + 0x35u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				r65 = count;
				break;
			}
		}
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			r65 = count;
			break;
		}
	}
	*p_count = count;
	*p_carry = carry;
}

/* Updates the boss each frame, dispatching its state handler, then checks whether it has walked far
   enough off screen to trigger its exit sequence. */
void boss_update_state(uint32_t *p_sub_state, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_timer_value, uint32_t *p_boss, uint32_t *p_spawn_flags, uint32_t *p_linked_object, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (unk_10611E != 0u)
		boss_spawn_attack_group(p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, &boss, p_spawn_flags, p_linked_object, p_source_data, &carry);
	else
	{
		update_boss_scroll_layer(&ignored, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, &boss, &ignored_2, p_linked_object, p_source_data, &carry);
		boss_dispatch_state_handler(boss, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, &d7, p_linked_object, p_source_data);
		boss_spawn_wave_group(*p_sub_state, *p_screen_x, boss, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_spawn_flags, p_linked_object, p_source_data);
		update_object_screen_x_clamped(boss, p_sub_state, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, &d7, p_linked_object, &carry);
		carry = 0u;
		if ((int16_t)io_read16(boss + 0x50u) >= 0)
		{
			if ((io_read8(boss + 0x36u) & 0x20u) != 0u)
			{
				io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
				io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
				io_write16(boss + 0x78u, 0u);
				io_write8(boss + 0x31u, 3u);
				carry = 0u;
				io_write8(boss + 0x6Cu, 1u);
			}
			else
			{
				d7 = (d7 & ~0xFFFFu) | io_read16(boss + 0xF0u);
				d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 0xB8u);
				t1 = io_read16(boss + 0x50u);
				carry = (uint16_t)d7 < t1;
				if ((uint16_t)d7 <= t1)
				{
					io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xDFFFu);
					io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
					io_write16(boss + 0x78u, 0u);
					io_write8(boss + 0x31u, 3u);
					carry = 0u;
					io_write8(boss + 0x6Cu, 1u);
				}
			}
		}
	}
	*p_timer_value = d7;
	*p_boss = boss;
	*p_carry = carry;
}

/* Increments the boss's animation step, spawns its group with facing, runs the pre-entry update, and
   clears its facing and velocity when a flag is set. */
void boss_spawn_group_entry(uint32_t *p_spawn_flags, uint32_t *p_screen_x, uint32_t *p_sprite_data, uint32_t *p_speed_offset, uint32_t *p_new_screen_x, uint32_t *p_sprite_y_low, uint32_t *p_sprite_y_high, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t boss = *p_boss;
	uint32_t carry = *p_carry;

	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	io_write16(boss + 0xB0u, 8u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_sprite_y_low, p_sprite_y_high, p_source_data, p_object_slot, p_source_data_2);
	update_boss_scroll_layer(p_spawn_flags, p_screen_x, p_sprite_data, p_speed_offset, p_new_screen_x, p_sprite_y_low, p_sprite_y_high, &boss, p_source_data, p_object_slot, p_source_data_2, &carry);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
	{
		io_write8(boss + 0x13u, 0u);
		carry = 0u;
		io_write8(boss + 0x24u, 0u);
	}
	*p_boss = boss;
	*p_carry = carry;
}

/* Sets the boss's facing flags and spawns its group using spawn_boss_group_with_facing. */
void boss_spawn_with_facing(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	io_write16(boss + 0xAEu, 0xFFDFu);
	spawn_boss_group_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_d6, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Spawns the boss group by selecting the facing direction when the boss is not yet facing, or spawning
   with a fixed direction otherwise, then sets the object's animation and clears its state. */
void spawn_boss_group_with_facing(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_spawn_flags = 1u;
	r65 = 1u;
	spawn_boss_group_plain(boss, p_spawn_flags, &ignored, &ignored_2, p_sprite_attributes, p_d6, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	if (io_read8(boss + 0x2Cu) == 0u)
		select_boss_group_facing_direction(boss, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_d6, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
	else
	{
		*p_spawn_flags = 0x6E0000u;
		r65 = 0x6E0000u;
		boss_group_spawn_with_direction(boss, p_spawn_flags, p_sprite_index, p_count_3, p_sprite_attributes, p_d6, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &carry);
	}
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x15u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	io_write8(boss + 0x12u, 0u);
}

/* Selects the sprite flags and facing direction for the boss group spawn based on the boss state byte,
   then delegates to the appropriate spawn function. */
void select_boss_group_facing_direction(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;

	if (io_read8(boss + 0x20u) == 2u)
	{
		*p_sprite_flags = 0x890097u;
		r65 = 0x890097u;
		boss_group_spawn_with_direction(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2, &carry);
		return;
	}
	if (io_read8(boss + 0x20u) < 2u)
	{
		*p_sprite_flags = 3u;
		r65 = 3u;
		boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x97u;
	r65 = *p_sprite_flags;
	if (unk_104300 != 4u || io_read8(boss + 0xCDu) == 0u)
	{
		boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
		return;
	}
	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x6Cu;
	r65 = *p_sprite_flags;
	boss_group_spawn_facing_left(boss, p_sprite_flags, p_sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data, p_source_data_2);
}

/* Mounts the object onto a mount, sets its vertical speed, and flags the mount as active. */
void mount_object(uint16_t vertical_speed, uint32_t object, uint32_t mount_record)
{
	if ((io_read8(object + 0x23u) & 0x40u) == 0u)
		io_write8(object + 0x12u, 0u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + vertical_speed);
	io_write16(object + 0x56u, 0u);
	io_write8(object + 0x23u, io_read8(object + 0x23u) | 0x40u);
	io_write32(object + 0xDCu, mount_record);
	io_write8(object + 0x37u, io_read8(object + 0x37u) | 0x40u);
	skip_horse_rider_action();
}

/* When the boss is signalled to spawn, clears its combat state and spawns a boss group facing right,
   then adjusts scroll positions and clears velocities. */
void spawn_boss_group_on_signal(uint32_t boss, uint32_t *p_sprite_data, uint32_t *p_count_out, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sub_object, uint32_t *p_source_data_2)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t sub_object = *p_sub_object;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x31u) == 3u)
	{
		sprite_data = (sprite_data & ~0xFFFFu) | io_read16(boss + 0x22u);
		t1 = sprite_data & 0xCC76u;
		sprite_data = (sprite_data & ~0xFFFFu) | t1;
		r65 = sprite_data;
		if (t1 == 0u && io_read8(boss + 0x13u) == 0u && io_read8(boss + 0x2Eu) == 0u && (io_read8(boss + 0x22u) & 2u) == 0u)
		{
			carry = reset_object_combat_state(boss);
			io_write32(boss + 0xC4u, sub_object);
			io_write8(sub_object + 2u, io_read8(sub_object + 2u) & 0x7Fu);
			io_write8(sub_object + 0x82u, io_read8(sub_object + 0x82u) & 0x7Fu);
			io_write8(sub_object + 0x60u, io_read8(sub_object + 0x60u) & 0xEFu);
			io_write8(boss + 0x32u, 6u);
			count = 0x21u;
			r65 = 0x21u;
			spawn_boss_group_plain(boss, &count, p_count_out, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
			boss_group_spawn_facing_right(boss, &sprite_data, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, p_source_data, &sub_object, p_source_data_2, &carry);
			carry = advance_sprite_scroll(boss);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
			io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x14u);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xCu);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x9278u);
			io_write8(boss + 0x35u, 0x10u);
			clear_object_velocities(boss);
		}
	}
	*p_sprite_data = sprite_data;
	*p_sub_object = sub_object;
}

/* Checks whether the horse rider is close enough to a target ahead of it to mount it, setting the mount
   flags and storing the target when the gap is large enough. */
void horse_rider_approach_target(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	uint16_t d0 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((io_read8(horse_rider + 0x36u) & 0x10u) != 0u)
	{
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	if (io_read16(target + 0x78u) == 0u)
	{
		t1 = io_read16(horse_rider + 0x50u);
		t2 = io_read16(target + 0x50u);
		d0 = (uint16_t)(t2 - t1);
		r65 = d0;
		if (t1 <= t2 && d0 >= 0x2Au)
		{
			io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x40u);
			io_write8(horse_rider + 0xFEu, 1u);
			io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
			io_write16(horse_rider + 0x56u, 0u);
			io_write32(horse_rider + 0xDCu, target);
			io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
			io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x10u);
			io_write8(horse_rider + 6u, 0x20u);
			return;
		}
	}
	io_write8(target + 0x35u, io_read8(target + 0x35u) + 1u);
	horse_rider_mount(speed, horse_rider, target);
}

/* Dismounts the horse rider by adjusting its position and speed, setting its target, and changing its
   animation state flags. */
void horse_rider_dismount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 != 3u || (io_read8(horse_rider + 0x22u) & 0x40u) == 0u)
	{
		io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
		io_write16(horse_rider + 0x56u, 0u);
		io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) - 4u);
		io_write32(horse_rider + 0xDCu, target);
		io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x1840u);
		io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
		io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x20u);
	}
}

/* If the game state or the rider's flags block mounting, it falls back to a normal mount; otherwise it
   sets the rider's offset-6 timer to initiate the mount sequence. */
void horse_rider_check_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	if (unk_104300 == 5u || (io_read8(horse_rider + 0x22u) & 4u) == 0u || io_read8(horse_rider + 0x13u) == 0u || io_read16(target + 0x78u) == 0u)
	{
		speed = (uint16_t)((speed & ~0xFFu) | (r79 & 0xFFu));
		horse_rider_mount(speed, horse_rider, target);
		return;
	}
	io_write8(horse_rider + 6u, 0x40u);
}

/* Mounts the horse rider by adjusting its position and speed, setting its target, and changing its
   animation state flags. */
void horse_rider_mount(uint16_t speed, uint32_t horse_rider, uint32_t target)
{
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x1040u);
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
	io_write16(horse_rider + 0x56u, 0u);
	io_write32(horse_rider + 0xDCu, target);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0xCFu);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) | 0x10u);
	io_write8(horse_rider + 6u, 0x20u);
}

/* Handles the boss's riding state, checking for the dismount trigger or the facing direction, and
   updates the combat state or spawns the boss if dismounting. */
void boss_update_riding_state(uint32_t boss, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t source_data = *p_source_data_2;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (io_read8(boss + 0x31u) != 3u)
		return;
	if (unk_104300 == 3u)
	{
		if ((io_read8(boss + 0xEBu) & 0x40u) == 0u)
			return;
		io_write32(boss + 0xDCu, source_data);
		io_write8(source_data + 0x60u, 0u);
		io_write8(boss + 0x60u, 0u);
		io_write8(boss + 0x6Cu, 0u);
		io_write8(source_data + 0x42u, 1u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
		io_write8(boss + 0x35u, 0x36u);
		io_write8(boss + 0x31u, 5u);
		clear_object_velocities(boss);
		carry = reset_object_combat_state(boss);
		carry = advance_sprite_scroll(boss);
		*p_source_data_2 = a5;
		boss_spawn_with_facing(boss, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot);
		return;
	}
	*p_action_word = (*p_action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
	t1 = *p_action_word & 0x4C76u;
	*p_action_word = (*p_action_word & ~0xFFFFu) | t1;
	r65 = *p_action_word;
	if (t1 != 0u)
	{
		return;
	}
	*p_sprite_word = (*p_sprite_word & ~0xFFu) | io_read8(boss + 0x70u);
	*p_sprite_word = *p_sprite_word & ~0xF0u;
	if ((uint8_t)*p_sprite_word != 4u)
	{
		return;
	}
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
	io_write8(boss + 0x6Du, 1u);
	io_write32(boss + 0xDCu, source_data);
	io_write8(source_data + 0x60u, 0u);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	io_write8(source_data + 0x42u, 1u);
	*p_source_data_2 = source_data;
	boss_update_combat_state(boss, p_action_word, p_sprite_word, p_sprite_flags, p_sprite_attributes, p_source_data, p_source_data_2, p_object_slot);
}

/* Reads the boss's action word and either spawns its first group via
   select_sprite_index_and_spawn_boss_groups or resets its combat state and timer when not ready to
   spawn. */
void boss_update_combat_state(uint32_t boss, uint32_t *p_action_word, uint32_t *p_sprite_word, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t action_word = *p_action_word;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	action_word = (action_word & ~0xFFFFu) | io_read16(boss + 0x22u);
	action_word = action_word & ~0xEDFFu;
	if ((uint16_t)action_word == 0x200u)
		r65 = action_word;
	else if (io_read8(boss + 0x2Eu) != 0u)
		select_sprite_index_and_spawn_boss_groups(boss, &action_word, p_sprite_word, p_sprite_flags, p_count_3, &ignored, &ignored_2, p_source_data, p_source_data_2, p_object_slot, &carry);
	else
	{
		io_write8(boss + 0x6Du, 0u);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 0x31u, 5u);
		carry = reset_object_combat_state(boss);
		r65 = action_word;
	}
	*p_action_word = action_word;
}

/* Sets the horse rider's facing direction to left and flags it for a direction change. */
void horse_rider_face_left(uint32_t horse_rider)
{
	io_write16(horse_rider + 0x50u, io_read16(horse_rider + 0x50u) - 4u);
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) | 0x2000u);
}

/* Adds the horse rider's horizontal speed to its position, reading the speed from the object's own speed
   field. */
uint32_t horse_rider_adjust_speed(uint32_t speed, uint32_t horse_rider)
{
	speed = (speed & ~0xFFFFu) | io_read16(horse_rider + 0x76u);
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + speed);
	io_write16(horse_rider + 0x56u, 0u);
	return speed;
}

/* Counts down a dismount timer at offset 0x39 and resets the rider's animations when it reaches one, or
   resets animations when the dismount flag at offset 0x31 is active or the rider is facing away. */
void horse_rider_update_dismount_timer(uint32_t horse_rider)
{
	uint8_t t1 = 0;

	if (io_read8(horse_rider + 0x39u) != 0u)
	{
		t1 = io_read8(horse_rider + 0x39u);
		io_write8(horse_rider + 0x39u, t1 - 1u);
		if (t1 != 1u)
			return;
		horse_rider_reset_animations(horse_rider);
		return;
	}
	if (io_read8(horse_rider + 0x31u) == 4u)
		return;
	if ((io_read8(horse_rider + 3u) & 0x80u) != 0u)
	{
		horse_rider_reset_animations(horse_rider);
		return;
	}
}

/* Clears the horse rider's animation state flags across multiple animation slots and resets its facing
   direction. */
void horse_rider_reset_animations(uint32_t horse_rider)
{
	io_write8(horse_rider + 0x39u, 0u);
	io_write8(horse_rider + 3u, io_read8(horse_rider + 3u) & 0x7Fu);
	io_write8(horse_rider + 0x83u, io_read8(horse_rider + 0x83u) & 0x7Fu);
	io_write8(horse_rider + 0x103u, io_read8(horse_rider + 0x103u) & 0x7Fu);
	io_write8(horse_rider + 0x183u, io_read8(horse_rider + 0x183u) & 0x7Fu);
	io_write8(horse_rider + 0x203u, io_read8(horse_rider + 0x203u) & 0x7Fu);
	io_write8(horse_rider + 0x283u, io_read8(horse_rider + 0x283u) & 0x7Fu);
	if (io_read8(horse_rider + 0x6Cu) != 0u)
		io_write8(horse_rider + 0x60u, 0xC0u);
}

/* Checks whether the horse rider should spawn or dismount based on its state, then runs the resulting
   action through the state machine. */
void run_horse_rider_spawn_step(uint32_t sprite_flags, uint32_t object_slot, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	horse_rider_init_spawn_check(*p_horse_rider, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, &object_slot, p_state);
	run_horse_rider_action_step(object_slot, &sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, p_source_data_2, p_horse_rider, p_state);
}

/* Loads the horse rider's action byte from its state field and delegates to the common state machine
   runner to execute the step. */
void run_horse_rider_action_step(uint32_t object_slot, uint32_t *p_action_word, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_count, uint32_t *p_source_data_2, uint32_t *p_horse_rider, uint32_t *p_state)
{
	uint32_t carry = 0;
	uint32_t action_table = 0, ignored = 0, ignored_2 = 0;

	action_table = code_table_053e76_ADDRESS;
	*p_action_word = (*p_action_word & ~0xFFu) | io_read8(*p_horse_rider + 0x75u);
	run_object_action_dispatch(action_table, p_action_word, p_sprite_index, p_sprite_attributes, p_sprite_data, p_sprite_count, &ignored, p_source_data_2, p_horse_rider, &ignored_2, &object_slot, p_state, &carry);
}

/* Reads the horse rider's substate byte and dispatches to the matching sub-handler, passing through the
   sprite pointers and result flags. */
void dispatch_horse_rider_substate(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	substate_index = IN_PAGE(substate_index, io_read8(horse_rider + 0x75u));
	substate_index = LINKED(substate_index, substate_index & 0xFFu);
	substate_index = LINKED(substate_index, (uint16_t)(substate_index << 2));
	switch ((uint16_t)substate_index)
	{
	case 4:
		horse_rider_enter_next_state(substate_index, horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 0:
		clear_horse_rider_action_state();
		break;
	case 8:
		horse_rider_update_if_idle(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 12:
	case 16:
	case 40:
	case 44:
		horse_rider_face_and_spawn(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 20:
		boss_increment_wave_and_spawn(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 24:
		horse_rider_spawn_group(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 28:
		skip_horse_rider_substate();
		break;
	case 32:
		horse_rider_transition_check(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 36:
		horse_rider_mount_rider(horse_rider, &ignored, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored_2, p_active_flag, &ignored_3, p_source_data, p_source_data_2, &carry);
		break;
	case 48:
		reset_sprite_frame_timers(horse_rider);
		break;
	case 52:
		decrement_sprite_frame_timer(horse_rider);
		break;
	case 56:
		set_sprite_frame_timer_short(horse_rider);
		break;
	case 60:
		boss_group_spawn_next(horse_rider, p_sprite_index, p_sprite_attributes, p_sprite_data, p_active_flag, p_source_data, p_source_data_2);
		break;
	case 64:
		start_object_delay(horse_rider);
		break;
	case 68:
		tick_rider_timer_countdown(horse_rider);
		break;
	case 72:
		set_player_default_state();
		break;
	}
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Sets the active flag and calls the shared horse rider state update with the active flag set, entering
   the next substate. */
void horse_rider_enter_next_state(uint32_t substate_index, uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_active_flag = 1u;
	dispatch_horse_rider_action(horse_rider, &substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Clears the active flag and calls the shared horse rider state update with the active flag cleared,
   then passes the carry result back to the caller. */
void horse_rider_clear_active_flag(uint32_t horse_rider, uint32_t *p_substate_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sprite_count, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_result, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = *p_carry;

	*p_active_flag = 0u;
	dispatch_horse_rider_action(horse_rider, p_substate_index, p_sprite_index, p_sprite_attributes, p_sprite_data, &sprite_flags, p_sprite_count, p_active_flag, p_source_data, p_source_data_2, p_carry_result, &carry);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
	*p_carry = carry;
}

/* Dispatches the horse rider's current action by looking up a phase-specific jump table, then delegates
   to the matching spawn or attack handler. */
void dispatch_horse_rider_action(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry_flag, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;
	uint32_t jump_target = 0;

	carry = 0u;
	if (io_read8(horse_rider + 0x17u) != 0u)
		clear_horse_rider_action_state();
	else
	{
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) & 0xEFFFu);
		if ((io_read8(horse_rider + 0x23u) & 8u) != 0u)
			a1 = code_table_053f7a_ADDRESS;
		else if ((io_read8(horse_rider + 0x23u) & 0x10u) != 0u)
			a1 = code_table_053f9a_ADDRESS;
		else
			a1 = code_table_053f5a_ADDRESS;
		sprite_index = IN_PAGE(sprite_index, io_read8(horse_rider + 0xCCu));
		sprite_index = (sprite_index & ~0xFFu) | ((uint8_t)sprite_index >> 3);
		sprite_index = LINKED(sprite_index, sprite_index & 0x1Cu);
		jump_target = DATA32(a1 + (uint16_t)sprite_index);
		switch (jump_target)
		{
		case spawn_horse_rider_phase_ADDRESS:
			spawn_horse_rider_phase(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_facing_variant_ADDRESS:
			spawn_horse_rider_facing_variant(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_state_variant_ADDRESS:
			spawn_horse_rider_state_variant(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case spawn_horse_rider_set_ADDRESS:
			spawn_horse_rider_set(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_group_action_ADDRESS:
			horse_rider_group_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_sprite_action_ADDRESS:
			horse_rider_sprite_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_directional_action_ADDRESS:
			horse_rider_directional_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_ne_action_ADDRESS:
			horse_rider_ne_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_sw_action_ADDRESS:
			horse_rider_sw_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_md_action_ADDRESS:
			horse_rider_md_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_stand_phase_action_ADDRESS:
			horse_rider_stand_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_walk_phase_action_ADDRESS:
			horse_rider_walk_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_run_phase_action_ADDRESS:
			horse_rider_run_phase_action(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_54_ADDRESS:
			horse_rider_attack_54(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_58_ADDRESS:
			horse_rider_attack_58(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_a_ADDRESS:
			horse_rider_attack_variant_a(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_b_ADDRESS:
			horse_rider_attack_variant_b(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		case horse_rider_attack_variant_c_ADDRESS:
			horse_rider_attack_variant_c(horse_rider, &sprite_index, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, p_carry_flag, &carry);
			break;
		}
	}
	*p_sprite_index = sprite_index;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the sprite flags for a horse rider phase and delegates to horse_rider_phase_action to spawn the
   mounted rider. */
void spawn_horse_rider_phase(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x140Bu;
	screen_base = 0x660042u;
	r70 = 0x660042u;
	horse_rider_phase_action(screen_base, boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Reads the boss state and picks one of two horse rider facing variants before spawning through
   horse_rider_phase_action. */
void spawn_horse_rider_facing_variant(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x180Fu;
	screen_base = 0x76004Fu;
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_index & 1u) == 0u)
	{
		r70 = 0x76004Fu;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x1910u;
		screen_base = 0x7D007Au;
		r70 = 0x7D007Au;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Unused: Sets sprite flags and calls horse_rider_phase_action with a fixed spawn configuration. */
void unreached_053fe8(uint32_t sprite_flags, uint32_t sprite_index, uint32_t sprite_count, uint32_t object_slot, uint32_t boss, uint32_t spawn_offset)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	r70 = 0x6E0000u;
	horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, &ignored, &sprite_count, &ignored_2, &ignored_3, &object_slot, &ignored_4, &spawn_offset, &ignored_5, &carry);
}

/* Reads the boss state bit and selects one of two spawn configurations before calling
   horse_rider_phase_action. */
void spawn_horse_rider_state_variant(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x160Du;
	screen_base = 0x6E0000u;
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x22u);
	if ((sprite_index & 1u) == 0u)
	{
		r70 = 0x6E0000u;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x7170u;
		screen_base = 0x1850182u;
		r70 = 0x1850182u;
		horse_rider_phase_action(screen_base, boss, &sprite_flags, &sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_index = sprite_index;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets the sprite flags for a horse rider set and spawns it through horse_rider_phase_action. */
void spawn_horse_rider_set(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_spawn_offset, uint32_t *p_carry)
{
	uint32_t sprite_data = *p_sprite_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x150Cu;
	screen_base = 0x6A0047u;
	r70 = 0x6A0047u;
	horse_rider_phase_action(screen_base, boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &sprite_data, p_active_flag, p_object_slot, p_source_data, p_source_data_2, p_spawn_offset, &carry);
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags from the rider's facing and calls horse_rider_phase_action to spawn or update a
   mounted boss group. */
void horse_rider_group_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x170Eu;
	screen_base = 0x72004Cu;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0x72004Cu;
		horse_rider_phase_action(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x6D6Cu;
		screen_base = 0x1780175u;
		r70 = 0x1780175u;
		horse_rider_phase_action(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Checks the horse rider's facing flag, spawn flag, proximity threshold and row collisions, then either
   spawns and updates a boss group or falls through to spawn a mounted rider with a projectile. */
void horse_rider_phase_action(uint32_t screen_base, uint32_t horse_rider, uint32_t *p_spawn_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t spawn_index = *p_spawn_index;
	uint32_t sprite_data = *p_sprite_data;
	uint8_t facing_flag = (uint8_t)*p_facing_flag;
	uint32_t spawn_offset = *p_spawn_offset;
	uint32_t carry = *p_carry;
	uint32_t a5 = 0, d0 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if ((uint8_t)facing_flag != 0u)
	{
		stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
		horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
		d0 = stack;
		r65 = d0;
		boss_group_spawn_with_direction(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
		horse_rider_update(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &sprite_data, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
	}
	else if (io_read8(horse_rider + 0x2Eu) != 0u)
		select_sprite_index_and_spawn_boss_groups(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, &d7, p_object_slot, &a5, p_source_data_2, &carry);
	else
	{
		carry = check_object_below_threshold(horse_rider);
		if (carry)
		{
			stack = (screen_base & ~0xFFFFu) | (r70 & 0xFFFFu);
			horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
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
				horse_rider_load_sprites(horse_rider, &ignored_2, &sprite_data, &ignored_3, &ignored_4, p_source_data_2);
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
				horse_rider_spawn_mounted(horse_rider, p_sprite_flags, p_sprite_count, &sprite_data, p_source_data, &ignored);
				play_player_sounds_table(horse_rider);
				d0 = stack_C;
				io_write8(horse_rider + 0x75u, io_read8(horse_rider + 0x75u) + 1u);
				io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x200u);
				boss_spawn_followup_mirrored(horse_rider, &d0, p_sprite_flags, p_sprite_attributes, p_sprite_count, &d7, p_object_slot, &ignored);
				trigger_sprite_effect(horse_rider);
				a5 = stack_8;
				*p_source_data_2 = stack;
				spawn_boss_projectile_by_state(horse_rider, a5, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_source_data, p_source_data_2, &carry);
			}
		}
	}
	*p_spawn_index = d0;
	*p_sprite_data = (*p_sprite_data & 0xFFFF0000u) | (sprite_data & 0xFFFFu);
	*p_facing_flag = d7;
	*p_spawn_offset = a5;
	*p_carry = carry;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a mounted rider. */
void horse_rider_sprite_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4C43u;
	screen_base = 0x10A00FBu;
	r70 = 0x10A00FBu;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags based on the rider's facing direction and calls horse_rider_phase_action_b to spawn
   a mounted rider. */
void horse_rider_directional_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t d2 = 0, screen_base = 0;

	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x5047u;
	d2 = 0x11A0107u;
	sprite_attributes = (sprite_attributes & ~0xFFFFu) | io_read16(horse_rider + 0x22u);
	if ((sprite_attributes & 1u) == 0u)
	{
		r70 = 0x11A0007u | (d2 & 0xFF00u);
		horse_rider_phase_action_b(d2, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	else
	{
		sprite_flags = (sprite_flags & ~0xFFFFu) | 0x4239u;
		screen_base = 0xEC00ECu;
		r70 = 0xEC00ECu;
		horse_rider_phase_action_b(screen_base, horse_rider, &sprite_flags, &sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	}
	*p_sprite_flags = sprite_flags;
	*p_sprite_attributes = sprite_attributes;
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

/* Sets sprite flags and calls horse_rider_phase_action_b to load sprites for a northeast-facing mounted
   rider. */
void horse_rider_ne_action(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_sprite_data, uint32_t *p_source_data, uint32_t *p_facing_flag, uint32_t *p_object_slot, uint32_t *p_spawn_offset, uint32_t *p_source_data_2, uint32_t *p_source_data_3, uint32_t *p_carry)
{
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint32_t screen_base = 0;

	*p_sprite_flags = (*p_sprite_flags & ~0xFFFFu) | 0x4E45u;
	screen_base = 0x1120101u;
	r70 = 0x1120101u;
	horse_rider_phase_action_b(screen_base, horse_rider, p_sprite_flags, p_sprite_attributes, p_sprite_count, p_sprite_data, &source_data, p_facing_flag, p_object_slot, p_spawn_offset, p_source_data_2, p_source_data_3, &carry);
	*p_source_data = (*p_source_data & 0xFFFF0000u) | (source_data & 0xFFFFu);
	*p_carry = carry;
}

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

/* Spawns a boss group facing right, setting the sprite colour to the default palette before delegating. */
void boss_group_spawn_facing_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_sprite_index = 0u;
	r65 = 0u;
	r67 = 0xFFu;
	spawn_boss_group_continuation(boss, p_sprite_index, p_sprite_flags, p_count, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Spawns a boss group facing left, clearing the facing flag before delegating to the shared group
   continuation. */
void boss_group_spawn_facing_left(uint32_t boss, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result)
{
	uint32_t carry = 0;

	*p_sprite_flags = 0u;
	r67 = 0u;
	spawn_boss_group_continuation(boss, p_count_2, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
}

/* Spawns a boss group, swapping the sprite colour bytes when the boss is in a flipped state. */
void boss_group_spawn_with_direction(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_count_3_2, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_spawn_result, uint32_t *p_carry)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = *p_carry;
	uint32_t t1 = 0;

	*p_sprite_flags = 0u;
	r67 = 0u;
	if ((io_read8(boss + 0x27u) & 2u) == 0u)
		spawn_boss_group_continuation(boss, &sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
	else
	{
		t1 = (sprite_index & ~0xFF00u) | (r65 & 0xFF00u);
		sprite_index = (t1 << 16) | (t1 >> 16);
		r65 = sprite_index;
		spawn_boss_group_continuation(boss, &sprite_index, p_count, p_count_3, p_count_3_2, p_active_flag, p_object_slot, p_source_data_2, p_spawn_result, &carry);
	}
	*p_sprite_index = sprite_index;
	*p_carry = carry;
}

/* Spawns a second group of boss members, reading the object slot from the boss's stored data. */
void spawn_boss_group_continuation(uint32_t boss, uint32_t *p_count_2, uint32_t *p_count, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	r49 = boss + 0x17u;
	*p_source_data = boss + 0x62u;
	*p_object_slot = io_read32(boss + 0xA8u);
	*p_active_flag = 1u;
	spawn_group_members((uint8_t)*p_active_flag, boss, *p_source_data, p_count_2, p_count, p_sprite_attributes, p_count_3, p_object_slot, p_source_data_2, &carry);
	*p_carry = carry;
}

/* Spawns a group of enemies from a data table, copying their positions, sprite attributes and offsets
   into object slots. */
void spawn_group_members(uint8_t active_flag, uint32_t source_object, uint32_t output_register, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_carry)
{
	uint32_t count = *p_count;
	uint32_t sprite_attributes = *p_sprite_attributes;
	uint32_t count_3 = *p_count_3;
	uint32_t object_slot = *p_object_slot;
	uint32_t source_data = *p_source_data;
	uint32_t carry = *p_carry;
	uint8_t d1 = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, count_4 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	io_write16(output_register, (count & ~0xFF00u) | (r65 & 0xFF00u));
	io_write8(r49, r67);
	if ((int8_t)r67 < 0)
	{
		count_4 = 5u;
		a1 = source_object;
		do
		{
			carry = 0u;
			io_write8(a1 + 7u, 0u);
			t1 = count_4 - 1u;
			count_4 = t1;
			a1 += 0x80u;
		} while (t1 != 0xFFFFu);
		r49 = a1;
		r74 = count_4;
	}
	else
	{
		source_data = mem_read32(io_read32(source_object + 0x4Cu) + (int16_t)(((count & ~0xFF00u) | (r65 & 0xFF00u)) << 2));
		r84 = 0u;
		d2 = mem_read16(source_data);
		count_3 = d2;
		r70 = (uint8_t)(d2 + 1u);
		source_data += 2u;
		clear_object_flags_range(active_flag, source_object, object_slot);
		do
		{
			count_4 = object_slot - source_object;
			count_4 = 0x80u == 0u ? count_4 : count_4 / 0x80u;
			r74 = count_4;
			if (0x80u == 0u)
				halt_forever();
			count = (uint16_t)count_4;
			r65 = count;
			carry = count < 6u;
			if (count >= 6u)
				break;
			count_4 = (count_4 & ~0xFFu) | mem_read8(source_data);
			sprite_attributes = (sprite_attributes & ~0xFFu) | (uint8_t)count_4;
			count_4 = count_4 & ~0xF0u;
			io_write8(object_slot, count_4);
			count_4 = (count_4 & ~0xFFu) | (uint8_t)sprite_attributes;
			count_4 = count_4 & ~0xCFu;
			io_write8(object_slot + 0xEu, count_4);
			count_4 = (count_4 & ~0xFFFFu) | count;
			source_data++;
			if ((sprite_attributes & 0x80u) != 0u)
			{
				count_4 = (count_4 & ~0xFFu) | (uint8_t)(0u - count_4);
				d1 = 1u;
				r67 = 1u;
				a1 = source_object;
				r49 = a1;
				t2 = count - 1u;
				count = (count & ~0xFFu) | t2;
				if ((int8_t)t2 >= 0)
				{
					do
					{
						io_write8(a1 + 7u, d1);
						a1 += 0x80u;
						r49 = a1;
						t3 = count - 1u;
						count = t3;
					} while (t3 != 0xFFFFu);
				}
			}
			else
				count_4 = 0u;
			if ((uint8_t)active_flag != 0u)
				io_write8(object_slot + 7u, count_4);
			io_write8(object_slot + 0x1Au, 0u);
			set_sprite_attributes(source_object, object_slot, &count_4, &sprite_attributes, &source_data);
			io_write8(object_slot + 0x74u, active_flag);
			source_data = read_sprite_offsets(source_object, object_slot, source_data);
			io_write16(object_slot + 0x14u, io_read16(source_object + 0x14u));
			io_write16(object_slot + 0x10u, io_read16(source_object + 0x10u));
			io_write8(object_slot + 2u, io_read8(object_slot + 2u) | 0x81u);
			carry = 0u;
			io_write8(object_slot + 3u, io_read8(source_object + 3u));
			t4 = count_3 - 1u;
			count_3 = t4;
			object_slot += 0x80u;
		} while (t4 != 0xFFFFu);
		r70 = (r70 & ~0xFF00u) | (d2 & 0xFF00u);
		r82 = count_3;
	}
	*p_count = count;
	*p_count_2 = count_4;
	*p_sprite_attributes = sprite_attributes;
	*p_count_3 = count_3;
	*p_object_slot = object_slot;
	*p_source_data = source_data;
	*p_carry = carry;
}

/* Clears a byte at offset 7 of each object in a range from the first object to the end, stopping if
   there are too many. */
void clear_object_flags_range(uint8_t count, uint32_t first_object, uint32_t end_object)
{
	uint32_t a1 = 0, count_2 = 0;
	uint16_t t1 = 0;

	if ((uint8_t)count == 0u)
		return;
	count_2 = end_object - first_object;
	count_2 = 0x80u == 0u ? count_2 : count_2 / 0x80u;
	if (0x80u == 0u)
		halt_forever();
	count_2 &= 0xFFu;
	if (count_2 >= 6u)
		return;
	a1 = first_object;
	do
	{
		io_write8(a1 + 7u, 0u);
		a1 += 0x80u;
		r49 = a1;
		t1 = count_2 - 1u;
		count_2 = t1;
	} while (t1 != 0xFFFFu);
}

/* Reads signed sprite X and Y offsets from the source data, applying direction flip, or sets a special
   offset when the object's flag at 0x74 is active. */
uint32_t read_sprite_offsets(uint32_t object, uint32_t sprite_data, uint32_t source)
{
	uint16_t d0 = 0;

	if (io_read8(sprite_data + 0x74u) != 0u)
	{
		d0 = (uint16_t)(io_read16(object + 0x62u) - 0xB0u);
		if (d0 < 3u)
		{
			source += 2u;
			r65 = d0;
			return source;
		}
	}
	d0 = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(sprite_data + 0x58u, d0);
	d0 = (uint16_t)(int8_t)mem_read8(source);
	source++;
	if ((io_read8(object + 0xBu) & 0x20u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(sprite_data + 0x5Au, d0);
	r65 = d0;
	return source;
}

/* Reads sprite attributes from the source data, writing the tile number, priority, colour and rotation
   flags into the sprite data structure. */
void set_sprite_attributes(uint32_t object, uint32_t sprite_data, uint32_t *p_colour, uint32_t *p_flags, uint32_t *p_source)
{
	uint32_t flags = *p_flags;
	uint32_t source = *p_source;
	uint8_t d0 = 0, d3 = 0;
	uint16_t colour = 0;

	d3 = mem_read8(source);
	d0 = (uint8_t)d3;
	d3 &= 0x1Fu;
	source++;
	if ((flags & 0x40u) != 0u)
		d3 += io_read8(object + 0x20u);
	d0 = (d0 >> 5) & 3u;
	io_write8(sprite_data + 0x72u, d0);
	if (d0 == 0u)
		d0 = io_read8(object + 0x38u);
	io_write8(sprite_data + 0x19u, d3 | ((uint32_t)d0 << 5));
	colour = mem_read16(source);
	flags = (flags & ~0xFFFFu) | colour;
	colour &= 0x3FFFu;
	io_write16(sprite_data + 4u, colour);
	flags = flags << 2;
	flags = (flags << 16) | (flags >> 16);
	r76 = flags;
	flags = flags & ~0xFCu;
	io_write8(sprite_data + 0x18u, flags);
	r74 = colour;
	r76 = (r76 & ~0xFFu) | (flags & 0xFFu);
	source += 2u;
	*p_colour = (*p_colour & 0xFFFF0000u) | colour;
	*p_flags = flags;
	*p_source = source;
}

/* Updates the object's animation frame from the pattern data, cycling through frames with a countdown
   when the low nibble reaches eight. */
void update_sprite_animation(uint32_t object)
{
	uint8_t d0 = 0, d1 = 0;
	uint8_t t1 = 0;

	d0 = mem_read8(io_read32(object + 0x28u));
	d1 = d0 & 0xFu;
	if (d1 != 8u)
	{
		io_write8(object + 0xFBu, 0u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	if (io_read8(object + 0xFBu) == 0u)
	{
		io_write8(object + 0xFBu, 4u);
		d0 = (d0 & ~0xFu) | io_read8(object + 0x70u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	t1 = io_read8(object + 0xFBu);
	io_write8(object + 0xFBu, t1 - 1u);
	if (t1 != 1u)
	{
		d0 = (d0 & ~0xFu) | io_read8(object + 0x70u);
		d1 = mem_read8(io_read32(object + 0xA0u));
		io_write8(object + 0x70u, d0);
		d1 = (d1 ^ d0) & d0;
		io_write8(object + 0x71u, d1);
		r67 = d1;
		return;
	}
	d0 = (d0 & ~0xFu) | d1;
	io_write8(object + 0xFBu, 0u);
	d1 = mem_read8(io_read32(object + 0xA0u));
	io_write8(object + 0x70u, d0);
	d1 = (d1 ^ d0) & d0;
	io_write8(object + 0x71u, d1);
	r67 = d1;
}

/* Resets the boss's scroll state and action counter when the spawn flag is clear, then spawns a group of
   riders or guards. */
void boss_reset_and_spawn_group(uint32_t boss, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint32_t saved_r74 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	saved_r74 = r74;
	t1 = io_read8(boss + 0x31u);
	carry = t1 < 4u;
	if (t1 != 4u)
	{
		scroll_flags = (scroll_flags & ~0xFFFFu) | io_read16(boss + 0x22u);
		t2 = scroll_flags & 0xCC72u;
		carry = 0u;
		scroll_flags = (scroll_flags & ~0xFFFFu) | t2;
		r65 = scroll_flags;
		if (t2 == 0u)
		{
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x400u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x185u);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0x7Eu, 0xFF80u);
			io_write8(boss + 0x35u, 2u);
			boss_group_spawner(boss, &scroll_flags, p_action_flags, &ignored, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, &carry);
			carry = 0u;
			if (io_read8(boss + 0x13u) == 0u)
			{
				carry = 0u;
				io_write8(boss + 0x32u, 0u);
			}
		}
	}
	r74 = saved_r74;
	*p_scroll_flags = scroll_flags;
	*p_carry = carry;
}

/* Resets an object's combat state by clearing its position, velocity and animation fields, resetting the
   scroll, and clearing combat flags, unless the object is already in state 4. */
void reset_object_combat(uint32_t object)
{
	uint32_t carry = 0;

	if (io_read8(object + 0x31u) == 4u)
		return;
	io_write8(object + 0x13u, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) | 0x8000u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0x9278u);
	io_write8(object + 0x35u, 0xDu);
	io_write16(object + 0x32u, 4u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	carry = reset_object_combat_state(object);
	carry = advance_sprite_scroll(object);
	if (io_read8(object + 0x17u) != 0xFFu)
		io_write8(object + 0x17u, 0u);
	if (io_read8(object + 0xAu) != 0xFFu)
		io_write8(object + 0xAu, 0u);
}

/* Initializes the first boss's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void boss_init_stage_one(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB23Du);
	sprite_index = 1u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	count = 0x22u;
	r65 = 0x22u;
	*p_animation_link = 6u;
	r67 = 6u;
	spawn_boss_group(boss, &count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_object_slot, &carry);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x10u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	io_write16(boss + 0xAEu, 0xFFDFu);
	carry = reset_object_combat_state(boss);
}

/* Initializes the second boss stage if the boss's state flag is not already set. */
void boss_try_init_stage_two(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count_3, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(boss + 0x23u) & 0x20u) == 0u)
		boss_init_stage_two(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_count_3, p_source_data, p_source_data_2, p_carry_data, &carry);
	*p_carry = carry;
}

/* Initializes the second boss's state, spawns its first and second groups of members facing right, and
   resets its combat state. */
void boss_init_stage_two(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, sprite_index = 0;

	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0xC2u, 0u);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x20u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xA23Du);
	sprite_index = 0x1Du;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	count = 0x3Bu;
	r65 = 0x3Bu;
	*p_animation_link = 8u;
	r67 = 8u;
	spawn_boss_group(boss, &count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0x15u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	carry = reset_object_combat_state(boss);
	*p_carry = carry;
}

/* Reads the object's position and offset fields, then updates a batch of projectile positions relative
   to the object and writes back the final coordinates. */
void update_projectile_batch_from_object(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint16_t d4 = 0, d5 = 0;
	uint32_t d6 = 0, d7 = 0;

	d4 = io_read16(object + 0xB8u);
	d5 = io_read16(object + 0xBCu);
	d6 = (uint16_t)(d4 + io_read16(object + 0x68u));
	d7 = (uint16_t)(d5 + io_read16(object + 0x6Au));
	io_write16(object + 0x3Cu, d6);
	io_write16(object + 0x3Eu, d7);
	*p_projectile_count = io_read8(object + 0x21u);
	r76 = d4;
	r79 = d5;
	r82 = d6;
	update_projectile_positions((uint16_t)*p_projectile_count, d4, d5, object, &d6, &d7);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | d5;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

/* Reads the object's position at offset 0x50, forces the projectile count to one, and updates a single
   projectile's position relative to the object. */
void update_single_projectile_position(uint32_t object, uint32_t *p_projectile_count, uint32_t *p_base_y, uint32_t *p_base_x, uint32_t *p_final_y)
{
	uint32_t base_x = *p_base_x;
	uint32_t final_y = *p_final_y;
	uint16_t base_x_2 = 0, d5 = 0;

	r76 = io_read16(object + 0x50u);
	d5 = io_read16(object + 0x54u);
	r79 = d5;
	*p_projectile_count = 1u;
	base_x_2 = (uint16_t)r76;
	d5 = (uint16_t)((d5 & ~0xFFu) | (r79 & 0xFFu));
	update_projectile_positions((uint16_t)*p_projectile_count, base_x_2, d5, object, &base_x, &final_y);
	*p_base_y = (*p_base_y & 0xFFFF0000u) | d5;
	*p_base_x = (*p_base_x & 0xFFFF0000u) | (base_x & 0xFFFFu);
	*p_final_y = (*p_final_y & 0xFFFF0000u) | (final_y & 0xFFFFu);
}

/* Moves a batch of projectile objects by adding offsets to their positions, manages their visibility
   flags, or clears them when inactive. */
void update_projectile_positions(uint16_t count, uint16_t base_x, uint16_t base_y, uint32_t object, uint32_t *p_final_x, uint32_t *p_final_y)
{
	uint16_t final_x = (uint16_t)*p_final_x;
	uint16_t final_y = (uint16_t)*p_final_y;
	uint8_t d1 = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = object;
	count--;
	if (io_read8(object + 2u) != 0u)
	{
		do
		{
			final_x = (uint16_t)(base_x + io_read16(a4 + 0x58u));
			io_write16(a4 + 0xCu, final_x);
			final_y = (uint16_t)(base_y + io_read16(a4 + 0x5Au));
			io_write16(a4 + 8u, final_y);
			io_write8(a4, io_read8(a4) & 0x7Fu);
			if ((io_read8(a4 + 2u) & 0x80u) != 0u)
			{
				if ((io_read8(a4 + 3u) & 0x80u) == 0u)
					io_write8(a4, io_read8(a4) | 0x80u);
				else
				{
					d1 = (uint8_t)unk_104176 & 7u;
					r67 = d1;
					if (d1 < 6u)
						io_write8(a4, io_read8(a4) | 0x80u);
				}
			}
			a4 += 0x80u;
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
		r52 = a4;
		r65 = count;
		r82 = final_x;
	}
	else
	{
		do
		{
			io_write16(a4 + 2u, 0u);
			io_write16(a4 + 0x60u, 0u);
			io_write16(a4, 0u);
			io_write8(a4 + 7u, 0u);
			io_write8(a4 + 6u, 0u);
			a4 += 0x80u;
			t2 = count - 1u;
			count = t2;
		} while (t2 != 0xFFFFu);
		r52 = a4;
		r65 = count;
	}
	*p_final_x = (*p_final_x & 0xFFFF0000u) | final_x;
	*p_final_y = (*p_final_y & 0xFFFF0000u) | final_y;
}

/* Reads the boss's sub-state byte and dispatches to the matching state handler, from clearing fields to
   spawning groups, firing, or updating timers. */
void boss_dispatch_state_handler(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	*p_sub_state = io_read8(boss + 0x35u);
	*p_sub_state = (uint16_t)(*p_sub_state << 2);
	switch (*p_sub_state)
	{
	case 4:
		boss_countdown_spawn_group(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 0:
		clear_object_fields();
		return;
	case 8:
		boss_update_scroll_and_act(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 96:
		advance_horse_rider_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 12:
		boss_spawn_on_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 16:
		boss_step_countdown(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 20:
		boss_update_scroll_phases(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 24:
		*p_tile_data = apply_object_velocity(*p_tile_data, boss);
		return;
	case 28:
		boss_scroll_timer_update(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 32:
	case 68:
		horse_rider_countdown_check(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 36:
		step_horse_rider_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 40:
		boss_update_vertical_movement(boss, p_scroll_speed, p_tile_data);
		return;
	case 44:
		boss_fire_attack(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 48:
		boss_group_movement_step(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 52:
		boss_group_spawn_on_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 56:
		boss_tick_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 60:
		boss_countdown_or_move(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 64:
		boss_group_spawn_on_byte_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 72:
		boss_update_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 76:
	case 80:
	case 84:
		noop_placeholder();
		return;
	case 88:
		boss_run_group_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 92:
		boss_clear_flag_spawn_group(boss, p_sub_state, p_scroll_speed, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 100:
		boss_spawn_group_and_face_right(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 104:
		boss_scroll_spawn_reset(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 108:
		boss_spawn_group_and_scroll(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 112:
		boss_enter_from_left(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 116:
		boss_enter_right_check(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 120:
		boss_spawn_group_on_ready(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 124:
		horse_rider_check_spawn_flags(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 128:
		boss_group_start_walk(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 132:
		boss_horse_rider_step(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	case 136:
		step_boss_group_action_timer(boss, p_sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	}
}

/* Decrements the boss's countdown and spawns a group with sound when it reaches one, or performs an
   alternate action depending on the boss's flag bits. */
void boss_countdown_spawn_group(uint32_t boss, uint32_t *p_sub_state, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t sub_state = *p_sub_state;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x70u);
	sub_state = sub_state & ~0xF0u;
	if ((io_read8(boss + 0x36u) & 2u) == 0u || (uint8_t)sub_state != 4u)
	{
		if ((io_read8(boss + 0x36u) & 4u) == 0u || (uint8_t)sub_state != 8u)
		{
			t1 = io_read8(boss + 0x34u);
			io_write8(boss + 0x34u, t1 - 1u);
			if (t1 != 1u)
				clear_object_fields();
			else
				boss_spawn_group_with_sound(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		}
		else
		{
			sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x34u);
			stack = sub_state;
			boss_spawn_riders_if_ready(boss, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
			sub_state = stack;
			io_write8(boss + 0x34u, sub_state);
			boss_stage_enter_left(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		}
	}
	else
	{
		sub_state = (sub_state & ~0xFFu) | io_read8(boss + 0x34u);
		stack = sub_state;
		boss_spawn_riders_if_ready(boss, &ignored, p_scroll_speed, p_tile_data, p_sprite_flags, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
		sub_state = stack;
		io_write8(boss + 0x34u, sub_state);
		boss_group_spawn_and_reset(boss, &sub_state, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
	}
	*p_sub_state = sub_state;
}

/* Plays a sound command, resets the boss's scroll and throw state, then spawns a group of riders or
   guards. */
void boss_spawn_group_with_sound(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry_data, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t sound_byte = 0;

	sound_byte = 0x1Cu;
	*p_carry_data = queue_or_play_sound(sound_byte, *p_carry_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDE7Fu);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0xEFFFu);
	io_write8(boss + 0x35u, 2u);
	io_write16(boss + 0x7Cu, 0x600u);
	if ((unk_106118 & 8u) != 0u && io_read32(boss + 0x54u) >= 0xC90000u)
		io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
	boss_group_spawner(boss, p_action_flags, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_source_data, p_source_data_2, p_carry_data, &carry);
	*p_carry = carry;
}

/* Spawns the boss's group of riders or guards, choosing the group type and facing direction from the
   boss's state, then fires a projectile and advances the scroll. */
void boss_group_spawner(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_count, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d1_2 = 0, d2 = 0;
	uint32_t count = 0, d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	if ((io_read8(boss + 0x23u) & 8u) != 0u)
	{
		count = 0x12E00CCu;
		r65 = 0x12E00CCu;
		spawn_boss_group_with_special_flip(boss, &count, &ignored_5, p_sprite_attributes, p_active_flag, p_source_data_2);
		d0 = data_055b8c[io_read8(boss + 0x25u)];
		r65 = d0;
		boss_group_spawn_with_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
	}
	else
	{
		d0 = 0x14u;
		r65 = 0x14u;
		if (io_read8(boss + 0x25u) == 0u)
		{
			d0 = 0x46u;
			r65 = 0x46u;
		}
		io_write16(boss + 0x64u, 6u);
		io_write16(boss + 0x66u, 0x15u);
		io_write16(boss + 0x68u, 0u);
		io_write16(boss + 0x6Au, 0u);
		if (io_read8(boss + 0x2Eu) == 0u)
		{
			d2 = (uint16_t)((uint32_t)io_read8(boss + 0x25u) << 2);
			r70 = d2;
			if (io_read8(boss + 0x2Cu) == 0u)
			{
				if ((io_read8(boss + 0x22u) & 0x10u) != 0u)
				{
					d0 = 0x14u;
					r65 = 0x14u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else if ((uint8_t)d2 == 8u || (uint8_t)d2 == 0x18u)
				{
					spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					select_boss_group_facing_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
					io_write8(boss + 0x75u, 0u);
				}
				else
				{
					io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x1000u);
					d1 = 0x11u;
					if ((io_read8(boss + 0x27u) & 2u) != 0u)
						d1 = (uint8_t)(d1 + 9u);
					stack = d1;
					d0 = 0x14u;
					r65 = d0;
					spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
					d1 = stack;
					d0 = (d0 & ~0xFFFFu) | d1;
					boss_spawn_followup_group(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
					if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
						io_write8(boss + 0x75u, 2u);
				}
			}
			else if ((io_read8(boss + 0x22u) & 2u) != 0u)
			{
				if (io_read8(boss + 0xCCu) != 0u)
				{
					d0 = 0x14u;
					r65 = 0x14u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
				else
				{
					d0 = 0x46u;
					r65 = 0x46u;
					spawn_boss_group_plain(boss, &d0, &d1, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
					spawn_boss_group_with_position(boss, &d0, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2);
				}
			}
			else
			{
				d1_2 = (uint16_t)TABLE32(animation_pairs_055b30, d2);
				stack = d1_2;
				spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)stack;
				r65 = d0;
				boss_group_spawn_with_direction(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
				if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
					io_write8(boss + 0x75u, 2u);
			}
		}
		else
		{
			d1 = 0x2Eu;
			stack = d1;
			d0 = 0x14u;
			r65 = d0;
			spawn_boss_group_plain(boss, &d0, &ignored_5, &ignored, p_sprite_attributes, p_active_flag, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
			d1 = stack;
			d0 = (d0 & ~0xFFFFu) | d1;
			boss_spawn_followup_group(boss, &d0, &d1, p_sprite_index, p_sprite_attributes, p_active_flag, p_count, p_object_slot, p_source_data, p_source_data_2, &carry);
			if (io_read8(boss + 0x2Eu) == 0u && io_read8(boss + 0xCDu) == 0u)
				io_write8(boss + 0x75u, 2u);
		}
		boss_fire_projectile(boss, p_sprite_index, p_sprite_attributes, p_count, p_source_data_2);
		carry = advance_sprite_scroll(boss);
		clear_object_fields();
	}
	*p_action_flags = d0;
	*p_sprite_flags = d1;
	*p_carry = carry;
}

/* Clears several fields of an object to zero, resetting its state and position values. */
void clear_object_fields(void)
{
}

/* Advances the boss's scroll timer and when it goes negative decrements its counter, then charges,
   checks the background tile, or finds a target and reinitialises stage one. */
void boss_update_scroll_and_act(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	*p_scroll_speed = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + *p_scroll_speed;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		if (io_read8(boss + 0x32u) != 0u)
		{
			t2 = io_read8(boss + 0x32u);
			io_write8(boss + 0x32u, t2 - 1u);
			if (t2 == 1u)
				io_write8(boss + 0x24u, 0u);
		}
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		else if (unk_104300 != 3u)
			boss_check_background_tile(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
		else
		{
			find_closest_sprite_for_target(boss, p_sprite_flags, p_tile_position, &ignored, p_source_data, p_sound_data, &carry);
			if (carry)
			{
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_tile_position & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x16u);
				set_object_hitbox_state(boss);
				io_write8(boss + 3u, io_read8(boss + 3u) & 0xCFu);
				io_write8(boss + 3u, io_read8(boss + 3u) | 0x10u);
				boss_init_stage_one(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
			}
		}
	}
}

/* Draws the background scroll layer and, when the tile fetch carries, initialises the boss's stage-one
   state. */
void boss_check_background_tile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	draw_background_scroll_layer(boss, p_tile_index, p_sprite_flags, p_scroll_offset, &ignored, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 3u);
		set_object_hitbox_state(boss);
		boss_init_stage_one(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, p_tile_data_table, p_tile_pattern_table, p_result_carry);
	}
}

/* Sets the object's hitbox or state byte to 192 if its counter is zero, and always sets a flag byte at
   offset 0x6C to 1. */
void set_object_hitbox_state(uint32_t object)
{
	if (io_read8(object + 0x39u) == 0u)
		io_write8(object + 0x60u, 0xC0u);
	io_write8(object + 0x6Cu, 1u);
}

/* Adds the stored scroll speed to the horse rider's timer and, when it goes negative, clamps it and
   triggers a charge or fire if the rider's state allows it. */
void advance_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_data, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint16_t t1 = 0;

	*p_timer = io_read16(horse_rider + 0x7Eu);
	t1 = io_read16(horse_rider + 0x7Cu) + *p_timer;
	io_write16(horse_rider + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(horse_rider);
		if ((io_read8(horse_rider + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(horse_rider, p_timer, p_sprite_flags, p_sprite_index, p_sprite_data, p_sound_number, p_source_data, p_sound_data);
	}
}

/* Clears the horse rider's velocity, fires a projectile or plays a sound depending on the sprite state,
   then spawns a facing-right group or sets the rider's state. */
void horse_rider_charge_or_fire(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sound_number = *p_sound_number;
	uint32_t sound_data = *p_sound_data;
	uint32_t ignored = 0;

	io_write16(horse_rider + 0x7Au, 0u);
	io_write16(horse_rider + 0x78u, 0u);
	io_write16(horse_rider + 0x7Eu, 0u);
	io_write16(horse_rider + 0x7Cu, 0u);
	io_write16(horse_rider + 0xD4u, 0u);
	io_write8(horse_rider + 0xE5u, 0u);
	sprite_index = (sprite_index & ~0xFFFFu) | io_read16(horse_rider + 0x36u);
	sprite_index = sprite_index & ~0xFFF8u;
	if ((uint16_t)sprite_index != 4u)
	{
		sound_number = (sound_number & ~0xFFFFu) | 0x10u;
		sound_data = queue_or_play_sound((uint8_t)sound_number, sound_data);
	}
	else
	{
		sprite_index = (sprite_index & ~0xFFFFu) | 0x5Bu;
		*p_y_position &= ~0xFFFFu;
		r65 = sprite_index;
		r67 &= ~0xFFu;
		spawn_boss_projectile((uint8_t)sprite_index, (uint16_t)*p_y_position, horse_rider, p_sprite_data, p_sprite_flags, &ignored, &sound_data);
		sound_number = 0x16u;
		sound_data = queue_or_play_sound((uint8_t)sound_number, sound_data);
	}
	sound_number = horse_rider_adjust_speed(sound_number, horse_rider);
	io_write16(horse_rider + 0x52u, 0u);
	if ((io_read8(horse_rider + 0x22u) & 2u) == 0u)
	{
		horse_rider_spawn_facing_right(horse_rider, &sprite_index, p_y_position, p_sprite_data, p_sprite_flags, &sound_number, p_source_data, &sound_data);
		io_write8(horse_rider + 0x34u, 2u);
		io_write8(horse_rider + 0x35u, 3u);
		io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
		io_write8(horse_rider + 0x13u, 0u);
	}
	else
	{
		io_write8(horse_rider + 0x13u, 1u);
		io_write8(horse_rider + 0x35u, 0x1Fu);
	}
	*p_sprite_index = sprite_index;
	*p_sound_number = sound_number;
	*p_sound_data = sound_data;
}

/* Fetches a scroll tile line for the background layer and sets the scroll layer type bits when the
   fetched tile is 5. */
void draw_background_scroll_layer(uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d0 = 0, scroll_flags = 0;

	*p_tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_tile_data_table = 0x22u;
	scroll_flags = 0u;
	r65 = 0u;
	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, &tile_index, p_tile_offset, p_scroll_offset, p_tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	if (carry)
	{
		tile_index = tile_index & ~0xF8u;
		if ((uint8_t)tile_index != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			d0 = 0x10u;
			r65 = 0x10u;
			if ((r74 & 0x800u) != 0u)
			{
				d0 = 0x20u;
				r65 = 0x20u;
			}
			io_write8(scroll_object + 3u, io_read8(scroll_object + 3u) & 0xCFu);
			carry = 0u;
			io_write8(scroll_object + 3u, io_read8(scroll_object + 3u) | d0);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_tile_index = tile_index;
	*p_carry = carry;
}

/* Searches for the closest active sprite to a target point using the sprite search routine, and if found
   and matching a specific flag value, records the slot and sets a hit flag on the object. */
void find_closest_sprite_for_target(uint32_t object, uint32_t *p_result_flags, uint32_t *p_result_distance, uint32_t *p_target_y, uint32_t *p_target_x, uint32_t *p_result_slot, uint32_t *p_carry)
{
	uint32_t result_flags = *p_result_flags;
	uint32_t result_distance = *p_result_distance;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	r82 = 0u;
	r84 = 0u;
	*p_target_x = 0x22u;
	*p_target_y = 0u;
	find_closest_sprite_to_point((uint16_t)*p_target_y, (uint16_t)*p_target_x, object, &result_flags, &result_distance, p_result_slot, &carry);
	if (carry)
	{
		result_flags = result_flags & ~0xF0u;
		if ((uint8_t)result_flags != 0xBu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			io_write32(object + 0xDCu, *p_result_slot);
			carry = 0u;
			io_write16(object + 0x36u, io_read16(object + 0x36u) | 0x1000u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_result_flags = result_flags;
	*p_result_distance = (*p_result_distance & 0xFFFF0000u) | (result_distance & 0xFFFFu);
	*p_carry = carry;
}

/* Clamps the object's timer at offset 0x7C to a minimum value if it falls below that threshold. */
void clamp_object_timer(uint32_t object)
{
	if (io_read16(object + 0x7Cu) < 0xFA00u)
		io_write16(object + 0x7Cu, 0xFA00u);
}

/* Decrements the boss's spawn timer and, when it reaches one, clears state and spawns the boss group
   with facing. */
void boss_spawn_on_timer(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x24u, 0u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x93FDu);
	horse_rider_dismount_check(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the boss's countdown and when it reaches one either resets and spawns a group with sound,
   or spawns a group and scrolls the background. */
void boss_step_countdown(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	if ((io_read8(boss + 0x36u) & 2u) == 0u)
	{
		io_write16(boss + 0xB4u, 0x600u);
		io_write16(boss + 0x7Eu, 0xFFC0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB7FFu);
		set_object_hitbox_state(boss);
		boss_spawn_group_with_sound(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2, &carry);
		return;
	}
	boss_group_spawn_and_scroll(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
}

/* Spawns a boss group facing right, fires a projectile, and draws foreground scroll layers with carry
   checks adjusting the scroll position. */
void boss_group_spawn_and_scroll(uint32_t boss_group, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_pattern, uint32_t *p_source_data, uint32_t *p_carry_data, uint32_t *p_sound_data)
{
	uint32_t tile_offset = *p_tile_offset;
	uint32_t carry = 0;
	uint32_t count = 0, d3 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0, tile_position = 0;

	io_write16(boss_group + 0x22u, io_read16(boss_group + 0x22u) & 0xDE7Fu);
	io_write16(boss_group + 0x22u, io_read16(boss_group + 0x22u) | 0x802u);
	io_write8(boss_group + 0x35u, io_read8(boss_group + 0x35u) + 1u);
	io_write16(boss_group + 0x7Cu, 0x600u);
	count = 0x15u;
	r65 = 0x15u;
	spawn_boss_group_plain(boss_group, &count, p_y_position, &ignored, &tile_offset, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_sound_data);
	boss_group_spawn_facing_right(boss_group, &sprite_index, &d3, &tile_offset, &ignored_2, &ignored_3, p_source_data, p_carry_data, p_sound_data, &carry);
	io_write8(boss_group + 0x24u, 1u);
	io_write8(boss_group + 6u, 0x10u);
	d7 = 0x1Du;
	*p_sound_data = queue_or_play_sound((uint8_t)d7, *p_sound_data);
	boss_fire_projectile(boss_group, &d3, &tile_offset, &d7, p_sound_data);
	io_write16(boss_group + 0xAEu, 0xFFD7u);
	tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	d7 = 0x1Fu;
	sprite_index &= ~0xFFFFu;
	r65 = sprite_index;
	draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
	r74 = d3;
	if (carry)
	{
		tile_offset = 0xEu;
		r76 = 0xEu;
		d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
		r74 = d3;
		io_write16(boss_group + 0xD4u, d3);
		io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
	}
	else
	{
		tile_position = 0u;
		r82 = 0u;
		r84 = 0u;
		d7 = 0x27u;
		r65 = sprite_index;
		draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
		r74 = d3;
		if (carry)
		{
			tile_offset = 6u;
			r76 = 6u;
			d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
			r74 = d3;
			io_write16(boss_group + 0xD4u, d3);
			io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
		}
		else
		{
			tile_position = 0u;
			r82 = 0u;
			r84 = 0u;
			d7 = 0x2Du;
			r65 = sprite_index;
			draw_foreground_scroll_layer((uint8_t)sprite_index, boss_group, &d3, &tile_offset, p_scroll_offset, &tile_position, &d7, p_carry_data, p_sound_data, &carry);
			r74 = d3;
			if (carry)
			{
				tile_offset = 0u;
				r76 = 0u;
				d3 = (d3 & ~0xFFFFu) | (uint16_t)((d3 & ~0xFF00u) | (r74 & 0xFF00u) | 0x10u);
				r74 = d3;
				io_write16(boss_group + 0xD4u, d3);
				io_write16(boss_group + 0x54u, io_read16(boss_group + 0x54u) - tile_offset);
			}
		}
	}
	*p_sprite_index = sprite_index;
	*p_tile_data = d3;
	*p_tile_offset = tile_offset;
	*p_tile_position = tile_position;
	*p_tile_pattern = d7;
}

/* Checks the boss's scroll phase and spawns the first group or the group spawner depending on the tile
   type and scroll position. */
void boss_update_scroll_phases(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, tile_position = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0xD4u);
	*p_tile_index = (*p_tile_index & ~0xFFFFu) | t1;
	r74 = *p_tile_index;
	if (t1 != 0u)
	{
		*p_tile_index = *p_tile_index & 7u;
		if (*p_tile_index != 5u)
		{
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0xB6u, (*p_tile_index & ~0xFF00u) | (r74 & 0xFF00u));
			*p_sprite_index = 2u;
			boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			return;
		}
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x18u);
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write8(boss + 0x24u, 0u);
		*p_sprite_index = 0x5Eu;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	if (io_read16(boss + 0x54u) >= 0xC0u)
	{
		io_write16(boss + 0x7Eu, 0x80u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB7FFu);
		set_object_hitbox_state(boss);
		io_write8(boss + 0x35u, 2u);
		boss_group_spawner(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry, &carry);
		return;
	}
	tile_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_tile_data_table = 0x2Du;
	*p_sprite_index = 0u;
	draw_foreground_scroll_layer((uint8_t)*p_sprite_index, boss, p_tile_index, p_sprite_flags, p_scroll_offset, &tile_position, p_tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	r74 = *p_tile_index;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index != 5u)
	{
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0xB6u, (*p_tile_index & ~0xFF00u) | (r74 & 0xFF00u));
		*p_sprite_index = 2u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_tile_data_table);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x18u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x24u, 0u);
	*p_sprite_index = 0x5Eu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_tile_index, p_sprite_flags, &ignored, p_tile_data_table, &ignored_2, p_tile_pattern_table, p_result_carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x10u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Fetches a scroll tile line for the foreground layer, preserving the high word of the scroll offset and
   tile position from the previous call. */
void draw_foreground_scroll_layer(uint8_t scroll_flags, uint32_t scroll_object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_position, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry, uint32_t *p_carry)
{
	uint32_t tile_index = *p_tile_index;
	uint32_t tile_position = *p_tile_position;
	uint32_t tile_data_table = *p_tile_data_table;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	fetch_scroll_line_scroll_layer(scroll_flags, scroll_object, &tile_index, p_tile_offset, p_scroll_offset, &tile_position, &tile_data_table, p_tile_pattern_table, p_result_carry, &carry);
	tile_index = (tile_index & ~0xFF00u) | (r74 & 0xFF00u);
	if (carry)
	{
		tile_index = tile_index & ~0xF8u;
		carry = (uint8_t)tile_index < 3u;
		if ((uint8_t)tile_index != 3u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_tile_index = tile_index;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
	*p_tile_data_table = (*p_tile_data_table & 0xFFFF0000u) | (tile_data_table & 0xFFFFu);
	*p_carry = carry;
}

/* Calculates and applies velocity to an object based on its movement type, handling special cases like
   landing or sliding. */
uint32_t apply_object_velocity(uint32_t speed, uint32_t object)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0;
	uint32_t a1 = 0;

	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	d0 = io_read16(object + 0xECu);
	if (io_read8(object + 0xAu) != 1u)
		return speed;
	d1 = (uint16_t)d0;
	a1 = offset_pairs_055f14_ADDRESS + (int16_t)((d0 - 0x15u) << 2);
	d2 = DATA16(a1);
	r70 = d2;
	speed = (speed & ~0xFFFFu) | DATA16(a1 + 2u);
	r74 = speed;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
	{
		d2 = (uint16_t)(0u - d2);
		r70 = d2;
	}
	io_write16(object + 0x78u, d2);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + speed);
	if (d1 == 0x18u)
	{
		io_write16(object + 0x22u, io_read16(object + 0x22u) & ~0x10u);
		io_write16(object + 0x7Cu, 0x400u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
	return speed;
}

/* Advances the boss's scroll timer, spawns its first group when the timer was zero, and charges or
   checks the background tile when it goes negative. */
void boss_scroll_timer_update(uint32_t boss, uint32_t *p_scroll_speed, uint32_t *p_tile_data, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	*p_scroll_speed = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + *p_scroll_speed;
	zero = t1 == 0u;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) == 0u)
		{
			boss_check_background_tile(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_tile_position, p_source_data, p_sound_data, p_source_data_2);
			return;
		}
		set_object_hitbox_state(boss);
		horse_rider_charge_or_fire(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, p_source_data, p_sound_data, p_source_data_2);
		return;
	}
	if (zero)
	{
		*p_scroll_speed = 3u;
		boss_spawn_first_group(boss, p_scroll_speed, p_tile_data, p_sprite_flags, p_tile_offset, &ignored, p_source_data, &ignored_2, p_sound_data, p_source_data_2);
		io_write8(boss + 0x24u, 0u);
		io_write8(boss + 6u, 8u);
	}
}

/* Decrements the horse rider's countdown timer and triggers the boss stage enter action when the timer
   reaches one. */
void horse_rider_countdown_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 == 1u)
		boss_stage_enter_action(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, &ignored, p_sound_number, &ignored_2, p_source_data, p_sound_data);
}

/* Initializes the boss's animation and scroll state, spawns a group of members, plays a sound, and fires
   the boss's first projectile. */
void boss_stage_enter_action(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDE7Au);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x4002u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Cu, io_read16(boss + 0xB4u));
	io_write16(boss + 0x7Eu, 0xFFC0u);
	count = 0x3Fu;
	r65 = 0x3Fu;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_result_carry);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_object_slot, p_result_carry, &carry);
	carry = advance_sprite_scroll(boss);
	io_write16(boss + 0xAEu, 0xFFD7u);
	io_write8(boss + 0x24u, 1u);
	*p_sound_number = 0x1Cu;
	*p_result_carry = queue_or_play_sound((uint8_t)*p_sound_number, *p_result_carry);
	boss_fire_projectile(boss, p_sprite_flags, p_sprite_attributes, p_sound_number, p_result_carry);
}

/* Checks the boss's facing direction and spawns a projectile in the correct direction when facing right. */
void boss_fire_projectile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_projectile_slot)
{
	uint32_t sprite_index = *p_sprite_index;
	uint8_t x_high_byte = 0;
	uint16_t d0 = 0, y_high_byte = 0;

	d0 = io_read16(boss + 0x36u) & 0xFu;
	r65 = d0;
	if (d0 != 4u)
		return;
	x_high_byte = 0x80u;
	r65 = 0x80u;
	y_high_byte = 8u;
	r67 = 8u;
	spawn_boss_projectile(x_high_byte, y_high_byte, boss, &sprite_index, p_sprite_flags, p_count, p_projectile_slot);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Decrements the horse rider's timer, spawns a boss group and sets state when it expires, or clamps it
   and triggers a charge or fire when it goes negative. */
void step_horse_rider_timer(uint32_t horse_rider, uint32_t *p_timer_low, uint32_t *p_output_1, uint32_t *p_output_2, uint32_t *p_output_3, uint32_t *p_output_4, uint32_t *p_output_5, uint32_t *p_output_6)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	*p_timer_low = (*p_timer_low & ~0xFFFFu) | io_read16(horse_rider + 0x7Eu);
	t1 = io_read16(horse_rider + 0x7Cu) + *p_timer_low;
	negative = t1 >> 15;
	io_write16(horse_rider + 0x7Cu, t1);
	if (t1 == 0u)
	{
		*p_timer_low = 0x40u;
		r65 = 0x40u;
		spawn_boss_group_plain(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, &ignored, p_output_4, &ignored_2, p_output_5, p_output_6);
		io_write8(horse_rider + 6u, 0x10u);
		return;
	}
	if (negative == 0u)
	{
		return;
	}
	clamp_object_timer(horse_rider);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) == 0u)
	{
		*p_timer_low = (*p_timer_low & ~0xFFFFu) | io_read16(horse_rider + 0x54u);
		if (io_read16(horse_rider + 0xACu) < (uint16_t)*p_timer_low)
		{
			io_write8(horse_rider + 0x38u, 1u);
			return;
		}
	}
	io_write8(horse_rider + 0x24u, 0u);
	if ((io_read8(horse_rider + 0x37u) & 0x40u) == 0u || (io_read8(horse_rider + 0x36u) & 8u) != 0u)
	{
		return;
	}
	set_object_hitbox_state(horse_rider);
	io_write8(horse_rider + 6u, 0x20u);
	if ((io_read8(horse_rider + 0x23u) & 0x40u) == 0u)
	{
		horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
		return;
	}
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) - 8u);
	horse_rider_charge_or_fire(horse_rider, p_timer_low, p_output_1, p_output_2, p_output_3, p_output_4, p_output_5, p_output_6);
}

/* Adjusts the boss's vertical speed and position based on its phase and facing direction, updating the
   sprite offset. */
void boss_update_vertical_movement(uint32_t boss, uint32_t *p_vertical_speed, uint32_t *p_sprite_flags)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint16_t sprite_flags = (uint16_t)*p_sprite_flags;
	uint16_t d0 = 0, d2 = 0, d4 = 0;

	vertical_speed = apply_group_vertical_speed(vertical_speed, boss);
	d0 = io_read16(boss + 0xECu);
	if (io_read8(boss + 0xAu) == 1u)
	{
		vertical_speed = (vertical_speed & ~0xFFFFu) | 0x10u;
		d2 = 0xFFEFu;
		r70 = 0xFFEFu;
		sprite_flags = 0x14u;
		r74 = 0x14u;
		d4 = 6u;
		if (d0 == 0x1Eu)
		{
			vertical_speed = (vertical_speed & ~0xFFFFu) | 4u;
			d2 = 0xFFF3u;
			r70 = 0xFFF3u;
			sprite_flags = 0x18u;
			r74 = 0x18u;
			d4 = 8u;
			io_write16(boss + 0x68u, 8u);
			io_write16(boss + 0x6Au, 4u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - vertical_speed);
		io_write16(boss + 0xAEu, d2);
		io_write16(boss + 0x64u, sprite_flags);
		io_write16(boss + 0x66u, d4);
	}
	*p_vertical_speed = vertical_speed;
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | sprite_flags;
}

/* Spawns the boss's attack projectiles or a new sprite group depending on its facing direction and
   attack counter, then decrements the counter. */
void boss_fire_attack(uint32_t boss, uint32_t *p_result_flags, uint32_t *p_result_action, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_projectile_count, uint32_t *p_object_slot, uint32_t *p_projectile_slot)
{
	uint32_t result_action = *p_result_action;
	uint32_t ignored = 0, ignored_2 = 0, result_flags = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(boss + 0x78u) < 0)
	{
		result_flags = io_read16(boss + 0x36u);
		result_action = (result_action & ~0xFFFFu) | result_flags;
		if ((result_flags & 0x8020u) != 0u)
		{
			result_flags = 5u;
			boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
			io_write16(boss + 0xAEu, 0xFFEFu);
			io_write16(boss + 0x64u, 0xDu);
			io_write16(boss + 0x66u, 6u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else
		{
			result_action = result_action & ~0xFFF0u;
			if ((uint16_t)result_action == 2u)
			{
				result_flags = 5u;
				boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
				io_write16(boss + 0xAEu, 0xFFEFu);
				io_write16(boss + 0x64u, 0xDu);
				io_write16(boss + 0x66u, 6u);
				io_write16(boss + 0x68u, 0u);
				io_write16(boss + 0x6Au, 0u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
			else
			{
				result_action = apply_group_vertical_speed(result_action, boss);
				result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0x34u);
				t1 = result_flags & 3u;
				result_flags = (result_flags & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					result_flags = io_read16(boss + 0x36u);
					result_flags = result_flags & 7u;
					if (result_flags == 4u)
					{
						result_flags = 0x40u;
						result_action = (result_action & ~0xFFFFu) | 4u;
						r65 = result_flags;
						spawn_boss_projectile_type2((uint8_t)result_flags, (uint16_t)result_action, boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_boss_projectile_attack(boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				t2 = io_read8(boss + 0x34u);
				io_write8(boss + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					result_flags = 5u;
					boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
					io_write16(boss + 0xAEu, 0xFFEFu);
					io_write16(boss + 0x64u, 0xDu);
					io_write16(boss + 0x66u, 6u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
				}
			}
		}
	}
	else
	{
		result_flags = io_read16(boss + 0x36u);
		result_action = (result_action & ~0xFFFFu) | result_flags;
		if ((result_flags & 0x4010u) != 0u)
		{
			result_flags = 5u;
			boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
			io_write16(boss + 0xAEu, 0xFFEFu);
			io_write16(boss + 0x64u, 0xDu);
			io_write16(boss + 0x66u, 6u);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
		else
		{
			result_action = result_action & ~0xFFF0u;
			if ((uint16_t)result_action == 1u)
			{
				result_flags = 5u;
				boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
				io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
				io_write16(boss + 0xAEu, 0xFFEFu);
				io_write16(boss + 0x64u, 0xDu);
				io_write16(boss + 0x66u, 6u);
				io_write16(boss + 0x68u, 0u);
				io_write16(boss + 0x6Au, 0u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
			else
			{
				result_action = apply_group_vertical_speed(result_action, boss);
				result_flags = (result_flags & ~0xFFu) | io_read8(boss + 0x34u);
				t1 = result_flags & 3u;
				result_flags = (result_flags & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					result_flags = io_read16(boss + 0x36u);
					result_flags = result_flags & 7u;
					if (result_flags == 4u)
					{
						result_flags = 0x40u;
						result_action = (result_action & ~0xFFFFu) | 4u;
						r65 = result_flags;
						spawn_boss_projectile_type2((uint8_t)result_flags, (uint16_t)result_action, boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
					}
					else
						spawn_boss_projectile_attack(boss, p_sprite_flags, p_sprite_attributes, p_projectile_count, p_projectile_slot);
				}
				t2 = io_read8(boss + 0x34u);
				io_write8(boss + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					result_flags = 5u;
					boss_spawn_first_group(boss, &result_flags, &result_action, p_sprite_flags, p_sprite_attributes, &ignored, p_projectile_count, &ignored_2, p_object_slot, p_projectile_slot);
					io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 4u);
					io_write16(boss + 0xAEu, 0xFFEFu);
					io_write16(boss + 0x64u, 0xDu);
					io_write16(boss + 0x66u, 6u);
					io_write16(boss + 0x68u, 0u);
					io_write16(boss + 0x6Au, 0u);
					io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
				}
			}
		}
	}
	*p_result_flags = result_flags;
	*p_result_action = result_action;
}

/* Applies the group's vertical speed and, for the active boss type, sets its movement zone and spawns
   the boss group. */
void boss_group_movement_step(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	*p_speed = apply_group_vertical_speed(*p_speed, boss);
	*p_sprite_flags = io_read16(boss + 0xECu);
	if (*p_sprite_flags == 0x21u)
	{
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x7Cu, 0u);
	}
	if (io_read8(boss + 0xAu) != 1u)
	{
		return;
	}
	*p_speed = (*p_speed & ~0xFFFFu) | 0xFFFCu;
	d2 = 0xFFF3u;
	r70 = 0xFFF3u;
	io_write16(boss + 0x64u, 6u);
	io_write16(boss + 0x66u, 0xAu);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	if (*p_sprite_flags != 0x21u)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + *p_speed);
		io_write16(boss + 0xAEu, d2);
		return;
	}
	spawn_boss_group_with_facing(boss, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xDFFBu);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x13u, 0u);
	horse_rider_dismount_check(boss, p_sprite_flags, p_speed, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	carry = advance_sprite_scroll(boss);
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Reads the group's vertical speed at offset 0x78 and passes it with the given speed to
   set_group_vertical_speed. */
uint32_t apply_group_vertical_speed(uint32_t speed, uint32_t group)
{
	uint16_t group_index = 0;

	group_index = io_read16(group + 0x78u);
	return set_group_vertical_speed(group_index, speed, group);
}

/* Sets the group's vertical speed, using a default value when the current speed is zero or one. */
uint32_t set_group_vertical_speed(uint16_t group_index, uint32_t speed, uint32_t group)
{
	uint32_t carry = 0;
	uint32_t vertical_speed = 0;

	io_write16(group + 0x78u, group_index);
	io_write16(group + 0x7Cu, 0u);
	speed = (speed & ~0xFFFFu) | io_read16(group + 0x36u);
	speed = speed & ~0xFFF8u;
	speed = (speed & ~0xFFFFu) | (uint16_t)(speed - 1u);
	if ((uint16_t)speed == 1u)
	{
		vertical_speed = 0xFC00u;
		set_object_vertical_speed(group, &vertical_speed, &carry);
		return vertical_speed;
	}
	if ((uint16_t)speed != 0u)
		return speed;
	vertical_speed = fill_000400_ADDRESS;
	set_object_vertical_speed(group, &vertical_speed, &carry);
	return vertical_speed;
}

/* Sets the object's vertical speed, negating it if the object is facing a specific direction, and clears
   the carry flag. */
void set_object_vertical_speed(uint32_t object, uint32_t *p_vertical_speed, uint32_t *p_carry)
{
	uint32_t vertical_speed = *p_vertical_speed;
	uint32_t carry = *p_carry;

	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		vertical_speed = (uint16_t)(0u - vertical_speed);
	vertical_speed = (int16_t)vertical_speed;
	carry = 0u;
	io_write16(object + 0x7Cu, vertical_speed);
	r67 = vertical_speed & 0xFFu;
	*p_vertical_speed = vertical_speed;
	*p_carry = carry;
}

/* Decrements the boss's spawn timer and when it reaches one, spawns a group of members facing right,
   sets their horizontal speed based on the boss's facing direction, and resets the timer. */
void boss_group_spawn_on_timer(uint32_t boss, uint32_t *p_speed, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t speed = *p_speed;
	uint32_t carry = 0;
	uint32_t count = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	count = 2u;
	r65 = 2u;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	boss_group_spawn_facing_right(boss, &d0, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &carry);
	io_write16(boss + 0x32u, 0x10u);
	d0 = (d0 & ~0xFFFFu) | 0x200u;
	if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write16(boss + 0x78u, d0);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_speed = d0;
}

/* Decrements the boss's group timer; when it reaches one, the boss spawns its first group with sprite
   index 0x25 and advances the step, otherwise the timer resets to 60 and the step counter increases. */
void boss_tick_group_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write16(boss + 0x78u, 0u);
	if (io_read8(boss + 0x20u) == 3u)
	{
		*p_sprite_index = 0x25u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		io_write8(boss + 0x35u, 0x20u);
		return;
	}
	io_write16(boss + 0x32u, 0x3Cu);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Counts down the boss's timer and spawns the boss group on expiry, or adjusts its horizontal position
   each frame. */
void boss_countdown_or_move(uint32_t boss, uint32_t *p_remaining_time, uint32_t *p_speed, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t speed = *p_speed;
	uint32_t result_data = *p_result_data;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		boss_spawn_with_facing(boss, &d0, &speed, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
		io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 0x12u, 0u);
		horse_rider_dismount_check(boss, &d0, &speed, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
	}
	else
	{
		d0 = io_read16(boss + 0x32u);
		speed = (speed & ~0xFFFFu) | 1u;
		t2 = d0 & 1u;
		d0 = t2;
		if (t2 != 0u)
			speed = (speed & ~0xFFFFu) | (uint16_t)(0u - speed);
		io_write16(boss + 0x50u, io_read16(boss + 0x50u) + speed);
	}
	*p_remaining_time = d0;
	*p_speed = speed;
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the boss's byte-sized spawn timer and when it reaches one, resets the boss's state, spawns
   a group of members facing right, and advances the sprite scroll. */
void boss_group_spawn_on_byte_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_result_carry)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x32u);
	io_write8(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write8(boss + 0x2Cu, 3u);
	io_write8(boss + 0x2Eu, io_read8(boss + 0x2Eu) + 1u);
	carry = advance_sprite_scroll(boss);
	count = 0x34u;
	r65 = 0x34u;
	spawn_boss_group_plain(boss, &count, p_count, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_result_carry);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_object_slot, p_result_carry, &carry);
}

/* Adds the boss's velocity to its group timer; when it reaches zero the boss spawns a plain group, and
   when it goes negative the timer is clamped and the horse rider charges or fires. */
void boss_update_group_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t negative = 0;
	uint32_t ignored = 0, ignored_2 = 0, sprite_index = 0;
	uint16_t t1 = 0;

	sprite_index = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + sprite_index;
	negative = t1 >> 15;
	io_write16(boss + 0x7Cu, t1);
	if (t1 == 0u)
	{
		sprite_index = 0x40u;
		r65 = 0x40u;
		spawn_boss_group_plain(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
	}
	else if (negative)
	{
		clamp_object_timer(boss);
		io_write8(boss + 0x24u, 0u);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			horse_rider_charge_or_fire(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_active_flag, p_source_data, p_source_data_2);
	}
	*p_sprite_index = sprite_index;
}

/* An empty function that does nothing. */
void noop_placeholder(void)
{
}

/* Counts down the boss's group timer and, when it expires, spawns groups and projectiles or flips the
   boss group depending on direction. */
void boss_run_group_timer(uint32_t boss, uint32_t *p_timer_result, uint32_t *p_sprite_index, uint32_t *p_tile_index, uint32_t *p_sprite_flags, uint32_t *p_screen_y, uint32_t *p_tile_data_table, uint32_t *p_tile_pattern_table, uint32_t *p_result_carry)
{
	uint32_t screen_y = *p_screen_y;
	uint32_t negative = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	d0 = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + d0;
	negative = t1 >> 15;
	io_write16(boss + 0x7Cu, t1);
	if (t1 == 0u)
	{
		if ((io_read8(boss + 0x23u) & 8u) != 0u)
		{
			d0 = 0x12E00CCu;
			r65 = 0x12E00CCu;
			spawn_boss_group_with_special_flip(boss, &d0, p_sprite_index, p_sprite_flags, &ignored_4, p_result_carry);
			spawn_boss_group_with_position(boss, &d0, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xCu);
			io_write16(boss + 0x68u, 4u);
			io_write16(boss + 0x6Au, 0x18u);
		}
	}
	else if (negative)
	{
		clamp_object_timer(boss);
		d0 = io_read16(boss + 0x54u);
		t2 = io_read16(boss + 0xE0u);
		t3 = d0;
		d0 = (uint16_t)(t3 - t2);
		if (t3 <= t2)
		{
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			io_write16(boss + 0x7Au, 0u);
			io_write16(boss + 0x78u, 0u);
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0xD4u, 0u);
			io_write8(boss + 0xE5u, 0u);
			io_write16(boss + 0xB6u, io_read16(boss + 0x36u));
			d0 = io_read16(boss + 0x36u);
			d0 = d0 & 7u;
			if (d0 == 4u)
			{
				d0 = 0x5Bu;
				*p_sprite_index &= ~0xFFFFu;
				r65 = d0;
				r67 = 0u;
				spawn_boss_projectile((uint8_t)d0, (uint16_t)*p_sprite_index, boss, &ignored, p_sprite_flags, &ignored_2, &ignored_3);
			}
			io_write8(boss + 0x35u, 0u);
			io_write8(boss + 0x12u, 0u);
			io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB3FDu);
			d0 = 0x513Eu;
			boss_spawn_group_reversed(boss, &d0, p_sprite_index, p_sprite_flags, p_result_carry);
			spawn_boss_group_with_position(boss, &d0, p_tile_index, p_sprite_flags, &ignored_4, p_tile_data_table, &ignored_5, p_tile_pattern_table, p_result_carry);
			spawn_boss_projectile_type_a(boss, p_tile_index, p_sprite_flags, &screen_y, &ignored_4, p_tile_data_table, p_result_carry);
			io_write16(boss + 0x64u, 8u);
			io_write16(boss + 0x66u, 0xBu);
			io_write16(boss + 0x68u, 0u);
			io_write16(boss + 0x6Au, 0x21u);
		}
	}
	*p_timer_result = d0;
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Clears the boss's facing flag bit, resets and spawns a group of riders, then restores the flag and
   sets the spawn counter. */
void boss_clear_flag_spawn_group(uint32_t boss, uint32_t *p_scroll_flags, uint32_t *p_action_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	if ((io_read8(boss + 0x22u) & 2u) != 0u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x10u);
	d0 = io_read16(boss + 0x22u);
	d0 = d0 & 0x8000u;
	stack = d0;
	io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
	boss_reset_and_spawn_group(boss, &ignored, p_action_flags, p_sprite_attributes, &ignored_2, p_source_data, &ignored_3, p_sound_data, p_source_data_2, &carry);
	*p_scroll_flags = stack;
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | *p_scroll_flags);
	io_write8(boss + 0x35u, 0x18u);
}

/* Resets the boss's combat state, spawns the first group and a facing-right group, then adjusts the
   spawn position and clears the timers. */
void boss_spawn_group_and_face_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if ((io_read8(boss + 0x22u) & 2u) != 0u)
		return;
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x35u, 6u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x802u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xBE7Fu);
	carry = reset_object_combat_state(boss);
	*p_sprite_index = 0x5Eu;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data, p_source_data_2, &carry);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x10u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
}

/* When the boss's movement flags are clear, advances the scroll, spawns with facing, resets the counter,
   and spawns a group with sound. */
void boss_scroll_spawn_reset(uint32_t boss, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_sound_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	*p_sprite_flags = io_read16(boss + 0x22u);
	t1 = *p_sprite_flags & 0x1200u;
	*p_sprite_flags = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(boss + 0x13u, 0u);
	carry = advance_sprite_scroll(boss);
	boss_spawn_with_facing(boss, &ignored, &ignored_2, &ignored_3, p_count, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_source_data_2);
	io_write16(boss + 0x78u, io_read16(boss + 0xB2u));
	io_write8(boss + 0x32u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 2u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x181u);
	io_write8(boss + 0x35u, 1u);
	boss_spawn_group_with_sound(boss, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_count, &ignored_4, p_source_data, &ignored_6, p_sound_data, p_source_data_2, &carry);
}

/* Checks the boss's state flags; if clear, resets the step, clears the timers, spawns a group with
   scrolling, and resets the combat state. */
void boss_spawn_group_and_scroll(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0x6Du, 0u);
		io_write8(boss + 0x35u, 4u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x800u);
		io_write16(boss + 0x7Au, 0u);
		io_write16(boss + 0x78u, 0u);
		boss_group_spawn_and_scroll(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_tile_offset, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2);
		carry = reset_object_combat_state(boss);
	}
}

/* Checks the boss's state flags; if clear, resets the step and delegates to boss_enter_left to begin the
   boss's left-side entrance. */
void boss_enter_from_left(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(boss + 0x13u, 0u);
		boss_enter_left(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, p_active_flag, &ignored_2, p_source_data, p_source_data_2, &carry);
	}
}

/* Checks the boss's movement flags and, when clear, triggers the boss's right-side entrance. */
void boss_enter_right_check(uint32_t boss, uint32_t *p_movement_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	*p_movement_flags = io_read16(boss + 0x22u);
	t1 = *p_movement_flags & 0x1200u;
	*p_movement_flags = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(boss + 0x13u, 0u);
	boss_spawn_riders_if_ready(boss, &ignored, &ignored_2, &ignored_3, p_count_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_source_data, &carry);
	boss_enter_right(boss, p_movement_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored_4, p_active_flag, &ignored_6, p_object_slot, p_source_data, &carry);
}

/* Spawns the boss's first group with speed when its spawn flag is clear, then stores the scroll offset. */
void boss_spawn_group_on_ready(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_vertical_speed, uint32_t *p_tile_data, uint32_t *p_tile_pattern, uint32_t *p_sound_data, uint32_t *p_spawn_carry)
{
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, scroll_offset = 0;
	uint16_t t1 = 0;

	d0 = io_read16(boss + 0x22u);
	t1 = d0 & 0x1200u;
	scroll_offset = t1;
	if (t1 == 0u)
	{
		r70 = (r70 & ~0xFFu) | (uint8_t)(io_read8(boss + 0x13u) - 1u);
		scroll_offset = io_read16(boss + 0xB2u);
		r65 = scroll_offset;
		io_write8(boss + 0x13u, 0u);
		boss_spawn_group_with_speed(boss, &scroll_offset, p_sprite_index, p_vertical_speed, p_tile_data, &ignored, p_tile_pattern, &ignored_2, p_sound_data, p_spawn_carry, &carry);
	}
	*p_scroll_offset = scroll_offset;
}

/* Reads the horse rider's spawn flags and spawns a facing-right group when the relevant flag bits are
   clear. */
void horse_rider_check_spawn_flags(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_sound_data)
{
	uint32_t d0 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(horse_rider + 0x22u);
	t1 = d0 & 0x1200u;
	*p_sprite_index = t1;
	if (t1 == 0u)
	{
		io_write8(horse_rider + 0x13u, 0u);
		horse_rider_spawn_facing_right(horse_rider, p_sprite_index, p_y_position, p_sprite_data, p_sprite_flags, p_active_flag, p_source_data, p_sound_data);
		io_write8(horse_rider + 0x34u, 2u);
		io_write8(horse_rider + 0x35u, 3u);
		io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
		io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
		io_write8(horse_rider + 0x13u, 0u);
	}
}

/* Starts the boss group's walk initialization when the object's state byte is zero, setting its walk
   speed and spawning the group. */
void boss_group_start_walk(uint32_t boss_group, uint32_t *p_state, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	if (io_read8(boss_group + 0xAu) != 0u)
		return;
	io_write16(boss_group + 0x32u, 0x34u);
	boss_group_init_walk(boss_group, p_state, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
}

/* Initializes the boss object with a walk speed and timer, then spawns a boss group with a member count
   of sixty-eight. */
void boss_group_init_walk(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write8(boss + 0x35u, 0x21u);
	d0 = 0x80u;
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(boss + 0x78u, d0);
	io_write16(boss + 0x7Cu, 0x300u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	*p_state = 0x44u;
	r65 = 0x44u;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data_2);
}

/* Steps the horse rider boss's horizontal velocity and, when it goes negative, clears velocities and
   spawns the boss group. */
void boss_horse_rider_step(uint32_t boss, uint32_t *p_velocity_x, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_result_data, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t result_data = *p_result_data;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	decrement_timer_if_positive(boss);
	d0 = io_read16(boss + 0x7Eu);
	t1 = io_read16(boss + 0x7Cu) + d0;
	io_write16(boss + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
		{
			clear_object_velocities(boss);
			io_write16(boss + 0xD4u, 0u);
			io_write8(boss + 0xE5u, 0u);
			horse_rider_adjust_speed(*p_active_flag, boss);
			if (io_read16(boss + 0x32u) == 0u)
			{
				boss_spawn_with_facing(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
				io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
				io_write8(boss + 0x35u, 0u);
				io_write8(boss + 0x12u, 0u);
				horse_rider_dismount_check(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &result_data, p_active_flag, p_object_slot, p_source_data);
			}
			else
			{
				d0 = 4u;
				r65 = 4u;
				spawn_boss_group_plain(boss, &d0, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
				io_write8(boss + 0x34u, 4u);
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			}
		}
	}
	*p_velocity_x = d0;
	*p_result_data = (*p_result_data & 0xFFFF0000u) | (result_data & 0xFFFFu);
}

/* Decrements the group's action timer and, when it expires, either spawns the next group or toggles
   facing and starts walking. */
void step_boss_group_action_timer(uint32_t boss_group, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_active_flag, uint32_t *p_object_slot, uint32_t *p_source_data)
{
	uint32_t carry_state = *p_carry_state;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	decrement_timer_if_positive(boss_group);
	t1 = io_read8(boss_group + 0x34u);
	io_write8(boss_group + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		if (io_read16(boss_group + 0x32u) == 0u)
		{
			boss_spawn_with_facing(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, &ignored, p_active_flag, &ignored_2, p_object_slot, p_source_data);
			io_write8(boss_group + 0x22u, io_read8(boss_group + 0x22u) & 0x7Fu);
			io_write8(boss_group + 0x35u, 0u);
			io_write8(boss_group + 0x12u, 0u);
			horse_rider_dismount_check(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, &carry_state, p_active_flag, p_object_slot, p_source_data);
		}
		else
		{
			io_write8(boss_group + 0xBu, io_read8(boss_group + 0xBu) ^ 0x10u);
			boss_group_init_walk(boss_group, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_active_flag, p_object_slot, p_source_data);
		}
	}
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (carry_state & 0xFFFFu);
}

/* Decrements the 16-bit timer at offset 0x32 of the object by one, but only when it is not already zero. */
void decrement_timer_if_positive(uint32_t object)
{
	if (io_read16(object + 0x32u) != 0u)
		io_write16(object + 0x32u, io_read16(object + 0x32u) - 1u);
}

/* Dispatches the boss group's current action by index, calling the matching handler for each of the
   nineteen action types. */
void dispatch_boss_group_action(uint32_t *p_action_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_boss_group, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t action_index = *p_action_index;
	uint32_t carry_state = *p_carry_state;
	uint32_t boss_group = *p_boss_group;

	io_write8(boss_group + 0x32u, 0u);
	action_index = IN_PAGE(action_index, io_read8(boss_group + 0x35u));
	action_index = LINKED(action_index, action_index & 0xFFu);
	action_index = LINKED(action_index, (uint16_t)(action_index << 2));
	switch ((uint16_t)action_index)
	{
	case 0:
		r65 = action_index;
		boss_fire_when_idle(boss_group, p_sprite_attributes, p_sprite_flags_2, p_active_flag, p_source_data_2);
		break;
	case 4:
		check_boss_group_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 8:
		r65 = action_index;
		boss_group_step_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 12:
		boss_group_check_land(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 16:
		r65 = action_index;
		group_countdown_check(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	case 20:
		r65 = action_index;
		boss_set_jump_velocity(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 24:
		r65 = action_index;
		check_boss_group_fire_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 28:
		r65 = action_index;
		decrement_group_timer(boss_group, p_active_flag, p_source_data_2);
		break;
	case 32:
		boss_group_check_jump(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 36:
		r65 = action_index;
		decrement_timer_wrap_counter(boss_group);
		break;
	case 40:
		r65 = action_index;
		advance_boss_countdown_spawn_group(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 44:
		r65 = action_index;
		group_clear_when_inactive(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	case 48:
		r65 = action_index;
		boss_spawn_group_on_timer(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 52:
		r65 = action_index;
		reset_timer_to_minimum(boss_group);
		break;
	case 56:
		r65 = action_index;
		boss_spawn_group_with_thrown_item(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, &carry_state, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 60:
		boss_spawn_group_on_scroll(&action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, &boss_group, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 64:
		check_boss_group_scroll_threshold(&action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, &carry_state, p_count_3, p_active_flag, &boss_group, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 68:
		r65 = action_index;
		boss_spawn_group_with_mount(boss_group, &action_index, p_sprite_flags, p_sprite_attributes, p_sprite_flags_2, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
		break;
	case 72:
		r65 = action_index;
		clear_group_on_timer_expiry(boss_group, &action_index, p_active_flag, p_source_data_2);
		break;
	}
	*p_action_index = action_index;
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (carry_state & 0xFFFFu);
	*p_boss_group = boss_group;
}

/* Fires a projectile when the boss is idle, then sets the projectile hit box and increments the boss
   animation frame. */
void boss_fire_when_idle(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count, uint32_t *p_spawn_result)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	boss_fire_projectile(boss, &sprite_index, p_sprite_flags, p_count, p_spawn_result);
	io_write16(boss + 0x78u, io_read16(boss + 0xB2u));
	io_write16(boss + 0x7Cu, 0x200u);
	io_write16(boss + 0x7Eu, 0xFFE0u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Loads the boss group's timer from the object, clamps it when expired, and spawns a projectile if the
   boss has the projectile-ready flag set. */
void check_boss_group_timer(uint32_t boss, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t state_word = *p_state_word;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	state_word = (state_word & ~0xFFFFu) | t1;
	r65 = state_word;
	if ((int16_t)t1 < 0)
	{
		clamp_object_timer(boss);
		if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			boss_group_spawn_projectile(boss, &state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	}
	*p_state_word = state_word;
}

/* Spawns a boss group, adjusts the boss's movement speed, and fires a projectile if the object's state
   at offset 0x36 is four. */
void boss_group_spawn_projectile(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t d1 = 0, state = 0;

	state = 0x2Bu;
	r65 = 0x2Bu;
	spawn_boss_group_plain(boss, &state, &d1, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write8(boss + 0x34u, 4u);
	io_write8(boss + 0x35u, 2u);
	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	*p_active_flag = horse_rider_adjust_speed(*p_active_flag, boss);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x10u);
	io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x10u);
	state = (state & ~0xFFFFu) | io_read16(boss + 0x36u);
	state = state & ~0xFFF8u;
	r65 = state;
	if ((uint16_t)state == 4u)
	{
		state = (state & ~0xFFFFu) | 0x2Bu;
		r65 = state;
		d1 = 0u;
		r67 = d1;
		spawn_boss_projectile((uint8_t)state, (uint16_t)d1, boss, p_sprite_index, p_sprite_flags, p_active_flag, p_source_data_2);
	}
	*p_state = state;
	*p_count = d1;
}

/* Decrements the boss's timer byte at offset 0x34 and spawns a new group with a jump speed when the
   timer reaches one. */
void boss_group_step_timer(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_state = 0x2Cu;
	r65 = 0x2Cu;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write16(boss + 0x7Cu, 0x180u);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Clamps the boss's timer when it drops below zero and spawns a group with cleared slots if the landing
   flag at offset 0x37 is set. */
void boss_group_check_land(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_count_2, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	*p_state = (*p_state & ~0xFFFFu) | t1;
	r65 = *p_state;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	clamp_object_timer(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) == 0u)
	{
		return;
	}
	*p_state = 0x2Du;
	r65 = 0x2Du;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, &ignored, p_source_data, p_object_slot, &ignored_2);
	horse_rider_adjust_speed(ignored, boss);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 0x34u, 0x20u);
	io_write8(boss + 0x35u, 4u);
	set_object_priority_flags(boss);
	clear_object_slots(boss, p_count_2, p_source_data_2);
}

/* Decrements the group's countdown timer at offset 0x34 and clears the group state when it reaches zero. */
void group_countdown_check(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(group + 0x34u);
	io_write8(group + 0x34u, t1 - 1u);
	if (t1 == 1u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &carry);
}

/* Clears five sub-object slots, resets the group's state fields, and clears the linked object slots. */
void clear_group_state(uint32_t group, uint32_t *p_player_index, uint32_t *p_count, uint32_t *p_end_address, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	a1 = group;
	count = 5u;
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write8(a1 + 0x74u, 0u);
		io_write16(a1 + 6u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write16(group + 0x60u, 0u);
	a1 = io_read32(group + 0xE6u);
	mem_write8(a1 + 0x14u, 4u);
	mem_write8(a1 + 0x11u, 0u);
	mem_write8(a1 + 0x10u, mem_read8(a1 + 0x10u) & 0x7Fu);
	io_write8(group + 0xE5u, 0u);
	io_write8(group + 0x16u, 0u);
	clear_object_slots(group, p_count, p_end_address);
	r65 = 0u;
	carry = 0u;
	*p_player_index = io_read8(group + 0xFFu);
	unk_104174 |= shl32(1u, (int)(*p_player_index & 7u));
	*p_carry = carry;
}

/* Sets the boss's jump velocity to plus or minus 16 depending on a facing flag, spawns the first group
   with sprite index 8, and advances the step counter. */
void boss_set_jump_velocity(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	io_write16(boss + 0xACu, io_read16(boss + 0x54u) - 0x18u);
	io_write8(boss + 0xE5u, 1u);
	io_write8(boss + 0x24u, 1u);
	io_write8(boss + 0x38u, 1u);
	io_write16(boss + 0x7Cu, 0xFF00u);
	io_write16(boss + 0x7Eu, 0xFF80u);
	sprite_index = 8u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x800u);
	sprite_index = 0x10u;
	r65 = 0x10u;
	if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
	{
		sprite_index = (uint16_t)(0u - sprite_index);
		r65 = sprite_index;
	}
	io_write16(boss + 0x50u, io_read16(boss + 0x50u) + sprite_index);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = sprite_index;
}

/* Checks whether the boss group's fire timer has expired, toggles the facing direction, nudges the
   position, and spawns a projectile if the boss is ready to fire. */
void check_boss_group_fire_timer(uint32_t boss, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t d0 = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		*p_state_word = (*p_state_word & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = *p_state_word;
		if ((uint16_t)*p_state_word <= io_read16(boss + 0xACu))
		{
			io_write8(boss + 0x24u, 0u);
			if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
			{
				d0 = 8u;
				if ((io_read8(boss + 0xBu) & 0x10u) == 0u)
					d0 = (uint16_t)(0u - d0);
				io_write16(boss + 0x50u, io_read16(boss + 0x50u) + d0);
				io_write8(boss + 0xBu, io_read8(boss + 0xBu) ^ 0x10u);
				boss_group_spawn_projectile(boss, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
				return;
			}
		}
	}
}

/* Decrements the group's timer and, when it reaches one, sets the state and clears the object slots. */
void decrement_group_timer(uint32_t group, uint32_t *p_count, uint32_t *p_end_address)
{
	uint16_t t1 = 0;

	t1 = io_read16(group + 0x32u);
	io_write16(group + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(group + 0x34u, 0x20u);
	io_write8(group + 0x35u, 4u);
	set_object_priority_flags(group);
	clear_object_slots(group, p_count, p_end_address);
}

/* Spawns a boss group and updates the state byte when the boss's timer at offset 0x7C drops below zero. */
void boss_group_check_jump(uint32_t boss, uint32_t *p_state, uint32_t *p_count, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_object_slot, uint32_t *p_source_data_2)
{
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x7Cu);
	*p_state = (*p_state & ~0xFFFFu) | t1;
	r65 = *p_state;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	*p_state = 0x2Au;
	r65 = 0x2Au;
	spawn_boss_group_plain(boss, p_state, p_count, p_sprite_index, p_sprite_flags, p_count_3, p_active_flag, p_source_data, p_object_slot, p_source_data_2);
	io_write8(boss + 0x35u, 1u);
}

/* Decrements the timer at offset 0x32 by one; when it reaches zero it resets the timer to 64 and
   increments a byte counter at offset 0x35. */
void decrement_timer_wrap_counter(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x32u, 0x40u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
}

/* Decrements the boss's spawn timer and, when it reaches one, spawns a follow-up group and clears the
   boss's object slots. */
void advance_boss_countdown_spawn_group(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x32u);
	io_write16(boss + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	spawn_boss_group_with_direction(boss, p_sprite_attributes, p_count_3, &ignored);
	*p_sprite_index = 0x21u;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored, &carry);
	io_write16(boss + 0x94u, 0x40u);
	io_write16(boss + 0x90u, 0x40u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	clear_object_slots(boss, p_count, p_object_slot);
}

/* Clears the group state when the group's active flag at offset 0x17 is zero. */
void group_clear_when_inactive(uint32_t group, uint32_t *p_player_index, uint32_t *p_member_count, uint32_t *p_end_address)
{
	uint32_t carry = 0;

	if (io_read8(group + 0x17u) == 0u)
		clear_group_state(group, p_player_index, p_member_count, p_end_address, &carry);
}

/* When the boss's timer has expired, clamps it, reads the scroll offset, and spawns a group facing right
   if the threshold is reached. */
void boss_spawn_group_on_timer(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	if ((int16_t)io_read16(boss + 0x7Cu) >= 0)
		return;
	clamp_object_timer(boss);
	*p_scroll_offset = (*p_scroll_offset & ~0xFFFFu) | io_read16(boss + 0x54u);
	r65 = *p_scroll_offset;
	if (io_read16(boss + 0xE0u) < (uint16_t)*p_scroll_offset)
	{
		return;
	}
	io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
	boss_spawn_group_facing_right(boss, p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_object_slot, p_source_data, p_source_data_2, p_end_address);
}

/* Clears the boss's velocities, spawns a first group then a facing-right group, and advances the boss's
   state counter. */
void boss_spawn_group_facing_right(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_active_flag, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(boss + 0x7Au, 0u);
	io_write16(boss + 0x78u, 0u);
	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x10u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xC0Au);
	*p_sprite_index = (uint8_t)(0x3Au + io_read8(boss + 0xD4u));
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_object_slot);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, p_active_flag, p_source_data, p_source_data_2, p_object_slot, &carry);
}

/* Resets the 16-bit field at offset 0x50 to 16 when it drops below 16, and clears all bits except bit 4
   of the byte at offset 2. */
void reset_timer_to_minimum(uint32_t object)
{
	if (io_read16(object + 0x50u) < 0x10u)
	{
		io_write16(object + 0x50u, 0x10u);
		io_write8(object + 2u, io_read8(object + 2u) & 0x10u);
	}
}

/* When the boss's timer has expired, clamps it and spawns a group facing right with a projectile if the
   threshold is reached. */
void boss_spawn_group_with_thrown_item(uint32_t boss, uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_projectile_type, uint32_t *p_screen_y, uint32_t *p_object_slot, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t projectile_type = *p_projectile_type;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0x54u);
		r65 = scroll_offset;
		if ((uint16_t)scroll_offset <= io_read16(boss + 0xE0u))
		{
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			io_write16(boss + 0x7Au, 0xFFF0u);
			io_write8(boss + 0x35u, 0xFu);
			scroll_offset = 0x49u;
			boss_spawn_group_with_projectile(boss, &scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, &projectile_type, p_screen_y, p_object_slot, p_source_data, p_source_data_2, p_end_address);
		}
	}
	*p_scroll_offset = scroll_offset;
	*p_projectile_type = (*p_projectile_type & 0xFFFF0000u) | (projectile_type & 0xFFFFu);
}

/* Spawns a boss group facing right with a projectile type B, clears the boss's object slots, and returns
   the updated threshold. */
void boss_spawn_group_with_projectile(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_screen_y, uint32_t *p_count, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint32_t threshold = *p_threshold;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(boss + 0x7Eu, 0u);
	io_write16(boss + 0x7Cu, 0u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0xC0Au);
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x10u);
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_screen_y, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_screen_y, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &carry);
	spawn_boss_projectile_type_b(boss, p_sprite_flags, p_sprite_attributes, &threshold, p_screen_y, &ignored_2, &ignored_5);
	clear_object_slots(boss, p_count, p_object_slot);
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
}

/* Reads the boss's scroll position and either updates the group's scroll or spawns a group with scroll
   when the offset exceeds the threshold. */
void boss_spawn_group_on_scroll(uint32_t *p_scroll_offset, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint16_t t1 = 0;

	t1 = io_read16(*p_boss + 0x78u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		r65 = scroll_offset;
		*p_scroll_offset = scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_boss, p_end_address);
		return;
	}
	if ((int16_t)io_read16(*p_boss + 0x78u) < 0)
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
	if ((uint16_t)scroll_offset >= 0x11u)
	{
		r65 = scroll_offset;
		*p_scroll_offset = scroll_offset;
		update_group_scroll_position(p_scroll_offset, p_group, p_boss, p_end_address);
		return;
	}
	scroll_offset = 0x53u;
	*p_scroll_offset = scroll_offset;
	boss_spawn_group_with_scroll(p_scroll_offset, p_sprite_index, p_animation_link, p_sprite_flags, p_count_3, p_group, p_boss, p_source_data, p_source_data_2, p_end_address);
}

/* Spawns a boss group facing right with hidden flags, clears its projectile, then updates the group's
   scroll position. */
void boss_spawn_group_with_scroll(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t group = *p_group;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write8(group + 3u, io_read8(group + 3u) | 0x80u);
	io_write8(group + 0x83u, io_read8(group + 0x83u) | 0x80u);
	io_write8(group + 0x103u, io_read8(group + 0x103u) | 0x80u);
	boss_spawn_first_group(group, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	boss_group_spawn_facing_right(group, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored_2, p_source_data, p_source_data_2, &ignored_5, &carry);
	clear_projectile_object(group);
	*p_group = group;
	update_group_scroll_position(p_sprite_index, p_scroll_offset, p_group, p_end_address);
}

/* Clears the group's object slots, applies its speed offset, and clears its sub-object state when the
   group is past the scroll threshold. */
void update_group_scroll_position(uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_group, uint32_t *p_end_address)
{
	uint32_t group = *p_group;
	uint32_t carry = 0;

	clear_object_slots(group, p_scroll_offset, p_end_address);
	*p_scroll_offset = apply_group_speed_offset(*p_scroll_offset, group);
	if (io_read16(group + 0x50u) < 0x70u)
	{
		if (group == SPRITE_RAM + 0x1C80u || group == SPRITE_RAM + 0x1F80u || group == SPRITE_RAM + 0x2280u || group == SPRITE_RAM + 0x2580u)
			clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
		else
		{
			group -= 0x100u;
			clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
		}
	}
	*p_group = group;
}

/* Checks the boss's entry-group scroll threshold and either advances the group's scroll position or
   spawns a new group when the threshold is reached. */
void check_boss_group_scroll_threshold(uint32_t *p_scroll_offset, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_threshold, uint32_t *p_count_3, uint32_t *p_group, uint32_t *p_boss, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_end_address)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t threshold = *p_threshold;
	uint32_t boss = *p_boss;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 0x30u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xECu);
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0xE1u);
	if ((uint16_t)scroll_offset >= 2u)
	{
		scroll_offset = (scroll_offset & ~0xFFFFu) | io_read16(boss + 0xECu);
		scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 0x2Cu);
		if ((uint16_t)scroll_offset >= 2u)
			spawn_boss_entry_group(boss, &scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, &threshold, p_count_3, p_source_data, p_source_data_2, &ignored);
	}
	t1 = io_read16(boss + 0x78u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		r65 = scroll_offset;
		update_group_scroll_position(&scroll_offset, p_group, &boss, p_end_address);
	}
	else
	{
		if ((int16_t)io_read16(boss + 0x78u) < 0)
			scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(0u - scroll_offset);
		if ((uint16_t)scroll_offset >= 0x11u)
		{
			r65 = scroll_offset;
			update_group_scroll_position(&scroll_offset, p_group, &boss, p_end_address);
		}
		else
		{
			io_write8(boss + 0x203u, io_read8(boss + 0x203u) | 0x80u);
			io_write8(boss + 0x283u, io_read8(boss + 0x283u) | 0x80u);
			io_write8(boss + 0x303u, io_read8(boss + 0x303u) | 0x80u);
			scroll_offset = 0x60u;
			boss_spawn_group_with_scroll(&scroll_offset, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_group, &boss, p_source_data, p_source_data_2, p_end_address);
		}
	}
	*p_scroll_offset = scroll_offset;
	*p_threshold = (*p_threshold & 0xFFFF0000u) | (threshold & 0xFFFFu);
	*p_boss = boss;
}

/* Clamps the boss's timer and spawns a group facing left with a mount if the mount flag is set. */
void boss_spawn_group_with_mount(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	clamp_object_timer(boss);
	if ((io_read8(boss + 0x37u) & 0x40u) != 0u)
		boss_spawn_group_with_horse(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_d6, p_sound_number, p_source_data, p_source_data_2, p_object_slot);
}

/* Spawns a boss group facing left with a mount, sets the spawn timer and plays a sound. */
void boss_spawn_group_with_horse(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_d6, uint32_t *p_sound_number, uint32_t *p_source_data, uint32_t *p_source_data_2, uint32_t *p_object_slot)
{
	uint16_t d0 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	clear_object_velocities(boss);
	d0 = (uint16_t)(io_read16(boss + 0xAEu) + 1u);
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + d0);
	io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) - d0);
	sprite_index = 0x22u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	count = 0x5Bu;
	r65 = 0x5Bu;
	boss_group_spawn_facing_left(boss, &count, p_animation_link, p_sprite_flags, p_sprite_attributes, p_d6, &ignored_2, p_source_data, p_source_data_2, &ignored_5);
	set_default_mount_scale(boss, p_sprite_index, p_object_slot);
	io_write16(boss + 0x32u, 0x40u);
	*p_sound_number = 0xBu;
	*p_object_slot = queue_or_play_sound((uint8_t)*p_sound_number, *p_object_slot);
	io_write8(boss + 0x35u, 9u);
}

/* Decrements the group's countdown timer and, when it reaches zero, clears the group's object slots and
   resets its state. */
void clear_group_on_timer_expiry(uint32_t group, uint32_t *p_player_index, uint32_t *p_scroll_offset, uint32_t *p_end_address)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(group + 0x34u);
	io_write8(group + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	clear_object_slots(group, &ignored, &ignored_2);
	clear_group_state(group, p_player_index, p_scroll_offset, p_end_address, &carry);
}

/* Clears seven 128-byte object slots starting from the pointer stored at offset 0x1C of the object,
   zeroing fields at offsets 0, 2, 6, 0x22 and 0x60 in each slot. */
void clear_object_slots(uint32_t object, uint32_t *p_count, uint32_t *p_end_address)
{
	uint32_t count = 0, end_address = 0;
	uint16_t t1 = 0;

	end_address = io_read32(object + 0x1Cu);
	count = 7u;
	do
	{
		mem_write16(end_address, 0u);
		mem_write16(end_address + 2u, 0u);
		mem_write16(end_address + 0x60u, 0u);
		mem_write16(end_address + 6u, 0u);
		mem_write8(end_address + 0x22u, 0u);
		end_address += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_end_address = end_address;
}

/* Clears the boss's movement flags, looks up its animation state in the jump table, and dispatches to
   the matching boss or horse rider state handler. */
void dispatch_boss_rider_state(uint16_t speed_byte, uint32_t scroll_base, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object, uint32_t *p_object_slot)
{
	uint32_t jump_target = 0;

	io_write8(*p_object + 0x37u, io_read8(*p_object + 0x37u) & 0xCFu);
	io_write8(*p_object + 0x32u, 0u);
	*p_animation_link = IN_PAGE(*p_animation_link, io_read8(*p_object + 0x35u));
	*p_animation_link = LINKED(*p_animation_link, *p_animation_link & 0xFFu);
	*p_animation_link = LINKED(*p_animation_link, (uint16_t)(*p_animation_link << 2));
	jump_target = code_table_0569fa[(uint16_t)*p_animation_link / 4u];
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
		boss_rider_prepare_group(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case boss_rider_update_state_ADDRESS:
		boss_rider_update_state(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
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
		countdown_set_state_spawn(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case countdown_clear_flags_advance_ADDRESS:
		countdown_clear_flags_advance(p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case spawn_boss_rider_with_random_ADDRESS:
		spawn_boss_rider_with_random(speed_byte, *p_object, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_object_slot);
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
		spawn_boss_rider_entry(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case update_boss_rider_scroll_ADDRESS:
		update_boss_rider_scroll(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
		return;
	case run_object_countdown_handler_ADDRESS:
		run_object_countdown_handler(speed_byte, scroll_base, p_animation_link, p_sprite_flags, p_sprite_index, p_sprite_attributes, p_source_data, p_object, p_object_slot);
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

/* Resets the horse rider's animations, toggles its combat flag, then aims toward the player and spawns a
   rider group. */
void horse_rider_aim_and_spawn_group(uint32_t horse_rider, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags_2, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	uint32_t d5 = 0;

	horse_rider_reset_animations(horse_rider);
	toggle_object_flag_bit(horse_rider);
	io_write16(horse_rider + 0x36u, io_read16(horse_rider + 0x36u) & 0x3FFFu);
	boss_aim_and_spawn_rider_group(horse_rider, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_flags_2, &d5, p_object_slot);
	*p_carry_state = (*p_carry_state & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Resets the boss's velocities and state, reads its screen position, then aims and spawns a rider group
   toward the player. */
void boss_aim_and_spawn_rider_group(uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	io_write8(boss + 0x38u, 2u);
	io_write8(boss + 0xE4u, io_read8(boss + 6u));
	io_write8(boss + 6u, 4u);
	clear_object_velocities(boss);
	io_write8(boss + 0x60u, 0u);
	io_write8(boss + 0x6Cu, 0u);
	read_object_screen_position(boss, &d6, &d7, &ignored);
	boss_aim_and_spawn_group(d6, d7, boss, p_facing, p_animation_link, p_sprite_flags, p_sprite_attributes, &d5, p_object_slot);
	*p_speed = (*p_speed & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

/* Computes the sprite angle quadrant from the x and y components, sets the boss's direction vector at
   full speed, and spawns a group with the resulting facing. */
void boss_aim_and_spawn_group(uint32_t x_component, uint32_t y_component, uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_object_slot)
{
	uint32_t direction = *p_direction;
	uint16_t d5 = 0;
	uint32_t ignored = 0, object = 0;

	x_component = (x_component & ~0xFFu) | (r82 & 0xFFu);
	compute_sprite_angle_quadrant(&ignored, &x_component, &y_component);
	d5 = 0x200u;
	r79 = 0x200u;
	direction = (direction & ~0xFFFFu) | (uint16_t)y_component;
	object = boss;
	set_sprite_direction_vector((uint8_t)direction, d5, object);
	boss_spawn_group_set_facing(boss, p_facing, p_animation_link, p_sprite_flags, &direction, p_object_slot);
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Spawns a boss group facing right, then sets the boss's facing direction based on its horizontal
   velocity. */
void boss_spawn_group_set_facing(uint32_t boss, uint32_t *p_facing, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t facing = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x26u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(boss, &ignored_6, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	facing = 0u;
	if ((int16_t)io_read16(boss + 0x78u) < 0)
		facing = 0x10u;
	io_write8(boss + 0xBu, facing);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_facing = facing;
}

/* Toggles the flag at offset 0x43 of a sub-object pointed to by offset 0xDC, setting it when bits in the
   parent's flags at offset 0x27 change. */
void toggle_object_flag_bit(uint32_t object)
{
	uint32_t a5 = 0;

	a5 = io_read32(object + 0xDCu);
	if (mem_read8(a5 + 0x43u) == 0u)
	{
		if ((io_read8(object + 0x27u) & 2u) != 0u)
			mem_write8(a5 + 0x43u, 1u);
		return;
	}
	if ((io_read8(object + 0x27u) & 1u) == 0u)
		return;
	mem_write8(a5 + 0x43u, 0u);
}

/* Spawns a boss group and mounts the boss on a horse when its screen position is within range, copying
   the horse's coordinates. */
void boss_group_mount_horse(uint32_t boss, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_sprite_flags, uint32_t *p_sprite_index, uint32_t *p_screen_data, uint32_t *p_source_data_2)
{
	uint32_t sprite_index = *p_sprite_index;
	uint16_t screen_data = (uint16_t)*p_screen_data;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, screen_data_2 = 0, y_position = 0;
	uint32_t stack = 0;

	read_object_screen_position(boss, &ignored, &y_position, &screen_data_2);
	if ((uint16_t)(y_position + 3u) >= 7u)
		return;
	stack = screen_data_2;
	*p_count = 0x153u;
	r65 = 0x153u;
	spawn_boss_group_plain(boss, p_count, p_count_2, &ignored_2, &sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2);
	boss_group_spawn_facing_right(boss, &ignored_6, p_sprite_flags, &sprite_index, &ignored, &ignored_3, &ignored_4, &ignored_5, p_source_data_2, &carry);
	a5 = stack;
	check_group_slot_state(boss, p_count, &carry);
	sprite_index = (sprite_index & ~0xFFFFu) | mem_read16(a5 + 0x50u);
	io_write16(boss + 0x50u, sprite_index);
	io_write16(boss + 0x52u, 0u);
	screen_data = mem_read16(a5 + 0x54u);
	r79 = screen_data;
	io_write16(boss + 0x54u, screen_data);
	io_write16(boss + 0x56u, 0u);
	clear_object_velocities(boss);
	mem_write8(a5 + 0x42u, 1u);
	io_write8(boss + 6u, 2u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = sprite_index;
	*p_screen_data = (*p_screen_data & 0xFFFF0000u) | screen_data;
}

/* Reads the object's current screen position from its video data and returns the pixel offsets to the
   scroll position. */
void read_object_screen_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_screen_data)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t screen_data = 0;

	screen_data = io_read32(object + 0xDCu);
	x_position = (uint16_t)(mem_read16(screen_data + 0x50u) - io_read16(object + 0x50u));
	r82 = x_position;
	y_position = (uint16_t)(mem_read16(screen_data + 0x54u) - io_read16(object + 0x54u));
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_screen_data = screen_data;
}

/* Sets up the boss's entrance fight: spawns rider groups or follow-up waves depending on the sub-state,
   configures the boss's timer and facing, and spawns rider variants. */
void boss_enter_stage_fight(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t a5 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	a5 = io_read32(boss + 0xDCu);
	if (mem_read8(a5 + 0x31u) != 5u)
		return;
	io_write8(boss + 0xBu, 0u);
	if (mem_read8(a5 + 0x43u) != 0u)
	{
		if (unk_104300 != 2u)
		{
			spawn_rider_group_phase_four(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
			return;
		}
		*p_sprite_index = 0x27u;
		boss_spawn_first_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
		io_write8(boss + 0x34u, 0x10u);
		io_write16(boss + 0x7Cu, 0xFF00u);
		io_write8(boss + 0x35u, 3u);
		mem_write8(io_read32(boss + 0xDCu) + 0x42u, 1u);
		io_write8(boss + 6u, 4u);
		return;
	}
	count = 0xA5u;
	r65 = 0xA5u;
	spawn_boss_group_plain(boss, &count, p_animation_link, &ignored_5, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
	*p_sprite_index = 0x28u;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6, &carry);
	io_write8(boss + 0x35u, 0xBu);
	if (unk_104300 == 2u)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 8u);
		mem_write8(io_read32(boss + 0xDCu) + 0x42u, 1u);
		io_write8(boss + 6u, 4u);
	}
	if ((io_read8(boss + 0x27u) & 2u) != 0u)
	{
		mem_write8(io_read32(boss + 0xDCu) + 0x43u, 2u);
		spawn_boss_rider_third(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_boss_rider_variant(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a boss group facing right at sprite word 0x29, sets phase to 4, and spawns a rider (third
   variant if a flag is set). */
void spawn_rider_group_phase_four(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	sprite_index = 0x29u;
	boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &carry);
	io_write8(boss + 0x35u, 4u);
	if ((io_read8(boss + 0x27u) & 1u) != 0u)
	{
		mem_write8(io_read32(boss + 0xDCu) + 0x43u, 2u);
		spawn_boss_rider_third(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
		return;
	}
	spawn_boss_rider(boss, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Decrements the boss's countdown timer and when it reaches one, clears the timer and spawns a rider
   group at phase four. */
void boss_countdown_spawn_riders(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write16(boss + 0x7Cu, 0u);
	spawn_rider_group_phase_four(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_spawned_object);
}

/* Spawns a first group at sprite word 0x2A and a follow-up group at 0x2B, then advances the rider phase
   counter. */
void spawn_followup_group_phase_five(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	*p_sprite_index = 0x2Au;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_sprite_index = 0x2Bu;
	boss_spawn_followup_group(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_spawned_object, &carry);
	io_write8(boss + 0x34u, 0x2Cu);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Decrements the rider phase counter; when it reaches one, spawns a new boss group and advances the
   phase, otherwise loads horse rider sprites. */
void advance_rider_phase(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_data = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		d1 = 0u;
		d2 = 0x10u;
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0xECu);
		if ((uint16_t)sprite_index != 0xAEu)
			d2 = (uint8_t)(d2 + 1u);
		stack_8 = d1;
		stack = d2;
		horse_rider_load_sprites(boss, &sprite_index, &sprite_count, &ignored_4, &sprite_data, p_source_data);
		*p_animation_link = stack_8;
		d2 = (uint16_t)stack;
		io_write16(sprite_data + 0x58u, *p_animation_link);
		io_write16(sprite_data + 0x5Au, d2);
		r70 = (r70 & ~0xFFu) | d2;
	}
	else
	{
		sprite_index = 0x2Cu;
		boss_spawn_first_group(boss, &sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		boss_group_spawn_facing_right(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
		if (io_read8(boss + 0x20u) >= 2u)
			io_write8(boss + 0x35u, 7u);
		else
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
	*p_sprite_index = sprite_index;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Spawns a boss group facing right at sprite word 0x2D and sets the phase counter to 9. */
void spawn_rider_group_phase_nine(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(boss + 0xAu) != 0u)
		return;
	*p_sprite_index = 0x2Du;
	boss_spawn_first_group(boss, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	boss_group_spawn_facing_right(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write8(boss + 0x35u, 9u);
}

/* Spawns a projectile or a horse depending on the boss state, incrementing the animation frame and
   setting the horse state on success. */
void boss_spawn_projectile_or_horse(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_spawn_result)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;

	if (io_read8(boss + 0x20u) == 3u)
	{
		if (io_read16(boss + 0xECu) == 0xB4u && io_read8(boss + 0xAu) == 1u)
		{
			spawn_boss_projectile_slot(boss, &sprite_index, p_sprite_flags, p_spawn_result, &carry);
			if (carry == 0u)
				io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
	}
	else if (io_read8(boss + 0xAu) == 0u)
	{
		spawn_boss_horse(boss, &sprite_index, p_sprite_flags, p_spawn_result, &carry);
		if (carry == 0u)
		{
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
			io_write8(boss + 0x34u, 0x2Cu);
		}
	}
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Decrements the horse rider's timer and, when it reaches one, spawns the first and right-facing boss
   groups and sets the next state. */
void boss_horse_rider_timer_tick(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(horse_rider + 0x20u) == 3u)
	{
		if (io_read8(horse_rider + 0xAu) != 0u)
			return;
		boss_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_sprite_index = 0x2Du;
	boss_spawn_first_group(horse_rider, p_sprite_index, p_animation_link, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
	boss_group_spawn_facing_right(horse_rider, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	io_write8(horse_rider + 0x35u, 9u);
}

/* Spawns a death explosion for the boss when its phase reaches the final stage, incrementing the
   explosion counter. */
void boss_spawn_death_explosion(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_explosion_slot)
{
	uint32_t sprite_index = *p_sprite_index;

	if (io_read16(boss + 0xECu) != 0xB9u || io_read8(boss + 0xAu) != 1u)
		return;
	spawn_boss_explosion(boss, &sprite_index, p_sprite_flags, p_explosion_slot);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* Calls the horse rider enter routine when the horse rider is not already active. */
void boss_horse_rider_enter_check(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	if (io_read8(horse_rider + 0xAu) == 0u)
		boss_horse_rider_enter(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Sets the horse rider's state, marks its wave entry, and spawns it with scroll based on the wave's
   direction. */
void boss_horse_rider_enter(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t a5 = 0;

	io_write8(horse_rider + 0x35u, 0xCu);
	a5 = io_read32(horse_rider + 0xDCu);
	mem_write8(a5 + 0x42u, 1u);
	*p_sprite_index = 2u;
	if (mem_read8(a5 + 0x43u) != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Advances the state, initialises a wave batch from the child script, marks the wave entry, and spawns
   the horse rider with scroll. */
void boss_horse_rider_reinforce(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_object_slot)
{
	uint32_t extend = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, table_address = 0;

	if (io_read8(horse_rider + 0x17u) != 0u)
		return;
	io_write8(horse_rider + 0x35u, io_read8(horse_rider + 0x35u) + 1u);
	table_address = child_script_0682ce_ADDRESS;
	initialise_wave_batch(horse_rider, table_address, &ignored, &ignored_2, p_sprite_attributes, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &extend);
	a5 = io_read32(horse_rider + 0xDCu);
	mem_write8(a5 + 0x42u, 2u);
	*p_sprite_index = 3u;
	if (mem_read8(a5 + 0x43u) != 2u)
	{
		horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
		return;
	}
	*p_sprite_index = 1u;
	horse_rider_enter_with_scroll(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, p_object_slot);
}

/* Resets the horse rider's animations, spawns its first group, then spawns a group facing right and sets
   the vertical scroll offset. */
void horse_rider_enter_with_scroll(uint32_t horse_rider, uint32_t *p_action_index, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_carry_state, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, sprite_index = 0;

	horse_rider_leave_mount(horse_rider, p_action_index, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_carry_state, &ignored, &ignored_2, p_object_slot);
	clear_or_flag_group_slot(horse_rider);
	horse_rider_reset_animations(horse_rider);
	sprite_index = 0x27u;
	boss_spawn_first_group(horse_rider, &sprite_index, p_sprite_index, &ignored_3, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot);
	boss_group_spawn_facing_right(horse_rider, p_action_index, p_sprite_attributes, p_sprite_flags, &ignored_4, &ignored_5, &ignored, &ignored_2, p_object_slot, &carry);
	io_write8(horse_rider + 6u, 4u);
	io_write16(horse_rider + 0x7Cu, 0xFE00u);
}

/* Fetches the scroll layer tile line for the boss; on success resets the boss's combat state, velocities
   and animation, then spawns its group with facing and sets the default direction. */
void spawn_rider_boss(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_spawned_object)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0;

	scroll_offset = 0u;
	r84 = 0u;
	d7 = 0xFFDFu;
	*p_sprite_index = 0u;
	fetch_scroll_line_full_scroll_layer(boss, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_tile_offset, &scroll_offset, &d7, &ignored, p_spawned_object, &carry);
	if (carry)
	{
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + d7);
		clear_object_velocities(boss);
		carry = reset_object_combat_state(boss);
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0x2Cu, 0u);
		io_write16(boss + 0x22u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x178u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
		io_write8(boss + 0x12u, 0u);
		io_write8(boss + 0x6Cu, 1u);
		set_sprite_priority_flags(boss);
		io_write8(boss + 0x31u, 3u);
		io_write8(boss + 0x35u, 0u);
		io_write8(boss + 6u, io_read8(boss + 0xE4u));
		boss_spawn_with_facing(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_spawned_object);
		set_object_default_direction(boss);
	}
}

/* Sets the object's facing direction to right and its animation frame to the default start. */
void set_object_default_direction(uint32_t object)
{
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xCCu, 0x40u);
	io_write8(object + 0x25u, 2u);
}

/* Spawns the boss's wave groups based on the timer at offset 0x7C: when zero it spawns with flip, when
   negative it clamps the timer and may spawn a mirrored group and reinitialize position. */
void boss_spawn_wave_by_timer(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(boss + 0x7Cu) == 0u)
	{
		sprite_index = 0x12E00CCu;
		r65 = 0x12E00CCu;
		spawn_boss_group_with_flip(boss, &sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
		spawn_boss_group_with_position(boss, &sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	}
	else if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_timer(boss);
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x54u);
		t1 = io_read16(boss + 0xE0u);
		t2 = sprite_index;
		sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(t2 - t1);
		if (t2 <= t1)
		{
			sprite_index = (sprite_index & ~0xFFFFu) | 0x513Eu;
			boss_spawn_group_mirrored(boss, &sprite_index, p_animation_link, p_sprite_attributes, p_spawned_object);
			sprite_index = 0x1120101u;
			r65 = 0x1120101u;
			boss_group_spawn_with_direction(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object, &carry);
			io_write16(boss + 0x54u, io_read16(boss + 0xE0u));
			set_object_default_direction(boss);
			initialize_object_position(boss);
		}
	}
	*p_sprite_index = sprite_index;
}

/* Spawns a boss group at a computed scroll offset, selecting the script table based on the object's
   facing direction, then initializes its position. */
void spawn_boss_group_with_offset(uint32_t object, uint32_t *p_scroll_offset, uint32_t *p_boss_index, uint32_t *p_count_2, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_source_data)
{
	uint32_t boss_index = *p_boss_index;
	uint32_t carry = 0;
	uint32_t a1 = 0, d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	d0 = (uint16_t)(io_read16(object + 0xECu) - 0xCDu);
	if (d0 >= 8u)
	{
		d0 = (uint16_t)(d0 - 0x51u);
		if (d0 >= 8u)
			d0 = (uint16_t)(d0 - 0x11u);
	}
	boss_index = (boss_index & ~0xFFFFu) | 0xCDu;
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		boss_index = (boss_index & ~0xFFFFu) | 0x12Fu;
	d0 = (uint16_t)(d0 + boss_index);
	r65 = d0;
	stack = boss_index;
	r67 = io_read8(object + 0xAu);
	spawn_boss_group(object, &d0, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	d0 = 0x1120101u;
	r65 = 0x1120101u;
	boss_group_spawn_with_direction(object, &d0, &ignored_6, p_count_2, p_sprite_attributes, &ignored_2, p_active_flag, &ignored_4, p_source_data_2, p_source_data, &carry);
	d1 = stack;
	d0 = (d0 & ~0xFFFFu) | io_read16(object + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - d1);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	a1 = 0x66188u;
	if ((io_read8(object + 0x27u) & 2u) != 0u)
		a1 = steve_scripts_81_ADDRESS;
	io_write32(object + 0x48u, a1 + (uint16_t)d0);
	initialize_object_position(object);
	*p_scroll_offset = d0;
	*p_boss_index = d1;
}

/* Initializes the object's screen position from a lookup table based on its type, sets its scroll
   boundary, and resets animation and movement state. */
void initialize_object_position(uint32_t object)
{
	uint16_t d0 = 0, d1 = 0;

	d0 = data_0682d6[io_read8(object + 0x20u) & 3u];
	io_write16(object + 0xE0u, d0);
	d1 = 0x200u;
	if (d0 < io_read16(object + 0x50u))
		d1 = 0xFE00u;
	io_write16(object + 0x78u, d1);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write16(object + 0xD4u, 0u);
	io_write8(object + 0xE5u, 0u);
	io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	io_write8(object + 0x12u, 0u);
	io_write16(object + 0x22u, io_read16(object + 0x22u) & 0xB3FDu);
	r67 = 0u;
}

/* Spawns a boss duel if the duel flag is set, otherwise checks the rider's vertical distance and
   advances the phase when close. */
void check_rider_duel_or_advance(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;

	if ((int8_t)unk_10611E < 0)
		spawn_boss_duel(boss, &sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_source_data);
	else
	{
		sprite_index = (sprite_index & ~0xFFFFu) | io_read16(boss + 0x50u);
		sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(sprite_index - io_read16(boss + 0xE0u));
		sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(sprite_index + 2u);
		if ((uint16_t)sprite_index < 4u)
		{
			io_write16(boss + 0x78u, 0u);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
	}
	*p_sprite_index = sprite_index;
}

/* Spawns a boss duel if the duel flag is set, otherwise does nothing. */
void spawn_duel_if_flagged(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if ((int8_t)unk_10611E < 0)
		spawn_boss_duel(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_source_data);
}

/* Spawns the boss and its duel partner facing each other, sets their scripts, positions, velocities, and
   combat state for the one-on-one confrontation. */
void spawn_boss_duel(uint32_t boss, uint32_t *p_state_word, uint32_t *p_direction_word, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t state_word = *p_state_word;
	uint32_t direction_word = *p_direction_word;
	uint32_t carry = 0;
	uint32_t a0 = 0, a1 = 0, d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write16(boss + 0x1ECu, io_read16(boss + 0xECu));
	io_write8(boss + 0x3Bu, 1u);
	state_word = (state_word & ~0xFFFFu) | io_read16(boss + 0xECu);
	state_word = (state_word & ~0xFFFFu) | (uint16_t)(state_word - 0xCDu);
	if ((uint16_t)state_word >= 8u)
	{
		state_word = (state_word & ~0xFFFFu) | (uint16_t)(state_word - 0x51u);
		if ((uint16_t)state_word >= 8u)
			state_word = (state_word & ~0xFFFFu) | (uint16_t)(state_word - 0x11u);
	}
	state_word = (state_word & ~0xFFFFu) | (uint16_t)(state_word + 0x137u);
	r65 = state_word;
	direction_word = (direction_word & ~0xFFu) | io_read8(boss + 0xAu);
	direction_word = direction_word & ~0xFF00u;
	r67 = direction_word;
	spawn_boss_group(boss, &state_word, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	boss_group_spawn_facing_right(boss, &d0, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	d0 = (d0 & ~0xFFFFu) | io_read16(boss + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x137u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	io_write32(boss + 0x48u, steve_scripts_82_ADDRESS + (uint16_t)d0);
	io_write16(boss + 0x78u, 0x600u);
	io_write16(boss + 0xD4u, 0u);
	io_write8(boss + 0xE5u, 0u);
	io_write8(boss + 0x35u, 0x10u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0xB3F5u);
	carry = reset_object_combat_state(boss);
	a1 = boss + 0x100u;
	io_write8(a1 + 0x3Bu, 3u);
	io_write16(a1 + 0x22u, io_read16(boss + 0x22u));
	io_write8(a1 + 0x35u, 0x11u);
	io_write16(a1 + 2u, io_read16(boss + 2u));
	io_write8(a1 + 6u, 0x20u);
	io_write16(a1 + 0x10u, io_read16(boss + 0x10u));
	io_write16(a1 + 0x14u, io_read16(boss + 0x14u));
	io_write8(a1 + 0x38u, io_read8(boss + 0x38u));
	io_write32(a1 + 0x4Cu, io_read32(boss + 0x4Cu));
	io_write32(a1 + 0xA4u, io_read32(boss + 0xA4u));
	io_write8(a1 + 0x20u, io_read8(boss + 0x20u));
	io_write8(a1 + 0x2Du, io_read8(boss + 0x2Du));
	io_write8(boss + 0x2Cu, 0u);
	apply_position_offset_table(d0, direction_word, boss, a1);
	io_write16(a1 + 0x78u, 0x180u);
	io_write16(a1 + 0x7Au, 0u);
	io_write16(a1 + 0x7Cu, 0x400u);
	io_write16(a1 + 0x7Eu, 0xFFC0u);
	io_write16(a1 + 0xAEu, 0xFFDFu);
	io_write16(a1 + 0xB0u, 8u);
	a0 = a1;
	d0 = 0x14u;
	r65 = 0x14u;
	spawn_boss_group_plain(a0, &d0, &ignored_6, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	select_boss_group_facing_direction(a0, &d0, &d1, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	io_write8(a0 + 0xBu, 0u);
	set_object_default_direction(a0);
	*p_state_word = d0;
	*p_direction_word = d1;
}

/* Spawns a boss group facing right when the object's timer exceeds a threshold, resets the explosion
   state, and clears the group count. */
void spawn_boss_group_facing_right(uint32_t object, uint32_t *p_sprite_index, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read16(object + 0x50u) < 0x1DCu)
		return;
	io_write16(object + 0x78u, 0u);
	count = 0x153u;
	r65 = 0x153u;
	spawn_boss_group_plain(object, &count, p_count_2, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
	boss_group_spawn_facing_right(object, p_sprite_index, p_count_3, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	clear_explosion_object(object);
}

/* Updates the horse rider group's speed, and when its timer expires spawns the rider facing right,
   clears velocities, and advances the animation state. */
void update_horse_rider_group(uint32_t horse_rider, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_tile_offset, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, scroll_offset = 0;

	update_group_speed(horse_rider);
	if ((int16_t)io_read16(horse_rider + 0x7Cu) >= 0)
		return;
	clamp_object_timer(horse_rider);
	scroll_offset = 0u;
	d7 = io_read16(horse_rider + 0xAEu);
	*p_state_word &= ~0xFFu;
	fetch_scroll_line_full_scroll_layer(horse_rider, p_state_word, p_sprite_flags, p_sprite_attributes, p_tile_offset, &scroll_offset, &d7, &ignored, p_source_data, &carry);
	if (carry == 0u)
	{
		return;
	}
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + d7);
	horse_rider_spawn_facing_right(horse_rider, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored, p_source_data);
	io_write8(horse_rider + 0x2Cu, 0u);
	io_write8(horse_rider + 0x34u, 2u);
	io_write8(horse_rider + 0x35u, io_read8(horse_rider + 0x35u) + 1u);
	clear_object_velocities(horse_rider);
	io_write16(horse_rider + 0xD4u, 0u);
	io_write8(horse_rider + 0xE5u, 0u);
	io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
}

/* Updates the group speed, decrements the boss's countdown timer, and when it reaches one spawns the
   next boss group with facing and advances the sub-state. */
void boss_update_and_spawn_next(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawned_object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	update_group_speed(boss);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	boss_spawn_with_facing(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x93FDu);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
}

/* Updates the group speed and when the parent's timer is zero, moves the boss pointer back one object
   slot, resets its state and flags, and spawns a new boss group with facing. */
void boss_respawn_from_parent(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_boss, uint32_t *p_spawned_object)
{
	uint32_t boss = *p_boss;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_group_speed(boss);
	if (io_read16(boss - 0x88u) != 0u)
		return;
	boss -= 0x100u;
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x81u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x68Bu);
	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0x3FFFu);
	io_write8(boss + 6u, 0x20u);
	io_write8(boss + 0x3Bu, 5u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	io_write32(boss + 0x50u, io_read32(boss + 0x150u));
	io_write32(boss + 0x54u, io_read32(boss + 0x154u));
	boss_spawn_with_facing(boss, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_spawned_object);
	io_write8(boss + 0x35u, 0x2Du);
	*p_boss = boss;
}

/* Sets the boss's position and facing, then spawns its first and follow-up sprite groups and advances
   its state counter. */
void spawn_boss_group_positioned(uint16_t direction_word, uint32_t boss, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t next_state = *p_next_state;
	uint32_t carry = 0;
	uint32_t direction_flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write16(boss + 0xACu, (direction_word & ~0xFFu) | (r82 & 0xFFu));
	next_state = (next_state & ~0xFFFFu) | 0x200u;
	direction_flags = 0u;
	if ((int16_t)io_read16(boss + 0x50u) >= 0 && (uint16_t)((direction_word & ~0xFFu) | (r82 & 0xFFu)) < io_read16(boss + 0x50u))
	{
		next_state = (next_state & ~0xFFFFu) | (uint16_t)(0u - next_state);
		direction_flags = 0x10u;
	}
	io_write16(boss + 0x78u, next_state);
	io_write8(boss + 0xBu, direction_flags);
	next_state = (next_state & ~0xFFFFu) | 0xAu;
	boss_spawn_first_group(boss, &next_state, &direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	next_state = (next_state & ~0xFFFFu) | 9u;
	if (io_read8(boss + 0x20u) == 3u && unk_104300 == 4u && io_read8(boss + 0xCDu) != 0u)
		next_state = (next_state & ~0xFFFFu) | 0x77u;
	boss_spawn_followup_group(boss, &next_state, &direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	io_write8(boss + 0x35u, 0x14u);
	*p_next_state = next_state;
	*p_direction_flags = direction_flags;
}

/* Checks the horse rider's vertical range and, when close enough, triggers a combat entrance with
   facing. */
void check_rider_vertical_entry(uint32_t horse_rider, uint32_t *p_vertical_result, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_object_slot)
{
	uint32_t carry = 0;

	check_vertical_range(horse_rider, p_vertical_result, &carry);
	if (carry)
		boss_rider_enter_with_combat(horse_rider, p_vertical_result, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_object_slot);
}

/* Sets the object's scroll base position from a type-specific table, choosing between two tables based
   on the game state. */
void set_object_scroll_base(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_position_table)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t position_table = 0;

	position_table = data_0682de_ADDRESS;
	if (unk_104300 == 6u)
		position_table = data_0682fe_ADDRESS;
	position_table += (uint16_t)((uint32_t)io_read8(object + 0x20u) << 3);
	x_position = DATA16(position_table);
	io_write16(object + 0x50u, x_position);
	position_table += 2u;
	y_position = DATA16(position_table);
	io_write16(object + 0x54u, y_position);
	position_table += 2u;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | y_position;
	*p_position_table = position_table;
}

/* Fetches a scroll line for the background layer using the object's direction flag to determine scroll
   direction, returning a carry result. */
void fetch_scroll_line_with_direction(uint32_t object, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_tile_pattern_table, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d6 = 0, ignored = 0, scroll_flags = 0, tile_position = 0;

	d6 = 8u;
	r84 = 8u;
	if ((io_read8(object + 0xBu) & 0x10u) != 0u)
		d6 = (uint16_t)(0u - d6);
	tile_position = io_read16(object + 0xAEu);
	scroll_flags = 0u;
	fetch_scroll_line_full_scroll_layer(object, &scroll_flags, p_tile_index, p_tile_offset, p_scroll_offset, &d6, &tile_position, &ignored, p_tile_pattern_table, &carry);
	if (carry)
	{
		carry = (uint8_t)*p_tile_index < 3u;
		if ((uint8_t)*p_tile_index == 3u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_carry = carry;
}

/* Applies the group's per-frame speed offset to the group position using a zero base offset. */
void update_group_speed(uint32_t group)
{
	apply_group_speed_offset(0u, group);
}

/* Clamps the horse rider's x position to the target and, when the rider has reached it, triggers a
   combat entrance. */
void check_rider_horizontal_entry(uint32_t horse_rider, uint32_t *p_x_position, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_flags, uint32_t *p_object_slot)
{
	uint16_t t1 = 0;

	t1 = io_read16(horse_rider + 0x54u);
	*p_x_position = (*p_x_position & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0 || (uint16_t)*p_x_position < io_read16(horse_rider + 0xACu))
	{
		return;
	}
	io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0xACu));
	boss_rider_enter_with_combat(horse_rider, p_x_position, p_sprite_index, p_sprite_attributes, p_sprite_flags, p_object_slot);
}

/* Resets the horse rider's animations and velocities, optionally resets its combat state, spawns it with
   facing, and starts a camera move when entering in combat mode. */
void boss_rider_enter_with_combat(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data_2)
{
	uint32_t carry = 0;
	uint32_t axis_config = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	horse_rider_reset_animations(boss);
	clear_object_velocities(boss);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x80u);
	if (unk_104318 != 0u)
		carry = reset_object_combat_state(boss);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data_2);
	set_object_facing_direction(boss);
	if (unk_104318 == 0u)
	{
		io_write8(boss + 0x6Cu, 1u);
		set_sprite_priority_flags(boss);
		boss_init_and_spawn(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data_2);
		return;
	}
	io_write8(boss + 0x34u, 1u);
	if (io_read8(boss + 0x35u) != 0x2Cu && unk_104300 == 1u && (uint16_t)(unk_106036 >> 16u) < 0x1480u)
	{
		io_write8(boss + 0x34u, 0x30u);
		axis_config = unk_106119_ADDRESS;
		unk_106119 &= ~2u;
		start_camera_axis_move(axis_config);
		horse_rider_reset_animations(boss);
	}
	io_write8(boss + 0x35u, 0x16u);
}

/* Unused: Sets the object's state byte to combat mode and calls boss_rider_enter_with_combat to spawn
   the boss rider. */
void unreached_057458(uint32_t spawn_param, uint32_t boss)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	mem_write8(boss + 0x35u, 0x2Cu);
	boss_rider_enter_with_combat(boss, &ignored, &ignored_2, &ignored_3, &spawn_param, &ignored_4);
}

/* Reads the object's facing flag and sets its animation direction and frame offset accordingly. */
void set_object_facing_direction(uint32_t object)
{
	uint8_t d0 = 0, d1 = 0;

	d0 = io_read8(object + 0xBu) & 0x10u;
	io_write8(object + 0x25u, (d0 >> 2) + 2u);
	d1 = (uint8_t)(((uint32_t)d0 << 3) + 0x40u);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xCCu, d1);
}

/* Decrements the boss group spawn counter and when it reaches zero spawns the next boss group from the
   direction table and advances the state counter. */
void decrement_group_spawn_counter(uint32_t boss, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	spawn_mounted_boss_group_facing(boss, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 2u);
}

/* Reads a direction and spawn data from a global table indexed by the object's facing direction, then
   spawns the boss group with those parameters. */
void spawn_mounted_boss_group_facing(uint32_t object, uint32_t *p_sprite_index, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_active_flag, uint32_t *p_source_data_2, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	a1 = read_global_direction_index();
	d0 = (uint16_t)((io_read8(object + 0x20u) & 3u) << 3);
	a1 += d0;
	d1 = mem_read8(a1);
	a1++;
	io_write8(object + 0xBu, mem_read8(a1 + 1u + d0));
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xCCu, d1);
	io_write8(object + 0x25u, d1 >> 5);
	io_write8(object + 0xBu, mem_read8(a1));
	a1++;
	d0_2 = mem_read16(a1);
	r65 = d0_2;
	stack = a1 + 2u;
	spawn_boss_group_plain(object, &d0_2, &ignored, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, p_source_data);
	*p_sprite_index = mem_read32(stack);
	r65 = *p_sprite_index;
	boss_group_spawn_with_direction(object, p_sprite_index, p_count_2, p_count_3, p_sprite_attributes, &ignored_3, p_active_flag, &ignored_5, p_source_data_2, p_source_data, &carry);
}

/* Resets a counter or timer value on the object to zero. */
void reset_object_counter(void)
{
}

/* Unused: Reads a spawn count from a global table based on the object's facing direction and spawns a
   boss group with zeroed member count. */
void unreached_0574d6(uint32_t sprite_attributes, uint32_t object)
{
	uint32_t a1 = 0, d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	a1 = read_global_direction_index();
	d0 = mem_read16(a1 + 2u + (uint16_t)((mem_read8(object + 0x20u) & 3u) << 2));
	r65 = d0;
	spawn_boss_group_plain(object, &d0, &ignored, &ignored_2, &sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
}

/* Returns the current global direction index from the shared direction table. */
uint32_t read_global_direction_index(void)
{
	uint32_t a1 = 0;

	a1 = data_06831e[unk_104300];
	return a1;
}

/* Spawns the boss rider with boss_rider_simple_spawn only when the boss spawn flag is not yet set. */
void spawn_boss_rider_if_needed(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	if (unk_104318 == 0u)
		boss_rider_simple_spawn(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data);
}

/* Resets the horse rider's animations, marks it active, and spawns its sprite group. */
void boss_rider_simple_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	io_write8(boss + 0x6Cu, 1u);
	horse_rider_reset_animations(boss);
	boss_init_and_spawn(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Resets the boss's facing, sprite and state fields, sets its facing direction, then spawns its sprite
   group. */
void boss_init_and_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss + 0x31u, 3u);
	io_write8(boss + 0x6Cu, 1u);
	io_write8(boss + 0x35u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x178u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
	io_write8(boss + 0x12u, 0u);
	set_object_facing_direction(boss);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	io_write16(boss + 0xB0u, 8u);
}

/* Reads the boss's scroll-base position, computes the aim vector toward the scroll target, and spawns a
   group aimed at it. */
void boss_rider_aim_at_scroll_position(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_object_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t y_position = (uint16_t)*p_y_position;
	uint16_t d6 = 0, d7 = 0;
	uint32_t d5 = 0, d5_2 = 0, position_table = 0;

	if (unk_1060AD == 0u)
		return;
	unk_10611E = 0u;
	io_write8(boss + 2u, io_read8(boss + 2u) | 0x81u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & ~0x60Bu);
	io_write8(boss + 0x35u, 0x14u);
	io_write8(boss + 6u, 0x20u);
	io_write8(boss + 0x3Bu, 5u);
	io_write16(boss + 0x68u, 0u);
	io_write16(boss + 0x6Au, 0u);
	set_object_scroll_base(boss, &x_position, &d5, &position_table);
	d6 = mem_read16(position_table);
	d7 = mem_read16(position_table + 2u);
	io_write16(boss + 0xACu, d7);
	x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position + 0x10u);
	d6 = (uint16_t)(d6 + 0x10u - x_position);
	r82 = d6;
	d7 = (uint16_t)(d7 + 0x10u - (d5 + 0x10u));
	boss_aim_and_spawn_group(d6, d7, boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, &x_position, &d5_2, p_object_slot);
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
}

/* Clears the boss's byte at offset 0x2C, spawns its sprite group, then increments the byte at offset
   0x35. */
void boss_respawn_clear_flag(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss + 0x2Cu, 0u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* An empty function body that performs no operation. */
void skip_rider_state_noop(void)
{
}

/* Reads the global rider source address and spawns the boss's sprite group with facing based on that
   source. */
void boss_spawn_with_rider_source(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t rider_source = 0;

	rider_source = unk_106158;
	spawn_boss_group_facing(boss, rider_source, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Compares the rider source position against the boss to determine facing, then spawns the boss's first
   and follow-up sprite groups. */
void spawn_boss_group_facing(uint32_t boss, uint32_t rider_source, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t carry = 0;
	uint16_t d0 = 0, d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, sprite_index = 0;

	d0 = 0x180u;
	direction_flags &= ~0xFFu;
	d2 = mem_read16(rider_source + 0x50u);
	r70 = d2;
	if (d2 < io_read16(boss + 0x50u))
	{
		d0 = (uint16_t)(0u - d0);
		direction_flags |= 0x10u;
	}
	io_write16(boss + 0x78u, d0);
	io_write8(boss + 0xBu, direction_flags);
	sprite_index = 0x61u;
	boss_spawn_first_group(boss, &sprite_index, &direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_next_state = 0x24u;
	boss_spawn_followup_group(boss, p_next_state, &direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot, &carry);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_direction_flags = direction_flags;
}

/* Spawns a boss group facing right when the object is within five pixels of a target position, adjusting
   the object's position and resetting its state. */
void spawn_boss_group_on_approach(uint32_t object, uint32_t *p_scroll_offset, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t scroll_offset = *p_scroll_offset;
	uint32_t carry = 0;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	a1 = unk_106158;
	scroll_offset = (scroll_offset & ~0xFFFFu) | mem_read16(a1 + 0x50u);
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - io_read16(object + 0x50u));
	scroll_offset = (scroll_offset & ~0xFFFFu) | (uint16_t)(scroll_offset - 4u);
	if ((uint16_t)scroll_offset < 5u)
	{
		io_write16(object + 0x50u, mem_read16(a1 + 0x50u) - 8u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 0x10u);
		io_write8(object + 0x34u, 0x10u);
		io_write16(object + 0x78u, 0u);
		io_write8(object + 0xBu, 0u);
		count = 0x21u;
		r65 = 0x21u;
		spawn_boss_group_plain(object, &count, p_count_2, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		boss_group_spawn_facing_right(object, &scroll_offset, p_count_3, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
	*p_scroll_offset = scroll_offset;
}

/* Decrements the boss countdown and when it reaches one, spawns a plain group and the follow-up group,
   plays a sound, and advances the state. */
void spawn_boss_group_on_countdown(uint32_t boss, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sound_data)
{
	uint32_t carry = 0;
	uint8_t sound_byte = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	count = 0x154u;
	r65 = 0x154u;
	spawn_boss_group_plain(boss, &count, p_direction_flags, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_next_state = 0x59u;
	boss_spawn_followup_group(boss, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_sound_data, &carry);
	sound_byte = 0x43u;
	*p_sound_data = queue_or_play_sound(sound_byte, *p_sound_data);
	io_write8(boss + 0x34u, 0x4Eu);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
}

/* Decrements the horse rider's countdown at offset 0x34 and when it reaches one loads its sprites,
   spawns a boss group facing left, and sets the spawn state byte at offset 0x35. */
void horse_rider_countdown_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_flags, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_sprite_index, uint32_t *p_source_data)
{
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(horse_rider + 0x34u);
	io_write8(horse_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	horse_rider_load_sprites(horse_rider, &sprite_flags, &sprite_index, &ignored, &ignored_2, p_source_data);
	sprite_flags = (sprite_flags & ~0xFFFFu) | 0x155u;
	r65 = sprite_flags;
	boss_group_spawn_facing_left(horse_rider, &sprite_flags, p_spawn_flags, p_spawn_data_1, p_spawn_data_2, &ignored_3, &ignored_4, &ignored, &ignored_2, p_source_data);
	mem_write8(unk_106158 + 0x42u, 1u);
	io_write8(horse_rider + 0x35u, io_read8(horse_rider + 0x35u) + 1u);
	*p_sprite_flags = sprite_flags;
	*p_sprite_index = (*p_sprite_index & 0xFFFF0000u) | (sprite_index & 0xFFFFu);
}

/* If the rider source is in state five, loads the horse rider sprites, spawns the follow-up group, plays
   a sound, and advances the state. */
void spawn_boss_rider_group(uint32_t boss, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 0x31u) != 5u)
		return;
	horse_rider_load_sprites(boss, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_next_state = 0x59u;
	boss_spawn_followup_group(boss, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_object_slot, &carry);
	io_write8(boss + 0xACu, 2u);
	io_write8(boss + 0x34u, 0x42u);
	sound_byte = 0x44u;
	*p_object_slot = queue_or_play_sound(sound_byte, *p_object_slot);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Counts down a timer on the boss; when it expires, either spawns the boss group and resets the timer or
   plays a sound, loads horse rider sprites, and spawns a follow-up group. */
void boss_rider_transition_timer(uint32_t boss, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	t2 = io_read8(boss + 0xACu);
	io_write8(boss + 0xACu, t2 - 1u);
	if (t2 == 1u)
	{
		mem_write8(unk_106158 + 0x42u, 1u);
		boss_spawn_with_facing(boss, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_source_data);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x10u);
		io_write8(boss + 0x34u, 0x10u);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		return;
	}
	io_write8(boss + 0x34u, 0x54u);
	sound_byte = 0x45u;
	queue_or_play_sound(sound_byte, *p_source_data);
	horse_rider_load_sprites(boss, &ignored, &sprite_count, &ignored_2, &ignored_3, &ignored_4);
	*p_next_state = 0x59u;
	boss_spawn_followup_group(boss, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_source_data, &carry);
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Decrements the object's byte at offset 0x34, and when it reaches one sets a global flag and the
   object's byte at offset 0x35 to 0x1B. */
void decrement_object_counter(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		mem_write8(unk_106158 + 0x42u, 1u);
		io_write8(object + 0x35u, 0x1Bu);
	}
}

/* Checks whether the boss has moved past a position threshold; if so, stores the value and sets a state,
   otherwise spawns the boss's sprite group with facing. */
void boss_position_check_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t table_pointer = 0;

	check_object_position_threshold(boss, &table_pointer, &carry);
	if (carry)
	{
		io_write32(boss + 0xDCu, table_pointer);
		io_write8(boss + 0x35u, 0x25u);
		return;
	}
	spawn_boss_group_facing(boss, table_pointer, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, p_source_data);
}

/* Checks the group's position against a threshold and, when within range, updates the position and sets
   the state. */
void check_group_position_threshold(uint32_t group)
{
	uint32_t carry = 0;
	uint32_t table_pointer = 0;

	check_object_position_threshold(group, &table_pointer, &carry);
	if (carry)
	{
		io_write32(group + 0xDCu, table_pointer);
		io_write8(group + 0x35u, 0x25u);
	}
}

/* Reads the object's word at offset 0x50, compares it against the global table entry at the same offset,
   and sets the carry flag when the difference is within the threshold range. */
void check_object_position_threshold(uint32_t object, uint32_t *p_table_pointer, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_table_pointer = unk_10615C;
	carry = (uint16_t)(mem_read16(*p_table_pointer + 0x50u) - io_read16(object + 0x50u) + 0x20u) < 0x40u;
	*p_carry = carry;
}

/* Increments the object's byte at offset 0x35 when the referenced sub-object's byte at offset 0x31
   equals one. */
void advance_boss_rider_timer(uint32_t object)
{
	if (mem_read8(io_read32(object + 0xDCu) + 0x31u) == 1u)
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
}

/* Calls the boss rider's attack handler, clears its velocities, and sets its state byte to the attack
   phase. */
void enter_boss_rider_attack_state(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	boss_stage_enter_left(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write8(boss + 0x35u, 0x2Bu);
}

/* Runs the horse rider countdown check and sets a default y position when the boss state counter is not
   yet at the expected value. */
void update_boss_rider_countdown(uint32_t boss, uint32_t *p_next_state, uint32_t *p_y_position, uint32_t *p_sprite_data, uint32_t *p_sprite_flags, uint32_t *p_sound_data)
{
	uint32_t ignored = 0, ignored_2 = 0;

	horse_rider_countdown_check(boss, p_next_state, p_y_position, p_sprite_data, p_sprite_flags, &ignored, &ignored_2, p_sound_data);
	if (io_read8(boss + 0x35u) != 0x2Au)
		io_write16(boss + 0x7Eu, 0xFFC0u);
}

/* Runs the common horse rider update and timer, then resets the state to the spawn value when it reaches
   three. */
void horse_rider_step(uint32_t *p_sprite_index, uint32_t *p_animation_link, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_horse_rider, uint32_t *p_object_slot)
{
	uint32_t horse_rider = *p_horse_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	r65 = *p_sprite_index;
	update_boss_scroll_layer(p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &horse_rider, &ignored_3, &ignored_4, p_object_slot, &carry);
	step_horse_rider_timer(horse_rider, p_sprite_index, p_animation_link, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_4, p_object_slot);
	if (io_read8(horse_rider + 0x35u) == 3u)
		io_write8(horse_rider + 0x35u, 0x2Cu);
	*p_horse_rider = horse_rider;
}

/* Counts down a timer on the boss; when it expires, spawns the boss's sprite group and resets its
   facing, state byte, and word at offset 0x22. */
void boss_countdown_spawn_reset(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	io_write8(boss + 0x35u, 0x1Cu);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x93FDu);
}

/* Initializes the boss rider's sprite scroll, spawns its sprite groups, computes the facing and vertical
   offset for its entrance, and sets its animation state. */
void boss_rider_prepare_group(uint32_t source_data, uint32_t tile_data_table, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_boss_rider, uint32_t *p_object_slot)
{
	uint32_t direction_flags = *p_direction_flags;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, scroll_flags = 0, scroll_offset = 0;

	io_write16(boss_rider + 0x36u, io_read16(boss_rider + 0x36u) & 0x3FFFu);
	run_horse_rider_action_step(tile_data_table, &direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &source_data, &boss_rider, p_object_slot);
	io_write8(boss_rider + 0xBu, 0u);
	io_write8(boss_rider + 0x25u, 2u);
	io_write8(boss_rider + 0x26u, 0x40u);
	io_write8(boss_rider + 0xCCu, 0x40u);
	if ((io_read8(boss_rider + 0x23u) & 0x80u) == 0u)
	{
		carry = advance_sprite_scroll(boss_rider);
		direction_flags = 0u;
		boss_spawn_first_group(boss_rider, &direction_flags, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_object_slot);
		if (io_read8(boss_rider + 0x2Cu) == 0u)
		{
			direction_flags = 0x24u;
			boss_spawn_followup_group(boss_rider, &direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot, &carry);
		}
		else if (io_read8(boss_rider + 0x17u) == 0xFFu)
		{
			io_write8(boss_rider + 0x75u, 8u);
			boss_spawn_and_next_wave(boss_rider, &direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot, &carry);
		}
		else
			spawn_boss_group_with_position(boss_rider, &direction_flags, &sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &tile_data_table, p_object_slot);
	}
	compute_direction_table_values(boss_rider, &direction_flags, &d6);
	r65 = direction_flags;
	io_write16(boss_rider + 0xACu, d6);
	if ((int16_t)io_read16(boss_rider + 0x50u) < 0)
	{
		direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)(((direction_flags & ~0xFF00u) | (r65 & 0xFF00u)) + 0x100u);
		r65 = direction_flags;
	}
	else
	{
		direction_flags = (direction_flags & ~0xFFFFu) | 0x180u;
		r65 = direction_flags;
		d6 = (uint16_t)(d6 - io_read16(boss_rider + 0x50u) + 2u);
		if (d6 >= 5u)
		{
			if ((int16_t)(d6 - 5u) < 0)
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)(direction_flags - 0x100u);
				r65 = direction_flags;
			}
			else
			{
				direction_flags = (direction_flags & ~0xFFFFu) | (uint16_t)(((direction_flags & ~0xFF00u) | (r65 & 0xFF00u)) + 0x100u);
				r65 = direction_flags;
			}
		}
	}
	io_write16(boss_rider + 0x78u, direction_flags);
	io_write8(boss_rider + 0x35u, io_read8(boss_rider + 0x35u) + 1u);
	io_write8(boss_rider + 0x12u, 3u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) | 0x8080u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDEFEu);
	if ((io_read8(boss_rider + 0x36u) & 0x10u) != 0u)
	{
		boss_rider_attack_state(&direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &boss_rider, p_object_slot);
		io_write16(boss_rider + 0x78u, io_read16(boss_rider + 0x78u) + 0x100u);
	}
	else
	{
		scroll_offset = 0u;
		r84 = 0u;
		d7 = io_read16(boss_rider + 0xAEu);
		scroll_flags = 0u;
		fetch_scroll_line_full_scroll_layer(boss_rider, &scroll_flags, &sprite_count, p_sprite_attributes, p_source_data_2, &scroll_offset, &d7, &tile_data_table, p_object_slot, &carry);
		if (carry)
		{
			io_write16(boss_rider + 0x54u, io_read16(boss_rider + 0x54u) + d7);
			sprite_count = sprite_count & ~0xF0u;
			if ((uint8_t)sprite_count == 1u)
				io_write8(boss_rider + 0x7Cu, io_read8(boss_rider + 0x78u));
		}
		sprite_count = (sprite_count & ~0xFF00u) | (r74 & 0xFF00u);
		direction_flags = set_object_direction_and_size((uint16_t)sprite_count, boss_rider);
	}
	*p_direction_flags = direction_flags;
	*p_sprite_count = sprite_count;
	*p_boss_rider = boss_rider;
}

/* Processes the boss rider's scroll and vertical position to spawn riders or transition to an attack
   state when the rider is off-screen. */
void boss_rider_update_state(uint32_t source_data, uint32_t tile_data_table, uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_boss_rider, uint32_t *p_object_slot)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t d7 = 0, scroll_offset = 0;

	run_horse_rider_action_step(tile_data_table, p_direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &source_data, &boss_rider, p_object_slot);
	io_write16(boss_rider + 0x7Cu, 0u);
	scroll_offset = 8u;
	r84 = 8u;
	d7 = io_read16(boss_rider + 0xAEu);
	*p_direction_flags &= ~0xFFu;
	fetch_scroll_line_full_scroll_layer(boss_rider, p_direction_flags, &sprite_count, p_sprite_attributes, p_source_data_2, &scroll_offset, &d7, &tile_data_table, p_object_slot, &carry);
	if (carry == 0u)
		boss_rider_attack_state(p_direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &boss_rider, p_object_slot);
	else
	{
		sprite_count = sprite_count & ~0xF0u;
		if ((uint8_t)sprite_count == 3u)
			boss_rider_attack_state(p_direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &boss_rider, p_object_slot);
		else
		{
			io_write16(boss_rider + 0x54u, io_read16(boss_rider + 0x54u) + d7);
			if ((uint8_t)sprite_count == 1u)
				io_write8(boss_rider + 0x7Cu, io_read8(boss_rider + 0x78u));
			sprite_count = (sprite_count & ~0xFF00u) | (r74 & 0xFF00u);
			*p_direction_flags = set_object_direction_and_size((uint16_t)sprite_count, boss_rider);
			horse_rider_load_and_spawn(boss_rider, p_direction_flags, &sprite_count, p_sprite_attributes, p_source_data_2, p_object_slot);
			check_vertical_range(boss_rider, p_direction_flags, &carry);
			if (carry)
			{
				io_write16(boss_rider + 0x78u, 0x180u);
				if (io_read16(boss_rider + 0x7Cu) != 0u)
					io_write16(boss_rider + 0x7Cu, io_read16(boss_rider + 0x78u));
			}
			if (unk_1060AD != 0u)
			{
				unk_10611E = 0u;
				spawn_rider_attack_group(p_direction_flags, p_sprite_index, &sprite_count, p_sprite_attributes, p_source_data_2, &boss_rider, p_object_slot);
			}
		}
	}
	*p_sprite_count = sprite_count;
	*p_boss_rider = boss_rider;
}

/* Spawns the boss rider's attack sprite group at the stored position and advances the rider to the next
   state. */
void spawn_rider_attack_group(uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_boss_rider, uint32_t *p_object_slot)
{
	uint32_t boss_rider = *p_boss_rider;
	uint16_t d6 = 0;

	d6 = io_read16(boss_rider + 0xACu);
	r82 = d6;
	spawn_boss_group_positioned(d6, boss_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot);
	io_write8(boss_rider + 0x35u, 0x2Fu);
	*p_boss_rider = boss_rider;
	update_boss_rider_combat(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, p_boss_rider, p_object_slot);
}

/* Executes the boss rider's attack logic, updates its animation, and sets the rider's facing and state
   for the attack sequence. */
void boss_rider_attack_state(uint32_t *p_direction_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data_2, uint32_t *p_boss_rider, uint32_t *p_object_slot)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	update_boss_scroll_layer(p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_source_data_2, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_object_slot, &carry);
	update_boss_rider_attack(boss_rider, p_direction_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, p_object_slot);
	io_write16(boss_rider + 0x78u, 0x100u);
	io_write8(boss_rider + 0x35u, 0x31u);
	*p_boss_rider = boss_rider;
}

/* Loads the horse rider's sprite sequence, selects the script for the rider's character, and spawns the
   boss group. */
void horse_rider_load_and_spawn(uint32_t horse_rider, uint32_t *p_sprite_index, uint32_t *p_count, uint32_t *p_count_3, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t sprite_count = *p_sprite_count;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t a1 = 0, a2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (io_read8(horse_rider + 0x75u) == 0u)
	{
		horse_rider_load_sprites(horse_rider, &sprite_index, &sprite_count, &ignored, &ignored_2, p_source_data);
		sprite_index = LINKED(sprite_index, io_read16(horse_rider + 0xECu));
		sprite_index = LINKED(sprite_index, (uint16_t)(sprite_index - 5u));
		if ((uint8_t)sprite_index < 6u)
		{
			a1 = data_06837e_ADDRESS;
			a2 = steve_scripts_36_ADDRESS;
			if (io_read8(horse_rider + 0x20u) == 2u && (io_read8(horse_rider + 0x27u) & 2u) != 0u)
			{
				a1 = data_06838a_ADDRESS;
				a2 = bob_scripts_37_ADDRESS;
			}
			d2 = (uint16_t)(sprite_index + 1u);
			if (d2 == 6u)
				d2 = 0u;
			d2 = (uint16_t)((uint32_t)d2 << 2);
			r70 = d2;
			io_write32(horse_rider + 0xC8u, a2 + (int16_t)d2);
			sprite_index = LINKED(sprite_index, (uint16_t)(sprite_index << 1));
			sprite_index = LINKED(sprite_index, DATA16(a1 + (int16_t)sprite_index));
			r65 = sprite_index;
			r67 = io_read8(horse_rider + 0xAu);
			spawn_boss_group_continuation(horse_rider, &sprite_index, p_count, p_count_3, &ignored_3, &ignored_4, &ignored, &ignored_2, p_source_data, &carry);
		}
	}
	*p_sprite_index = sprite_index;
	*p_sprite_count = (*p_sprite_count & 0xFFFF0000u) | (sprite_count & 0xFFFFu);
}

/* Extracts the direction from the object's byte at offset 0x20 and uses it to index a direction table,
   placing the two resulting values into the low words of the output parameters. */
void compute_direction_table_values(uint32_t object, uint32_t *p_x_result, uint32_t *p_y_result)
{
	uint16_t x_result = 0, y_result = 0;

	x_result = (uint16_t)((io_read8(object + 0x20u) & 3u) << 2);
	y_result = mem_read16(TABLE32(data_067a16, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2)) + x_result);
	*p_x_result = (*p_x_result & 0xFFFF0000u) | x_result;
	*p_y_result = (*p_y_result & 0xFFFF0000u) | y_result;
}

/* Updates the boss rider each frame, entering combat when close or otherwise adjusting speed, fetching
   the scroll line, and dispatching its attack. */
void update_boss_rider_combat(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t speed = *p_speed;
	uint32_t facing = *p_facing;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint16_t d6 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	check_vertical_range(boss_rider, &speed, &carry);
	if (carry)
		boss_rider_enter_with_combat(boss_rider, &speed, &facing, p_tile_index, p_tile_offset, p_source_data);
	else
	{
		if (io_read16(boss_rider + 0x78u) == 0u)
		{
			d6 = io_read16(boss_rider + 0xACu);
			speed = (speed & ~0xFFFFu) | 0x200u;
			facing = 0u;
			if ((int16_t)io_read16(boss_rider + 0x50u) >= 0 && d6 < io_read16(boss_rider + 0x50u))
			{
				speed = (speed & ~0xFFFFu) | (uint16_t)(0u - speed);
				facing = 0x10u;
			}
			io_write16(boss_rider + 0x78u, speed);
			io_write8(boss_rider + 0xBu, facing);
		}
		fetch_scroll_line_with_direction(boss_rider, p_tile_index, p_tile_offset, p_scroll_offset, p_source_data, &carry);
		if (carry == 0u)
		{
			r65 = speed;
			update_boss_scroll_layer(&speed, &facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
			update_boss_rider_attack(boss_rider, &speed, &facing, p_tile_index, p_tile_offset, p_source_data);
			speed = (speed & ~0xFFFFu) | 0x200u;
			if ((io_read8(boss_rider + 0xBu) & 0x10u) != 0u)
				speed = (speed & ~0xFFFFu) | (uint16_t)(0u - speed);
			io_write16(boss_rider + 0x78u, speed);
			io_write8(boss_rider + 0x35u, 0x34u);
		}
	}
	*p_speed = speed;
	*p_facing = facing;
	*p_boss_rider = boss_rider;
}

/* Decrements the boss rider's frame counter at offset 0x34 and when it reaches one, advances the state
   byte and spawns the rider group. */
void countdown_then_spawn_riders(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint8_t t1 = 0;

	t1 = io_read8(boss_rider + 0x34u);
	io_write8(boss_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss_rider + 0x35u, io_read8(boss_rider + 0x35u) + 1u);
	*p_boss_rider = boss_rider;
	spawn_riders_and_advance(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_boss_rider, p_source_data);
}

/* Resets the boss rider's animation and speed fields, plays a sound effect, then spawns the group of
   riders through the group spawner. */
void spawn_riders_and_advance(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint8_t sound_byte = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	r65 = speed;
	update_boss_scroll_layer(&ignored, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored_2, &ignored_3, &boss_rider, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0xDFFFu);
	io_write16(boss_rider + 0x78u, io_read16(boss_rider + 0xB2u));
	io_write16(boss_rider + 0x7Cu, io_read16(boss_rider + 0xB4u));
	io_write16(boss_rider + 0x7Eu, 0xFFC0u);
	io_write16(boss_rider + 0xB6u, io_read16(boss_rider + 0x36u));
	sound_byte = 0x1Cu;
	*p_source_data = queue_or_play_sound(sound_byte, *p_source_data);
	*p_speed = d0;
	boss_group_spawner(boss_rider, p_speed, p_facing, p_tile_index, p_tile_offset, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	*p_boss_rider = boss_rider;
}

/* Updates the boss rider's timer, clamping it when negative, and when the flag at offset 0x37 is set,
   advances the state and spawns a new rider. */
void update_rider_timer_and_spawn(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	r65 = *p_speed;
	update_boss_scroll_layer(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
	if ((int16_t)io_read16(boss_rider + 0x7Cu) < 0)
	{
		clamp_object_timer(boss_rider);
		if ((io_read8(boss_rider + 0x37u) & 0x40u) != 0u)
		{
			io_write8(boss_rider + 0x35u, io_read8(boss_rider + 0x35u) + 1u);
			horse_rider_adjust_speed(ignored_2, boss_rider);
			spawn_horse_rider_with_sound(boss_rider, p_speed, p_facing, p_tile_index, p_tile_offset, p_source_data);
		}
	}
	*p_boss_rider = boss_rider;
}

/* Spawns a horse rider group facing right, clears velocities, sets the spawn counter and animation
   flags, and plays a sound effect. */
void spawn_horse_rider_with_sound(uint32_t horse_rider, uint32_t *p_state_word, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint8_t sound_byte = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	horse_rider_spawn_facing_right(horse_rider, p_state_word, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored, &ignored_2, p_source_data);
	io_write8(horse_rider + 0x34u, 2u);
	clear_object_velocities(horse_rider);
	io_write16(horse_rider + 0xD4u, 0u);
	io_write8(horse_rider + 0xE5u, 0u);
	io_write8(horse_rider + 0xFu, 0u);
	io_write16(horse_rider + 0xB6u, io_read16(horse_rider + 0x36u));
	io_write16(horse_rider + 0x22u, io_read16(horse_rider + 0x22u) | 0x2000u);
	sound_byte = 0x10u;
	*p_source_data = queue_or_play_sound(sound_byte, *p_source_data);
}

/* Decrements the boss rider's counter and when it reaches one, sets the state byte to 0x2D, clears
   velocity, resets speed, and calls the next handler. */
void countdown_set_state_spawn(uint16_t sound_number, uint32_t unused_data, uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint8_t t1 = 0;

	t1 = io_read8(boss_rider + 0x34u);
	io_write8(boss_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss_rider + 0x35u, 0x2Du);
	io_write8(boss_rider + 0x12u, 0u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0x927Du);
	io_write16(boss_rider + 0x78u, 0x180u);
	*p_boss_rider = boss_rider;
	boss_rider_prepare_group(sound_number, unused_data, p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_boss_rider, p_source_data);
}

/* Decrements the boss rider's counter and when it reaches one, clears the flag at offset 0x12, resets
   animation flags, and advances to the next state handler. */
void countdown_clear_flags_advance(uint32_t *p_speed, uint32_t *p_facing, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint8_t t1 = 0;

	t1 = io_read8(boss_rider + 0x34u);
	io_write8(boss_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss_rider + 0x12u, 0u);
	io_write16(boss_rider + 0x22u, io_read16(boss_rider + 0x22u) & 0x927Du);
	*p_boss_rider = boss_rider;
	spawn_rider_attack_group(p_speed, p_facing, p_tile_index, p_tile_offset, p_scroll_offset, p_boss_rider, p_source_data);
}

/* If the rider source is in state 0xFC, generates a random side, spawns a plain group, and then spawns
   the appropriate boss rider variant based on the random result. */
void spawn_boss_rider_with_random(uint32_t random_seed, uint32_t boss, uint32_t *p_next_state, uint32_t *p_direction_flags, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_object_slot)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	a1 = io_read32(boss + 0xDCu);
	if (mem_read8(a1 + 0x31u) == 0xFCu)
	{
		stack = a1;
		check_group_slot_state(boss, &ignored, &carry);
		a1 = stack;
		d0 = 0xAu;
		if ((mem_read8(a1 + 0x26u) & 0x80u) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(boss + 0x50u, mem_read16(a1 + 0x50u) + d0);
		random_seed = generate_random_seed(random_seed);
		random_seed = (random_seed & 0x20u) >> 5;
		if ((io_read8(boss + 0x27u) & shl32(1u, (int)(random_seed))) != 0u)
			random_seed = random_seed ^ 1u;
		mem_write8(a1 + 0x43u, random_seed);
		stack = random_seed;
		count = 0x157u;
		r65 = 0x157u;
		spawn_boss_group_plain(boss, &count, p_direction_flags, &ignored_2, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		*p_next_state = 0x5Au;
		boss_spawn_followup_group(boss, p_next_state, p_direction_flags, p_sprite_flags, p_sprite_attributes, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &carry);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		d7 = (uint8_t)stack;
		if ((io_read8(boss + 0x27u) & shl32(1u, (int)(d7))) != 0u)
		{
			mem_write8(io_read32(boss + 0xDCu) + 0x43u, 2u);
			spawn_boss_rider_third(boss, p_sprite_flags, p_sprite_attributes, p_object_slot);
		}
		else if (d7 == 0u)
			spawn_boss_rider(boss, p_sprite_flags, p_sprite_attributes, p_object_slot);
		else
			spawn_boss_rider_variant(boss, p_sprite_flags, p_sprite_attributes, p_object_slot);
	}
}

/* Initializes and spawns the boss rider when it has not yet spawned, resetting its combat state, facing,
   and sprite group. */
void initialize_boss_rider_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_param, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, dismount_type = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(boss + 0x17u) != 0u)
		return;
	a1 = io_read32(boss + 0xDCu);
	mem_write8(a1 + 0x42u, 1u);
	dismount_type = 2u;
	if (mem_read8(a1 + 0x43u) != 0u)
	{
		dismount_type = 3u;
		if (mem_read8(a1 + 0x43u) == 2u)
			dismount_type = 1u;
	}
	horse_rider_leave_mount(boss, &dismount_type, &ignored, &ignored_2, p_sprite_attributes, p_extra_param, &ignored_3, &ignored_4, p_source_data);
	clear_or_flag_group_slot(boss);
	carry = reset_object_combat_state(boss);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x2Cu, 0u);
	io_write16(boss + 0x22u, 0u);
	io_write8(boss + 0x12u, 0u);
	set_object_facing_direction(boss);
	io_write8(boss + 0x6Cu, 1u);
	set_sprite_priority_flags(boss);
	io_write8(boss + 0x31u, 3u);
	io_write8(boss + 0x35u, 0u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored_5, &ignored_6, &ignored_3, &ignored_4, p_source_data);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
}

/* Checks if the boss rider has scrolled far enough left, then updates its attack and sets its state. */
void boss_rider_check_distance(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	x_position = (x_position & ~0xFFFFu) | io_read16(boss_rider + 0x50u);
	y_position = (y_position & ~0xFFFFu) | 0x1A0u;
	y_position = (y_position & ~0xFFFFu) | (uint16_t)(y_position - x_position);
	x_position = (x_position & ~0xFFFFu) | unk_106032;
	x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - y_position);
	if ((uint16_t)x_position >= 0x4D0u)
	{
		io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) & 0xDFu);
		r65 = x_position;
		update_boss_scroll_layer(&x_position, &y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
		update_boss_rider_attack(boss_rider, &x_position, &y_position, p_sprite_index, p_sprite_y, p_source_data);
		io_write8(boss_rider + 0x35u, 0x3Au);
		io_write8(boss_rider + 6u, 0x20u);
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_boss_rider = boss_rider;
}

/* Clears the boss rider's animation flag and dispatches its attack handler based on whether it is in a
   special attack state. */
void update_boss_rider_attack(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss + 0x22u, io_read8(boss + 0x22u) & 0x7Fu);
	if ((io_read8(boss + 0xBu) & 0x10u) != 0u)
		spawn_riders_with_direction_check(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	else
		boss_spawn_riders_with_flags(boss, p_spawn_flags, p_sprite_index, p_sprite_count, p_sprite_attributes, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x8000u);
}

/* Decrements the boss's countdown and when it reaches one resets its combat state, then spawns its group
   and sets its animation and priority. */
void boss_launch_group_after_delay(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	carry = reset_object_combat_state(boss);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0x26u, 0x40u);
	io_write8(boss + 0xCCu, 0x40u);
	io_write8(boss + 0x25u, 2u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x137Du);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) | 0x100u);
	io_write8(boss + 0x31u, 3u);
	io_write8(boss + 0x6Cu, 1u);
	set_sprite_priority_flags(boss);
}

/* Spawns the boss's first and follow-up groups facing right, sets the boss's velocity and scroll
   position, then checks the vertical range for the next spawn. */
void boss_charge_forward(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_followup_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_spawn_data, uint32_t *p_source_data)
{
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	sprite_index = (sprite_index & ~0xFFFFu) | 0xAu;
	boss_spawn_first_group(boss, &sprite_index, p_followup_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	sprite_index = (sprite_index & ~0xFFFFu) | 9u;
	boss_spawn_followup_group(boss, &sprite_index, p_followup_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write8(boss + 0xBu, 0u);
	io_write8(boss + 0x26u, 0x40u);
	io_write8(boss + 0xCCu, 0x28u);
	io_write16(boss + 0xACu, 0x140u);
	io_write16(boss + 0x78u, 0x200u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	spawn_boss_group_on_vertical_match(boss, &sprite_index, p_followup_sprite_index, p_sprite_flags, p_sprite_attributes, p_spawn_data, p_source_data);
	*p_sprite_index = sprite_index;
}

/* Checks the boss's vertical range and when in range spawns a boss group facing right, sets its
   countdown, spawns a wave from the entity and advances the state byte. */
void spawn_boss_group_on_vertical_match(uint32_t boss, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_spawn_data_3, uint32_t *p_source_data)
{
	uint32_t carry = 0, extend = 0;
	uint32_t count = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	check_vertical_range(boss, p_vertical_result, &carry);
	if (carry)
	{
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x14u);
		count = 0x21u;
		r65 = 0x21u;
		spawn_boss_group_plain(boss, &count, p_spawn_flags, &ignored, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		boss_group_spawn_facing_right(boss, &ignored_6, p_spawn_data_1, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
		io_write8(boss + 0x34u, 6u);
		*p_source_data = child_script_057cc8_ADDRESS;
		entity = boss;
		spawn_wave_from_entity(entity, p_vertical_result, p_spawn_data_1, p_spawn_data_2, p_spawn_data_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &extend);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
}

/* Decrements the object's timer at offset 0x34, and when it reaches one, increments the counter at
   offset 0x35. */
void boss_rider_tick_step_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
}

/* Advances the boss's scroll, spawns both groups, reads a direction-dependent scroll speed from a lookup
   table, sets the boss's velocity and scroll, then checks the vertical range. */
void boss_scroll_charge(uint32_t boss, uint32_t *p_direction_flag, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t direction_flag = *p_direction_flag;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d2 = 0, d6 = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	carry = advance_sprite_scroll(boss);
	io_write16(boss + 0xAEu, 0xFFDFu);
	direction_flag = (direction_flag & ~0xFFFFu) | 0xAu;
	boss_spawn_first_group(boss, &direction_flag, &sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	direction_flag = (direction_flag & ~0xFFFFu) | 9u;
	boss_spawn_followup_group(boss, &direction_flag, &sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &carry);
	*p_source_data = data_057d6a_ADDRESS;
	d6 = data_057d6a[io_read8(boss + 0x20u) & 3u];
	io_write16(boss + 0xACu, d6);
	d0 = 0u;
	sprite_index = (sprite_index & ~0xFFu) | 0x40u;
	d2 = 0x200u;
	if (d6 < io_read16(boss + 0x50u))
	{
		d0 = 0x10u;
		sprite_index = (sprite_index & ~0xFFu) | (uint8_t)(0u - sprite_index);
		d2 = (uint16_t)(0u - d2);
	}
	io_write8(boss + 0xBu, d0);
	io_write8(boss + 0x26u, sprite_index);
	io_write8(boss + 0xCCu, sprite_index);
	io_write16(boss + 0x78u, d2);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	r70 = (r70 & ~0xFFu) | (d2 & 0xFFu);
	*p_direction_flag = d0;
	*p_sprite_index = sprite_index;
	spawn_boss_group_range_check(boss, p_direction_flag, p_sprite_index, p_sprite_flags, p_sprite_attributes, p_source_data);
}

/* Checks the boss's vertical range and when in range spawns a boss group facing right and increments the
   state byte at offset 0x35. */
void spawn_boss_group_range_check(uint32_t boss, uint32_t *p_vertical_result, uint32_t *p_spawn_flags, uint32_t *p_spawn_data_1, uint32_t *p_spawn_data_2, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	check_vertical_range(boss, p_vertical_result, &carry);
	if (carry)
	{
		io_write16(boss + 0x78u, 0u);
		io_write16(boss + 0x54u, io_read16(boss + 0x54u) - 0x14u);
		io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) + 0x14u);
		count = 0x21u;
		r65 = 0x21u;
		spawn_boss_group_plain(boss, &count, p_spawn_flags, &ignored, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data);
		boss_group_spawn_facing_right(boss, p_vertical_result, p_spawn_data_1, p_spawn_data_2, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
}

/* Skips if a flag is set, shifts the boss's scroll position, spawns the first and follow-up groups, sets
   the boss's velocity and scroll, then advances the spawn state. */
void boss_slide_scroll(uint32_t boss, uint32_t *p_direction_flag, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_sprite_attributes, uint32_t *p_source_data)
{
	uint32_t direction_flag = *p_direction_flag;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 2u) != 0u)
		return;
	io_write16(boss + 0x54u, io_read16(boss + 0x54u) + 0x14u);
	io_write16(boss + 0xAEu, io_read16(boss + 0xAEu) - 0x14u);
	direction_flag = (direction_flag & ~0xFFFFu) | 0xAu;
	boss_spawn_first_group(boss, &direction_flag, p_sprite_index, &ignored, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	direction_flag = (direction_flag & ~0xFFFFu) | 9u;
	boss_spawn_followup_group(boss, &direction_flag, p_sprite_index, p_sprite_flags, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write8(boss + 0xBu, 0u);
	io_write8(boss + 0x26u, 0x40u);
	io_write8(boss + 0xCCu, 0x28u);
	io_write16(boss + 0x78u, 0x200u);
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	*p_direction_flag = direction_flag;
}

/* Sets the object's counter at offset 0x35 to 0x28 when the value at offset 0x50 reaches 0x1B0 or more. */
void set_timer_on_threshold(uint32_t object)
{
	if (io_read16(object + 0x50u) >= 0x1B0u)
		io_write8(object + 0x35u, 0x28u);
}

/* Advances the boss rider through its movement phases, clearing velocities and respawning or
   transitioning to the attack state as the scroll position changes. */
void update_boss_rider_phases(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_count, uint32_t *p_sprite_attributes, uint32_t *p_extra_param, uint32_t *p_source_data)
{
	uint32_t spawn_flags = *p_spawn_flags;
	uint32_t sprite_index = *p_sprite_index;
	uint32_t carry = 0;
	uint16_t d2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, scroll_offset = 0, tile_position = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	if ((int16_t)io_read16(boss + 0x78u) > 0x200)
		io_write16(boss + 0x78u, 0x200u);
	spawn_flags = IN_PAGE(spawn_flags, io_read8(boss + 0x20u));
	spawn_flags = LINKED(spawn_flags, spawn_flags & 3u);
	spawn_flags = LINKED(spawn_flags, (uint16_t)(spawn_flags << 1));
	spawn_flags = LINKED(spawn_flags, data_057e4e[(uint16_t)spawn_flags / 2u]);
	sprite_index = (sprite_index & ~0xFFFFu) | unk_106032;
	d2 = (uint16_t)(0x1A0u - io_read16(boss + 0x50u));
	r70 = d2;
	sprite_index = (sprite_index & ~0xFFFFu) | (uint16_t)(sprite_index - d2);
	if ((uint16_t)spawn_flags <= (uint16_t)sprite_index)
	{
		clear_object_velocities(boss);
		boss_spawn_with_facing(boss, &spawn_flags, &sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_source_data);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
	else if (io_read16(boss + 0x50u) < 0x140u)
	{
		scroll_offset = 8u;
		tile_position = io_read16(boss + 0xAEu);
		fetch_scroll_line_full_scroll_layer(boss, &spawn_flags, p_sprite_count, p_sprite_attributes, p_extra_param, &scroll_offset, &tile_position, &ignored, p_source_data, &carry);
		if (carry == 0u || (uint8_t)*p_sprite_count == 3u)
		{
			io_write8(boss + 0x31u, 3u);
			carry = reset_object_combat_state(boss);
			boss_spawn_riders_with_flags(boss, &spawn_flags, &sprite_index, p_sprite_count, p_sprite_attributes, &ignored_2, &ignored_3, &ignored_4, &ignored, p_source_data, &carry);
			io_write8(boss + 0xBu, 0u);
		}
	}
	*p_spawn_flags = spawn_flags;
	*p_sprite_index = sprite_index;
}

/* Sets a flag on the object and writes a position value from a lookup table indexed by the object's
   field at offset 0x20 into offset 0x50. */
void set_object_position_from_table(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) | 2u);
	io_write16(object + 0x50u, data_057e4e[io_read8(object + 0x20u) & 3u] - unk_106032 + 0x1A0u);
}

/* Sets the object's flag at offset 2, runs the shared handler, then writes the animation state at offset
   0x35. */
void set_flag_and_run_shared_handler(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(object + 2u, io_read8(object + 2u) | 2u);
	boss_spawn_riders_if_ready(object, p_speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	io_write8(object + 0x35u, 0x47u);
}

/* Decrements the boss's countdown timer and, when it reaches one, spawns a group with a sound and sets
   the rider's post-spawn state. */
void boss_rider_countdown_then_spawn(uint32_t boss, uint32_t *p_action_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_count_3, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	boss_spawn_group_with_sound(boss, p_action_flags, p_sprite_index, p_sprite_attributes, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	io_write16(boss + 0x7Eu, 0xFFC0u);
	io_write8(boss + 0x35u, 0x47u);
}

/* Waits for the boss rider's timer, then makes it charge or fire and updates its offset position. */
void boss_rider_charge_timer(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t x_position = *p_x_position;
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) | 2u);
	if ((int16_t)io_read16(boss_rider + 0x7Cu) < 0)
	{
		clamp_object_timer(boss_rider);
		r65 = x_position;
		update_boss_scroll_layer(&x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
		if ((io_read8(boss_rider + 0x37u) & 0x40u) != 0u)
		{
			io_write8(boss_rider + 0x36u, io_read8(boss_rider + 0x36u) & 0xEFu);
			horse_rider_charge_or_fire(boss_rider, &x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
			io_write8(boss_rider + 0x35u, 0x48u);
			unk_106118 &= 0x7Fu;
			unk_106119 &= 0x7Fu;
			a5 = io_read32(boss_rider + 0xDCu);
			x_position = (x_position & ~0xFFFFu) | io_read16(boss_rider + 0x50u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - mem_read16(a5 + 0xCu));
			io_write8(boss_rider + 0xC2u, x_position);
			x_position = (x_position & ~0xFFFFu) | io_read16(boss_rider + 0x54u);
			x_position = (x_position & ~0xFFFFu) | (uint16_t)(x_position - mem_read16(a5 + 8u));
			io_write8(boss_rider + 0xC3u, x_position);
		}
	}
	*p_x_position = x_position;
	*p_boss_rider = boss_rider;
}

/* While the boss's countdown has not expired it updates the position from the parent, otherwise spawns
   the group, increments the spawn counter and updates the position. */
void boss_spawn_group_while_moving(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		update_object_position_from_parent(boss);
	else
	{
		io_write8(boss + 0x13u, 0u);
		io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
		boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		io_write8(boss + 0x12u, 0u);
		io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x937Du);
		update_object_position_from_parent(boss);
	}
}

/* Reads the object's parent record at offset 0xDC and adds the parent's offset coordinates to the
   object's signed byte offsets to set its position at 0x50 and 0x54. */
void update_object_position_from_parent(uint32_t object)
{
	uint32_t a5 = 0;

	a5 = io_read32(object + 0xDCu);
	io_write16(object + 0x50u, (int8_t)io_read8(object + 0xC2u) + mem_read16(a5 + 0xCu));
	io_write16(object + 0x54u, (int8_t)io_read8(object + 0xC3u) + mem_read16(a5 + 8u));
}

/* Updates the position from the parent until a global stage timer reaches a threshold, then spawns the
   boss's group and resets combat state. */
void boss_group_spawn_when_stage_ready(uint32_t boss, uint32_t *p_sprite_index, uint32_t *p_y_position, uint32_t *p_tile_data, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	if (unk_106032 < 0x7B0u)
	{
		update_object_position_from_parent(boss);
		return;
	}
	boss_group_spawn_and_reset(boss, p_sprite_index, p_y_position, p_tile_data, p_tile_offset, p_scroll_offset, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
	io_write8(boss + 0x35u, 0x4Bu);
	unk_106118 &= 0xDFu;
}

/* Decrements the boss rider's countdown and spawns a group of riders when it reaches one. */
void boss_rider_spawn_group(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) | 2u);
	r65 = *p_x_position;
	update_boss_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
	t1 = io_read8(boss_rider + 0x34u);
	io_write8(boss_rider + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		boss_group_spawn_and_scroll(boss_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		io_write8(boss_rider + 0x35u, 0x4Bu);
	}
	*p_boss_rider = boss_rider;
}

/* Draws the foreground scroll layer for the boss, then spawns the boss's first group and advances the
   spawn state when the scroll is ready. */
void boss_draw_scroll_layer(uint32_t boss, uint32_t *p_scroll_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_flags, uint32_t *p_tile_offset, uint32_t *p_scroll_offset, uint32_t *p_source_data)
{
	uint32_t scroll_flags = *p_scroll_flags;
	uint32_t sprite_flags = *p_sprite_flags;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, tile_data_table = 0, tile_position = 0;
	uint16_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	t1 = io_read16(boss + 0xD4u);
	sprite_flags = (sprite_flags & ~0xFFFFu) | t1;
	r74 = sprite_flags;
	if (t1 == 0u)
	{
		tile_position = 0u;
		r82 = 0u;
		r84 = 0u;
		tile_data_table = 0x2Du;
		scroll_flags &= ~0xFFFFu;
		draw_foreground_scroll_layer((uint8_t)scroll_flags, boss, &sprite_flags, p_tile_offset, p_scroll_offset, &tile_position, &tile_data_table, &ignored_4, p_source_data, &carry);
		r74 = sprite_flags;
		if (carry)
		{
			io_write16(boss + 0x7Eu, 0u);
			io_write16(boss + 0x7Cu, 0u);
			io_write16(boss + 0xB6u, (sprite_flags & ~0xFF00u) | (r74 & 0xFF00u));
			scroll_flags = 2u;
			boss_spawn_first_group(boss, &scroll_flags, p_sprite_index, &sprite_flags, p_tile_offset, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
			io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
		}
	}
	else
	{
		io_write16(boss + 0x7Eu, 0u);
		io_write16(boss + 0x7Cu, 0u);
		io_write16(boss + 0xB6u, (sprite_flags & ~0xFF00u) | (r74 & 0xFF00u));
		scroll_flags = 2u;
		boss_spawn_first_group(boss, &scroll_flags, p_sprite_index, &sprite_flags, p_tile_offset, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	}
	*p_scroll_flags = scroll_flags;
	*p_sprite_flags = sprite_flags;
}

/* Sets the group's flag bit and then applies the velocity to the group. */
uint32_t apply_group_speed_with_flag(uint32_t speed, uint32_t group)
{
	io_write8(group + 2u, io_read8(group + 2u) | 2u);
	return apply_object_velocity(speed, group);
}

/* Spawns the first boss group when the timer expires, or makes the rider charge or fire when its timer
   runs down. */
void boss_rider_spawn_or_charge(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) | 2u);
	if ((int16_t)io_read16(boss_rider + 0x7Cu) < 0)
	{
		clamp_object_timer(boss_rider);
		r65 = *p_x_position;
		update_boss_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
		if ((io_read8(boss_rider + 0x37u) & 0x40u) != 0u)
		{
			horse_rider_charge_or_fire(boss_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
			io_write8(boss_rider + 0x35u, 0x4Eu);
		}
	}
	else if (io_read16(boss_rider + 0x7Cu) == 0u)
	{
		*p_x_position = 3u;
		boss_spawn_first_group(boss_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
		io_write8(boss_rider + 0x24u, 0u);
		io_write8(boss_rider + 6u, 8u);
	}
	*p_boss_rider = boss_rider;
}

/* Sets the boss's active flag, decrements its timer, and resets the rider when the timer reaches one. */
void boss_reset_rider_on_timer(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint8_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 == 1u)
		boss_spawn_group_and_reset_rider(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, p_source_data);
}

/* Resets the boss's combat state and velocity, spawns its group, then resets its facing, animations and
   clears the animation flags. */
void boss_spawn_group_and_reset_rider(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(boss + 0x36u, io_read16(boss + 0x36u) & 0x3FFFu);
	io_write8(boss + 2u, io_read8(boss + 2u) & ~2u);
	carry = reset_object_combat_state(boss);
	io_write8(boss + 0x13u, 0u);
	unk_104318 = 0u;
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	set_object_facing_direction(boss);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
	io_write8(boss + 0x35u, 0u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x178u);
	io_write8(boss + 0xFAu, 0u);
	io_write8(boss + 0x31u, 3u);
	io_write8(boss + 0x6Cu, 1u);
	horse_rider_reset_animations(boss);
}

/* Sets the object's flag at offset 2 and vertical speed, then checks whether the object has moved far
   enough upward to reset combat and run the movement handler. */
void handle_upward_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t speed_word = *p_speed_word;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	io_write8(object + 2u, io_read8(object + 2u) | 2u);
	io_write16(object + 0x78u, 0xFE00u);
	speed_word = (speed_word & ~0xFFFFu) | 0x80u;
	if ((int16_t)io_read16(object + 0x50u) < 0)
	{
		if ((uint16_t)speed_word >= 4u)
			io_write16(object + 0x50u, 0xC0u);
		io_write8(object + 0x31u, 3u);
		carry = reset_object_combat_state(object);
		spawn_riders_with_direction_check(object, &speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
		io_write8(object + 0xBu, 0x10u);
	}
	else
	{
		speed_word = (speed_word & ~0xFFFFu) | io_read16(object + 0x50u);
		t1 = speed_word;
		speed_word = (speed_word & ~0xFFFFu) | (uint16_t)(t1 - 0xC0u);
		if (t1 < 0xC0u)
		{
			speed_word = (speed_word & ~0xFFFFu) | (uint16_t)(0u - speed_word);
			if ((uint16_t)speed_word >= 4u)
				io_write16(object + 0x50u, 0xC0u);
			io_write8(object + 0x31u, 3u);
			carry = reset_object_combat_state(object);
			spawn_riders_with_direction_check(object, &speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
			io_write8(object + 0xBu, 0x10u);
		}
	}
	*p_speed_word = speed_word;
}

/* Sets the object's flag at offset 2 and vertical speed, then checks whether the object has moved far
   enough downward to reset combat, run the movement handler, and update its state. */
void handle_downward_movement(uint32_t object, uint32_t *p_speed_word, uint32_t *p_sub_speed, uint32_t *p_direction, uint32_t *p_animation_state, uint32_t *p_source_data)
{
	uint32_t speed_word = *p_speed_word;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	io_write8(object + 2u, io_read8(object + 2u) | 2u);
	io_write16(object + 0x78u, 0x200u);
	if ((int16_t)io_read16(object + 0x50u) >= 0)
	{
		speed_word = (speed_word & ~0xFFFFu) | io_read16(object + 0x50u);
		t1 = speed_word;
		speed_word = (speed_word & ~0xFFFFu) | (uint16_t)(t1 - 0xA0u);
		if (t1 >= 0xA0u)
		{
			if ((uint16_t)speed_word >= 4u)
				io_write16(object + 0x50u, 0xA0u);
			carry = reset_object_combat_state(object);
			boss_spawn_riders_with_flags(object, &speed_word, p_sub_speed, p_direction, p_animation_state, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data, &carry);
			io_write8(object + 0xBu, 0u);
			io_write16(object + 0x78u, 0x180u);
			io_write8(object + 0x35u, 0x52u);
		}
	}
	*p_speed_word = speed_word;
}

/* Counts down the boss rider's timer and spawns a group of riders with a sound effect when it reaches
   one. */
void boss_rider_spawn_with_sound(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) | 2u);
	t1 = io_read8(boss_rider + 0x34u);
	io_write8(boss_rider + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	r65 = *p_x_position;
	update_boss_scroll_layer(&ignored, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored_2, &ignored_3, &boss_rider, &ignored_4, &ignored_5, p_source_data, &carry);
	boss_spawn_group_with_sound(boss_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_source_data, &carry);
	io_write16(boss_rider + 0x7Eu, 0xFFC0u);
	io_write8(boss_rider + 0x35u, 0x52u);
	*p_boss_rider = boss_rider;
}

/* Waits for the boss rider's timer and then makes it charge or fire without further state changes. */
void boss_rider_charge_only(uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_sprite_index, uint32_t *p_sprite_y, uint32_t *p_sprite_data, uint32_t *p_boss_rider, uint32_t *p_source_data)
{
	uint32_t boss_rider = *p_boss_rider;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(boss_rider + 2u, io_read8(boss_rider + 2u) | 2u);
	if ((int16_t)io_read16(boss_rider + 0x7Cu) < 0)
	{
		clamp_object_timer(boss_rider);
		r65 = *p_x_position;
		update_boss_scroll_layer(p_x_position, p_y_position, p_sprite_index, p_sprite_y, p_sprite_data, &ignored, &ignored_2, &boss_rider, &ignored_3, &ignored_4, p_source_data, &carry);
		if ((io_read8(boss_rider + 0x37u) & 0x40u) != 0u)
		{
			horse_rider_charge_or_fire(boss_rider, p_x_position, p_y_position, p_sprite_index, p_sprite_y, &ignored_2, &ignored_4, p_source_data);
			io_write8(boss_rider + 0x35u, 0x53u);
		}
	}
	*p_boss_rider = boss_rider;
}

/* Decrements the boss's countdown and when it reaches one increments the spawn counter and spawns the
   next group. */
void boss_incremental_group_spawn(uint32_t boss, uint32_t *p_spawn_flags, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_sprite_count, uint32_t *p_source_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(boss + 2u, io_read8(boss + 2u) | 2u);
	t1 = io_read8(boss + 0x34u);
	io_write8(boss + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(boss + 0x35u, io_read8(boss + 0x35u) + 1u);
	io_write8(boss + 0x13u, 0u);
	io_write8(boss + 0xC0u, io_read8(boss + 0xC0u) & 0x80u);
	io_write8(boss + 0x12u, 0u);
	io_write16(boss + 0x22u, io_read16(boss + 0x22u) & 0x9379u);
	boss_spawn_with_facing(boss, p_spawn_flags, p_sprite_index, p_sprite_attributes, p_sprite_count, &ignored, &ignored_2, &ignored_3, &ignored_4, p_source_data);
}

/* Sets bit 1 of the object's flags byte at offset 2, marking the object as active. */
void set_object_active_flag(uint32_t object)
{
	io_write8(object + 2u, io_read8(object + 2u) | 2u);
}

/* Fetches the scroll tile line for the horse rider and sets its direction and size, or adjusts its
   position and advances its state when the scroll wraps. */
void horse_rider_scroll_and_direction(uint32_t horse_rider, uint32_t *p_size_result, uint32_t *p_direction_flags, uint32_t *p_tile_offset, uint32_t *p_tile_position, uint32_t *p_tile_data)
{
	uint32_t size_result = *p_size_result;
	uint32_t direction_flags = *p_direction_flags;
	uint32_t carry = 0;
	uint32_t d0 = 0, d7 = 0, ignored = 0, scroll_offset = 0;

	io_write8(horse_rider + 2u, io_read8(horse_rider + 2u) | 2u);
	scroll_offset = 0u;
	d7 = io_read16(horse_rider + 0xAEu);
	fetch_scroll_line_full_scroll_layer(horse_rider, &size_result, &direction_flags, p_tile_offset, p_tile_position, &scroll_offset, &d7, &ignored, p_tile_data, &carry);
	if (carry == 0u)
	{
		direction_flags = (direction_flags & ~0xFF00u) | (r74 & 0xFF00u);
		d0 = set_object_direction_and_size((uint16_t)direction_flags, horse_rider);
	}
	else
	{
		io_write16(horse_rider + 0x54u, io_read16(horse_rider + 0x54u) + d7);
		direction_flags = direction_flags & ~0xF0u;
		if ((uint8_t)direction_flags != 1u)
		{
			direction_flags = (direction_flags & ~0xFF00u) | (r74 & 0xFF00u);
			d0 = set_object_direction_and_size((uint16_t)direction_flags, horse_rider);
		}
		else
		{
			io_write8(horse_rider + 0x34u, ((io_read8(horse_rider + 0x20u) & 3u) << 3) - 0x70u);
			io_write16(horse_rider + 0x78u, 0x180u);
			io_write16(horse_rider + 0x7Cu, 0x180u);
			io_write8(horse_rider + 0x35u, io_read8(horse_rider + 0x35u) + 1u);
			direction_flags = (direction_flags & ~0xFF00u) | (r74 & 0xFF00u);
			d0 = set_object_direction_and_size((uint16_t)direction_flags, horse_rider);
		}
	}
	*p_size_result = d0;
	*p_direction_flags = direction_flags;
}
