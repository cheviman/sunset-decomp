/**
 *    Name:        objects/groups.c
 *    Description: objects made of several parts and the groups that spawn them
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Configures a group spawn part by type, either loading its initial data from a table or aiming it at a
   target. */
void configure_group_spawn_part(uint16_t part_type, uint32_t part, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;

	switch ((uint32_t)(int16_t)part_type)
	{
	case 0:
		init_group_spawn_parts(part, p_count, &speed, p_direction);
		break;
	case 4:
		aim_group_part_at_target(part, &speed, p_direction);
		break;
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Loads the group spawn parts data from a ROM table, sets the object's sprite state, and computes its
   initial direction and speed. */
void init_group_spawn_parts(uint32_t object, uint32_t *p_count, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t data_pointer = 0, ignored = 0, speed = 0;

	io_write32(object + 0x4Cu, 0x33F12u);
	io_write8(object + 0x13u, 9u);
	data_pointer = type_47_parts_ADDRESS;
	load_object_data_from_table(object, p_count, &ignored, &data_pointer);
	io_write8(object + 6u, 0x80u);
	io_write16(object + 0x76u, 0x280u);
	set_sprite_direction_from_speed(object, &speed, p_direction);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Looks up the target object's sprite table, compares X and Y distances against thresholds, and aims the
   group part toward the target using the direction vector. */
void aim_group_part_at_target(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t zero = 0;
	uint8_t direction_2 = 0;
	uint16_t d4 = 0;
	uint32_t a4 = 0, ignored = 0, lookup_result = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	a4 = object;
	lookup_sprite_table(a4, &ignored, &lookup_result, &zero);
	if (zero == 0u)
	{
		t1 = io_read16(object + 0x3Cu);
		t2 = mem_read16(lookup_result + 0x3Cu);
		d4 = (uint16_t)(t2 - t1);
		r76 = d4;
		if (t2 < t1)
		{
			d4 = (uint16_t)(0u - d4);
			r76 = d4;
		}
		if (io_read16(object + 0x64u) < d4)
		{
			aim_turret_at_object(object, a4, lookup_result);
			io_write8(object + 0x26u, io_read8(object + 0x27u));
			direction_2 = io_read8(a4 + 0x26u);
			speed = io_read16(a4 + 0x76u);
			r79 = speed;
			*p_direction = set_sprite_direction_vector(direction_2, speed, a4);
		}
		else
		{
			t3 = io_read16(object + 0x3Eu);
			t4 = mem_read16(lookup_result + 0x3Eu);
			speed = (uint16_t)(t4 - t3);
			r79 = speed;
			if (t4 < t3)
			{
				speed = (uint16_t)(0u - speed);
				r79 = speed;
			}
			if (io_read16(object + 0x66u) < speed)
			{
				aim_turret_at_object(object, a4, lookup_result);
				io_write8(object + 0x26u, io_read8(object + 0x27u));
				direction_2 = io_read8(a4 + 0x26u);
				speed = io_read16(a4 + 0x76u);
				r79 = speed;
				*p_direction = set_sprite_direction_vector(direction_2, speed, a4);
			}
			else
			{
				mem_write8(lookup_result + 0xD4u, 1u);
				io_write16(object + 2u, 0u);
			}
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Dispatches the spawn handler for the object's state, loading enemy data or doing nothing. */
uint32_t spawn_handler_dispatch(uint32_t count, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f2c, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_object_data_ADDRESS:
		return load_object_data(object);
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return count;
	}
	unreachable();
}

/* Loads enemy data from a ROM table into the object array and increments the spawn counter, returning
   the number of enemies loaded. */
uint32_t load_object_data(uint32_t enemy)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(enemy + 0x4Cu, 0x35284u);
	io_write8(enemy + 0x31u, io_read8(enemy + 0x31u) + 1u);
	data_pointer = part_records_022f56_ADDRESS;
	load_object_data_from_table(enemy, &d4, &ignored, &data_pointer);
	return d4;
}

/* Empty function that performs no operations. */
void skip_group_action_step(void)
{
}

/* Dispatches a group part's action through a jump table indexed by a signed byte, calling either an
   empty handler or setting the spawn parts state. */
uint32_t dispatch_group_part_action(uint32_t unused_value, uint16_t action_index, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f82, 0x8u + (uint32_t)(int16_t)action_index);
	switch (jump_target)
	{
	case skip_group_action_step_ADDRESS:
		skip_group_action_step();
		return unused_value;
	case set_spawn_parts_state_ADDRESS:
		return set_spawn_parts_state(object);
	}
	unreachable();
}

/* Sets three state bytes of the object to nine and loads its enemy data. */
uint32_t set_spawn_parts_state(uint32_t object)
{
	io_write8(object + 0x6Cu, 9u);
	io_write8(object + 0xECu, 9u);
	io_write8(object + 0x16Cu, 9u);
	return load_object_data(object);
}

/* Loads object data from the type-minus-30 table, sets its state fields, and stores the object as the
   current reference. */
uint32_t spawn_type_minus_30_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = type_minus_30_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 4u);
	io_write8(object + 0x86u, 4u);
	io_write8(object + 0x13u, 0xFu);
	unk_10615C = object;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Clears bit 2 of the object's state flags and increments the object's step counter at offset 0x31. */
void clear_object_flag_and_step(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 0x13u, 0xCu);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	}
}

/* Dispatches on the spawn type to either do nothing or spawn a type-four part object. */
uint32_t dispatch_spawn_type_four(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_four(object);
	}
	unreachable();
}

/* Dispatches on the spawn type to either do nothing or spawn a type-one part object. */
uint32_t dispatch_spawn_type_one(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_one(object);
	}
	unreachable();
}

/* Loads object data from a part table, sets the object type to four and a flag to nine, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_four(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 4u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Loads object data from a part table, sets the object type to one and a flag to nine, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_one(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 6u, 1u);
	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Dispatches on the spawn type to either do nothing or spawn a type-two part object. */
uint32_t dispatch_spawn_type_two(uint32_t result, uint16_t spawn_type, uint32_t object)
{
	switch ((uint32_t)(int16_t)spawn_type)
	{
	case 4:
		skip_spawn_type_step();
		return result;
	case 0:
		return spawn_part_object_type_two(object);
	}
	unreachable();
}

/* Loads object data from a part table, sets the object type to two and a flag to eleven, and increments
   the spawn counter. */
uint32_t spawn_part_object_type_two(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x38F64u);
	data_pointer = part_records_0264ca_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x13u, 0xBu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Dispatches to the handler for the object's current part state, loading parts, updating the destruction
   timer, or clearing the enemy slot. */
uint32_t dispatch_part_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028eee, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_type_18_parts_ADDRESS:
		return load_type_18_parts(object);
	case update_object_destruction_timer_ADDRESS:
		update_object_destruction_timer(object);
		return passthrough_value;
	case keep_object_state_ADDRESS:
		keep_object_state();
		return passthrough_value;
	case clear_enemy_slot_if_flag_ADDRESS:
		clear_enemy_slot_if_flag(object);
		return passthrough_value;
	}
	unreachable();
}

/* Loads object data from the type minus 18 parts table and sets the object's animation and behaviour
   fields. */
uint32_t load_type_18_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3D4AAu);
	data_pointer = type_minus_18_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x34u, 3u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the object's destruction timer and, when it reaches zero, resets its animation, position,
   and flags for reuse. */
void update_object_destruction_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		return;
	}
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x31u, 1u);
	io_write16(object + 0xAu, io_read16(object + 0x62u));
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void keep_object_state(void)
{
}

/* Clears the enemy slot table when the object's byte at offset 0x16 has bit 2 set. */
void clear_enemy_slot_if_flag(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		clear_enemy_slot_table(object);
		return;
	}
}

/* Dispatches to the handler for variant A part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_a_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028f96, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case load_part_records_variant_a_ADDRESS:
		return load_part_records_variant_a(object);
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	}
	unreachable();
}

/* Sets the object's behaviour fields and loads object data from the part records table. */
uint32_t load_part_records_variant_a(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x6Cu, 0xAu);
	io_write8(object + 0xECu, 0xAu);
	io_write8(object + 0x16Cu, 0xAu);
	io_write32(object + 0x4Cu, 0x3DCB0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	io_write8(object + 0x13u, 1u);
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Does nothing to the object this frame, leaving its state exactly as it was. */
void leave_object_alone(void)
{
}

/* Dispatches to the handler for variant B part states, either loading part records or leaving the object
   unchanged. */
uint32_t dispatch_variant_b_state(uint32_t passthrough_value, uint16_t state, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029002, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case leave_object_alone_ADDRESS:
		leave_object_alone();
		return passthrough_value;
	case load_part_records_variant_b_ADDRESS:
		return load_part_records_variant_b(object);
	}
	unreachable();
}

/* Sets the object's behaviour fields with a slightly different variant value and loads object data from
   the part records table. */
uint32_t load_part_records_variant_b(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x6Cu, 0xBu);
	io_write8(object + 0xECu, 0xBu);
	io_write8(object + 0x16Cu, 0xBu);
	io_write32(object + 0x4Cu, 0x3DCB0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0xF4u, 0x384u);
	io_write8(object + 0x13u, 1u);
	data_pointer = part_records_028fde_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Decrements the object's direction counter and, when it reaches zero, flips the direction bit at offset
   0x402 to reverse the object's facing. */
void toggle_object_direction(uint32_t object)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(object + 0x402u, io_read8(object + 0x402u) ^ 0x80u);
	d7 = 0x80u;
	if ((io_read8(object + 0x402u) & 0x80u) == 0u)
		d7 = 0xF0u;
	io_write16(object + 0x34u, d7);
}

/* Steps the type 43 object through its state (explosion, wave spawn, reset, or spawner), then sets the
   hit-effect frame. */
void step_object_state(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		trigger_type_43_explosion(object);
		break;
	case 1:
		spawn_wave_on_timer_expiry(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 2:
		reset_object_on_timer(object);
		break;
	case 3:
		spawn_child_wave_on_position(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	case 4:
		update_wave_spawner_entity(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	set_hit_effect_frame(object);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the explosion timer, clears the upper bits of the frame counter, and plays the type 43
   explosion sound. */
void trigger_type_43_explosion(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write8(object + 0x72u, 0x60u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x402u, io_read8(object + 0x402u) & 0x7Fu);
	sound_byte = 0x4Du;
	queue_or_play_sound(sound_byte, 0u);
}

/* Decrements a countdown timer on the object and when it reaches one, spawns a wave batch, advances the
   step counter, and resets the timer. */
void spawn_wave_on_timer_expiry(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x382u, io_read8(object + 0x382u) & 0x77u);
	table_address = child_script_0419ee_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write16(r50 + 0x78u, io_read16(object + 0x78u));
	io_write8(object + 0x30u, io_read8(object + 0x30u) + 1u);
	io_write8(object + 0x72u, 0x20u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Decrements a timer at offset 0x72 and when it hits one, resets the object's position, animation state,
   and flags, and sets sprite priority bytes at multiple offsets to 0x10. */
void reset_object_on_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(object + 0x78u, 0x440u);
		io_write16(object + 0x7Cu, 0u);
		io_write16(object + 0x7Au, 0xFFFBu);
		io_write16(object + 0x7Eu, 0xFFF8u);
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xEFu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 6u, 0x10u);
		io_write8(object + 0x86u, 0x10u);
		io_write8(object + 0x106u, 0x10u);
		io_write8(object + 0x186u, 0x10u);
		io_write8(object + 0x206u, 0x10u);
		io_write8(object + 0x286u, 0x10u);
		io_write8(object + 0x306u, 0x10u);
		io_write8(object + 0x386u, 0x10u);
	}
}

/* Checks whether the object's Y position has dropped below a threshold and if so spawns a child wave
   batch, resets its scroll offset, and clamps a global scroll value. */
void spawn_child_wave_on_position(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((int16_t)io_read16(object + 0x54u) <= -0x30)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x7Eu, 0u);
		table_address = child_script_041966_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
		*p_return_value = r64 & 0xFFu;
		if ((int8_t)unk_10619D >= 0)
		{
			unk_10619D = 0x30u;
			unk_106184 = 1u;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Advances the wave spawner for an entity, passing its spawn data and wave data pointer through and
   writing back the low word of the spawn data. */
void update_wave_spawner_entity(uint32_t object, uint32_t *p_sub_state, uint32_t *p_spawn_data, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_pointer)
{
	uint32_t spawn_data = *p_spawn_data;

	advance_wave_spawner_direct(object, p_sub_state, &spawn_data, p_speed_x, p_speed_y, p_speed_z, p_wave_data_pointer);
	*p_spawn_data = (*p_spawn_data & 0xFFFF0000u) | (spawn_data & 0xFFFFu);
}

/* Updates the child spawner entity and resets the object's handler type and state counter when its spawn
   flag is set. */
void update_child_spawner_object(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	update_child_spawner_entity(object, p_return_value, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
	if (io_read8(object + 0x30u) == 1u)
	{
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the child spawner entity's timer and flags, and when its condition is met initialises a new
   wave batch from the child script table. */
void update_child_spawner_entity(uint32_t object, uint32_t *p_return_value, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	a4 = object + 0x300u;
	io_write8(a4 + 0x5Du, 0u);
	if ((io_read8(a4 + 0x60u) & 1u) != 0u)
		io_write8(a4 + 0x5Du, 0xFCu);
	update_spawner_timer(a4);
	if ((io_read8(a4 + 2u) & 8u) == 0u)
		return;
	io_write8(object + 0x30u, io_read8(object + 0x30u) + 1u);
	io_write8(a4 + 2u, io_read8(a4 + 2u) & 0x77u);
	io_write8(a4 + 0x5Du, 0u);
	table_address = child_script_0419e4_ADDRESS;
	initialise_wave_batch(object, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_return_value = r64 & 0xFFu;
	io_write16(r50 + 0x78u, io_read16(object + 0x78u));
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches a type 19 object's state: sets it up on state 0, or assigns its colour from a table on
   state 4. */
uint32_t dispatch_type_19_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_type_19_object(object);
	case 4:
		set_object_color_from_table(object);
		return result;
	}
	unreachable();
}

/* Sets up a type 19 object by loading its parts, setting its sprite to 0x20, and initializing position
   offsets. */
uint32_t setup_type_19_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4342Cu);
	data_pointer = type_18_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x20u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Au, 0xFFF4u);
	io_write16(object + 0x7Eu, 0xFFFAu);
	return d4;
}

/* Looks up a color value from a table indexed by a global counter and stores it into the object's color
   field at offset 0x5D. */
void set_object_color_from_table(uint32_t object)
{
	uint8_t d6 = 0;

	d6 = data_04175e[(uint8_t)unk_104176 & 7u];
	io_write8(object + 0x5Du, d6);
	r82 = d6;
}

/* Dispatches a type 20 object's state: sets it up on state 0, clamps its position bounds on state 4, or
   does nothing on state 8. */
uint32_t dispatch_type_20_handler(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return setup_type_20_object(object);
	case 4:
		clamp_dispatch_vertical_bounds(object);
		return result;
	case 8:
		skip_type_20_handler();
		return result;
	}
	unreachable();
}

/* Sets up a type 20 object by loading its parts, setting its sprite to 8, and initializing position
   offsets. */
uint32_t setup_type_20_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4347Eu);
	data_pointer = type_21_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 8u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x380u);
	io_write16(object + 0x7Eu, 0xFFE0u);
	return d4;
}

/* Clamps the object's position fields to minimum bounds and sets flags when the object moves out of
   range, incrementing a counter at offset 0x31. */
void clamp_dispatch_vertical_bounds(uint32_t object)
{
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x54u) < 0x48)
	{
		io_write16(object + 0x54u, 0x48u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x10u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Empty function that performs no operations; likely a stub or placeholder for a state handler. */
void skip_type_20_handler(void)
{
}

/* Dispatches one script step for a type 41 object, running spawn, timer, countdown, ground check, or
   speed stop, then checks the group bounds. */
void dispatch_type_41_script_step(uint16_t script_step, uint32_t object, uint32_t *p_result, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t result = *p_result;
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		*p_collision_tile = spawn_part_group(object);
		break;
	case 4:
		wait_or_advance_object_timer(object);
		break;
	case 8:
		countdown_object_timer_and_stop(object);
		break;
	case 12:
		check_object_ground_and_spawn(object, &result, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
		break;
	case 16:
		countdown_timer_and_stop_speed(object);
		break;
	}
	bounds = box_0144be_ADDRESS;
	check_group_bounds(object, bounds);
	*p_result = (*p_result & 0xFFFF0000u) | (result & 0xFFFFu);
}

/* Spawns a part group, cycling through the data table to vary the horizontal offset of each successive
   spawn. */
uint32_t spawn_part_group(uint32_t object)
{
	uint16_t d7 = 0;
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x20u);
	io_write32(object + 0x4Cu, 0x44348u);
	d7 = unk_105850;
	unk_105850++;
	io_write8(object + 0x30u, (uint8_t)d7);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + (int8_t)data_04246c[d7]);
	data_pointer = part_records_042474_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* When the timer has expired or a global frame threshold is reached, advances the object's animation
   timer frame. */
void wait_or_advance_object_timer(uint32_t object)
{
	if (io_read8(object + 0x30u) == 0u && unk_106032 >= 0x6D8u)
		unk_105851 = 1u;
	if (unk_105851 != 0u)
	{
		io_write8(object + 0x30u, data_0424b6[io_read8(object + 0x30u)]);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		return;
	}
}

/* Decrements the object's countdown timer; when it reaches one, clears a movement flag, sets a state
   byte, and resets the horizontal speed to zero. */
void countdown_object_timer_and_stop(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xCFu);
		io_write8(object + 0x6Eu, 1u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* Checks sprite and ground collision for the object, adjusts its vertical position on landing, and
   initialises a wave batch when a valid surface is found. */
void check_object_ground_and_spawn(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0, y_position = 0;
	uint16_t stack = 0;

	d0 = 0u;
	d1 = 0xFFE0u;
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	x_position = (x_position & ~0xFFFFu) | d0;
	r82 = x_position;
	y_position = d1;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 >= 8u)
		r67 = d1;
	else if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
		x_position = (x_position & ~0xFFFFu) | d0;
		r82 = x_position;
		y_position = (uint16_t)(d1 - 8u);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u || (uint8_t)r76 != 3u)
		{
			y_distance = (y_distance & ~0xFFFFu) | stack;
			r79 = y_distance;
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Cu, 0xFF00u);
			io_write16(object + 0x7Eu, 0u);
			io_write8(object + 0x30u, 0x10u);
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
			table_address = child_script_04255c_ADDRESS;
			initialise_wave_batch(object, table_address, &ignored, &tile_number, p_collision_tile, &y_distance, &x_position, &ignored_2, &ignored_3, p_target_slot, &extend);
			r67 = d1;
		}
		else
		{
			y_distance = (y_distance & ~0xFFFFu) | stack;
			r79 = y_distance;
			r67 = d1;
		}
	}
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(object + 0x7Cu, 0xFF00u);
		io_write16(object + 0x7Eu, 0u);
		io_write8(object + 0x30u, 0x10u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		table_address = child_script_04255c_ADDRESS;
		initialise_wave_batch(object, table_address, &ignored, &tile_number, p_collision_tile, &y_distance, &x_position, &ignored_2, &ignored_3, p_target_slot, &extend);
		r67 = d1;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_y_distance = y_distance;
	*p_x_position = x_position;
}

/* Decrements the object's countdown timer; when it reaches one, zeroes the object's speed. */
void countdown_timer_and_stop_speed(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write16(object + 2u, 0u);
}

/* Updates a simple part group, spawning it on entry and stopping its speed when the state flag is set,
   then checks the group bounds. */
uint32_t update_simple_part_group(uint32_t speed, uint16_t state, uint32_t group)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		speed = spawn_part_group_40(group);
		break;
	case 4:
		stop_speed_if_flag_set(group);
		break;
	}
	bounds = box_0144b6_ADDRESS;
	check_group_bounds(group, bounds);
	return speed;
}

/* Spawns a part group with state byte 0x40, loading its parts from the fixed part-records table. */
uint32_t spawn_part_group_40(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x40u);
	io_write32(object + 0x4Cu, 0x44394u);
	data_pointer = part_records_0425ae_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* If the object's flag at offset 0x16 bit 2 is set, zeroes the object's speed. */
void stop_speed_if_flag_set(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write16(object + 2u, 0u);
}

/* Runs one step of a group's script (spawn, idle, movement, timer or action sound), copies position
   fields, and clears the group when it leaves the bounds. */
uint32_t run_group_script_step(uint32_t result, uint16_t script_step, uint32_t group)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		result = spawn_part_group_470(group);
		break;
	case 4:
		store_object_and_advance_timer(group);
		break;
	case 8:
		match_type_and_stop_movement(group);
		break;
	case 12:
		set_object_frame_timer(group);
		break;
	case 16:
		play_action_sound_and_clear_motion(group);
		break;
	}
	io_write8(group + 0x35u, 0u);
	io_write16(group + 0x40u, io_read16(group + 0x78u));
	io_write16(group + 0x42u, io_read16(group + 0x7Cu));
	bounds = box_0144c6_ADDRESS;
	check_group_bounds(group, bounds);
	return result;
}

/* Spawns a part group, loading its parts from the fixed part-records table. */
uint32_t spawn_part_group_470(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x44470u);
	data_pointer = part_records_042618_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* When a global frame threshold is reached, stores the object pointer in a global and advances the
   object's animation timer frame. */
void store_object_and_advance_timer(uint32_t object)
{
	if (unk_106032 >= 0x9C0u)
	{
		unk_105852 = object;
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
}

/* If the object's type byte matches a global reference value, sets a global flag, clears a movement bit,
   advances the animation timer, and resets the horizontal speed. */
void match_type_and_stop_movement(uint32_t object)
{
	if (io_read8(object + 0x35u) == unk_1041A1)
	{
		unk_105856 = 1u;
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write16(object + 0x7Cu, 0xFF80u);
	}
}

/* Sets the object's frame timer to one and its animation speed to 128. */
void set_object_frame_timer(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x80u);
}

/* Plays sound 0x56 when the frame counter is zero and clears the object's motion words when the position
   counter is large. */
void play_action_sound_and_clear_motion(uint32_t object)
{
	uint8_t sound_byte = 0;

	if ((unk_104176 & 0x3Fu) == 0u)
	{
		sound_byte = 0x56u;
		queue_or_play_sound(sound_byte, 0u);
	}
	if (unk_106032 >= 0x1000u)
	{
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Cu, 0u);
	}
}

/* Updates an animated part group through its state, spawning it, running frame timers and clearing
   animation counters, then copies position fields and checks the group bounds. */
uint32_t update_animated_part_group(uint32_t speed, uint16_t state, uint32_t group)
{
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		speed = spawn_flagged_part_group(group);
		break;
	case 4:
		count_down_frame_timer(group);
		break;
	case 8:
		set_frame_timer_two(group);
		break;
	case 12:
		count_down_timer_above_threshold(group);
		break;
	case 16:
		reset_frame_timer(group);
		break;
	case 20:
		clear_animation_timers(group);
		break;
	}
	io_write8(group + 0x35u, 0u);
	io_write16(group + 0x40u, io_read16(group + 0x78u));
	io_write16(group + 0x42u, io_read16(group + 0x7Cu));
	bounds = box_0144c6_ADDRESS;
	check_group_bounds(group, bounds);
	return speed;
}

/* Spawns a part group, setting specific object flags before loading its parts from the fixed
   part-records table. */
uint32_t spawn_flagged_part_group(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write32(object + 0x4Cu, 0x44470u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x30u, 3u);
	data_pointer = part_records_042618_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Counts down the object's frame timer, and when it reaches one sets the next frame timer and speed to
   255. */
void count_down_frame_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write16(object + 0x7Cu, 0xFF00u);
	}
}

/* Sets the object's frame timer to two and its animation speed to 256. */
void set_frame_timer_two(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 2u);
	io_write16(object + 0x78u, 0x100u);
}

/* Counts down the object's frame timer only when its position field is above a threshold, resetting to
   255 when it reaches one. */
void count_down_timer_above_threshold(uint32_t object)
{
	uint8_t t1 = 0;

	if (io_read32(object + 0x54u) <= 0xB00000u)
	{
		t1 = io_read8(object + 0x30u);
		io_write8(object + 0x30u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
			io_write16(object + 0x7Cu, 0xFF80u);
		}
	}
}

/* Resets the object's frame timer to one and sets its animation speed to 128. */
void reset_frame_timer(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x78u, 0x80u);
}

/* Clears the object's animation speed and frame timer when a global counter reaches 4096. */
void clear_animation_timers(uint32_t object)
{
	if (unk_106032 >= 0x1000u)
	{
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Cu, 0u);
	}
}

/* Processes one phase of a group object, initialising its segments, resetting or activating it, spawning
   wave batches, and clearing its position fields. */
void process_group_object_step(uint16_t step_code, uint32_t object, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;

	switch ((uint32_t)(int16_t)step_code)
	{
	case 0:
		*p_speed_x = init_three_segment_object(object);
		break;
	case 4:
		clear_group_object_state();
		break;
	case 8:
		reset_object_if_inactive(object);
		break;
	case 12:
		reset_or_activate_object(object);
		break;
	case 16:
		process_group_wave_batch(object, &y_position, p_speed_x, p_speed_y, p_speed_z, p_wave_data);
		break;
	}
	io_write16(object + 0x42u, 0u);
	io_write16(object + 0x40u, 0u);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Initializes a three-segment object by setting sprite sizes, offsets, and loading part data from a ROM
   table. */
uint32_t init_three_segment_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x20u);
	io_write8(object + 0x86u, 0x20u);
	io_write8(object + 0x106u, 0x20u);
	io_write8(object + 0x26u, 0xA0u);
	io_write8(object + 0xA6u, 0xA0u);
	io_write8(object + 0x126u, 0xA0u);
	io_write32(object + 0x4Cu, 0x445CEu);
	data_pointer = part_records_0427ee_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Does nothing to the object's state. */
void clear_group_object_state(void)
{
}

/* Resets the object's state if it is marked inactive. */
void reset_object_if_inactive(uint32_t object)
{
	if (io_read32(object + 0x40u) == 0u)
	{
		clear_object_state_flags(object);
		return;
	}
}

/* Resets an object's state by clearing its flags, setting animation values, and zeroing its counters. */
void clear_object_state_flags(uint32_t object)
{
	io_write8(object + 0x34u, 0u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x30u);
	io_write8(object + 0x26u, 0xA0u);
	io_write8(object + 0xA6u, 0xA0u);
	io_write8(object + 0x126u, 0xA0u);
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, 1u);
}

/* Resets the object if inactive, otherwise sets its state to active and increments its timer. */
void reset_or_activate_object(uint32_t object)
{
	if (io_read32(object + 0x40u) == 0u)
	{
		clear_object_state_flags(object);
		return;
	}
	io_write8(object + 0x32u, 4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Resets the group when its position is zero, otherwise initialises the next wave batch of enemies after
   a countdown, and updates the group's facing and state. */
void process_group_wave_batch(uint32_t group, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;
	uint8_t t1 = 0;

	if (io_read32(group + 0x40u) == 0u)
		clear_object_state_flags(group);
	else if (io_read8(group + 0x32u) == 0u)
	{
		table_address = child_script_table_0428a8[(uint8_t)(io_read8(group + 0x26u) + 8u) >> 4];
		initialise_wave_batch(group, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
		if ((r64 & 0xFFu) != 0u)
		{
			io_write8(r50 + 0x61u, io_read8(group + 0x34u) & 0xFu);
			io_write8(r50 + 0x26u, io_read8(group + 0x26u));
			io_write8(group + 0x31u, 2u);
			io_write8(group + 0x13u, 1u);
			io_write8(group + 0x16u, 0u);
		}
	}
	else
	{
		t1 = io_read8(group + 0x32u);
		io_write8(group + 0x32u, t1 - 1u);
		if (t1 == 1u)
		{
			table_address = child_script_table_0428a8[(uint8_t)(io_read8(group + 0x26u) + 8u) >> 4];
			initialise_wave_batch(group, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
			if ((r64 & 0xFFu) != 0u)
			{
				io_write8(r50 + 0x61u, io_read8(group + 0x34u) & 0xFu);
				io_write8(r50 + 0x26u, io_read8(group + 0x26u));
				io_write8(group + 0x31u, 2u);
				io_write8(group + 0x13u, 1u);
				io_write8(group + 0x16u, 0u);
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}
