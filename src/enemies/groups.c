/**
 *    Name:        enemies/groups.c
 *    Description: the outlaws that come in groups and the parts of a group
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the group part's state for the fourth part type, spawning the part or advancing its hurt
   and countdown timers. */
void dispatch_group_part_four_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02358a, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_four_ADDRESS:
		spawn_group_part_four(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the fifth part type, spawning the part or advancing its hurt and
   countdown timers. */
void dispatch_group_part_five_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0235b6, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_five_ADDRESS:
		spawn_group_part_five(tile_number, object, p_collision_tile, p_speed, p_target_slot, p_target_slot_out);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part state, checks sprite collision, and when tile type ten is hit, offsets the
   object's sprite position. */
void update_group_part_sprite_collision(uint32_t tile_number, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0;

	dispatch_group_part_type_b_state(tile_number, object, p_collision_tile, p_y_distance, p_target_slot, &y_position, &ignored);
	r67 = 0xFFEFu;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_target_slot, &y_position, p_output_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 0xAu)
	{
		return;
	}
	io_write16(object + 0x50u, (uint16_t)(io_read16(*p_output_slot + 0x50u) + 0x18u) + ((uint32_t)(int16_t)io_read16(*p_output_slot + 0x40u) << 8));
	io_write16(object + 0x54u, (uint16_t)(io_read16(*p_output_slot + 0x54u) - 0x10u) + ((uint32_t)(int16_t)io_read16(*p_output_slot + 0x42u) << 8));
}

/* Dispatches the group part's state for the right-facing part type C, spawning the part or advancing its
   hurt and countdown timers. */
void dispatch_group_part_c_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023620, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_c_ADDRESS:
		spawn_group_part_type_c(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the left-facing part type D, spawning the part or advancing its
   hurt and countdown timers. */
void dispatch_group_part_d_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023656, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_d_ADDRESS:
		spawn_group_part_type_d(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		advance_hurt_or_clear_slot(state, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		break;
	}
}

/* Dispatches the group part's state for the right-facing part type E, spawning the part or updating its
   hurt and countdown. */
void dispatch_group_part_e_states(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023682, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_ADDRESS:
		spawn_group_part_type_e(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type F handler table, spawning a left-facing part
   or updating its hurt and flash timers. */
void dispatch_group_part_type_f_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236ae, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_f_ADDRESS:
		spawn_group_part_type_f(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type E handler table, spawning a right-facing
   part or updating its hurt and flash timers. */
void dispatch_group_part_type_e_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236da, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_type_e_dir_ADDRESS:
		spawn_group_part_type_e_dir(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the directional handler table, spawning a
   direction-aware part or updating its hurt and flash timers. */
void dispatch_group_part_directional_state(uint32_t tile_number, uint32_t state, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023706, 0x10u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_directional_ADDRESS:
		spawn_group_part_directional(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case update_group_part_hurt_ADDRESS:
		update_group_part_hurt(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		return;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		return;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		return;
	case update_group_part_hurt_or_clear_ADDRESS:
		update_group_part_hurt_or_clear(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		return;
	case decrement_countdown_or_clear_slot_ADDRESS:
		decrement_countdown_or_clear_slot(state, object);
		return;
	}
}

/* Dispatches the object's group part state through the type B handler table, spawning a left-facing part
   with sprite flags or advancing its hurt and countdown timers. */
void dispatch_group_part_type_b_state(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_return_value, uint32_t *p_target_slot)
{
	uint32_t return_value = *p_return_value;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023732, 0x10u + (uint32_t)(int16_t)return_value);
	switch (jump_target)
	{
	case spawn_group_part_type_b_ADDRESS:
		spawn_group_part_type_b(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &return_value, p_target_slot);
		break;
	case advance_hurt_with_delay_check_ADDRESS:
		advance_hurt_with_delay_check(object);
		break;
	case empty_stub_two_ADDRESS:
		empty_stub_two();
		break;
	case zero_object_word_fields_ADDRESS:
		zero_object_word_fields(object);
		break;
	case empty_stub_three_ADDRESS:
		empty_stub_three();
		break;
	case advance_hurt_or_clear_slot_ADDRESS:
		return_value = advance_hurt_or_clear_slot(return_value, object);
		break;
	case tick_damage_flash_ADDRESS:
		tick_damage_flash(object);
		break;
	case decrement_countdown_or_clear_slot_ADDRESS:
		return_value = decrement_countdown_or_clear_slot(return_value, object);
		break;
	}
	*p_return_value = return_value;
}

/* Sets the enemy's sprite type and tile, then spawns a group part from the shared part records table
   with collision. */
void spawn_group_part_four(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(enemy + 0x43u, 0xEu);
	io_write8(enemy + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Sets the enemy's sprite type and tile, then spawns a group part from the shared part records table
   with collision. */
void spawn_group_part_five(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(enemy + 0x43u, 0xFu);
	io_write8(enemy + 0x6Cu, 0x55u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, enemy, data_table, p_collision_tile, p_speed, p_target_slot, &ignored, p_target_slot_out);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the group part table with
   collision. */
void spawn_group_part_type_c(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xCu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the group part table with
   collision. */
void spawn_group_part_type_d(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xDu);
	io_write8(object + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the group part table with
   collision and sprite flags. */
void spawn_group_part_type_b(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xBu);
	io_write8(object + 0x6Cu, 0x54u);
	data_table = part_records_023834_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the alternate group part
   table with collision. */
void spawn_group_part_type_e(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xEu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Sets the object's group type and left-facing flag, then spawns a part from the alternate group part
   table with collision. */
void spawn_group_part_type_f(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0, ignored = 0;

	io_write8(object + 0x43u, 0xFu);
	io_write8(object + 0x6Cu, 0x53u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_collision(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, &ignored, p_target_slot);
}

/* Loads a group part's data from its table, sets its sprite type, clears its counters, runs the map
   collision and animation update, and advances its animation frame. */
void spawn_group_part_with_collision(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t ignored = 0;

	io_write32(object + 0x4Cu, 0x37416u);
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	io_write8(object + 6u, 8u);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	*p_sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_sprite_flags, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Sets the object's group type and right-facing flag, then spawns a part from the alternate group part
   table with direction. */
void spawn_group_part_type_e_dir(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xEu);
	io_write8(object + 0x6Cu, 0x52u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Sets the object's flags and loads its group part data from the direction table, then spawns the part
   with a directional update. */
void spawn_group_part_directional(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t data_table = 0;

	io_write8(object + 0x43u, 0xFu);
	io_write8(object + 0x6Cu, 0x53u);
	data_table = part_records_02383c_ADDRESS;
	spawn_group_part_with_direction(tile_number, object, data_table, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads a group part's data from its table, sets its sprite type, runs the map collision and animation
   update with a fixed sprite flag, and advances its animation frame. */
void spawn_group_part_with_direction(uint32_t tile_number, uint32_t object, uint32_t data_table, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, sprite_flags = 0;

	io_write32(object + 0x4Cu, 0x3F67Cu);
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_table);
	io_write8(object + 6u, 8u);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFFFFFEFu;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, p_y_position, &sprite_flags, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation and
   delay countdown, merging the ground-contact result into the y position. */
void update_group_part_hurt(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = 0u;
	r67 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	advance_hurt_with_delay_check(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the hurt animation and counts down a delay counter; when it reaches one, sets a high flag
   bit, reloads the delay and steps the animation counter. */
void advance_hurt_with_delay_check(uint32_t object)
{
	uint16_t t1 = 0;

	advance_hurt_animation(object);
	if (io_read16(object + 0x32u) != 0u)
	{
		t1 = io_read16(object + 0x32u);
		io_write16(object + 0x32u, t1 - 1u);
		if (t1 != 1u)
		{
			empty_stub_three();
			return;
		}
	}
	io_write8(object + 3u, io_read8(object + 3u) | 0x80u);
	io_write16(object + 0x32u, 0x3Cu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	empty_stub_two();
}

/* Empty function that does nothing. */
void empty_stub_two(void)
{
}

/* Resets the object's word fields at offsets 0x7E and 0x7C to zero. */
void zero_object_word_fields(uint32_t object)
{
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	empty_stub_three();
}

/* Empty function that does nothing. */
void empty_stub_three(void)
{
}

/* Checks collision offset and ground contact for a group part, then advances its hurt animation or
   clears its slot when the delay expires, merging the ground result into the y position. */
void update_group_part_hurt_or_clear(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	x_position = 0u;
	r67 = 0xFFEFu;
	y_position = 0xFFEFu;
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	check_ground_contact(tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	advance_hurt_or_clear_slot(0u, object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the hurt animation and decrements a delay counter; when the delay reaches zero or one, clears
   the enemy slot table. */
uint32_t advance_hurt_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint16_t t1 = 0;

	advance_hurt_animation(object);
	if (io_read16(object + 0x32u) == 0u)
		return clear_enemy_slot_table(object);
	t1 = io_read16(object + 0x32u);
	io_write16(object + 0x32u, t1 - 1u);
	if (t1 != 1u)
	{
		empty_stub_three();
		return return_value;
	}
	return clear_enemy_slot_table(object);
}

/* Counts down a hurt delay and, when it reaches zero, advances the object's animation frame and sets its
   animation state. */
void advance_hurt_animation(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x72u) != 0u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x2Au, io_read8(object + 0x2Au) + 1u);
			io_write8(object + 0x72u, 2u);
			r49 = scale_steps_0238d2_ADDRESS;
			io_write8(object + 0xFu, scale_steps_0238d2[io_read8(object + 0x2Au) & 0xFu]);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		}
		return;
	}
	io_write8(object + 0x2Au, io_read8(object + 0x2Au) + 1u);
	io_write8(object + 0x72u, 2u);
	r49 = scale_steps_0238d2_ADDRESS;
	io_write8(object + 0xFu, scale_steps_0238d2[io_read8(object + 0x2Au) & 0xFu]);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
}

/* Checks the ground below the object, and when the contact is lost it sets a downward velocity and
   starts the fall counter, while contact clears both. */
void check_ground_contact(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	if (io_read8(object + 0x75u) != 0u)
	{
		clamp_object_y_position(object);
		d6 = 0u;
		r82 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x75u, 0u);
		}
	}
	else
	{
		d6 = 0u;
		r82 = 0u;
		y_position = 0xFFEFu;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &d6, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			io_write16(object + 0x7Eu, 0xFFC0u);
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the object's animation frame and counts down a flash timer, decrementing a secondary counter
   when it expires. */
void tick_damage_flash(uint32_t object)
{
	uint8_t t1 = 0;

	io_write8(object + 0xFu, io_read8(object + 0xFu) + 1u);
	io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x74u, 0x10u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Decrements a countdown byte at offset 0x74 and, when it reaches one, clears the enemy slot table. */
uint32_t decrement_countdown_or_clear_slot(uint32_t return_value, uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
		return clear_enemy_slot_table(object);
	return return_value;
}

/* Checks whether the enemy is ready to spawn; when its animation flag is eleven it resets the enemy
   state, otherwise it sets the spawn-ready flag and advances the animation frame. */
uint32_t enemy_spawn_check(uint32_t count, uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) >= 0 && (io_read8(enemy + 0x60u) & 1u) == 0u)
		return count;
	if ((io_read8(enemy + 0x6Fu) & 0xFu) == 0xBu)
	{
		io_write32(enemy + 0x4Cu, 0x37416u);
		io_write8(enemy + 0x13u, 0x1Au);
		io_write8(enemy + 0x2Bu, 0u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 2u);
		return init_enemy_object_state(count, enemy);
	}
	io_write8(enemy + 0x31u, 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
	return count;
}

/* Steps the enemy's horse state, advancing its animation timer and resetting the frame and movement
   counters when the animation changes. */
void update_enemy_horse_state(uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x31u) >= 0 && (io_read8(enemy + 0x60u) & 1u) == 0u)
		return;
	if ((io_read8(enemy + 0x6Fu) & 0xFu) != 0xBu)
	{
		io_write8(enemy + 0x31u, 1u);
		io_write8(enemy + 0x60u, 0u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
		return;
	}
	io_write8(enemy + 0x13u, 0x1Du);
	io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 2u);
	io_write8(enemy + 0x31u, 0xFDu);
	io_write8(enemy + 0x8Fu, 8u);
	io_write8(enemy + 0x74u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x60u, 0u);
	io_write8(enemy + 0xECu, 0x3Fu);
	io_write8(enemy + 0x86u, 0x40u);
	io_write8(enemy + 0x83u, io_read8(enemy + 0x83u) & 0x7Fu);
}

/* Unused: Clears the enemy slot table when the enemy's state byte is negative. */
void unreached_0239f6(uint32_t enemy)
{
	if ((int8_t)mem_read8(enemy + 0x31u) >= 0)
		return;
	clear_enemy_slot_table(enemy);
}

/* Clears a table of enemy slots to zero, storing the end pointer in a global register and returning the
   remaining count. */
uint32_t clear_enemy_slot_table(uint32_t table_base)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = table_base;
	count = io_read8(table_base + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write16(a1 + 0x60u, 0u);
		io_write16(a1 + 6u, 0u);
		io_write16(a1 + 0x22u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	r49 = a1;
	return count;
}

/* Applies scroll speed, then dispatches the group part's state through a table to spawn, flash, or
   handle the part. */
void dispatch_group_part_state_table(uint16_t state_index, uint32_t object, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t jump_target = 0;

	apply_scroll_speed_upper(object);
	jump_target = TABLE32(state_handlers_023de8, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_group_part_facing_ADDRESS:
		spawn_group_part_facing(y_position, object, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case hit_and_flash_enemy_ADDRESS:
		*p_target_slot = hit_and_flash_enemy(*p_target_slot, state_index, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches the group part's walk state to spawn a walking part, handle hit, or run the common handler. */
void dispatch_group_part_walk(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e04, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_walk_ADDRESS:
		spawn_group_part_facing_walk(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to advance its animation by a large step and spawn a facing part. */
void dispatch_group_part_large_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e20, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_large_step_ADDRESS:
		spawn_group_part_facing_large_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to initialize it from a table, then clears its slot if its speed
   fields are negative. */
void dispatch_group_part_init(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e3c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_table_ADDRESS:
		init_object_with_table(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	if ((int16_t)io_read16(object + 0x50u) < 0 || (int16_t)io_read16(object + 0x54u) < 0)
		clear_enemy_slot_table(object);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches the group part's state to advance its animation by a medium step and spawn a facing part. */
void dispatch_group_part_medium_step(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023e6c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case spawn_group_part_facing_medium_step_ADDRESS:
		spawn_group_part_facing_medium_step(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_handler_one_ADDRESS:
		empty_handler_one();
		break;
	case apply_enemy_hit_response_ADDRESS:
		*p_y_position = apply_enemy_hit_response(*p_y_position, state, object);
		break;
	case group_part_common_handler_ADDRESS:
		group_part_common_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Resets the object's facing flag and animation offset, then spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write32(object + 0x148u, 0x152ACu);
	io_write8(object + 0x40u, 0u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's walk cycle and spawns a group part, nudging its position when the walk direction
   flag is set. */
void spawn_group_part_facing_walk(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 2u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	if (unk_104300 != 2u)
	{
		spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	io_write16(object + 0x50u, io_read16(object + 0x50u) - 2u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's animation frame by a large step and spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing_large_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 5u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Advances the object's animation frame by a medium step and spawns a group part with a facing-direction
   update. */
void spawn_group_part_facing_medium_step(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 4u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	spawn_group_part_with_facing(tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
}

/* Loads a group part's data from a dedicated table, sets its collision size, runs the map collision and
   facing-direction update, and advances its animation frame. */
void spawn_group_part_with_facing(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_023f3c_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_y_position = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Initializes the object's position and flags, loads part data from a table, and runs a map collision
   check to orient the object. */
void init_object_with_table(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t data_pointer = 0, ignored = 0;

	io_write16(object + 0x54u, io_read16(object + 0x54u) + 0x87u);
	io_write32(object + 0xC8u, 0x152ACu);
	io_write8(object + 0x40u, 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	data_pointer = part_records_023f54_ADDRESS;
	load_object_data_from_table(object, p_collision_tile, &ignored, &data_pointer);
	*p_spawn_type = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_one(void)
{
}

/* Applies the enemy hit response (sprite and sound) and sets the enemy's flash flag to make it blink. */
uint32_t hit_and_flash_enemy(uint32_t seed, uint16_t wave_seed, uint32_t enemy)
{
	seed = apply_enemy_hit_response(seed, wave_seed, enemy);
	io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 4u);
	return seed;
}

/* Enqueues a wave command, generates a random seed, and picks a two- or three-frame hit sprite for the
   enemy based on a coin-flip of the combined random values. */
uint32_t apply_enemy_hit_response(uint32_t seed, uint32_t wave_seed, uint32_t enemy)
{
	uint8_t sprite_id = 0;

	wave_seed = enqueue_wave_command_if_active(wave_seed, enemy);
	wave_seed = generate_random_seed(wave_seed);
	seed = (seed & ~0xFFFFu) | ((uint16_t)seed >> 8);
	if (((wave_seed + seed) & 0x10u) == 0u)
	{
		r67 = 2u;
		sprite_id = 2u;
		r82 = seed;
		set_enemy_hit_sprite(sprite_id, enemy);
		return seed;
	}
	r67 = 3u;
	sprite_id = 3u;
	r82 = seed;
	set_enemy_hit_sprite(sprite_id, enemy);
	return seed;
}

/* Sets the enemy's sprite to the given hit frame, decrements its counter, clears its timers, sets its
   active flag, and plays a sound. */
void set_enemy_hit_sprite(uint8_t sprite_id, uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x2Au, sprite_id);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
	io_write8(enemy + 0x60u, 0u);
	io_write16(enemy + 0x22u, 0u);
	io_write8(enemy + 0x73u, 0u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) | 4u);
	io_write8(enemy + 0x82u, io_read8(enemy + 0x82u) | 4u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Delegates to the common group part handler shared by all group part state dispatchers. */
void group_part_common_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	run_rider_collision_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Reads the enemy's lower mode nibble and enqueues a wave command when the mode is 3, 4, or 5, storing
   the mode in a global variable. */
uint32_t enqueue_wave_command_if_active(uint32_t command_word, uint32_t enemy)
{
	uint8_t d1 = 0;

	d1 = io_read8(enemy + 0x6Fu) & 0xFu;
	if (d1 == 3u || d1 == 5u || d1 == 4u)
		command_word = push_wave_command(command_word, enemy);
	r67 = d1;
	return command_word;
}

/* Dispatches the group part's state to load its animation from a table, apply a six-frame hit, or run
   the common handler. */
void dispatch_group_part_init_from_table(uint16_t state, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023ff6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_0x15338_ADDRESS:
		*p_collision_tile = init_object_from_table_0x15338(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_six_frame_hit_ADDRESS:
		apply_enemy_six_frame_hit(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Dispatches an object's spawn state to initialize it, apply a hit, or fall through to the common spawn
   handler. */
void dispatch_object_spawn_states(uint16_t state, uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024012, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_0x152ac_ADDRESS:
		*p_result = init_object_from_table_0x152ac(object);
		break;
	case skip_group_part_spawn_ADDRESS:
		skip_group_part_spawn();
		break;
	case apply_enemy_six_frame_hit_ADDRESS:
		apply_enemy_six_frame_hit(object);
		break;
	case common_spawn_handler_ADDRESS:
		common_spawn_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
		break;
	}
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Sets the object's animation pointer to a specific record and loads its data from the part records
   table. */
uint32_t init_object_from_table_0x15338(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = part_records_024076_ADDRESS;
	io_write32(object + 0xC8u, 0x15338u);
	return load_object_data_with_defaults(object, table_pointer);
}

/* Increments the object's word field at offset 0x50 by 2, sets its animation pointer to a specific
   record, and loads its data from the part records table. */
uint32_t init_object_from_table_0x152ac(uint32_t object)
{
	uint32_t table_pointer = 0;

	table_pointer = part_records_024086_ADDRESS;
	io_write16(object + 0x50u, io_read16(object + 0x50u) + 2u);
	io_write32(object + 0xC8u, 0x152ACu);
	return load_object_data_with_defaults(object, table_pointer);
}

/* Loads object data from the table and sets default values for position, animation, and behavior fields. */
uint32_t load_object_data_with_defaults(uint32_t object, uint32_t table_pointer)
{
	uint32_t d4 = 0, ignored = 0;

	load_object_data_from_table(object, &d4, &ignored, &table_pointer);
	io_write8(object + 0x40u, 1u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 3u);
	io_write32(object + 0x4Cu, 0x3820Au);
	io_write8(object + 0x6Cu, 0x28u);
	io_write8(object + 6u, 1u);
	io_write8(object + 0x86u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void skip_group_part_spawn(void)
{
}

/* Enqueues a wave command for the enemy and sets a six-frame hit sprite, used for a specific heavy-hit
   response. */
void apply_enemy_six_frame_hit(uint32_t enemy)
{
	uint8_t sprite_id = 0;

	enqueue_wave_command_if_active(0u, enemy);
	r67 = 6u;
	sprite_id = 6u;
	set_enemy_hit_sprite(sprite_id, enemy);
}

/* Forwards the object and its spawn parameters to the common spawn handler. */
void common_spawn_handler(uint32_t object, uint32_t *p_word_state, uint32_t *p_result, uint32_t *p_extra_result, uint32_t *p_count_out, uint32_t *p_count_2_out)
{
	uint32_t word_state = *p_word_state;

	run_rider_collision_handler(object, &word_state, p_result, p_extra_result, p_count_out, p_count_2_out);
	*p_word_state = (*p_word_state & 0xFFFF0000u) | (word_state & 0xFFFFu);
}

/* Dispatches on the action to load an object from part records (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_from_part_records(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_object_from_part_records(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant one (action zero) or to do nothing (action
   four). */
uint32_t dispatch_load_first_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_part_record_first_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Dispatches on the action to load part records with variant two and advance the counter (action zero)
   or to do nothing (action four). */
uint32_t dispatch_load_next_variant(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_part_record_next_variant(object);
	case 4:
		empty_handler_three();
		return return_value;
	}
	unreachable();
}

/* Clears a flag, loads object data from the part records table, and increments the object's counter. */
uint32_t load_object_from_part_records(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 0u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to one, loads part records from the table into the object, and advances
   its part counter. */
uint32_t load_part_record_first_variant(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to two, increments a word counter, loads part records into the object,
   and advances its part counter. */
uint32_t load_part_record_next_variant(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x43u, 2u);
	io_write16(object + 0x50u, io_read16(object + 0x50u) + 1u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = part_records_02411e_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_three(void)
{
}

/* Unused: Dispatches on the action to load type-33 part records with variant zero (action zero) or to do
   nothing (action four). */
void unreached_024128(uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		load_type_33_parts_variant_zero(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Unused: Dispatches on the action to load type-33 part records with variant one (action zero) or to do
   nothing (action four). */
void unreached_02413c(uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		load_type_33_parts_variant_one(object);
		return;
	case 4:
		empty_handler_four();
		return;
	}
}

/* Dispatches on the action to load type-33 part records with variant two and return the record count
   (action zero) or to do nothing (action four). */
uint32_t dispatch_load_variant_two(uint32_t return_value, uint16_t action, uint32_t object)
{
	switch ((uint32_t)(int16_t)action)
	{
	case 0:
		return load_type_33_parts_variant_two(object);
	case 4:
		empty_handler_four();
		return return_value;
	}
	unreachable();
}

/* Dispatches a type-33 object's state, loading variant-three parts for state zero or returning the value
   unchanged for state four. */
uint32_t dispatch_type_33_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return load_type_33_parts_variant_three(object);
	case 4:
		empty_handler_four();
		return pass_through_value;
	}
	unreachable();
}

/* Sets the object's variant byte to zero, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_zero(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0;

	mem_write8(object + 0x35u, 0u);
	mem_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &ignored, &ignored_2, &data_pointer);
	mem_write8(object + 0x31u, mem_read8(object + 0x31u) + 1u);
}

/* Sets the object's variant byte to one, loads type-33 part records into the object, and advances its
   part counter. */
void load_type_33_parts_variant_one(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, ignored_2 = 0;

	mem_write8(object + 0x35u, 1u);
	mem_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &ignored, &ignored_2, &data_pointer);
	mem_write8(object + 0x31u, mem_read8(object + 0x31u) + 1u);
}

/* Sets the object's variant byte to two, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_two(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x35u, 2u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's variant byte to three, loads type-33 part records into the object, advances its part
   counter, and returns the record count. */
uint32_t load_type_33_parts_variant_three(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x35u, 3u);
	io_write32(object + 0x4Cu, 0x3820Au);
	data_pointer = type_minus_33_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Empty function with no effect; likely a stub or placeholder in the original code. */
void empty_handler_four(void)
{
}

/* Sets the object's state byte at offset 0x32 to 4 and advances its frame counter. */
void set_object_state_four(uint32_t object)
{
	io_write8(object + 0x32u, 4u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Dispatches the enemy's state through init, update, clamp, and slot-clear handlers for the type minus
   77 object. */
uint32_t dispatch_type_minus_77_state(uint32_t return_value, uint16_t state, uint32_t enemy)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_type_minus_77_parts(enemy);
	case 4:
		update_type_minus_77_parts(enemy);
		return return_value;
	case 8:
		clamp_enemy_vertical_position(enemy);
		return return_value;
	case 12:
		check_and_clear_enemy_slots(enemy);
		return return_value;
	}
	unreachable();
}

/* Initializes an object from the type minus 77 parts table, setting its speed, flags, and Y position. */
uint32_t init_type_minus_77_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3F80Au);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x13u, 0xDu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x180u);
	io_write16(object + 0x7Cu, 0x400u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	data_pointer = type_minus_77_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Clamps the Y position of the object and advances its state counter when it reaches the bottom
   threshold. */
void update_type_minus_77_parts(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		clamp_object_y_position(object);
		if (io_read16(object + 0x54u) < 0x41u)
		{
			io_write16(object + 0x54u, 0x40u);
			io_write16(object + 0x7Cu, 0x100u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		}
	}
}

/* Clamps the enemy's vertical position if it goes negative, resets velocities and increments a counter
   when the Y value at offset 0x54 is below a threshold. */
void clamp_enemy_vertical_position(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		clamp_object_y_position(enemy);
		if (io_read16(enemy + 0x54u) < 0x41u)
		{
			io_write16(enemy + 0x54u, 0x40u);
			clear_object_velocities(enemy);
			io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
			check_and_clear_enemy_slots(enemy);
			return;
		}
	}
	check_and_clear_enemy_slots(enemy);
}

/* Clears the enemy slot table if the global flag at 0x43 is set, otherwise leaves it unchanged. */
void check_and_clear_enemy_slots(uint32_t table_base)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x43u) != 0u)
		clear_enemy_slot_table(table_base);
}

/* Resets scroll state and calls render_scroll_phases to render the camera scroll phases for the rider's
   layers. */
void render_rider_scroll(uint32_t *p_scroll_accumulator, uint32_t *p_result_flags, uint32_t *p_scroll_base, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_speed_flags, uint32_t *p_extra_flags, uint32_t *p_handler_type)
{
	uint32_t d1 = 0, d2 = 0, ignored = 0;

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
	unk_1060AD = 0u;
	render_scroll_phases(p_scroll_accumulator, p_result_flags, p_scroll_base, p_x_speed, p_y_speed, p_speed_flags, p_extra_flags, p_handler_type, &ignored);
	unk_1060AD = 1u;
}

/* Initializes the next batch of enemies for a wave from the entity's script, setting their speeds and
   returning the spawn count. */
void stream_handler_02b314(uint32_t enemy, uint32_t *p_return_value, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_object_pointer, uint32_t *p_wave_data_pointer, uint32_t *p_table_address)
{
	uint32_t spawn_data = *p_spawn_data;
	uint32_t extend = 0;
	uint32_t ignored = 0, table_address = 0;

	table_address = child_script_02b32a_ADDRESS;
	initialise_wave_batch(enemy, table_address, &ignored, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_object_pointer, p_wave_data_pointer, p_table_address, &extend);
	*p_return_value = r64 & 0xFFu;
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Dispatches on the state byte to initialize platform parts, check platform snap-down, or update
   platform parts for the enemy. */
void dispatch_platform_snap_state(uint32_t tile_number, uint16_t state, uint32_t enemy, uint32_t *p_result, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = init_type_minus_109_parts(enemy);
		break;
	case 4:
		check_enemy_platform_snap_down(tile_number, enemy, p_result, p_collision_distance, &tile_line, p_target_slot);
		break;
	case 8:
		update_type_minus_109_parts(enemy);
		break;
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Initializes an object from the type minus 109 parts table, setting its speed, flags, and Y position. */
uint32_t init_type_minus_109_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3F80Au);
	data_pointer = type_minus_109_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 0xFu);
	io_write8(object + 6u, 0x40u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Checks the enemy's collision with the platform below and snaps the enemy down onto it, resetting
   velocities and advancing the state counter. */
void check_enemy_platform_snap_down(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, y_position = 0;

	clamp_object_y_position(enemy);
	d6 = 0u;
	r82 = 0u;
	y_position = 0xFFF7u;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &d6, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 6u, 0x40u);
		io_write16(enemy + 0x7Cu, 0x300u);
		io_write16(enemy + 0x78u, 0x80u);
		io_write8(enemy + 0x13u, 0x10u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Clamps the Y position of the object to prevent it from falling too far. */
void update_type_minus_109_parts(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
		clamp_object_y_position(object);
}

/* Unused: Increments the byte at offset 0x71 of the object. */
void unreached_0456f0(uint32_t object)
{
	mem_write8(object + 0x71u, mem_read8(object + 0x71u) + 1u);
}

/* Adds a 16-bit value from the data stream to the object's byte at offset 0x71 and zeroes the byte at
   offset 0x70. */
void advance_object_data_pointer(uint32_t object)
{
	io_write8(object + 0x71u, io_read8(object + 0x71u) + mem_read16(r50));
	io_write8(object + 0x70u, 0u);
	r50 += 2u;
}

/* Reads direction and type bytes from the data stream, initializes the object's sprite group across
   multiple slots, and returns the count. */
uint32_t init_object_sprite_group(uint32_t object)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	io_write8(object + 0x2Bu, mem_read8(r50));
	d0 = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	r50 = a2 + 1u;
	io_write8(object + 0x13u, mem_read8(a2));
	r84 = 0u;
	count = io_read8(object + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = object;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r67 = d1;
	r82 = count;
	return count;
}

/* Reads the group's spawn data, sets each member's facing and sprite direction, and resets their
   animation frame. */
uint32_t setup_enemy_group(uint32_t group)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	io_write8(group + 0x2Bu, mem_read8(r50));
	a2 = r50 + 2u;
	d1 = mem_read8(a2);
	a2++;
	io_write8(group + 0x2Au, mem_read8(a2));
	a2++;
	r50 = a2 + 2u;
	io_write16(group + 0x76u, mem_read16(a2));
	d0 = 0xC0u;
	if (io_read16(group + 0x50u) < 0x100u)
		d0 = 0x40u;
	r84 = 0u;
	count = io_read8(group + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = group;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	unk_105804 |= 1u;
	r67 = d1;
	r82 = count;
	return count;
}

/* Reads a formation record from the spawn table, randomises the horizontal offset, and initialises each
   member of the group with the record's direction and sprite. */
void spawn_group_from_data(uint32_t seed, uint32_t group_object, uint32_t *p_offset, uint32_t *p_count)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t d2 = 0, d4 = 0, offset = 0;
	uint32_t a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	io_write8(group_object + 0x2Bu, mem_read8(r50));
	d0 = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	io_write8(group_object + 0x2Au, mem_read8(a2));
	a2++;
	d2 = mem_read16(a2);
	a2 += 2u;
	offset = mem_read16(a2);
	a2 += 2u;
	r50 = a2 + 2u;
	d4 = mem_read16(a2);
	seed = generate_random_seed(seed);
	seed = (uint32_t)(uint16_t)seed * d4;
	offset += (seed << 16) | (seed >> 16);
	if (io_read16(group_object + 0x50u) < 0x100u)
		offset = (uint16_t)(0u - offset);
	d2 -= offset;
	io_write16(group_object + 0x76u, d2);
	r84 = 0u;
	count = io_read8(group_object + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = group_object;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(group_object + 0x71u, io_read8(group_object + 0x71u) + 1u);
	unk_105804 |= 1u;
	r67 = d1;
	r70 = d2;
	r74 = offset;
	r76 = d4;
	r82 = count;
	*p_offset = (*p_offset & 0xFFFF0000u) | offset;
	*p_count = count;
}

/* Tests the group's x position against the camera bounds and advances the animation frame when it leaves
   the visible area. */
uint32_t check_group_x_bounds(uint32_t x_position, uint32_t group)
{
	uint16_t d7 = 0;

	x_position = (x_position & ~0xFFFFu) | io_read16(group + 0x50u);
	if ((uint16_t)x_position < mem_read16(r50 + 2u) && mem_read16(r50) <= (uint16_t)x_position)
	{
		d7 = io_read16(group + 0x54u);
		if (d7 < mem_read16(r50 + 6u) && mem_read16(r50 + 4u) <= d7)
			io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	}
	r82 = x_position;
	return x_position;
}

/* Tests the group's x position against the camera bounds and always advances the animation frame,
   regardless of visibility. */
uint32_t check_group_x_and_advance(uint32_t x_position, uint32_t group)
{
	uint16_t d7 = 0;

	x_position = (x_position & ~0xFFFFu) | io_read16(group + 0x50u);
	if ((uint16_t)x_position < mem_read16(r50 + 2u) && mem_read16(r50) <= (uint16_t)x_position)
	{
		d7 = io_read16(group + 0x54u);
		if (d7 < mem_read16(r50 + 6u) && mem_read16(r50 + 4u) <= d7)
			io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	}
	io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	r82 = x_position;
	return x_position;
}

/* Reads the next sprite slot offset from the group's data pointer, updates the combined position and
   speed for four sprite slots, and advances the slot counter. */
void update_group_sprite_speeds(uint32_t group, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t d7 = 0, sprite = 0;

	d7 = mem_read16(r50);
	sprite = group + (int16_t)d7;
	r50 += 2u;
	update_entity_sprite_speeds(group, sprite, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &d7);
	io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Reads the group data to find a member's flag and advances the animation frame if the flag is set,
   otherwise just advances it. */
void group_check_member_flag(uint32_t group)
{
	uint32_t a4 = 0;

	a4 = group + (int16_t)mem_read16(r50);
	r50 += 2u;
	if (io_read8(a4 + 0x12u) != 0u)
		io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
	io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
}

/* Looks up a sprite table for the player, computes the facing angle toward a target, and sets the
   direction for each spawned sprite in a group. */
void spawn_group_facing_player(uint32_t player, uint32_t *p_speed, uint32_t *p_count)
{
	uint32_t speed = *p_speed;
	uint16_t count = (uint16_t)*p_count;
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a2 = 0, a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	a2 = r50 + 2u;
	a4 = player + (int16_t)mem_read16(r50);
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	if (zero == 0u)
	{
		compute_sprite_facing_from_offset(player, a4, a6, &speed, &ignored_2, &ignored);
		count = (uint16_t)(mem_read16(a2) - 1u);
		a6 = a4;
		d7 = io_read8(a4 + 0x28u);
		a2 += 2u;
		do
		{
			io_write8(a6 + 0x28u, d7);
			io_write8(a6 + 0x26u, d7);
			a6 += 0x80u;
			t1 = count - 1u;
			count = t1;
			r82 = count;
		} while (t1 != 0xFFFFu);
	}
	io_write8(player + 0x71u, io_read8(player + 0x71u) + 1u);
	r50 = a2;
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Clears a specific flag bit on every member of the enemy group and advances the animation frame. */
void clear_group_member_flags(uint32_t group)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(io_read8(group + 0x21u) - 1u);
	a4 = group;
	do
	{
		io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) & ~4u);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
}

/* Reads the group data to check a member's flag but does not advance the animation frame, leaving that
   to the caller. */
void group_check_member_flag_no_advance(uint32_t group)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(group + 0x16u + (int16_t)d7) & 4u) != 0u)
		io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
}

/* Writes a state value from the script stream into the object, clears a related byte, and advances the
   script cursor by one. */
void set_object_state_and_delay(uint32_t object)
{
	io_write8(object + 0x13u, (uint8_t)mem_read16(r50));
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
}

/* Reads a signed offset from the script stream, ORs a specific flag bit into the object's byte at that
   offset, and advances the script cursor. */
void set_object_script_flag(uint32_t object)
{
	uint32_t t1 = 0;

	t1 = object + 0x39u + (int16_t)mem_read16(r50);
	io_write8(t1, io_read8(t1) | 0x10u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	r50 += 2u;
}

/* Clears the lower two flag bits at the offset from the script stream and advances the script cursor by
   one or two steps, setting a global dirty flag. */
void clear_object_flag_with_delay(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 2u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & ~3u);
		unk_105804 |= 1u;
	}
	else if ((io_read8(object + 0x39u + (int16_t)d7) & 1u) != 0u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		t1 = object + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & ~3u);
		unk_105804 |= 1u;
		return;
	}
}

/* Advances the script cursor by one or two steps based on a flag bit at the offset from the script
   stream, setting a global dirty flag. */
void clear_flag_advance_script(uint32_t object)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(object + 0x39u + (int16_t)d7) & 0x10u) == 0u)
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
	unk_105804 |= 1u;
}

/* Reads values from a table, randomises the group spacing from the base offset, and decrements a
   countdown timer, resetting the stagger counter when it reaches one. */
void stagger_group_spacing(uint32_t group, uint32_t *p_direction, uint32_t *p_base_offset)
{
	uint32_t direction = *p_direction;
	uint16_t base_offset = (uint16_t)*p_base_offset;
	uint32_t a2 = 0, d7 = 0;
	uint16_t t1 = 0;

	if (io_read8(group + 0x73u) == 0u)
	{
		a2 = r50 + 2u;
		base_offset = mem_read16(r50);
		r82 = base_offset;
		r50 = a2 + 2u;
		d7 = mem_read16(a2);
		base_offset = (uint16_t)((base_offset & ~0xFFu) | (r82 & 0xFFu));
		randomise_group_spacing(base_offset, &direction, &d7);
		io_write16(group + 0x74u, d7);
		io_write8(group + 0x73u, io_read8(group + 0x73u) + 1u);
	}
	t1 = io_read16(group + 0x74u);
	io_write16(group + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(group + 0x71u, io_read8(group + 0x71u) + 1u);
		io_write8(group + 0x73u, 0u);
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
	*p_base_offset = (*p_base_offset & 0xFFFF0000u) | base_offset;
}

/* Generates a random spacing value from the base offset using the random seed, and returns the spacing
   and offset. */
void randomise_group_spacing(uint16_t base_offset, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t offset = *p_offset;
	uint16_t spacing = 0;

	offset = (uint16_t)(offset - base_offset);
	spacing = (uint16_t)offset;
	offset = generate_random_seed(offset);
	offset = (uint32_t)(uint16_t)offset * spacing;
	offset = (offset << 16) | (offset >> 16);
	offset = (offset & ~0xFFFFu) | (uint16_t)(offset + base_offset);
	r79 = spacing;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | spacing;
	*p_offset = offset;
}

/* Loads a value from the script stream into the object's delay register and counts it down each frame;
   when the countdown reaches one it advances the script cursor and resets the counter. */
void load_delay_and_count_down(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read8(object + 0x73u) == 0u)
	{
		io_write8(object + 0x72u, mem_read8(mem_read32(r50) + (uint16_t)((uint32_t)unk_104310 << 1)));
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		r50 += 4u;
	}
	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
		io_write16(object + 0x72u, 0u);
	}
}

/* Unused: Copies the source data block into the group object and increments its member counter. */
void unreached_045984(uint32_t group_object, uint32_t source_data)
{
	uint16_t offset = 0;

	mem_write8(group_object + 6u, (uint8_t)mem_read16(source_data));
	offset = 6u;
	copy_object_data(offset, group_object);
	mem_write8(group_object + 0x71u, mem_read8(group_object + 0x71u) + 1u);
}

/* Reads the next speed value from a table, updates the sprite's direction vector, and increments its
   animation frame counter. */
void update_sprite_direction_frame(uint32_t sprite, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = 0;

	io_write16(sprite + 0x76u, mem_read16(r50));
	r50 += 2u;
	set_sprite_direction_from_speed(sprite, &speed, p_direction);
	io_write8(sprite + 0x71u, io_read8(sprite + 0x71u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}
