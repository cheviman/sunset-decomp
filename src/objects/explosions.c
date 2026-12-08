/**
 *    Name:        objects/explosions.c
 *    Description: explosions, hit effects and other effects
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_3_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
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
	if ((int8_t)io_read8(enemy + 0x31u) < 0)
	{
		io_write8(enemy + 0x31u, 1u);
		io_write8(enemy + 0x71u, io_read8(enemy + 0x71u) + 1u);
		io_write8(enemy + 0x60u, 0u);
	}
}

/* Sets bit 4 in the object's flags at offset 0x60, clears the bytes at offsets 0x13 and 0x16, and
   increments the counter at offset 0x71. */
void set_object_flag_and_step_timer(uint32_t object)
{
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x10u);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x71u, io_read8(object + 0x71u) + 1u);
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
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 8u);
	data_pointer = part_records_024a9c_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's animation and frame type, loads part data for a dust puff effect, and increments its
   part counter. */
uint32_t spawn_dust_puff(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Au);
	data_pointer = part_records_024a9c_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Sets the object's animation and frame type, loads part data for a debris burst effect, and increments
   its part counter. */
uint32_t spawn_debris_burst(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 8u);
	io_write8(object + 0x13u, 0x1Eu);
	data_pointer = part_records_024aa4_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Finds the nearest active sprite to the object and either assigns it as the spawn target or resets the
   object's state if none is found. */
void find_nearest_spawn_target(uint32_t object, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_spawn_type, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t y_offset = 0;
	uint32_t a1 = 0, spawn_type = 0;

	spawn_type = 0u;
	y_offset = 0xFFEFu;
	find_nearest_active_sprite((uint16_t)spawn_type, y_offset, object, p_tile_number, &y_distance, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	if (carry)
	{
		io_write32(object + 0x40u, *p_target_slot);
		r82 = spawn_type;
		r84 = spawn_type;
		clear_object_data_a();
	}
	else
	{
		io_write8(object + 0x31u, 0xFFu);
		if (io_read32(object + 0x40u) != 0u)
		{
			a1 = io_read32(object + 0x40u);
			r49 = a1;
			spawn_type = io_read8(object + 0x61u);
			spawn_type = spawn_type & ~0xFu;
			io_write8(object + 0x61u, (mem_read8(a1 + 0x61u) & 0xFu) | spawn_type);
		}
		r82 = spawn_type;
		r84 = spawn_type;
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
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x80u);
	io_write16(object + 0x62u, 0xFFFFu);
	io_write16(object + 0xAu, io_read16(object + 0x62u));
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write16(object + 0x7Eu, 0xFFD0u);
	io_write8(object + 6u, 0x40u);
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
	r82 = 0u;
	r84 = 0u;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, p_y_position, &y_position, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		clear_object_velocities(enemy);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) - 1u);
		enemy_pain_sound(enemy);
		io_write8(enemy + 0x6Eu, 4u);
		collision_tile = (collision_tile & ~0xFFu) | 0x10u;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFFFu) | (uint16_t)(0u - ((collision_tile & ~0xFF00u) | (r76 & 0xFF00u)));
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x280u;
		r79 = y_distance;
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

	switch (io_read8(object + 0x2Au))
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

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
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
	io_write16(object + 0x78u, 0x380u);
	io_write16(object + 0xB0u, 0x33Au);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x206u, 8u);
}

/* When the object's position drops below a threshold, resets its timer and animation state, then spawns
   a child wave batch. */
void reset_object_and_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	if (io_read16(object + 0x50u) <= 0x160u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x78u, 0x400u);
		io_write8(object + 0x72u, 0x10u);
	}
	spawn_child_wave_from_index(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Looks up the hit-effect frame from the object's direction and stores it in the effect's frame fields. */
void set_hit_effect_frame(uint32_t object)
{
	uint8_t d6 = 0;

	d6 = mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(object + 0x30u) << 2)) + ((uint8_t)unk_104176 & 7u));
	io_write8(object + 0x5Du, d6);
	io_write8(object + 0x1DDu, d6);
	io_write8(object + 0x25Du, d6);
	io_write8(object + 0x2DDu, d6);
	r82 = d6;
}

/* Decrements the object's timer at offset 0x72, bumps a sub-counter when it reaches one, then spawns a
   child wave batch. */
void tick_object_timer_spawn_child(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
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
	uint16_t t1 = 0;

	if (io_read16(object + 0xB0u) == 0u)
		return;
	t1 = io_read16(object + 0xB0u);
	io_write16(object + 0xB0u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x78u, 0x480u);
		return;
	}
	if (io_read16(object + 0x50u) < 0x168u)
	{
		io_write16(object + 0x78u, 0x430u);
		return;
	}
	if (io_read16(object + 0x50u) <= 0x1A8u)
		return;
	io_write16(object + 0x78u, 0x3D0u);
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
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if (io_read16(object + 0xB0u) == 0u || unk_105CA1 != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(object + 0x32u);
	d7 = (uint16_t)((d7 & ~0xFFu) | TABLE8(data_041826, (uint32_t)(int16_t)d7));
	if ((uint8_t)d7 == 0xFFu)
		return;
	table_address = TABLE32(child_script_table_04182a, (uint32_t)(int16_t)((uint32_t)d7 << 2));
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write32(r50 + 0x40u, object);
	io_write8(object + 0x32u, io_read8(object + 0x32u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the enemy's state, plays an explosion sound, and spawns a linked explosion object at the
   enemy's position. */
void enemy_spawn_explosion_child(uint32_t enemy)
{
	uint8_t d7_2 = 0, sound_byte = 0;
	uint16_t d7 = 0;
	uint32_t a1 = 0;

	io_write8(enemy + 0x21u, 3u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	io_write16(enemy + 0x7Au, 0xFFE0u);
	io_write8(enemy + 0x13u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x5Cu, 0u);
	io_write16(enemy + 0xDCu, 0u);
	io_write16(enemy + 0x15Cu, 0u);
	io_write8(enemy + 0x6Cu, io_read8(enemy + 0xECu));
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
	a1 = enemy + 0x180u;
	io_write8(a1 + 0x20u, 0xFu);
	io_write8(a1 + 0x21u, 3u);
	io_write32(a1 + 0x4Cu, io_read32(enemy + 0x4Cu));
	io_write8(a1 + 0x2Au, 0x22u);
	io_write16(a1 + 0x5Cu, 0u);
	io_write16(a1 + 0xDCu, 0u);
	io_write16(a1 + 0x15Cu, 0u);
	io_write16(a1 + 0x22u, io_read16(enemy + 0x22u));
	io_write8(a1 + 0x71u, io_read8(enemy + 0x71u));
	io_write16(a1 + 0x76u, io_read16(enemy + 0x76u));
	io_write16(a1 + 0x50u, io_read16(enemy + 0x50u));
	d7 = (uint16_t)(io_read16(enemy + 0x54u) + 0x18u);
	io_write16(a1 + 0x54u, d7);
	io_write16(a1 + 0x74u, d7 - 0x38u);
	io_write8(a1 + 0x16Cu, io_read8(enemy + 0x1ECu));
	d7_2 = io_read8(enemy + 0x16Cu);
	io_write8(enemy + 0x16Cu, 0u);
	io_write8(a1 + 0x6Cu, d7_2);
	io_write8(a1 + 0xECu, d7_2);
	r49 = a1;
}

/* Resets the enemy's timer fields at offsets 0x78 and 0x7A to zero and clears a flag bit when the timer
   value drops below 32. */
void reset_enemy_if_timer_low(uint32_t enemy)
{
	if (io_read16(enemy + 0x78u) < 0x20u)
	{
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) & 0x7Fu);
	}
}

/* Dispatches the cart's arrival state machine by its current step, calling the appropriate handler for
   each phase of the arrival sequence. */
void dispatch_cart_arrival_state(uint32_t cart)
{
	switch ((uint32_t)(int8_t)io_read8(cart + 0x73u))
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
	io_write8(cart + 0x13u, 0x22u);
	io_write8(cart + 0x16u, 0u);
	io_write16(cart + 0x78u, io_read16(cart + 0x76u));
	io_write16(cart + 0x7Cu, 0x300u);
	io_write16(cart + 0x7Eu, 0xFFC0u);
	io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
}

/* Moves the cart toward its target and stops it, clearing movement flags and advancing the animation,
   when it arrives or overshoots. */
void update_cart_arrival(uint32_t cart)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(cart + 0x7Cu) < -0x700)
	{
		io_write16(cart + 0x7Cu, 0xF900u);
		io_write16(cart + 0x7Eu, 0u);
	}
	t1 = io_read16(cart + 0x74u);
	t2 = io_read16(cart + 0x54u) - 0x20u;
	d7 = (uint16_t)(t2 - t1);
	if ((int16_t)t2 <= (int16_t)t1)
	{
		io_write16(cart + 0x54u, io_read16(cart + 0x54u) + (0u - d7));
		io_write16(cart + 0x7Au, 0xFFF0u);
		io_write16(cart + 0x7Eu, 0u);
		io_write16(cart + 0x7Cu, 0u);
		io_write8(cart + 0x16u, io_read8(cart + 0x16u) & ~4u);
		io_write8(cart + 0x96u, io_read8(cart + 0x96u) & ~4u);
		io_write8(cart + 0x116u, io_read8(cart + 0x116u) & ~4u);
		io_write8(cart + 0xECu, io_read8(cart + 0x16Cu));
		io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
	}
}

/* Checks if the enemy's position counter has reached the threshold and processes arrival logic or resets
   the enemy's action state. */
void handle_enemy_arrival_state(uint32_t enemy)
{
	if (io_read16(enemy + 0x78u) >= 0x10u)
	{
		cart_arrival_check();
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write8(enemy + 0x13u, 0x26u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x16Cu, io_read8(enemy + 0x6Cu));
	io_write8(enemy + 0x6Cu, io_read8(enemy + 0xECu));
}

/* Checks the cart's arrival status and processes its state logic. */
void cart_arrival_check(void)
{
}

/* Unused: Checks a map collision for the object, sets or clears the flip bit on its sprite flags based
   on a lookup table, and decrements the object's timer, zeroing its position when it reaches zero. */
void unreached_04b5b8(uint16_t linked_index, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t sprite_flags, uint32_t object)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, sprite_flags_2 = 0;
	uint16_t t1 = 0;

	sprite_flags = LINKED(sprite_flags, (uint16_t)linked_index);
	r82 = sprite_flags;
	sprite_flags_2 = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, &collision_tile, &y_distance, &sprite_flags, &sprite_flags_2, &ignored);
	sprite_flags = LINKED(sprite_flags, mem_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)sprite_flags;
	sprite_flags = LINKED(sprite_flags, (uint16_t)sprite_flags >> 4);
	sprite_flags = LINKED(sprite_flags, (uint16_t)(sprite_flags << 1));
	sprite_flags = LINKED(sprite_flags, data_04b612[(uint16_t)sprite_flags / 2u]);
	if ((sprite_flags & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		mem_write8(object + 2u, mem_read8(object + 2u) | 0x80u);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		mem_write8(object + 2u, mem_read8(object + 2u) & 0x7Fu);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) & 0x7Fu);
	}
	t1 = mem_read16(object + 0x74u);
	mem_write16(object + 0x74u, t1 - 1u);
	if (t1 == 0u)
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
	io_write32(object + 0x48u, 0x15800u);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write32(object + 0x48u, 0x15854u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Counts down the entity's delay timer and, when it expires and a flag bit is set, decrements the sprite
   frame timer and recomputes sprite speeds, advancing the frame counter. */
void tick_entity_delayed_sprite(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(entity + 0x72u) == 0u)
	{
		if ((io_read8(entity + 0x16u) & 4u) != 0u)
		{
			io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
			compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
			if (io_read8(sprite + 0x12u) != 0u)
				io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
		}
	}
	else
	{
		t1 = io_read8(entity + 0x72u);
		io_write8(entity + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((io_read8(entity + 0x16u) & 4u) != 0u)
			{
				io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
				compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
				if (io_read8(sprite + 0x12u) != 0u)
					io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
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
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = group_object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(group_object, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(group_object + 0x28u);
	if (d7 != io_read8(group_object + 0x26u))
	{
		io_write8(group_object + 0x26u, d7);
		io_write8(group_object + 0xA6u, d7);
		io_write8(group_object + 0x126u, d7);
		if (io_read8(group_object + 0x20u) == 0x31u)
			io_write8(group_object + 0x1A6u, d7);
		io_write8(group_object + 0x13u, 0x19u);
		io_write8(group_object + 0x16u, 0u);
	}
	t1 = io_read8(group_object + 0x74u);
	io_write8(group_object + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) - 1u);
	else
	{
		check_group_in_window(group_object, &d6, &ignored, &carry);
		if (carry == 0u)
			start_explosion_cleanup(group_object);
		else
			io_write8(group_object + 0x75u, io_read8(group_object + 0x75u) + 1u);
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Advances the explosion's animation frame and sets its active flag when the object is active. */
void advance_explosion_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Starts an explosion on an object, checking for an active explosion first, then setting the state and
   animation frame. */
void start_explosion_state(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x13u, 0x1Au);
	io_write8(object + 0x16u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Forces the explosion to its final animation frame when the object is active. */
void force_explosion_final_frame(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x75u, 6u);
}

/* Advances the explosion's cleanup timer and resets its animation frame counter. */
void start_explosion_cleanup(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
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
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, *p_tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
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
	uint8_t d7 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	io_write8(object + 0x27u, io_read8(object + 0x26u));
	d7 = 0x70u;
	io_write8(object + 0x26u, 0x70u);
	io_write8(object + 0xA6u, 0x70u);
	io_write8(object + 0x126u, 0x70u);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, d7);
	io_write8(object + 0x13u, 0x1Bu);
	io_write8(object + 0x16u, 0u);
}

/* Reads the object's state byte and dispatches the matching handler for delayed sprite, explosion, or
   enemy direction updates. */
void dispatch_entity_state_handler(uint32_t object, uint32_t *p_direction, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_speed, uint32_t *p_y_direction)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t y_direction = *p_y_direction;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		tick_entity_delayed_sprite(d7, object, p_direction, p_tile_number, p_collision_tile, &y_speed, &y_direction);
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
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	io_write8(object + 0x2Au, 0xCu);
	t1 = io_read8(object + 0x27u);
	d7 = t1;
	if (t1 != 0u)
		io_write8(object + 0x2Au, 0xDu);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, d7);
}

/* Sets up a wanted-poster or boss object by writing its animation table, picking a default speed value,
   clearing its direction and animation index, and incrementing its animation frame counter. */
void init_boss_wanted_object(uint32_t object)
{
	io_write32(object + 0x48u, 0x1581Cu);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write32(object + 0x48u, 0x15870u);
	io_write8(object + 0x36u, 0u);
	io_write8(object + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Updates the enemy's facing and explosion timers, checks the window region, and returns the computed
   angle and direction components. */
void update_enemy_sprite_direction(uint32_t object, uint32_t *p_combined_angle, uint32_t *p_x_component)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(object, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(object + 0x28u);
	if (d7 != io_read8(object + 0x26u))
	{
		io_write8(object + 0x26u, d7);
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x126u, d7);
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, d7);
		io_write8(object + 0x13u, 0x1Cu);
		io_write8(object + 0x16u, 0u);
	}
	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(object + 0x75u, io_read8(object + 0x75u) - 1u);
	else
	{
		check_group_in_window(object, &d6, &ignored, &carry);
		if (carry == 0u)
			start_explosion_cleanup(object);
		else
			io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
	}
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Starts an explosion on an object using a different state value, with the same explosion-cleanup check
   and animation setup. */
void start_explosion_variant(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x13u, 0x1Du);
	io_write8(object + 0x16u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}
