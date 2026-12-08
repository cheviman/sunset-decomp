/**
 *    Name:        game_20.c
 *    Description: the game's functions, part 20 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Decrements the enemy's frame counter, sets its animation flag, and zeroes its position when the
   counter drops below eight. */
void reverse_enemy_frame(uint32_t enemy)
{
	io_write8(enemy + 0xFu, io_read8(enemy + 0xFu) - 1u);
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) | 1u);
	if (io_read8(enemy + 0xFu) < 8u)
		io_write16(enemy + 2u, 0u);
}

/* Dispatches on the object's state to spawn its type 51 parts or call the enemy handler stub, then
   checks the group in bounds. */
uint32_t handle_type_51_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		result = spawn_type_51_object(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Checks whether the group's position lies inside the rectangular bounds from the fixed table. */
void check_group_in_bounds(uint32_t group)
{
	uint32_t bounds = 0;

	bounds = box_0144b6_ADDRESS;
	check_group_bounds(group, bounds);
}

/* Sets the object's byte at offset six to 0x80 and spawns its type 51 parts. */
uint32_t spawn_type_51_object(uint32_t object)
{
	io_write8(object + 6u, 0x80u);
	return spawn_type_51_parts(object);
}

/* Spawns a type 51 enemy, loading its parts from the type table and advancing the object's part counter. */
uint32_t spawn_type_51_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x4423Eu);
	data_pointer = type_51_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	enemy_handler_stub_two();
	return d4;
}

/* Empty stub function called during the enemy update loop, performs no operation. */
void enemy_handler_stub_two(void)
{
}

/* Dispatches on the object's state to spawn its type 51 parts via the alternate spawner or call the
   enemy handler stub, then checks the group in bounds. */
uint32_t handle_type_51_alt_state(uint32_t result, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		result = spawn_type_51_alt(object);
		break;
	case 4:
		enemy_handler_stub_two();
		break;
	}
	check_group_in_bounds(object);
	return result;
}

/* Sets the object's state byte to one and its byte at offset six to four, then spawns its type 51 parts. */
uint32_t spawn_type_51_alt(uint32_t object)
{
	io_write8(object + 0x13u, 1u);
	io_write8(object + 6u, 4u);
	return spawn_type_51_parts(object);
}

/* Runs a group's script step, spawning reversed type 51 parts on step zero or playing an idle sound on
   step four, then checks the group is still in bounds. */
uint32_t run_group_spawn_or_idle(uint32_t result, uint16_t script_step, uint32_t group)
{
	switch ((uint32_t)(int16_t)script_step)
	{
	case 0:
		result = spawn_type_51_reversed(group);
		break;
	case 4:
		play_idle_sound();
		break;
	}
	check_group_in_bounds(group);
	return result;
}

/* Sets the object's state, direction, and animation bytes for a reversed or mirrored spawn, then spawns
   its type 51 parts. */
uint32_t spawn_type_51_reversed(uint32_t object)
{
	uint32_t d4 = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 6u, 2u);
	io_write8(object + 0x86u, 2u);
	d4 = spawn_type_51_parts(object);
	io_write8(object + 3u, 0x80u);
	io_write8(object + 0x83u, 0x80u);
	return d4;
}

/* Plays sound 0x55 when the frame counter is zero, otherwise does nothing. */
void play_idle_sound(void)
{
	uint8_t sound_byte = 0;

	if ((unk_104176 & 0x3Fu) != 0u)
		return;
	sound_byte = 0x55u;
	queue_or_play_sound(sound_byte, 0u);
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

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_state_handler_a(uint16_t state, uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_042972, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_with_preserved_flags_ADDRESS:
		*p_tile_offset = init_object_with_preserved_flags(object);
		return;
	case fire_projectile_ADDRESS:
		fire_projectile(object, p_tile_line, p_scroll_offset);
		return;
	case check_scroll_tile_state_ADDRESS:
		check_scroll_tile_state(object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table);
		return;
	case clear_object_animation_frame_ADDRESS:
		clear_object_animation_frame(object);
		return;
	}
}

/* Initializes an object by loading part data from a table and preserving a specific byte's flags from
   the original object. */
uint32_t init_object_with_preserved_flags(uint32_t object)
{
	uint8_t d0 = 0;
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x40u);
	io_write32(object + 0x4Cu, 0x454EAu);
	d0 = io_read8(object + 0x61u);
	data_pointer = type_60_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 0x61u, io_read8(object + 0x61u) | d0);
	return d4;
}

/* Fires a projectile from the object by computing a direction vector at speed 0x400, writing the
   resulting position and motion, and playing sound 10. */
void fire_projectile(uint32_t object, uint32_t *p_speed_and_flags, uint32_t *p_direction_vector)
{
	uint16_t speed_and_flags = (uint16_t)*p_speed_and_flags;
	uint32_t direction_vector = *p_direction_vector;
	uint8_t direction = 0, sound_byte = 0;
	uint16_t d5 = 0;
	uint32_t ignored = 0, x_component = 0, y_component = 0;

	if (io_read8(object + 0x13u) == 0u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	direction = io_read8(object + 0x26u);
	d5 = 0x400u;
	io_write16(object + 0x76u, 0x400u);
	compute_direction_vector(direction, d5, &x_component, &y_component, &ignored);
	r82 = x_component;
	r84 = x_component;
	io_write16(object + 0x78u, (x_component & ~0xFFu) | (r82 & 0xFFu));
	io_write16(object + 0x7Cu, y_component);
	sound_byte = 0xAu;
	r79 = fill_000400_ADDRESS;
	queue_or_play_sound(sound_byte, ignored);
	*p_speed_and_flags = (*p_speed_and_flags & 0xFFFF0000u) | d5;
	*p_direction_vector = x_component;
}

/* When the object is in state one, fetches the scroll tile line and transitions the object to state two,
   three, or five depending on the tile type found. */
void check_scroll_tile_state(uint32_t object, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_scroll_offset, uint32_t *p_tile_data_table)
{
	uint32_t carry = 0;
	uint8_t scroll_flags = 0;
	uint16_t tile_position = 0;

	if (io_read8(object + 0x13u) != 1u)
		return;
	if (io_read8(object + 0x33u) == 0xFFu)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	scroll_flags = 0u;
	*p_scroll_offset = 0u;
	r84 = 0u;
	tile_position = 0u;
	fetch_scroll_line_simple(scroll_flags, tile_position, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_scroll_offset, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index != 4u)
	{
		if ((uint8_t)*p_tile_index == 3u)
		{
			io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
			io_write8(object + 0x13u, 5u);
			io_write8(object + 0x16u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
	io_write8(object + 0x13u, 3u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Clears the object's animation frame word to zero. */
void clear_object_animation_frame(uint32_t object)
{
	io_write16(object + 2u, 0u);
}

/* Initializes a four-segment object on entry or clears its animation frame when active, used for
   multi-part scenery or effects. */
uint32_t update_four_segment_object(uint32_t speed, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return init_four_segment_object(object);
	case 4:
		clear_object_frame_if_active(object);
		return speed;
	}
	unreachable();
}

/* Initializes a four-segment object by setting its sprite size and loading part data from a ROM table. */
uint32_t init_four_segment_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 4u);
	io_write32(object + 0x4Cu, 0x44812u);
	data_pointer = part_records_042a94_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Clears the object's animation frame word to zero only when the global active flag is set. */
void clear_object_frame_if_active(uint32_t object)
{
	if (unk_104317 != 0u)
		io_write16(object + 2u, 0u);
}

/* Initializes a seven-segment object or sets its group formation with spacing and heading, then checks
   the group bounds. */
void update_seven_segment_group(uint16_t state, uint32_t group, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_formation)
{
	uint32_t direction = *p_direction;
	uint32_t bounds = 0;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_speed = init_seven_segment_object(group);
		break;
	case 4:
		set_group_formation(group, &direction, p_formation);
		break;
	}
	bounds = box_0144ce_ADDRESS;
	check_group_bounds(group, bounds);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Initializes a seven-segment object by setting sprite sizes and offsets for each segment and loading
   part data from a table. */
uint32_t init_seven_segment_object(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	io_write8(object + 0x186u, 0x10u);
	io_write8(object + 0x206u, 0x10u);
	io_write8(object + 0x286u, 0x10u);
	io_write32(object + 0x4Cu, 0x4483Eu);
	data_pointer = part_records_042b06_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	return d4;
}

/* Sets up the group's formation offsets and heading, clears the bullet-active flags, and returns the new
   direction and speed. */
void set_group_formation(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint32_t direction = *p_direction;
	uint8_t direction_2 = 0;
	uint16_t d4 = 0;
	uint32_t d7 = 0, ignored = 0;
	uint8_t t1 = 0;

	io_write16(group_object + 0x264u, 0x38u);
	io_write16(group_object + 0x266u, 8u);
	io_write16(group_object + 0x2E4u, 0x38u);
	io_write16(group_object + 0x2E6u, 8u);
	io_write16(group_object + 0x240u, io_read16(group_object + 0x258u));
	io_write16(group_object + 0x242u, io_read16(group_object + 0x25Au));
	io_write16(group_object + 0x2C0u, io_read16(group_object + 0x2D8u));
	io_write16(group_object + 0x2C2u, io_read16(group_object + 0x2DAu));
	t1 = io_read8(group_object + 0x30u);
	io_write8(group_object + 0x30u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(group_object + 0x26u, io_read8(group_object + 0x26u) + 1u);
	if ((io_read8(group_object + 0x26u) & 3u) == 0u)
	{
		direction_2 = io_read8(group_object + 0x26u);
		speed = 0x3800u;
		compute_direction_vector(direction_2, speed, &direction, &d7, &ignored);
		direction = (int32_t)direction >> 8;
		r84 = direction;
		d7 = (int32_t)d7 >> 8;
		d4 = (uint16_t)direction;
		speed = (uint16_t)d7;
		d7 = (uint16_t)(d7 - 0x10u);
		io_write16(group_object + 0x268u, direction);
		io_write16(group_object + 0x26Au, d7);
		d7 = (uint16_t)(d7 + 8u);
		io_write16(group_object + 0x258u, direction);
		io_write16(group_object + 0x25Au, d7);
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction - io_read16(group_object + 0x240u));
		direction = (direction & ~0xFFFFu) | (uint16_t)(direction << 8);
		r82 = direction;
		io_write16(group_object + 0x240u, direction);
		io_write16(group_object + 0x242u, (d7 - io_read16(group_object + 0x242u)) << 8);
		d4 = (uint16_t)(0u - d4);
		speed = (uint16_t)(0u - speed - 0x10u);
		io_write16(group_object + 0x2E8u, d4);
		io_write16(group_object + 0x2EAu, speed);
		speed += 8u;
		io_write16(group_object + 0x2D8u, d4);
		io_write16(group_object + 0x2DAu, speed);
		d4 = (uint16_t)((uint32_t)(d4 - io_read16(group_object + 0x2C0u)) << 8);
		r76 = d4;
		io_write16(group_object + 0x2C0u, d4);
		speed = (uint16_t)((uint32_t)(speed - io_read16(group_object + 0x2C2u)) << 8);
		r79 = speed;
		io_write16(group_object + 0x2C2u, speed);
		clear_group_bullet_active(group_object);
	}
	io_write8(group_object + 0x30u, 2u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
	*p_direction = direction;
}

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_object_state_handler_b(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0449f6, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case init_object_from_table_ADDRESS:
		init_object_from_table(object);
		return;
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	}
}

/* Initializes an object by writing a default state value, setting its animation data and properties from
   a lookup table. */
void init_object_from_table(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, start_values_044a2e);
	io_write16(object + 0x60u, rom_044A30);
	io_write8(object + 0x6Eu, rom_044A32);
}

/* When the object is in state one, searches for a nearby active sprite and fetches the scroll tile line,
   then transitions the object based on the tile type found. */
void check_sprite_scroll_state(uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	if (io_read8(object + 0x13u) != 1u)
		return;
	*p_scroll_flags = 0u;
	r65 = 0u;
	d6 = 0u;
	d7 = 0u;
	find_nearest_active_sprite((uint16_t)d6, d7, object, p_tile_index, p_tile_line, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
	if (carry && (uint8_t)*p_tile_index != 0xBu && (uint8_t)*p_tile_index != 0xFu)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	fetch_scroll_line_simple((uint8_t)*p_scroll_flags, d7, object, p_map_base, p_tile_index, p_tile_offset, p_tile_line, &d6, p_tile_data_table, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_tile_index == 4u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	if ((uint8_t)*p_tile_index == 3u)
	{
		io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		return;
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
}

/* Sets the object's animation phase to four, clears its sub-counter, and decrements its phase counter. */
void advance_object_phase(uint32_t object)
{
	io_write8(object + 0x13u, 4u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
}

/* An empty function that does nothing. */
void skip_object_state_step(void)
{
}

/* Dispatches to the correct state handler for the object by looking up the state index in a jump table. */
void dispatch_object_state_handler_c(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_index, uint32_t *p_tile_offset, uint32_t *p_tile_line, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044abe, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case check_sprite_scroll_state_ADDRESS:
		check_sprite_scroll_state(object, p_scroll_flags, p_map_base, p_tile_index, p_tile_offset, p_tile_line, p_tile_data_table);
		return;
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_data_table_ADDRESS:
		setup_object_with_data_table(object);
		return;
	}
}

/* Sets up an object by writing a data table address and configuration values into its fields. */
void setup_object_with_data_table(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, data_044af6);
	io_write16(object + 0x60u, rom_044AF8);
	io_write8(object + 0x6Eu, rom_044AFA);
}

/* Dispatches a rider object's state to its handler, advancing the phase, setting up start values, or
   checking a simple rider terrain transition. */
void dispatch_rider_state_handler(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_tile_index, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044b06, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_object_with_start_values_ADDRESS:
		setup_object_with_start_values(object);
		return;
	case check_simple_rider_transition_ADDRESS:
		check_simple_rider_transition(object, p_scroll_flags, p_map_base, p_tile_number, p_y_distance, p_tile_index, p_tile_data_table);
		return;
	}
}

/* Sets up an object using start_values as its data table and writes matching configuration bytes. */
void setup_object_with_start_values(uint32_t object)
{
	io_write32(object + 0x4Cu, 0x44DF0u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 2u, start_values_044a2e);
	io_write16(object + 0x60u, rom_044A30);
	io_write8(object + 0x6Eu, rom_044A32);
}

/* When the rider's state is 1, checks the tile ahead with a simple fetch and transitions to state 2 or 3
   on solid terrain. */
void check_simple_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	if (io_read8(rider + 0x13u) == 1u)
	{
		*p_scroll_flags = 0u;
		r65 = 0u;
		d6 = 0u;
		d7 = 0u;
		find_nearest_active_sprite((uint16_t)d6, d7, rider, p_tile_number, p_y_distance, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
		if (carry && (uint8_t)*p_tile_number != 0xBu)
		{
			io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
			io_write8(rider + 0x13u, 2u);
			io_write8(rider + 0x16u, 0u);
			return;
		}
		fetch_scroll_line_simple((uint8_t)*p_scroll_flags, d7, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &d6, p_tile_data_table, &carry);
		if (carry)
		{
			if ((uint8_t)*p_tile_number == 4u)
			{
				io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
				io_write8(rider + 0x13u, 3u);
				io_write8(rider + 0x16u, 0u);
			}
			else if ((uint8_t)*p_tile_number != 3u)
			{
				io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
				io_write8(rider + 0x13u, 2u);
				io_write8(rider + 0x16u, 0u);
				return;
			}
		}
	}
}

/* Dispatches a type 51 object's state to its handler, advancing the phase, initializing the object, or
   checking a full rider terrain transition. */
void dispatch_type_51_state_handler(uint16_t state, uint32_t object, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_y_distance, uint32_t *p_tile_index, uint32_t *p_tile_data_table)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044b74, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case init_type_51_object_ADDRESS:
		init_type_51_object(object);
		return;
	case check_full_rider_transition_ADDRESS:
		check_full_rider_transition(object, p_scroll_flags, p_map_base, p_tile_number, p_y_distance, p_tile_index, p_tile_data_table);
		return;
	}
}

/* Initializes a type 51 object by setting its position, direction, animation data and state, then plays
   sound 0x51. */
void init_type_51_object(uint32_t object)
{
	uint8_t sound_byte = 0;

	io_write32(object + 0x4Cu, 0x45518u);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 0x30u, 0x1Au);
	io_write16(object + 2u, start_values_044a2e);
	io_write16(object + 0x60u, rom_044A30);
	io_write8(object + 0x6Eu, rom_044A32);
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* When the rider's state is 1 and within the height range, checks the tile with a full map layer fetch
   and transitions to state 2, 3, or 5 on solid terrain. */
void check_full_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	if (io_read8(rider + 0x13u) != 1u)
		return;
	d7 = io_read8(rider + 0x26u);
	if (d7 <= 0x47u || d7 >= 0xB8u || io_read16(rider + 0x54u) >= 0x80u)
	{
		*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
		return;
	}
	*p_scroll_flags = 0u;
	r65 = 0u;
	d6 = io_read16(rider + 0x68u);
	r82 = d6;
	d7_2 = io_read16(rider + 0x6Au);
	d6 = (d6 & ~0xFFu) | (r82 & 0xFFu);
	find_nearest_active_sprite((uint16_t)d6, (uint16_t)d7_2, rider, p_tile_number, p_y_distance, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_tile_number == 0xAu || (uint8_t)*p_tile_number == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_scroll_flags, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &d6, &d7_2, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
			return;
		}
		if ((uint8_t)*p_tile_number != 4u)
		{
			if ((uint8_t)*p_tile_number == 3u)
			{
				io_write16(rider + 0x50u, io_read16(rider + 0x50u) + io_read16(rider + 0x68u));
				io_write16(rider + 0x54u, io_read16(rider + 0x54u) + io_read16(rider + 0x6Au));
				io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
				io_write8(rider + 0x13u, 5u);
				io_write8(rider + 0x16u, 0u);
				return;
			}
			io_write16(rider + 0x50u, io_read16(rider + 0x50u) + io_read16(rider + 0x68u));
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + io_read16(rider + 0x6Au));
			io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
			io_write8(rider + 0x13u, 2u);
			io_write8(rider + 0x16u, 0u);
			return;
		}
		io_write16(rider + 0x50u, io_read16(rider + 0x50u) + io_read16(rider + 0x68u));
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + io_read16(rider + 0x6Au));
		io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
		io_write8(rider + 0x13u, 3u);
		io_write8(rider + 0x16u, 0u);
		return;
	}
	io_write16(rider + 0x50u, io_read16(rider + 0x50u) + io_read16(rider + 0x68u));
	io_write16(rider + 0x54u, io_read16(rider + 0x54u) + io_read16(rider + 0x6Au));
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0x7Fu);
	io_write8(rider + 0x13u, 2u);
	io_write8(rider + 0x16u, 0u);
}

/* Counts down the sprite's facing timer and, when it expires, nudges the facing angle toward a target
   and updates the sprite's direction. */
uint32_t update_sprite_facing_timer(uint32_t speed, uint32_t sprite)
{
	uint8_t d4 = 0, d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(sprite + 0x30u);
	io_write8(sprite + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		d4 = io_read8(sprite + 0x26u);
		r76 = (r76 & ~0xFFu) | d4;
		if (d4 == 0x80u)
			return speed;
		d7 = 1u;
		if ((int8_t)d4 < 0)
			d7 = (uint8_t)(0u - d7);
		d4 += d7;
		if (((d4 + 8u) & 0xF0u) != ((io_read8(sprite + 0x26u) + 8u) & 0xF0u))
			io_write8(sprite + 0x16u, 0u);
		io_write8(sprite + 0x26u, d4);
		set_sprite_direction_from_speed(sprite, &speed, &ignored);
		io_write8(sprite + 0x30u, 2u);
		if (io_read8(sprite + 0x20u) == 4u)
			io_write8(sprite + 0x30u, 1u);
	}
	return speed;
}

/* Dispatches a projectile object's state to its handler, advancing the phase, setting up sprite
   animation, or updating the projectile's flight. */
void dispatch_projectile_state_handler(uint16_t state, uint32_t object, uint32_t *p_sub_state, uint32_t *p_tile_number, uint32_t *p_target_tile, uint32_t *p_y_distance, uint32_t *p_facing_timer, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044ce0, 0x8u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case advance_object_phase_ADDRESS:
		advance_object_phase(object);
		return;
	case skip_object_state_step_ADDRESS:
		skip_object_state_step();
		return;
	case setup_sprite_animation_ADDRESS:
		setup_sprite_animation(object);
		return;
	case update_projectile_flight_ADDRESS:
		update_projectile_flight(object, p_sub_state, p_tile_number, p_target_tile, p_y_distance, p_facing_timer, p_target_slot);
		return;
	}
}

/* Initializes a sprite's animation state, sets its action type, assigns its graphics table pointers, and
   plays a sound. */
void setup_sprite_animation(uint32_t sprite)
{
	uint8_t sound_byte = 0;

	io_write32(sprite + 0x4Cu, 0x4553Cu);
	io_write8(sprite + 0x13u, 1u);
	io_write8(sprite + 6u, 0x40u);
	io_write8(sprite + 0x31u, io_read8(sprite + 0x31u) + 1u);
	io_write8(sprite + 0x30u, 0x1Au);
	if (io_read8(sprite + 0x20u) == 4u)
		io_write8(sprite + 0x30u, 1u);
	io_write16(sprite + 2u, data_044d3a);
	io_write16(sprite + 0x60u, rom_044D3C);
	io_write8(sprite + 0x6Eu, rom_044D3E);
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Moves the projectile along its speed, checks for a nearby active sprite or a map hit, and transitions
   it to a new state or spawns a child wave. */
void update_projectile_flight(uint32_t projectile, uint32_t *p_sub_state, uint32_t *p_tile_number, uint32_t *p_target_tile, uint32_t *p_y_distance, uint32_t *p_facing_timer, uint32_t *p_target_slot)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d6 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, table_address = 0;
	uint16_t t1 = 0;

	if (io_read8(projectile + 0x13u) != 1u)
		return;
	d7 = io_read8(projectile + 0x26u);
	if (d7 <= 0x47u || d7 >= 0xB8u || io_read16(projectile + 0x54u) >= 0x80u)
	{
		*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
		return;
	}
	*p_sub_state = 0u;
	r65 = 0u;
	d6 = io_read16(projectile + 0x68u);
	r82 = d6;
	d7_2 = io_read16(projectile + 0x6Au);
	d6 = (d6 & ~0xFFu) | (r82 & 0xFFu);
	find_nearest_active_sprite((uint16_t)d6, (uint16_t)d7_2, projectile, p_target_tile, p_facing_timer, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_target_tile == 0xAu || (uint8_t)*p_target_tile == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_sub_state, projectile, p_tile_number, p_target_tile, p_y_distance, p_facing_timer, &d6, &d7_2, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
			return;
		}
		if ((uint8_t)*p_target_tile == 4u)
		{
			io_write16(projectile + 0x50u, io_read16(projectile + 0x50u) + io_read16(projectile + 0x68u));
			io_write16(projectile + 0x54u, io_read16(projectile + 0x54u) + io_read16(projectile + 0x6Au));
			io_write8(projectile + 0x60u, io_read8(projectile + 0x60u) & 0x7Fu);
			io_write8(projectile + 0x13u, 3u);
			io_write8(projectile + 0x16u, 0u);
			return;
		}
		d6 = io_read16(projectile + 0x68u);
		io_write16(projectile + 0x50u, io_read16(projectile + 0x50u) + d6);
		d7_3 = io_read16(projectile + 0x6Au);
		t1 = io_read16(projectile + 0x54u);
		carry = (uint16_t)(t1 + d7_3) < t1;
		extend = carry;
		io_write16(projectile + 0x54u, t1 + d7_3);
		io_write8(projectile + 0x60u, io_read8(projectile + 0x60u) & 0x7Fu);
		io_write8(projectile + 0x13u, 2u);
		io_write8(projectile + 0x16u, 0u);
		table_address = child_script_044de4_ADDRESS;
		initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &d6, &ignored, &ignored_2, p_target_slot, &extend);
		return;
	}
	d6 = io_read16(projectile + 0x68u);
	io_write16(projectile + 0x50u, io_read16(projectile + 0x50u) + d6);
	d7_3 = io_read16(projectile + 0x6Au);
	t1 = io_read16(projectile + 0x54u);
	carry = (uint16_t)(t1 + d7_3) < t1;
	extend = carry;
	io_write16(projectile + 0x54u, t1 + d7_3);
	io_write8(projectile + 0x60u, io_read8(projectile + 0x60u) & 0x7Fu);
	io_write8(projectile + 0x13u, 2u);
	io_write8(projectile + 0x16u, 0u);
	table_address = child_script_044de4_ADDRESS;
	initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &d6, &ignored, &ignored_2, p_target_slot, &extend);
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

/* Reads the object's state byte and dispatches to the matching rider, mounted enemy, or horse handler,
   passing the position and collision pointers through. */
void dispatch_rider_physics_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t d2 = 0;

	x_position = (x_position & ~0xFFFFu) | box_0459d6;
	r65 = x_position;
	r67 = rom_0459D8;
	d2 = rom_0459DA;
	r70 = d2;
	tile_number = (tile_number & ~0xFFFFu) | rom_0459DC;
	r74 = tile_number;
	if ((int8_t)io_read8(object + 0x26u) < 0)
		r70 = (uint16_t)(0u - d2);
	switch (io_read8(object + 0x2Au))
	{
	case 0:
	case 11:
	case 12:
	case 13:
		update_rider_landing_state((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 1:
		check_rider_mounting_surface((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 2:
		check_rider_map_sprite_landing((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 3:
		rider_check_landing_target((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 4:
		check_rider_map_collision((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 5:
		check_rider_direction_collision((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 6:
		rider_aimed_knock_ground((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 7:
		rider_landing_head_check((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 8:
		run_rider_script_state_machine((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 9:
		dispatch_rider_contact_state((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 10:
		mounted_ground_walk_handler(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 14:
		update_rider_ground_check((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 15:
		update_rider_ground_ahead((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_phase_b((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 17:
		update_rider_map_animations_step((uint16_t)x_position, object, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 18:
		mounted_rider_state_dispatch(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 19:
		dispatch_rider_phase_c((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 20:
		update_mounted_state(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 21:
		update_mounted_walk_cycle(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 22:
		rider_map_knock_move((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 23:
		dispatch_rider_phase_a((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 24:
	case 25:
	case 26:
		mounted_walk_shoot_handler(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 27:
	case 29:
		mounted_horse_update_first(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 28:
		mounted_horse_update_second(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 30:
	case 31:
		mounted_face_hit_handler((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		rider_state_dispatch((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 34:
		rider_direction_state_dispatch((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 35:
		dispatch_rider_mount_state((uint8_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_phase((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 38:
		dismount_rider_sprite_check((uint16_t)x_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 39:
		mounted_enemy_update(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position);
		break;
	case 40:
		*p_y_position = horse_mounted_movement_handler(*p_y_position, object);
		break;
	case 41:
		update_mounted_horse(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 42:
		horse_mounted_action_handler(object, p_y_distance, p_y_position);
		break;
	case 43:
		mounted_spawn_approach_handler(object, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
}

/* Updates the rider object's map and sprite collisions each frame, transitioning it to landing, falling,
   or walking state based on the surface and contact type found. */
void update_rider_landing_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t x_high = 0, y_low = 0, y_position_2 = 0;
	uint32_t d7 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, object, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot);
		if (io_read8(object + 0x73u) != 0u)
		{
			y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry == 0u || (uint8_t)r76 != 5u)
			{
				y_position = (uint16_t)r70;
				r82 = y_position;
				y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
				check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry == 0u)
					set_object_state_six(object);
				else if ((uint8_t)r76 != 3u)
				{
					y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = y_position;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u)
						reset_object_script_state(object);
					else
					{
						switch ((uint32_t)(int8_t)r76)
						{
						case 5:
							reset_object_script_state(object);
							break;
						case 3:
							x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
							x_high = (uint16_t)(r67 & 0xFFFFu);
							y_low = (uint16_t)(r70 & 0xFFFFu);
							tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
							check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, &collision_tile, p_y_distance, &y_position, p_target_slot);
							break;
						case 1:
							set_object_state_facing_right(object);
							break;
						case 2:
							set_object_state_facing_left(object);
							break;
						case 4:
							set_object_state_two(object);
							break;
						case 6:
							clear_object_data();
							break;
						case 0:
						case 7:
						case 9:
						case 10:
						case 11:
						case 12:
						case 13:
						case 14:
							set_object_state_one(object);
							break;
						case 8:
							set_object_state_38(object);
							break;
						case 15:
							set_object_state_18(object);
							break;
						}
					}
				}
				else
				{
					io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					x_high = (uint16_t)(r67 & 0xFFFFu);
					y_low = (uint16_t)(r70 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
					check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, &collision_tile, p_y_distance, &y_position, p_target_slot);
				}
			}
			else
			{
				io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				set_object_state_seventeen(object);
			}
		}
		else
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x13u, 0u);
			io_write8(object + 0x16u, 0u);
			d7 = generate_random_seed(d7);
			io_write8(object + 0x72u, ((uint8_t)d7 >> 4) + 1u);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the object to a fresh state by setting the state byte to seven and zeroing the script cursor,
   delay counter, and associated timers. */
void reset_object_script_state(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 6 and clears its sub-state and four speed or position fields to zero. */
void set_object_state_six(uint32_t object)
{
	io_write8(object + 0x2Au, 6u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks the tile surface under a rider object at two positions and transitions it to landing, falling,
   or walking state based on the collision result. */
void check_rider_landing_surface(uint16_t x_low, uint16_t x_high, uint16_t y_low, uint32_t y_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_tile_line, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = y_low;
	r82 = x_position;
	y_position = (uint16_t)(y_high + 0x48u);
	r74 = y_high;
	check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_tile_result;
	if (carry == 0u || (uint8_t)r76 != 3u)
	{
		io_write8(object + 0x2Au, 5u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
	}
	else
	{
		x_position = (uint16_t)x_low;
		r82 = x_position;
		y_position = x_high;
		r74 = y_high;
		check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_tile_result;
		if (carry == 0u)
			reset_object_script_state(object);
		else if ((r76 & 0x200u) != 0u)
		{
			io_write8(object + 0x2Au, 8u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
		}
		else if ((r76 & 0x400u) != 0u)
		{
			io_write8(object + 0x2Au, 9u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
		}
		else
		{
			d7 = (uint8_t)(0u - io_read8(object + 0x26u));
			io_write8(object + 0x26u, d7);
			io_write8(object + 0xA6u, d7);
			io_write8(object + 0x126u, d7);
			io_write8(object + 0x2Au, 1u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Sets the object's state to 8, 9, or 5 depending on the direction flags, and clears its sub-state and
   speed fields. */
void set_object_state_from_direction(uint16_t direction_flags, uint32_t object)
{
	if ((direction_flags & 0x200u) == 0u)
	{
		if ((direction_flags & 0x400u) != 0u)
		{
			io_write8(object + 0x2Au, 9u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x2Au, 5u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 8u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 4 when facing left or 3 when facing right, and clears its sub-state and
   speed fields. */
void set_object_state_facing_right(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 4u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 3 when facing left or 4 when facing right, the inverse of the facing-right
   state setter. */
void set_object_state_facing_left(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 3u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 4u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 2 and clears its sub-state and speed fields to zero. */
void set_object_state_two(uint32_t object)
{
	io_write8(object + 0x2Au, 2u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 17 and clears its sub-state and speed fields to zero. */
void set_object_state_seventeen(uint32_t object)
{
	io_write8(object + 0x2Au, 0x11u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Clears the object's four 16-bit fields and the byte at offset 0x73 to zero. */
void clear_object_data(void)
{
}

/* Sets the object's state byte to 1 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_one(uint32_t object)
{
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 38 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_38(uint32_t object)
{
	io_write8(object + 0x2Au, 0x26u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 18 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_18(uint32_t object)
{
	io_write8(object + 0x2Au, 0x12u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks the map and sprite surfaces under a rider, then sets the rider's state to land, walk, fall, or
   carry based on the collision tile type. */
void check_rider_mounting_surface(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_result_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(object + 0x26u);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_result_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_result_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		set_object_state_six(object);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_high = (uint16_t)(r67 & 0xFFFFu);
		y_low = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, p_target_slot);
		return;
	}
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_result_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		set_object_state_six(object);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_from_direction((uint16_t)*p_collision_tile, object);
		return;
	case 4:
		set_object_state_facing_right(object);
		return;
	case 8:
		set_object_state_facing_left(object);
		return;
	case 16:
		set_object_state_two(object);
		return;
	case 24:
		clear_object_data();
		return;
	case 28:
	case 32:
	case 36:
	case 40:
	case 52:
	case 56:
		set_object_state_one(object);
		return;
	case 60:
		set_object_state_18(object);
		return;
	case 0:
	case 44:
	case 48:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		*p_result_x_position = enemy_group_window_check((uint16_t)*p_collision_tile, *p_result_x_position, d7, object);
		return;
	}
}

/* Checks whether the enemy group is inside a window; if so, rolls random state to decide whether to
   enter a special action state or fall back to window facing. */
uint32_t enemy_group_window_check(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | io_read8(group + 0x51u);
	timer = timer & ~0xE0u;
	if ((uint8_t)timer < 0x1Eu)
		return update_group_window_facing(x_position, group);
	timer = generate_random_seed(timer);
	if ((uint8_t)timer >= 0x40u)
		return update_group_window_facing(x_position, group);
	if ((uint8_t)timer >= 0x20u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		io_write8(group + 0x2Au, 8u);
		io_write8(group + 0x73u, 0u);
		io_write16(group + 0x7Au, 0u);
		io_write16(group + 0x78u, 0u);
		io_write16(group + 0x7Eu, 0u);
		io_write16(group + 0x7Cu, 0u);
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	if (unk_104300 == 2u && unk_10432B != 0u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		io_write8(group + 0x2Au, 8u);
		io_write8(group + 0x73u, 0u);
		io_write16(group + 0x7Au, 0u);
		io_write16(group + 0x78u, 0u);
		io_write16(group + 0x7Eu, 0u);
		io_write16(group + 0x7Cu, 0u);
		return x_position;
	}
	io_write8(group + 0x2Au, 9u);
	io_write8(group + 0x73u, 0u);
	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write16(group + 0x7Eu, 0u);
	io_write16(group + 0x7Cu, 0u);
	return x_position;
}

/* Checks whether the group object is inside a window, counts down its window timer, and sets its facing
   direction and animation state accordingly. */
uint32_t update_group_window_facing(uint32_t x_position, uint32_t group_object)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(group_object, &x_position, &ignored, &carry);
	if (carry == 0u || unk_104318 != 0u)
	{
		if (unk_104318 != 0u || unk_10432B == 0u)
			return x_position;
		d7 = 0x40u;
		if (io_read16(group_object + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(group_object + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(group_object + 0x26u))
					return x_position;
				io_write8(group_object + 0x26u, d7);
				io_write8(group_object + 0xA6u, d7);
				io_write8(group_object + 0x126u, d7);
				io_write8(group_object + 0x2Au, 1u);
				io_write8(group_object + 0x73u, 0u);
				io_write16(group_object + 0x7Au, 0u);
				io_write16(group_object + 0x78u, 0u);
				io_write16(group_object + 0x7Eu, 0u);
				io_write16(group_object + 0x7Cu, 0u);
				return x_position;
			}
			return x_position;
		}
		if (d7 == io_read8(group_object + 0x26u))
			return x_position;
		io_write8(group_object + 0x26u, d7);
		io_write8(group_object + 0xA6u, d7);
		io_write8(group_object + 0x126u, d7);
		io_write8(group_object + 0x2Au, 1u);
		io_write8(group_object + 0x73u, 0u);
		io_write16(group_object + 0x7Au, 0u);
		io_write16(group_object + 0x78u, 0u);
		io_write16(group_object + 0x7Eu, 0u);
		io_write16(group_object + 0x7Cu, 0u);
		return x_position;
	}
	if (io_read8(group_object + 0x72u) == 0u)
	{
		io_write8(group_object + 0x2Au, 0x18u);
		io_write8(group_object + 0x73u, 0u);
		io_write16(group_object + 0x7Au, 0u);
		io_write16(group_object + 0x78u, 0u);
		io_write16(group_object + 0x7Eu, 0u);
		io_write16(group_object + 0x7Cu, 0u);
		return x_position;
	}
	t1 = io_read8(group_object + 0x72u);
	io_write8(group_object + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		if (unk_104318 != 0u || unk_10432B == 0u)
			return x_position;
		d7 = 0x40u;
		if (io_read16(group_object + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(group_object + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(group_object + 0x26u))
					return x_position;
				io_write8(group_object + 0x26u, d7);
				io_write8(group_object + 0xA6u, d7);
				io_write8(group_object + 0x126u, d7);
				io_write8(group_object + 0x2Au, 1u);
				io_write8(group_object + 0x73u, 0u);
				io_write16(group_object + 0x7Au, 0u);
				io_write16(group_object + 0x78u, 0u);
				io_write16(group_object + 0x7Eu, 0u);
				io_write16(group_object + 0x7Cu, 0u);
				return x_position;
			}
			return x_position;
		}
		if (d7 == io_read8(group_object + 0x26u))
			return x_position;
		io_write8(group_object + 0x26u, d7);
		io_write8(group_object + 0xA6u, d7);
		io_write8(group_object + 0x126u, d7);
		io_write8(group_object + 0x2Au, 1u);
		io_write8(group_object + 0x73u, 0u);
		io_write16(group_object + 0x7Au, 0u);
		io_write16(group_object + 0x78u, 0u);
		io_write16(group_object + 0x7Eu, 0u);
		io_write16(group_object + 0x7Cu, 0u);
		return x_position;
	}
	io_write8(group_object + 0x2Au, 0x18u);
	io_write8(group_object + 0x73u, 0u);
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x78u, 0u);
	io_write16(group_object + 0x7Eu, 0u);
	io_write16(group_object + 0x7Cu, 0u);
	return x_position;
}

/* Checks map and sprite collisions for a rider object, landing on the surface or bouncing off walls and
   obstacles, and sets the object's state and direction accordingly. */
void check_rider_map_sprite_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		*p_tile_line = (*p_tile_line & ~0xFFu) | io_read8(object + 0x26u);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_tile_line, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 6u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	if ((uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry == 0u || (uint8_t)r76 != 3u)
		{
			io_write8(object + 0x2Au, 0x16u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		if ((r76 & 0x200u) == 0u)
		{
			if ((r76 & 0x400u) != 0u)
			{
				io_write8(object + 0x2Au, 9u);
				io_write8(object + 0x73u, 0u);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				return;
			}
			d7_2 = (uint8_t)(0u - io_read8(object + 0x26u));
			io_write8(object + 0x26u, d7_2);
			io_write8(object + 0xA6u, d7_2);
			io_write8(object + 0x126u, d7_2);
			io_write8(object + 0x2Au, 2u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x2Au, 0x17u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_tile_line = (*p_tile_line & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_tile_line, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	d7 = (uint16_t)((uint32_t)(int8_t)r76 << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 20:
		reset_object_script_state(object);
		return;
	case 4:
		set_object_state_facing_right(object);
		return;
	case 8:
		set_object_state_facing_left(object);
		return;
	case 24:
		clear_object_data();
		return;
	case 0:
	case 28:
	case 36:
	case 40:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		set_object_state_one(object);
		return;
	case 32:
		set_object_state_38(object);
		return;
	case 12:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_from_flags((uint16_t)*p_tile_line, object);
		return;
	case 16:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (r76 & 0xFF00u);
		*p_y_position = enemy_group_window_check_alt((uint16_t)*p_tile_line, *p_y_position, d7, object);
		return;
	}
}

/* Sets the object's state byte to 9, 22 or 23 depending on bits 9 and 10 of the flags, and clears its
   four 16-bit fields and the byte at offset 0x73. */
void set_object_state_from_flags(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) == 0u)
	{
		if ((flags & 0x400u) != 0u)
		{
			io_write8(object + 0x2Au, 9u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x2Au, 0x16u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 0x17u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Similar to the window check but sets a different action state on the enemy group when the random roll
   selects the special action path. */
uint32_t enemy_group_window_check_alt(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | io_read8(group + 0x51u);
	timer = timer & ~0xE0u;
	if ((uint8_t)timer < 0x1Eu)
		return update_group_window_facing(x_position, group);
	timer = generate_random_seed(timer);
	if ((uint8_t)timer >= 0x40u)
		return update_group_window_facing(x_position, group);
	if ((uint8_t)timer >= 0x20u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		io_write8(group + 0x2Au, 0x17u);
		io_write8(group + 0x73u, 0u);
		io_write16(group + 0x7Au, 0u);
		io_write16(group + 0x78u, 0u);
		io_write16(group + 0x7Eu, 0u);
		io_write16(group + 0x7Cu, 0u);
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	io_write8(group + 0x2Au, 9u);
	io_write8(group + 0x73u, 0u);
	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write16(group + 0x7Eu, 0u);
	io_write16(group + 0x7Cu, 0u);
	return x_position;
}

/* Checks the map and sprites under a rider for a landing surface, transitions to the appropriate state,
   or resets the script when no surface is found. */
void rider_check_landing_target(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, x_high = 0, y_low = 0, y_position_2 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position_2 = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position_2, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_collision_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_high = (uint16_t)(r67 & 0xFFFFu);
		y_low = (uint16_t)(r70 & 0xFFFFu);
		y_position = (y_position & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_3 = d1;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (r76 & 0xFF00u);
		set_object_state_from_direction((uint16_t)*p_collision_tile, object);
		return;
	case 4:
		set_object_state_two(object);
		return;
	case 6:
		clear_object_data();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_object_state_one(object);
		return;
	case 8:
		set_object_state_38(object);
		return;
	case 1:
		*p_updated_x_position = refresh_group_facing_right(*p_updated_x_position, object);
		return;
	case 2:
		*p_updated_x_position = refresh_group_facing_left(*p_updated_x_position, object);
		return;
	}
}

/* Refreshes the group's facing and animation when it faces right, otherwise sets its state to four and
   clears its motion and position fields. */
uint32_t refresh_group_facing_right(uint32_t x_position, uint32_t group)
{
	if ((int8_t)io_read8(group + 0x26u) >= 0)
		return refresh_group_window_facing(x_position, group);
	io_write8(group + 0x2Au, 4u);
	io_write8(group + 0x73u, 0u);
	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write16(group + 0x7Eu, 0u);
	io_write16(group + 0x7Cu, 0u);
	return x_position;
}

/* Delegates to update_group_window_facing to set the group object's facing and animation from its
   position. */
uint32_t refresh_group_window_facing(uint32_t x_position, uint32_t group_object)
{
	return update_group_window_facing(x_position, group_object);
}

/* Refreshes the group's facing and animation when it faces left, otherwise sets its state to four and
   clears its motion and position fields. */
uint32_t refresh_group_facing_left(uint32_t x_position, uint32_t group)
{
	if ((int8_t)io_read8(group + 0x26u) < 0)
		return refresh_group_window_facing(x_position, group);
	io_write8(group + 0x2Au, 4u);
	io_write8(group + 0x73u, 0u);
	io_write16(group + 0x7Au, 0u);
	io_write16(group + 0x78u, 0u);
	io_write16(group + 0x7Eu, 0u);
	io_write16(group + 0x7Cu, 0u);
	return x_position;
}

/* Checks map and sprite collisions for a rider, updates animations, and transitions the object's state
   based on the collision tile type. */
void check_rider_map_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, &ignored_2, &ignored);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 4u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_collision_distance;
		*p_updated_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, a4);
		return;
	}
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_high = (uint16_t)(r67 & 0xFFFFu);
		y_low = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_position;
		y_position_2 = d1;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		x_high = (uint16_t)(r67 & 0xFFFFu);
		y_low = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		set_object_state_two(object);
		return;
	case 6:
		clear_object_data();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_object_state_one(object);
		return;
	case 8:
		set_object_state_38(object);
		return;
	case 1:
		*p_updated_position = stop_facing_left_window_enemy(*p_updated_position, object);
		return;
	case 2:
		*p_updated_position = stop_facing_right_window_enemy(*p_updated_position, object);
		return;
	}
}

/* Stops the enemy facing left by clearing its state and animation fields, or refreshes its facing if it
   is not facing left. */
uint32_t stop_facing_left_window_enemy(uint32_t speed_data, uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	io_write8(enemy + 0x2Au, 3u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	return speed_data;
}

/* Stops the enemy facing right by clearing its state and animation fields, or refreshes its facing if it
   is not facing right. */
uint32_t stop_facing_right_window_enemy(uint32_t speed_data, uint32_t enemy)
{
	if ((int8_t)io_read8(enemy + 0x26u) >= 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	io_write8(enemy + 0x2Au, 3u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	return speed_data;
}

/* Delegates to update_group_window_facing to set the group object's facing and animation from its
   position. */
uint32_t refresh_group_window_facing_alias(uint32_t x_position, uint32_t group_object)
{
	return update_group_window_facing(x_position, group_object);
}

/* Updates map direction for a rider and dispatches to shot, window, or generic collision checks based on
   the object's current collision state. */
void check_rider_direction_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, speed = 0, tile_high = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		tile_high = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_rider_direction_hit(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		distance = (uint16_t)(r67 & 0xFFFFu);
		tile_high = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		check_group_window_response(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		check_collision_set_state(x_position, speed, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Checks sprite collisions at the object's position and at a spot ahead, and when hit, sets a direction
   vector and speed to move the object away. */
void check_rider_direction_hit(uint16_t tile_low, uint16_t distance, uint16_t tile_high, uint32_t screen_x, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance_result = *p_distance_result;
	uint32_t tile_high_result = *p_tile_high_result;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, object_2 = 0, y_position = 0;

	tile_high_result = (tile_high_result & ~0xFFFFu) | (uint16_t)tile_low;
	r82 = tile_high_result;
	y_position = distance;
	r74 = screen_x;
	check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
	r76 = tile_result;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance_result & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
		d6 = tile_high;
		r82 = d6;
		y_position = (uint16_t)(screen_x + 0x28u);
		check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &d6, &y_position, p_target_slot, &carry, &extend);
		if (carry)
		{
			tile_result = (tile_result & ~0xFFu) | 8u;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			distance_result = (distance_result & ~0xFFFFu) | 0x640u;
			r79 = distance_result;
			object_2 = object;
			tile_high_result = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance_result, object_2);
		}
		else
		{
			tile_result = (tile_result & ~0xFFu) | 8u;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			distance_result = (distance_result & ~0xFFFFu) | 0x540u;
			r79 = distance_result;
			object_2 = object;
			tile_high_result = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance_result, object_2);
		}
	}
	*p_tile_result = tile_result;
	*p_distance_result = distance_result;
	*p_tile_high_result = tile_high_result;
}

/* Tests whether the group object is inside a window region, decrements a counter, clamps a vertical
   coordinate, and runs sprite collision checks to advance the object's state or set it to state 32. */
void check_group_window_response(uint16_t tile_low, uint16_t distance, uint16_t tile_high, uint32_t screen_x, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t distance_result = *p_distance_result;
	uint32_t tile_high_result = *p_tile_high_result;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, y_position = 0;
	uint16_t stack = 0;

	check_group_in_window(object, &tile_high_result, &ignored, &carry);
	if (carry && io_read8(object + 0x72u) != 0u)
		io_write8(object + 0x72u, io_read8(object + 0x72u) - 1u);
	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(object + 0x7Cu) < 0)
	{
		tile_high_result = (uint16_t)tile_low;
		r82 = tile_high_result;
		y_position = 0x25u;
		r74 = screen_x;
		check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
		r76 = tile_result;
		if (carry == 0u || (uint8_t)r76 != 5u)
		{
			tile_high_result = tile_high;
			r82 = tile_high_result;
			y_position = (uint16_t)screen_x;
			r74 = screen_x;
			check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
			r76 = tile_result;
			if (carry && (uint8_t)r76 == 3u)
				io_write16(object + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(object + 0x54u) >= 0x10)
			{
				tile_high_result = (uint16_t)tile_low;
				r82 = tile_high_result;
				y_position = distance;
				r74 = screen_x;
				check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
				r76 = tile_result;
				if (carry && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 != 3u)
					{
						io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance_result & ~0xFFu) | (r79 & 0xFFu)));
						io_write16(object + 0x7Au, 0u);
						io_write16(object + 0x78u, 0u);
						io_write16(object + 0x7Eu, 0u);
						io_write16(object + 0x7Cu, 0u);
						io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
						io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
					}
					else
					{
						stack = (distance_result & ~0xFFu) | (r79 & 0xFFu);
						tile_high_result = (uint16_t)tile_low;
						r82 = tile_high_result;
						y_position = (uint16_t)(distance - 8u);
						r74 = screen_x;
						check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
						r76 = tile_result;
						if (carry == 0u || (uint8_t)r76 != 3u)
						{
							distance_result = (distance_result & ~0xFFFFu) | stack;
							r79 = distance_result;
							io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance_result & ~0xFFu) | (r79 & 0xFFu)));
							io_write16(object + 0x7Au, 0u);
							io_write16(object + 0x78u, 0u);
							io_write16(object + 0x7Eu, 0u);
							io_write16(object + 0x7Cu, 0u);
							io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
							io_write8(object + 0x102u, io_read8(object + 0x102u) | 0x40u);
						}
						else
						{
							distance_result = (distance_result & ~0xFFFFu) | stack;
							r79 = distance_result;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((distance_result & ~0xFFu) | (r79 & 0xFFu)));
			set_object_state_seventeen(object);
		}
	}
	*p_tile_result = tile_result;
	*p_distance_result = distance_result;
	*p_tile_high_result = (*p_tile_high_result & 0xFFFF0000u) | (tile_high_result & 0xFFFFu);
}
