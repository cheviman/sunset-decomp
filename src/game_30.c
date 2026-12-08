/**
 *    Name:        game_30.c
 *    Description: the game's functions, part 30 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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
