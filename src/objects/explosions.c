/**
 *    Name:        objects/explosions.c
 *    Description: explosions, hit effects and other effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Starts the object's explosion when its flag is set, sets a direction-dependent speed, and signals the
   explosion to begin. */
void start_explosion(uint32_t object)
{
	uint16_t x_speed = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->animation_flags = 0u;
	x_speed = 0x200u;
	if (OBJECT(object)->mirrored != 0u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	boss_phase_armed = 1u;
}

/* Resets the explosion's timers and speed when its position leaves the screen bounds. */
void check_explosion_bounds(uint32_t object)
{
	if (OBJECT(object)->x < 8u || OBJECT(object)->x >= 0x1F8u)
	{
		OBJECT(object)->step++;
		scene_step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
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
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x33ED8u;
	data_pointer = type_62_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->draw_order = 0x80u;
	OBJECT(object)->state++;
	OBJECT(object)->countdown = 0x78u;
	return parts_remaining;
}

/* Checks the explosion's target and decrements the object's timer, clearing the target flag when it
   expires or the target is gone. */
void check_explosion_target(uint32_t object)
{
	uint32_t linked_address = 0, linked_object = 0;
	uint16_t countdown = 0;
	uint32_t link = 0;

	link = OBJECT(object)->link;
	linked_address = link;
	if (link == 0u)
	{
		if (scene_step == 0u)
		{
			countdown = OBJECT(object)->countdown;
			OBJECT(object)->countdown = countdown - 1u;
			if (countdown == 1u)
			{
				OBJECT(object)->flags = 0u;
				OBJECT(object)->contact_mask = 0u;
			}
			return;
		}
	}
	else
	{
		linked_object = linked_address;
		script_arguments = linked_object;
		if (OBJECT(linked_object)->action < 4u)
		{
			if (scene_step == 0u)
			{
				countdown = OBJECT(object)->countdown;
				OBJECT(object)->countdown = countdown - 1u;
				if (countdown == 1u)
				{
					OBJECT(object)->flags = 0u;
					OBJECT(object)->contact_mask = 0u;
				}
				return;
			}
			OBJECT(object)->flags = 0u;
			OBJECT(object)->contact_mask = 0u;
			return;
		}
	}
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
}

/* Dispatches an explosion object's state, loading explosion parts for the first state or returning the
   value unchanged for the remaining states. */
uint32_t dispatch_explosion_state(uint32_t pass_through_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_024988, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_explosion_parts_ADDRESS:
		return load_explosion_parts(object);
	case noop_empty_ADDRESS:
		noop_empty();
		return pass_through_value;
	case noop_empty_two_ADDRESS:
		noop_empty_two();
		return pass_through_value;
	}
	unreachable();
}

/* Loads explosion part data from the type_minus_3_parts table into the object and increments its part
   counter. */
uint32_t load_explosion_parts(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->animations = 0x38F64u;
	data_pointer = type_minus_3_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* An empty function that does nothing. */
void noop_empty(void)
{
}

/* An empty function that does nothing. */
void noop_empty_two(void)
{
}

/* Unused: An empty function that does nothing. */
void noop_empty_three(void)
{
}

/* Increments the enemy's timer byte when it has expired, and resets a related counter. */
void advance_enemy_timer(uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->state < 0)
	{
		OBJECT(enemy)->state = 1u;
		OBJECT(enemy)->script_position++;
		OBJECT(enemy)->combat = 0u;
	}
}

/* Sets bit 4 in the object's flags at offset 0x60, clears the bytes at offsets 0x13 and 0x16, and
   increments the counter at offset 0x71. */
void set_object_flag_and_step_timer(uint32_t object)
{
	OBJECT(object)->combat |= 0x10u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->script_position++;
}

/* Dispatches the object's state to spawn a blood spray, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_blood_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(handlers_0249f8, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_blood_spray_ADDRESS:
		*p_collision_tile = spawn_blood_spray(object);
		break;
	case clear_object_data_a_ADDRESS:
		clear_object_data_a();
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a dust puff, clear data, set a timer, check a projectile hit,
   or enforce the floor. */
void dispatch_dust_effect_state(uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a18, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_dust_puff_ADDRESS:
		*p_collision_tile = spawn_dust_puff(object);
		break;
	case clear_object_data_a_ADDRESS:
		clear_object_data_a();
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Dispatches the object's state to spawn a debris burst, find a spawn target, set a timer, check a
   projectile hit, or enforce the floor. */
void dispatch_debris_effect_state(uint16_t state_index, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_024a38, 0xCu + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case spawn_debris_burst_ADDRESS:
		*p_collision_tile = spawn_debris_burst(object);
		break;
	case find_nearest_spawn_target_ADDRESS:
		find_nearest_spawn_target(object, p_tile_number, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case set_object_state_with_timer_ADDRESS:
		set_object_state_with_timer(object);
		break;
	case check_enemy_projectile_hit_ADDRESS:
		check_enemy_projectile_hit(*p_tile_number, object, p_collision_tile, p_y_distance, p_spawn_type, p_target_slot);
		break;
	case enforce_object_floor_ADDRESS:
		enforce_object_floor(object);
		break;
	}
}

/* Sets the object's animation and frame type, loads blood spray part data into it, and increments its
   part counter. */
uint32_t spawn_blood_spray(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 8u;
	data_pointer = part_records_024a9c_ADDRESS;
	OBJECT(object)->animations = 0x38F64u;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets the object's animation and frame type, loads part data for a dust puff effect, and increments its
   part counter. */
uint32_t spawn_dust_puff(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Au;
	data_pointer = part_records_024a9c_ADDRESS;
	OBJECT(object)->animations = 0x38F64u;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Sets the object's animation and frame type, loads part data for a debris burst effect, and increments
   its part counter. */
uint32_t spawn_debris_burst(uint32_t object)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(object)->draw_order = 8u;
	OBJECT(object)->animation = 0x1Eu;
	data_pointer = part_records_024aa4_ADDRESS;
	OBJECT(object)->animations = 0x38F64u;
	load_object_data_from_table(object, &parts_remaining, &ignored, &data_pointer);
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Finds the nearest active sprite to the object and either assigns it as the spawn target or resets the
   object's state if none is found. */
void find_nearest_spawn_target(uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t y_offset = 0;
	uint32_t link = 0, spawn_type = 0;

	spawn_type = 0u;
	y_offset = 0xFFEFu;
	find_nearest_active_sprite((uint16_t)spawn_type, y_offset, object, p_tile_number, &y_distance, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	if (carry)
	{
		OBJECT(object)->link = *p_target_slot;
		fetch_x_offset_0_7 = spawn_type;
		fetch_x_offset_16_31 = spawn_type;
		clear_object_data_a();
	}
	else
	{
		OBJECT(object)->state = 0xFFu;
		if (OBJECT(object)->link != 0u)
		{
			link = OBJECT(object)->link;
			nearby_player = link;
			spawn_type = OBJECT(object)->combat_detail;
			spawn_type = spawn_type & ~0xFu;
			OBJECT(object)->combat_detail = (mem_read8(link + 0x61u) & 0xFu) | spawn_type;
		}
		fetch_x_offset_0_7 = spawn_type;
		fetch_x_offset_16_31 = spawn_type;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_spawn_type = spawn_type;
}

/* This function is called by the game but has an empty body, so it performs no operations on the object. */
void clear_object_data_a(void)
{
}

/* Decrements the byte at offset 0x31, sets bit 7 in the flags at offset 0x60, resets the words at 0x62
   and 0xA, clears bit 2 at offset 0x16, and sets the timer at 0x7E and the byte at offset 6. */
void set_object_state_with_timer(uint32_t object)
{
	OBJECT(object)->state--;
	OBJECT(object)->combat |= 0x80u;
	OBJECT(object)->start_health = 0xFFFFu;
	OBJECT(object)->health = OBJECT(object)->start_health;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object)->y_acceleration = -0x30;
	OBJECT(object)->draw_order = 0x40u;
}

/* Checks the enemy for a hit, and on contact it adjusts the position, clears the velocities, decrements
   the hit counter, plays a pain sound and sets the knockdown state. */
void check_enemy_projectile_hit(uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, y_position = 0;

	clamp_object_y_position(enemy);
	*p_y_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(enemy);
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy)->state--;
		enemy_pain_sound(enemy);
		OBJECT(enemy)->attack = 4u;
		collision_tile = (collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			collision_tile = (collision_tile & ~0xFFFFu) | (uint16_t)(0u - ((collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u)));
		OBJECT(enemy)->y_acceleration = -0x40;
		y_distance = (y_distance & ~0xFFFFu) | 0x280u;
		ground_distance_0_7 = y_distance;
		object = enemy;
		*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Clamps the object's vertical position to the floor value. */
void enforce_object_floor(uint32_t object)
{
	clamp_object_y_position(object);
}

/* Dispatches on the object's state byte to update the hit effect or step the explosion object state,
   writing back the updated y position. */
void dispatch_hit_effect_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch (OBJECT(object)->action)
	{
	case 0:
		update_hit_effect_object(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 1:
		step_object_state(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the hit effect by dispatching on its state to start stun, reset, tick timer, or update
   direction, then updates the child spawner and sets the hit-effect frame. */
void update_hit_effect_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		start_hit_stun(object);
		break;
	case 1:
		reset_object_and_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		tick_object_timer_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 3:
		update_stun_direction_spawn_child(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	update_child_spawner_object(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	set_hit_effect_frame(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Puts the object into a hit-stun animation, sets its position, increments its frame counter and
   activates it. */
void start_hit_stun(uint32_t object)
{
	OBJECT(object)->x_speed = 0x380;
	OBJECT(object + 0x80u)->scroll_offset = 0x33Au;
	OBJECT(object)->step++;
	OBJECT(object + 0x200u)->draw_order = 8u;
}

/* When the object's position drops below a threshold, resets its timer and animation state, then spawns
   a child wave batch. */
void reset_object_and_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	if (OBJECT(object)->x <= 0x160u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->x_speed = 0x400;
		OBJECT(object)->wait = 0x10u;
	}
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Looks up the hit-effect frame from the object's direction and stores it in the effect's frame fields. */
void set_hit_effect_frame(uint32_t object)
{
	uint8_t effect_frame = 0;

	effect_frame = mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)OBJECT(object)->timer << 2)) + ((uint8_t)vblank_count & 7u));
	OBJECT(object)->target = (OBJECT(object)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x180u)->target = (OBJECT(object + 0x180u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x200u)->target = (OBJECT(object + 0x200u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	OBJECT(object + 0x280u)->target = (OBJECT(object + 0x280u)->target & 0xFF00FFFFu) | ((effect_frame & 0xFFu) << 16u);
	fetch_x_offset_0_7 = effect_frame;
}

/* Decrements the object's timer at offset 0x72, bumps a sub-counter when it reaches one, then spawns a
   child wave batch. */
void tick_object_timer_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint8_t wait = 0;

	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
		OBJECT(object)->step++;
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the object's hit-stun timer, spawns a child wave batch, and toggles its facing direction. */
void update_stun_direction_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	update_hit_stun_timer(object);
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	toggle_object_direction(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements the object's hit-stun timer and adjusts its animation position based on the timer and
   speed. */
void update_hit_stun_timer(uint32_t object)
{
	uint16_t scroll_offset = 0;

	if (OBJECT(object + 0x80u)->scroll_offset == 0u)
		return;
	scroll_offset = OBJECT(object + 0x80u)->scroll_offset;
	OBJECT(object + 0x80u)->scroll_offset = scroll_offset - 1u;
	if (scroll_offset == 1u)
	{
		OBJECT(object)->x_speed = 0x480;
		return;
	}
	if (OBJECT(object)->x < 0x168u)
	{
		OBJECT(object)->x_speed = 0x430;
		return;
	}
	if (OBJECT(object)->x <= 0x1A8u)
		return;
	OBJECT(object)->x_speed = 0x3D0;
}

/* Unused: Sets the object's speed field to a small positive or large negative value depending on a
   threshold comparison. */
void unreached_0417c6(uint32_t object)
{
	if (mem_read16(object + 0x54u) < 0x30u)
	{
		mem_write16(object + 0x7Cu, 8u);
		return;
	}
	if (mem_read16(object + 0x54u) <= 0x38u)
		return;
	mem_write16(object + 0x7Cu, 0xFFF8u);
}

/* Reads a child script index from the object, initialises a wave batch from the corresponding table, and
   advances the index. */
void spawn_child_wave_from_index(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint16_t script_index = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if (OBJECT(object + 0x80u)->scroll_offset == 0u || group1_enemy_count != 0u)
		return;
	script_index = (uint16_t)(int8_t)OBJECT(object)->countdown_byte;
	script_index = (uint16_t)((script_index & ~0xFFu) | TABLE8(data_041826, (uint32_t)(int16_t)script_index));
	if ((uint8_t)script_index == 0xFFu)
		return;
	table_address = TABLE32(child_script_table_04182a, (uint32_t)(int16_t)((uint32_t)script_index << 2));
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = probe_x_0_7 & 0xFFu;
	OBJECT(script_arguments)->link = object;
	OBJECT(object)->countdown_byte++;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the enemy's state, plays an explosion sound, and spawns a linked explosion object at the
   enemy's position. */
void enemy_spawn_explosion_child(uint32_t enemy)
{
	uint8_t colour_override = 0, sound_byte = 0;
	uint16_t y = 0;
	uint32_t object = 0;

	OBJECT(enemy)->parts = 3u;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	OBJECT(enemy)->x_acceleration = -0x20;
	OBJECT(enemy)->animation = 0x20u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->base_offset_x = 0;
	OBJECT(enemy + 0x80u)->base_offset_x = 0;
	OBJECT(enemy + 0x100u)->base_offset_x = 0;
	OBJECT(enemy)->colour_override = OBJECT(enemy + 0x80u)->colour_override;
	OBJECT(enemy)->step++;
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
	object = enemy + 0x180u;
	OBJECT(object)->kind = 0xFu;
	OBJECT(object)->parts = 3u;
	OBJECT(object)->animations = OBJECT(enemy)->animations;
	OBJECT(object)->action = 0x22u;
	OBJECT(object)->base_offset_x = 0;
	OBJECT(object + 0x80u)->base_offset_x = 0;
	OBJECT(object + 0x100u)->base_offset_x = 0;
	OBJECT(object)->status = OBJECT(enemy)->status;
	OBJECT(object)->script_position = OBJECT(enemy)->script_position;
	OBJECT(object)->speed = OBJECT(enemy)->speed;
	OBJECT(object)->x = OBJECT(enemy)->x;
	y = (uint16_t)(OBJECT(enemy)->y + 0x18u);
	OBJECT(object)->y = y;
	OBJECT(object)->action_time = y - 0x38u;
	OBJECT(object + 0x100u)->colour_override = OBJECT(enemy + 0x180u)->colour_override;
	colour_override = OBJECT(enemy + 0x100u)->colour_override;
	OBJECT(enemy + 0x100u)->colour_override = 0u;
	OBJECT(object)->colour_override = colour_override;
	OBJECT(object + 0x80u)->colour_override = colour_override;
	nearby_player = object;
}

/* Resets the enemy's timer fields at offsets 0x78 and 0x7A to zero and clears a flag bit when the timer
   value drops below 32. */
void reset_enemy_if_timer_low(uint32_t enemy)
{
	if ((uint16_t)OBJECT(enemy)->x_speed < 0x20u)
	{
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy + 0x100u)->flags &= 0x7Fu;
	}
}

/* Dispatches the cart's arrival state machine by its current step, calling the appropriate handler for
   each phase of the arrival sequence. */
void dispatch_cart_arrival_state(uint32_t cart)
{
	switch ((uint32_t)(int8_t)OBJECT(cart)->step)
	{
	case 0:
		start_cart_arrival(cart);
		return;
	case 1:
		update_cart_arrival(cart);
		return;
	case 2:
		handle_enemy_arrival_state(cart);
		return;
	case 3:
		cart_arrival_check();
		return;
	}
}

/* Sets the cart's state to arrival, copies its target position, and advances its animation frame. */
void start_cart_arrival(uint32_t cart)
{
	OBJECT(cart)->animation = 0x22u;
	OBJECT(cart)->animation_flags = 0u;
	OBJECT(cart)->x_speed = OBJECT(cart)->speed;
	OBJECT(cart)->y_speed = 0x300;
	OBJECT(cart)->y_acceleration = -0x40;
	OBJECT(cart)->step++;
}

/* Moves the cart toward its target and stops it, clearing movement flags and advancing the animation,
   when it arrives or overshoots. */
void update_cart_arrival(uint32_t cart)
{
	uint16_t y_overshoot = 0;
	uint16_t action_time = 0, adjusted_y = 0;

	if (OBJECT(cart)->y_speed < -0x700)
	{
		OBJECT(cart)->y_speed = -0x700;
		OBJECT(cart)->y_acceleration = 0;
	}
	action_time = OBJECT(cart)->action_time;
	adjusted_y = OBJECT(cart)->y - 0x20u;
	y_overshoot = (uint16_t)(adjusted_y - action_time);
	if ((int16_t)adjusted_y <= (int16_t)action_time)
	{
		OBJECT(cart)->y += 0u - y_overshoot;
		OBJECT(cart)->x_acceleration = -0x10;
		OBJECT(cart)->y_acceleration = 0;
		OBJECT(cart)->y_speed = 0;
		OBJECT(cart)->animation_flags &= ~4u;
		OBJECT(cart + 0x80u)->animation_flags &= ~4u;
		OBJECT(cart + 0x100u)->animation_flags &= ~4u;
		OBJECT(cart + 0x80u)->colour_override = OBJECT(cart + 0x100u)->colour_override;
		OBJECT(cart)->step++;
	}
}

/* Checks if the enemy's position counter has reached the threshold and processes arrival logic or resets
   the enemy's action state. */
void handle_enemy_arrival_state(uint32_t enemy)
{
	if ((uint16_t)OBJECT(enemy)->x_speed >= 0x10u)
	{
		cart_arrival_check();
		return;
	}
	OBJECT(enemy)->step++;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->animation = 0x26u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy + 0x100u)->colour_override = OBJECT(enemy)->colour_override;
	OBJECT(enemy)->colour_override = OBJECT(enemy + 0x80u)->colour_override;
}

/* Checks the cart's arrival status and processes its state logic. */
void cart_arrival_check(void)
{
}

/* Unused: Checks a map collision for the object, sets or clears the flip bit on its sprite flags based
   on a lookup table, and decrements the object's timer, zeroing its position when it reaches zero. */
void unreached_04b5b8(uint16_t linked_index, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t sprite_flags, uint32_t object)
{
	uint8_t flip_bit_index = 0;
	uint32_t ignored = 0, sprite_flags_2 = 0;
	uint16_t countdown_timer = 0;

	sprite_flags = LINKED(sprite_flags, (uint16_t)linked_index);
	fetch_x_offset_0_7 = sprite_flags;
	sprite_flags_2 = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, &collision_tile, &y_distance, &sprite_flags, &sprite_flags_2, &ignored);
	sprite_flags = LINKED(sprite_flags, mem_read16(object + 0x74u));
	flip_bit_index = (uint8_t)(uint16_t)sprite_flags;
	sprite_flags = LINKED(sprite_flags, (uint16_t)sprite_flags >> 4);
	sprite_flags = LINKED(sprite_flags, (uint16_t)(sprite_flags << 1));
	sprite_flags = LINKED(sprite_flags, data_04b612[(uint16_t)sprite_flags / 2u]);
	if ((sprite_flags & shl32(1u, (int)(flip_bit_index & 0xFu))) != 0u)
	{
		mem_write8(object + 2u, mem_read8(object + 2u) | 0x80u);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		mem_write8(object + 2u, mem_read8(object + 2u) & 0x7Fu);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) & 0x7Fu);
	}
	countdown_timer = mem_read16(object + 0x74u);
	mem_write16(object + 0x74u, countdown_timer - 1u);
	if (countdown_timer == 0u)
	{
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object, 0u);
		mem_write16(object + 6u, 0u);
	}
}

/* Sets up an explosion object with its graphic, animation speed, and initial frame. */
void init_explosion_object(uint32_t object)
{
	OBJECT(object)->table = 0x15800u;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object)->table = 0x15854u;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
}

/* Counts down the entity's delay timer and, when it expires and a flag bit is set, decrements the sprite
   frame timer and recomputes sprite speeds, advancing the frame counter. */
void tick_entity_delayed_sprite(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(entity)->wait == 0u)
	{
		if ((OBJECT(entity)->animation_flags & 4u) != 0u)
		{
			OBJECT(entity)->action_time_byte--;
			compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &object);
			if (OBJECT(object)->mode != 0u)
				OBJECT(entity)->sub_step++;
		}
	}
	else
	{
		wait = OBJECT(entity)->wait;
		OBJECT(entity)->wait = wait - 1u;
		if (wait == 1u)
		{
			if ((OBJECT(entity)->animation_flags & 4u) != 0u)
			{
				OBJECT(entity)->action_time_byte--;
				compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &object);
				if (OBJECT(object)->mode != 0u)
					OBJECT(entity)->sub_step++;
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates the window group's facing, decrements its timers, checks if it is still in the window, and
   returns the computed angle and direction components. */
void update_window_group(uint32_t group_object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t combined_angle = 0, facing_table_pointer = 0, facing_x_component = 0, ignored = 0, window_object = 0;
	uint8_t action_time_byte = 0;

	window_object = group_object;
	lookup_sprite_table(window_object, &ignored, &facing_table_pointer, &zero);
	compute_sprite_facing_from_offset(group_object, window_object, facing_table_pointer, &combined_angle, &facing_x_component, &ignored);
	aim_angle = OBJECT(group_object)->aim_angle;
	if (aim_angle != OBJECT(group_object)->angle)
	{
		OBJECT(group_object)->angle = aim_angle;
		OBJECT(group_object + 0x80u)->angle = aim_angle;
		OBJECT(group_object + 0x100u)->angle = aim_angle;
		if (OBJECT(group_object)->kind == 0x31u)
			OBJECT(group_object + 0x180u)->angle = aim_angle;
		OBJECT(group_object)->animation = 0x19u;
		OBJECT(group_object)->animation_flags = 0u;
	}
	action_time_byte = OBJECT(group_object)->action_time_byte;
	OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(group_object)->sub_step--;
	else
	{
		check_group_in_window(group_object, &facing_x_component, &ignored, &inside_window);
		if (inside_window == 0u)
			start_explosion_cleanup(group_object);
		else
			OBJECT(group_object)->sub_step++;
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (facing_x_component & 0xFFFFu);
}

/* Advances the explosion's animation frame and sets its active flag when the object is active. */
void advance_explosion_frame(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Starts an explosion on an object, checking for an active explosion first, then setting the state and
   animation frame. */
void start_explosion_state(uint32_t object)
{
	uint8_t saved_object_flags = 0, cleared_object_flags = 0, final_object_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	cleared_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = cleared_object_flags & ~1u;
	if ((cleared_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0x1Au;
	OBJECT(object)->animation_flags = 0u;
	final_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = final_object_flags & 0xEFu;
	if ((final_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->action_time_byte = TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* Forces the explosion to its final animation frame when the object is active. */
void force_explosion_final_frame(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->sub_step = 6u;
}

/* Advances the explosion's cleanup timer and resets its animation frame counter. */
void start_explosion_cleanup(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
}

/* Checks the explosion object's map collision and animation, then dispatches cleanup, state handling, or
   direction restoration based on its sub-state. */
void update_explosion_entity(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t direction = *p_direction;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			finish_explosion_cleanup(object);
			break;
		case 1:
			dispatch_entity_state_handler(object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &direction);
			break;
		case 2:
			restore_explosion_direction(object);
			break;
		}
	}
	*p_x_position = x_position;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Finishes the explosion cleanup by advancing its timer, resetting its animation frame, and clearing its
   state flags. */
void finish_explosion_cleanup(uint32_t object)
{
	uint8_t angle = 0;

	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->target_angle = OBJECT(object)->angle;
	angle = 0x70u;
	OBJECT(object)->angle = 0x70u;
	OBJECT(object + 0x80u)->angle = 0x70u;
	OBJECT(object + 0x100u)->angle = 0x70u;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = angle;
	OBJECT(object)->animation = 0x1Bu;
	OBJECT(object)->animation_flags = 0u;
}

/* Reads the object's state byte and dispatches the matching handler for delayed sprite, explosion, or
   enemy direction updates. */
void dispatch_entity_state_handler(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_speed, uint32_t *p_y_direction)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t y_direction = *p_y_direction;
	uint16_t state_shifted = 0;

	state_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch ((uint32_t)(int16_t)state_shifted)
	{
	case 4:
		tick_entity_delayed_sprite(state_shifted, object, p_direction, p_tile_number, p_collision_tile, &y_speed, &y_direction);
		break;
	case 12:
		advance_explosion_frame(object);
		break;
	case 20:
		force_explosion_final_frame(object);
		break;
	case 24:
		start_explosion_cleanup(object);
		break;
	case 0:
		init_boss_wanted_object(object);
		break;
	case 8:
		update_enemy_sprite_direction(object, &y_speed, &y_direction);
		break;
	case 16:
		start_explosion_variant(object);
		break;
	}
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | (y_speed & 0xFFFFu);
	*p_y_direction = (*p_y_direction & 0xFFFF0000u) | (y_direction & 0xFFFFu);
}

/* Restores the explosion's direction and updates its sprite type based on whether it has a saved
   direction. */
void restore_explosion_direction(uint32_t object)
{
	uint8_t angle = 0;
	uint8_t saved_angle = 0;

	OBJECT(object)->action = 0xCu;
	saved_angle = OBJECT(object)->target_angle;
	angle = saved_angle;
	if (saved_angle != 0u)
		OBJECT(object)->action = 0xDu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = angle;
}

/* Sets up a wanted-poster or boss object by writing its animation table, picking a default speed value,
   clearing its direction and animation index, and incrementing its animation frame counter. */
void init_boss_wanted_object(uint32_t object)
{
	OBJECT(object)->table = 0x1581Cu;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object)->table = 0x15870u;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
}

/* Updates the enemy's facing and explosion timers, checks the window region, and returns the computed
   angle and direction components. */
void update_enemy_sprite_direction(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t combined_angle = 0, ignored = 0, object_slot = 0, sprite_offset = 0, x_component = 0;
	uint8_t action_time_byte = 0;

	object_slot = object;
	lookup_sprite_table(object_slot, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(object, object_slot, sprite_offset, &combined_angle, &x_component, &ignored);
	aim_angle = OBJECT(object)->aim_angle;
	if (aim_angle != OBJECT(object)->angle)
	{
		OBJECT(object)->angle = aim_angle;
		OBJECT(object + 0x80u)->angle = aim_angle;
		OBJECT(object + 0x100u)->angle = aim_angle;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = aim_angle;
		OBJECT(object)->animation = 0x1Cu;
		OBJECT(object)->animation_flags = 0u;
	}
	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(object)->sub_step--;
	else
	{
		check_group_in_window(object, &x_component, &ignored, &inside_window);
		if (inside_window == 0u)
			start_explosion_cleanup(object);
		else
			OBJECT(object)->sub_step++;
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
}

/* Starts an explosion on an object using a different state value, with the same explosion-cleanup check
   and animation setup. */
void start_explosion_variant(uint32_t object)
{
	uint8_t saved_object_flags = 0, cleared_object_flags = 0, final_object_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	cleared_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = cleared_object_flags & ~1u;
	if ((cleared_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0x1Du;
	OBJECT(object)->animation_flags = 0u;
	final_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = final_object_flags & 0xEFu;
	if ((final_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0x10u;
		OBJECT(object)->action_time_byte = TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}
