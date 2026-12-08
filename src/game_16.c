/**
 *    Name:        game_16.c
 *    Description: the game's functions, part 16 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Counts down the object's timer byte, clears a flag bit and increments the layer priority on expiry,
   then clears the enemy slot table if a global flag is set. */
void tick_object_and_clear_if_flagged(uint32_t object)
{
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x40u) != 0u)
		clear_enemy_slot_table(object);
}

/* Decrements the car's timer and randomises the group spacing when its flag is set, then clears the
   enemy slot table if the boss is not yet active. */
void setup_train_car_group(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;
	uint32_t a1 = 0;

	if ((io_read8(train_car + 0x16u) & 4u) != 0u)
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		randomise_train_group_spacing(train_car, &spacing, &offset);
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x40u) != 0u)
		clear_enemy_slot_table(train_car);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Runs the train car's state machine, dispatching to setup, tick, or respawn based on the state. */
void run_train_car_state(uint16_t state, uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		setup_train_car_object(train_car, p_object, &spacing, &offset);
		break;
	case 4:
		tick_boss_part_timer(train_car);
		break;
	case 8:
		respawn_train_car(train_car, &spacing, &offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Spawns a train object for type zero or initialises the boss for type four. */
uint32_t spawn_train_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_train_object(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an explosion effect for type zero or initialises the boss for type four. */
uint32_t spawn_explosion_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_explosion_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a dust puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_dust_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_dust_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a smoke puff effect for type zero or initialises the boss for type four. */
uint32_t spawn_smoke_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_smoke_puff_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns a small spark effect for type zero or initialises the boss for type four. */
uint32_t spawn_spark_dispatch_object(uint32_t result, uint16_t type, uint32_t object)
{
	switch ((uint32_t)(int16_t)type)
	{
	case 0:
		return spawn_small_spark_effect(object);
	case 4:
		init_boss_object(object);
		return result;
	}
	unreachable();
}

/* Spawns an alternate explosion effect or initialises the boss object depending on the phase. */
uint32_t boss_part_spawn_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_explosion_effect_alt(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a small smoke effect or initialises the boss object depending on the phase. */
uint32_t boss_part_smoke_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_small_smoke_effect(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Spawns a boss part at the screen origin or initialises the boss object depending on the phase. */
uint32_t boss_part_origin_or_init(uint32_t saved_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_boss_at_origin(object);
	case 4:
		init_boss_object(object);
		return saved_value;
	}
	unreachable();
}

/* Randomises train group spacing, loads the train car object from the table facing left, and stores the
   spacing and offset. */
void setup_train_car_object(uint32_t train_car, uint32_t *p_object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;
	uint32_t d5 = 0, d6 = 0;

	randomise_train_group_spacing(train_car, &d5, &d6);
	direction = 0x19u;
	r67 = 0xFFC0u;
	r70 = 0u;
	x_position = 0xFFC0u;
	y_position = 0u;
	*p_object = load_object_from_table(direction, x_position, y_position, train_car);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Sets the train car's direction, speed, and position, then loads its object data from the ROM table. */
uint32_t spawn_train_object(uint32_t train_car)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	r67 = 0xFF80u;
	r70 = 0x20u;
	io_write8(train_car + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, train_car);
}

/* Sets the object's layer priority and loads the explosion effect from the object table. */
uint32_t spawn_explosion_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	r67 = 0xFF80u;
	io_write8(object + 0xFu, 0x20u);
	r70 = palettes_00ffd0_ADDRESS;
	x_position = 0xFF80u;
	y_position = 0xFFD0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a dust puff effect from the object table. */
uint32_t spawn_dust_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x16u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a smoke puff effect from the object table. */
uint32_t spawn_smoke_puff_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	r67 = 0xFF80u;
	r70 = 0xFF80u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0xFF80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a small spark effect from the object table. */
uint32_t spawn_small_spark_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x18u;
	r67 = 0xFF80u;
	r70 = 0x80u;
	io_write8(object + 0xFu, 0x20u);
	x_position = 0xFF80u;
	y_position = 0x80u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads an alternate explosion effect from the object table. */
uint32_t spawn_explosion_effect_alt(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x15u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x28u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's layer priority and loads a small smoke effect from the object table. */
uint32_t spawn_small_smoke_effect(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x17u;
	r67 = 0xFF80u;
	r70 = 0x20u;
	io_write8(object + 0xFu, 0x10u);
	x_position = 0xFF80u;
	y_position = 0x20u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Sets the object's byte at 0xF to 0x18 and loads its data from the table at the far left of the screen
   to spawn a boss part. */
uint32_t spawn_boss_at_origin(uint32_t object)
{
	uint8_t direction = 0;
	uint16_t x_position = 0, y_position = 0;

	direction = 0x14u;
	r67 = 0xFF80u;
	r70 = 0u;
	io_write8(object + 0xFu, 0x18u);
	x_position = 0xFF80u;
	y_position = 0u;
	return load_object_from_table(direction, x_position, y_position, object);
}

/* Loads object data from the ROM table into the object's work RAM, then sets its direction, position,
   and layer priority. */
uint32_t load_object_from_table(uint8_t direction, uint16_t x_position, uint16_t y_position, uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_027360_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write32(object + 0x4Cu, 0x37416u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, direction);
	io_write16(object + 0x78u, x_position);
	io_write16(object + 0x7Cu, y_position);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the boss part's countdown timer, and when it expires clears a flag bit and advances the
   sub-state before reinitialising the boss. */
void tick_boss_part_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x74u);
	io_write8(object + 0x74u, t1 - 1u);
	if (t1 != 1u)
	{
		init_boss_object(object);
		return;
	}
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	init_boss_object(object);
}

/* Decrements the respawn timer when the train car is already active, randomises spacing, and
   reinitialises the boss object. */
void respawn_train_car(uint32_t train_car, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t offset = *p_offset;

	if ((io_read8(train_car + 0x16u) & 4u) == 0u)
		init_boss_object(train_car);
	else
	{
		io_write8(train_car + 0x31u, io_read8(train_car + 0x31u) - 1u);
		randomise_train_group_spacing(train_car, &spacing, &offset);
		init_boss_object(train_car);
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | (offset & 0xFFFFu);
}

/* Checks the boss slot flag and clears the enemy slot table if the boss is not yet active. */
void init_boss_object(uint32_t table_base)
{
	uint32_t a1 = 0;

	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 2u) == 0u)
		clear_enemy_slot_table(table_base);
}

/* Runs the upward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_up_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_boss_part_upward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Runs the downward-moving boss part's state machine, spawning it, ticking its timer, or updating its
   phase. */
void run_boss_part_down_state(uint16_t state, uint32_t boss_part, uint32_t *p_result, uint32_t *p_x_position, uint32_t *p_x_speed)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		*p_result = spawn_boss_part_downward(boss_part);
		return;
	case 4:
		update_boss_part_timer(boss_part);
		return;
	case 8:
		update_boss_part_phase(boss_part, p_result, p_x_position, p_x_speed);
		return;
	}
}

/* Sets the boss part's speed and behaviour fields for upward movement and spawns it. */
uint32_t spawn_boss_part_upward(uint32_t object)
{
	io_write16(object + 0x50u, 0x120u);
	io_write8(object + 0x34u, 0x1Au);
	io_write8(object + 0x33u, 1u);
	return spawn_boss_part(object);
}

/* Sets the boss part's speed and behaviour fields for downward movement and spawns it. */
uint32_t spawn_boss_part_downward(uint32_t object)
{
	io_write16(object + 0x50u, 0x120u);
	io_write8(object + 0x34u, 6u);
	io_write8(object + 0x33u, 0u);
	return spawn_boss_part(object);
}

/* Spawns a boss part by loading its data from a table and setting its initial sprite, position, and
   behaviour fields. */
uint32_t spawn_boss_part(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 0x33u);
	io_write16(object + 0x54u, 0xA0u);
	io_write8(object + 0x18u, 3u);
	io_write16(object + 0x78u, 0xFE00u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Decrements the boss part's frame counter and sets its movement direction and speed when the counter
   reaches one. */
void update_boss_part_timer(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	advance_object_frame_counter(object);
	t1 = io_read8(object + 0x34u);
	io_write8(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write16(object + 0x7Cu, 0x200u);
	d0 = 0x200u;
	d1 = 2u;
	r67 = 2u;
	if (io_read8(object + 0x33u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = 0u;
		r67 = 0u;
	}
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x35u, d1);
	io_write16(object + 0x40u, io_read16(object + 0x50u));
	io_write16(object + 0x42u, io_read16(object + 0x54u));
}

/* Runs the boss part phase, checks for a boss part at stage five to trigger a screen effect and clear
   enemy slots, otherwise advances the frame counter. */
void update_boss_part_phase(uint32_t boss_part, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint32_t a1 = 0;

	run_boss_part_phase(boss_part, p_x_position, p_y_position, p_x_speed);
	if (unk_106158 != 0u)
	{
		a1 = unk_106158;
		r49 = a1;
		if (mem_read8(a1 + 0x31u) == 5u)
		{
			unk_1040A0 |= 0x70u;
			io_write8(IO_1C0301, unk_1040A0);
			unk_1040AD |= 0x10u;
			io_write8(IO_1C0201, unk_1040AD);
			clear_enemy_slot_table(boss_part);
			return;
		}
	}
	advance_object_frame_counter(boss_part);
}

/* Increments the object's frame counter by two and sets its animation flip flag, while the counter is
   below 0x28. */
void advance_object_frame_counter(uint32_t object)
{
	if (io_read8(object + 0xFu) < 0x28u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	}
}

/* Dispatches the boss part's current phase: reset on speed limit, move down, check if it reached the
   player, or move up. */
void run_boss_part_phase(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	switch ((uint16_t)((io_read8(object + 0x35u) & 3u) << 2))
	{
	case 0:
		reset_object_on_speed_limit(object);
		break;
	case 4:
		move_boss_part_down(object, p_x_position, p_y_position, p_x_speed);
		break;
	case 8:
		check_enemy_reached_player(object);
		break;
	case 12:
		move_boss_part_up(object, p_x_position, p_y_position, p_x_speed);
		break;
	}
}

/* When the object's word at offset 0x54 reaches 0xAC, sets its state to 0x29, clears four word fields,
   and increments the byte at offset 0x35. */
void reset_object_on_speed_limit(uint32_t object)
{
	if (io_read16(object + 0x54u) >= 0xACu)
	{
		io_write8(object + 0x26u, 0x29u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
	}
}

/* Moves the boss part downward along a direction vector and resets its speed when it reaches the bottom
   of its path. */
void move_boss_part_down(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t direction = 0;
	uint16_t speed = 0;
	uint32_t d6 = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	io_write8(object + 0x26u, io_read8(object + 0x26u) - 4u);
	if (io_read8(object + 0x26u) < 0x57u && io_read8(object + 0x26u) >= 0x4Eu)
		io_write8(object + 0x26u, 0x57u);
	direction = io_read8(object + 0x26u);
	speed = 0x1800u;
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	x_position = (uint16_t)(io_read16(object + 0x40u) - 0x20u);
	y_position = io_read16(object + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + d6;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	io_write32(object + 0x50u, x_position);
	io_write32(object + 0x54u, y_position);
	if (io_read8(object + 0x26u) == 0x57u)
	{
		io_write8(object + 0x35u, io_read8(object + 0x35u) + 1u);
		io_write16(object + 0x52u, 0u);
		io_write16(object + 0x56u, 0u);
		io_write16(object + 0x7Cu, 0x200u);
		io_write16(object + 0x78u, 0x200u);
	}
	r76 = x_position;
	r79 = y_position;
	r82 = d6;
	r84 = d6;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = d6;
}

/* When the enemy's horizontal distance to the player exceeds a threshold, it changes to a different
   state, zeroes four word fields, and advances its sub-state counter. */
void check_enemy_reached_player(uint32_t enemy)
{
	if (io_read16(enemy + 0x54u) >= 0xACu)
	{
		io_write8(enemy + 0x26u, 0xD7u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		io_write8(enemy + 0x35u, io_read8(enemy + 0x35u) + 1u);
	}
}

/* Moves the boss part upward along a direction vector and resets its speed when it reaches the top of
   its path. */
void move_boss_part_up(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_x_speed)
{
	uint8_t direction = 0;
	uint16_t speed = 0;
	uint32_t d6 = 0, ignored = 0, x_position = 0, y_component = 0, y_position = 0;

	io_write8(object + 0x26u, io_read8(object + 0x26u) + 4u);
	if (io_read8(object + 0x26u) >= 0xA9u && io_read8(object + 0x26u) < 0xB2u)
		io_write8(object + 0x26u, 0xA9u);
	direction = io_read8(object + 0x26u);
	speed = 0x1800u;
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	x_position = (uint16_t)(io_read16(object + 0x40u) + 0x20u);
	y_position = io_read16(object + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	x_position = ((x_position << 16) | (x_position >> 16)) + d6;
	y_position = ((y_position << 16) | (y_position >> 16)) + ((uint32_t)(int16_t)y_component << 8);
	io_write32(object + 0x50u, x_position);
	io_write32(object + 0x54u, y_position);
	if (io_read8(object + 0x26u) == 0xA9u)
	{
		io_write8(object + 0x35u, 0u);
		io_write16(object + 0x52u, 0u);
		io_write16(object + 0x56u, 0u);
		io_write16(object + 0x7Cu, 0x200u);
		io_write16(object + 0x78u, 0xFE00u);
	}
	r76 = x_position;
	r79 = y_position;
	r82 = d6;
	r84 = d6;
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_x_speed = d6;
}

/* Handles the boss part's state, either spawning a simple boss part or advancing the spawn timer. */
uint32_t handle_boss_part_state(uint32_t return_value, uint16_t state, uint32_t object)
{
	switch ((uint32_t)(int16_t)state)
	{
	case 0:
		return spawn_boss_part_simple(object);
	case 4:
		advance_enemy_spawn_timer(object);
		return return_value;
	}
	unreachable();
}

/* Spawns a boss part by loading its data from a table and setting its basic sprite and behaviour fields
   without position overrides. */
uint32_t spawn_boss_part_simple(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	data_pointer = part_records_0275f8_ADDRESS;
	io_write32(object + 0x4Cu, 0x38F64u);
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x13u, 0x33u);
	io_write8(object + 0x18u, 3u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Advances the object's spawn timer by two each frame, sets the spawn flag, and clears the enemy slot
   table when the spawn counter has expired. */
void advance_enemy_spawn_timer(uint32_t object)
{
	uint32_t a1 = 0;

	if (unk_106158 == 0u)
	{
		if (io_read8(object + 0xFu) < 0x20u)
		{
			io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
		}
		return;
	}
	a1 = unk_106158;
	r49 = a1;
	if (mem_read8(a1 + 0x31u) == 5u)
	{
		clear_enemy_slot_table(object);
		return;
	}
	if (io_read8(object + 0xFu) < 0x20u)
	{
		io_write8(object + 0xFu, io_read8(object + 0xFu) + 2u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) | 1u);
	}
}

/* Dispatches Hawkeye Hank's state to the matching handler, such as initializing parts, stepping, ticking
   entry, or doing nothing. */
uint32_t dispatch_hawkeye_hank_state(uint32_t return_value, uint16_t state_index, uint32_t boss)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02785c, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_hawkeye_hank_parts_ADDRESS:
		return init_hawkeye_hank_parts(boss);
	case hawkeye_hank_step_ADDRESS:
		hawkeye_hank_step(boss);
		return return_value;
	case tick_hawkeye_hank_entry_ADDRESS:
		tick_hawkeye_hank_entry(boss);
		return return_value;
	case skip_hawkeye_hank_state_ADDRESS:
		skip_hawkeye_hank_state();
		return return_value;
	}
	unreachable();
}

/* Initializes Hawkeye Hank's hatfield parts by loading object data from a table, setting the initial
   direction, and starting the boss appearance. */
uint32_t init_hawkeye_hank_parts(uint32_t boss)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(boss + 0x4Cu, 0x3BD4Cu);
	a6 = hawkeye_hank_hatfield_parts_ADDRESS;
	load_object_data_from_table(boss, &d4, &ignored, &a6);
	set_object_initial_direction(boss, a6);
	io_write8(boss + 0x75u, 0u);
	io_write16(boss + 0x50u, io_read16(boss + 0x50u) + 8u);
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) + 1u);
	start_boss_appearance(boss);
	return d4;
}

/* Steps the Hawkeye Hank boss state, decrementing its counter and setting its state to 3 when the step
   is not yet done, or resetting the entry state when it is. */
void hawkeye_hank_step(uint32_t boss)
{
	uint8_t sound_byte = 0;

	if (io_read8(boss + 0x43u) == 0u)
	{
		io_write8(boss + 0x31u, 1u);
		io_write16(boss + 0xAu, 2u);
		tick_hawkeye_hank_entry(boss);
		return;
	}
	io_write8(boss + 0x31u, io_read8(boss + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(boss + 0x2Au, 3u);
	io_write8(boss + 0x73u, 0u);
	io_write8(boss + 6u, 0x40u);
	io_write8(boss + 0x86u, 0x40u);
	io_write8(boss + 0x106u, 0x40u);
	io_write8(boss + 0x186u, 0x40u);
	sound_byte = 0xFEu;
	queue_or_play_sound(sound_byte, 0u);
	tick_hawkeye_hank_entry(boss);
}

/* Ticks the boss entry timer for Hawkeye Hank and plays the stored entrance sound when it expires. */
void tick_hawkeye_hank_entry(uint32_t boss)
{
	uint8_t sound_number = 0;

	sound_number = 0x87u;
	tick_boss_entry_timer(sound_number, boss);
	skip_hawkeye_hank_state();
}

/* An empty handler that does nothing; the enemy's state uses it as a no-op or placeholder. */
void skip_hawkeye_hank_state(void)
{
}

/* Dispatches the rider's sub-state at offset 0x2A to the matching handler for collect, step, dismount,
   scroll, phase action, brother step, or walk. */
void dispatch_rider_state_machine(uint32_t rider, uint32_t *p_sprite_count, uint32_t *p_dismount_result, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_direction_vector)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t direction_vector = *p_direction_vector;

	if (io_read16(rider + 0x34u) != 0u)
		io_write16(rider + 0x34u, io_read16(rider + 0x34u) - 1u);
	switch (io_read8(rider + 0x2Au))
	{
	case 0:
		dispatch_rider_wave_action(rider, &sprite_count, p_speed_x, &direction_vector);
		break;
	case 1:
		step_rider_state(rider, &sprite_count, p_screen_y, p_speed_flag, p_speed_x, &direction_vector);
		break;
	case 2:
		*p_dismount_result = run_rider_dismount_state(*p_dismount_result, rider);
		break;
	case 3:
		sprite_count = dispatch_rider_scroll_state(sprite_count, rider);
		break;
	case 4:
		update_rider_phase_action(rider, &sprite_count, p_screen_y, p_speed_x, &direction_vector);
		break;
	case 5:
		step_brother_state(rider, &sprite_count, p_screen_y, p_speed_flag, p_speed_x, &direction_vector);
		break;
	case 6:
		sprite_count = run_rider_state(sprite_count, rider);
		break;
	}
	*p_sprite_count = sprite_count;
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Dispatches the rider's state at offset 0x73 to the matching handler for collect, dismount, countdown,
   or spawn. */
void dispatch_rider_wave_action(uint32_t rider, uint32_t *p_sprite_count, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t angle = *p_angle;
	uint32_t direction_vector = *p_direction_vector;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		*p_sprite_count = collect_wave_sprites(*p_sprite_count, rider);
		break;
	case 1:
		tick_rider_dismount_timer(rider);
		break;
	case 2:
		countdown_enemy_state_timer(rider);
		break;
	case 3:
		spawn_rider_group(rider, &angle, &direction_vector);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* When no wave is active, collects active sprites into the sprite table, sets the object's animation to
   a fixed code, and increments its state counter. */
uint32_t collect_wave_sprites(uint32_t sprite_count, uint32_t object)
{
	if (unk_106104 == 0u)
	{
		sprite_count = collect_active_sprites();
		io_write8(object + 0x72u, 0x30u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
	return sprite_count;
}

/* Decrements the rider's dismount timer and, when it reaches zero, increments the dismount phase, clears
   the movement flags, and plays a sound. */
void tick_rider_dismount_timer(uint32_t rider)
{
	uint8_t sound_byte = 0;
	uint8_t t1 = 0;

	t1 = io_read8(rider + 0x72u);
	io_write8(rider + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) & ~4u);
		sound_byte = 0x28u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(rider + 0x72u, 0x48u);
	}
}

/* Decrements the enemy's state timer at offset 0x72 and, when it reaches zero, sets the animation type
   to 0x80 on four frames, resets the facing direction, and advances the sub-state counter. */
void countdown_enemy_state_timer(uint32_t enemy)
{
	uint8_t t1 = 0;

	t1 = io_read8(enemy + 0x72u);
	io_write8(enemy + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(enemy + 0x26u, 0x80u);
		io_write8(enemy + 0xA6u, 0x80u);
		io_write8(enemy + 0x126u, 0x80u);
		io_write8(enemy + 0x1A6u, 0x80u);
		io_write8(enemy + 0x13u, 2u);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Spawns a new group of riders by randomising their spacing, setting the rider's state to entering and
   clearing its sub-state. */
void spawn_rider_group(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t spacing = (uint16_t)*p_spacing;
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint16_t d6 = 0;
	uint32_t d5 = 0, d7 = 0;

	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	unk_104318 = 0u;
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
	io_write32(rider + 0x48u, 0x152C8u);
	r82 = 0x78u;
	d7 = 0x12Cu;
	d6 = 0x78u;
	randomise_group_spacing(d6, &d5, &d7);
	io_write16(rider + 0x34u, d7);
	io_write8(rider + 0x2Au, 2u);
	io_write8(rider + 0x73u, 0u);
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | d6;
}

/* Steps a rider's current state, updating aim, movement, firing, group behaviour, or damage handling,
   and writing back the speed values. */
void step_rider_state(uint32_t rider, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		rider_aim_and_move(d7, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 4:
		update_rider_group_state(d7, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 8:
		update_rider_approach_state(rider, &speed_x, &speed_y);
		break;
	case 12:
		handle_enemy_damage_and_knockback(rider);
		break;
	case 16:
		check_enemy_knockback_state(rider);
		break;
	case 20:
		update_rider_firing_state(d7, rider);
		break;
	case 24:
		update_rider_timed_group(d7, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 28:
		update_rider_spawn_state(rider, &speed_x, &speed_y);
		break;
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Checks the rider's position threshold and screen proximity, then either randomises its spacing or aims
   it at the screen position and advances its facing. */
void rider_aim_and_move(uint32_t unused_data, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t d7 = 0, sprite = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		if (io_read16(rider + 0x34u) == 0u)
		{
			r82 = 0x78u;
			d7 = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
			io_write16(rider + 0x34u, d7);
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &unused_data, &sprite);
				if (io_read8(sprite + 0x12u) == 0u)
				{
					r82 = 0x78u;
					d7 = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
					io_write16(rider + 0x34u, d7);
					io_write8(rider + 0x2Au, 2u);
					io_write8(rider + 0x73u, 0u);
				}
				else
				{
					aim_rider_at_screen_position(rider, &speed_x, &speed_y);
					io_write8(rider + 0xF3u, 1u);
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
					io_write8(rider + 0x13u, 3u);
					io_write8(rider + 0x16u, 0u);
				}
			}
		}
	}
	else
	{
		io_write8(rider + 0x75u, io_read8(rider + 0x75u) + 1u);
		if (io_read8(rider + 0x75u) != 1u)
		{
			io_write8(rider + 0x2Au, 6u);
			io_write8(rider + 0x73u, 0u);
		}
		else if (io_read16(rider + 0x34u) == 0u)
		{
			r82 = 0x78u;
			d7 = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
			io_write16(rider + 0x34u, d7);
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &unused_data, &sprite);
				if (io_read8(sprite + 0x12u) == 0u)
				{
					r82 = 0x78u;
					d7 = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
					io_write16(rider + 0x34u, d7);
					io_write8(rider + 0x2Au, 2u);
					io_write8(rider + 0x73u, 0u);
				}
				else
				{
					aim_rider_at_screen_position(rider, &speed_x, &speed_y);
					io_write8(rider + 0xF3u, 1u);
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
					io_write8(rider + 0x13u, 3u);
					io_write8(rider + 0x16u, 0u);
				}
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates a rider's group state, resetting spacing and facing when the rider is off screen or the sprite
   is not flagged for group movement, and incrementing the group counter when it is. */
void update_rider_group_state(uint32_t seed, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t d7 = 0, sprite = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		if (io_read16(rider + 0x34u) == 0u)
		{
			r82 = 0x78u;
			d7 = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
			io_write16(rider + 0x34u, d7);
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &sprite);
				if (io_read8(sprite + 0x12u) == 0u || (io_read8(sprite + 0x60u) & 0x40u) == 0u)
				{
					r82 = 0x78u;
					d7 = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
					io_write16(rider + 0x34u, d7);
					io_write8(rider + 0x2Au, 2u);
					io_write8(rider + 0x73u, 0u);
				}
				else
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			}
		}
	}
	else
	{
		io_write8(rider + 0x75u, io_read8(rider + 0x75u) + 1u);
		if (io_read8(rider + 0x75u) != 1u)
		{
			io_write8(rider + 0x2Au, 6u);
			io_write8(rider + 0x73u, 0u);
		}
		else if (io_read16(rider + 0x34u) == 0u)
		{
			r82 = 0x78u;
			d7 = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
			io_write16(rider + 0x34u, d7);
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &sprite);
				if (io_read8(sprite + 0x12u) == 0u || (io_read8(sprite + 0x60u) & 0x40u) == 0u)
				{
					r82 = 0x78u;
					d7 = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &d7);
					io_write16(rider + 0x34u, d7);
					io_write8(rider + 0x2Au, 2u);
					io_write8(rider + 0x73u, 0u);
				}
				else
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Generates a random seed and, based on the result, either sets the object's type and clears its state
   or resets its facing, animation state, and counters. */
void randomize_enemy_direction(uint32_t seed, uint32_t object)
{
	seed = generate_random_seed(seed);
	if ((seed & 1u) != 0u)
	{
		io_write8(object + 0x2Au, 2u);
		io_write8(object + 0x73u, 0u);
		return;
	}
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
	io_write8(object + 0x13u, 0xBu);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0xF3u, 0u);
}

/* Unused: Sets the enemy's object type to 4 and clears its sub-state counter at offset 0x73 to zero. */
void unreached_027b2c(uint32_t enemy)
{
	mem_write8(enemy + 0x2Au, 4u);
	mem_write8(enemy + 0x73u, 0u);
}

/* Advances the rider's approach state, aiming at the screen position and transitioning to the next state
   when the timer expires or the position flag is set. */
void update_rider_approach_state(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t angle = *p_angle;
	uint32_t direction_vector = *p_direction_vector;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		aim_rider_at_screen_position(rider, &angle, &direction_vector);
		if (io_read8(rider + 0xF3u) != 0u)
		{
			io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
			io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
			io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
			io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
		}
		else
		{
			t1 = io_read8(rider + 0x72u);
			io_write8(rider + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
				io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
				io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
				io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
				io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
			}
			else
			{
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) - 1u);
				io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
				io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
				io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
				io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
			}
		}
	}
	else
	{
		io_write8(rider + 0x75u, io_read8(rider + 0x75u) + 1u);
		if (io_read8(rider + 0x75u) != 1u)
		{
			io_write8(rider + 0x2Au, 6u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			aim_rider_at_screen_position(rider, &angle, &direction_vector);
			if (io_read8(rider + 0xF3u) != 0u)
			{
				io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
				io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
				io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
				io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
				io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
			}
			else
			{
				t1 = io_read8(rider + 0x72u);
				io_write8(rider + 0x72u, t1 - 1u);
				if (t1 == 1u)
				{
					io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
					io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
					io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
					io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
				}
				else
				{
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) - 1u);
					io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
					io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
					io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
					io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
				}
			}
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Processes the enemy's damage flags, clearing the knockback flag on four frames and moving to state 5
   or 6 as the flags require. */
void handle_enemy_damage_and_knockback(uint32_t enemy)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(enemy + 0x73u, 5u);
		return;
	}
	t2 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
	io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
	io_write8(enemy + 0x116u, io_read8(enemy + 0x116u) & ~4u);
	io_write8(enemy + 0x196u, io_read8(enemy + 0x196u) & ~4u);
	io_write8(enemy + 0xF3u, 0u);
	t3 = io_read8(enemy + 0x39u);
	io_write8(enemy + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(enemy + 0x73u, 6u);
		io_write8(enemy + 0x72u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* If the enemy's knockback flag is set at offset 0x16, it transitions the enemy to state 5. */
void check_enemy_knockback_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
		io_write8(enemy + 0x73u, 5u);
}

/* Updates the rider's firing state each frame, using a random seed to decide whether to enter, shoot, or
   transition based on the rider's current phase. */
void update_rider_firing_state(uint32_t seed, uint32_t rider)
{
	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(rider + 0xF5u) == 0u)
	{
		seed = generate_random_seed(seed);
		if ((seed & 0xFu) >= 8u)
		{
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
			return;
		}
		io_write8(rider + 0x73u, 1u);
		pick_random_wave_animation(rider);
		return;
	}
	if (io_read8(rider + 0xF5u) == 1u)
	{
		io_write8(rider + 0x2Au, 4u);
		io_write8(rider + 0x73u, 0u);
		io_write8(rider + 0xF5u, 0u);
		return;
	}
	io_write8(rider + 0x2Au, 4u);
	io_write8(rider + 0x73u, 2u);
	io_write8(rider + 0xF5u, 0u);
}

/* Reads a direction index, looks up a base animation code from a table, adds a random offset to it, and
   stores the result as the object's animation. */
void pick_random_wave_animation(uint32_t object)
{
	uint32_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
	io_write8(object + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)d7));
	d7 = generate_random_seed(d7);
	io_write8(object + 0x72u, io_read8(object + 0x72u) + ((d7 & 0xFu) + 6u));
}

/* Updates a rider's timed group state by decrementing a countdown and advancing the group counter when
   it expires, resetting the group state when the rider is off screen. */
void update_rider_timed_group(uint32_t seed, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		carry = check_rider_position_threshold(rider);
		if (carry == 0u)
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				t1 = io_read8(rider + 0x72u);
				io_write8(rider + 0x72u, t1 - 1u);
				if (t1 == 1u)
				{
					io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
					compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &sprite);
					if (io_read8(sprite + 0x12u) == 0u)
						io_write8(rider + 0x73u, 5u);
				}
			}
		}
		else
		{
			io_write8(rider + 0x75u, io_read8(rider + 0x75u) + 1u);
			if (io_read8(rider + 0x75u) != 1u)
			{
				io_write8(rider + 0x2Au, 6u);
				io_write8(rider + 0x73u, 0u);
			}
			else
			{
				carry = check_rider_screen_proximity(rider);
				if (carry)
					randomize_enemy_direction(seed, rider);
				else
				{
					t1 = io_read8(rider + 0x72u);
					io_write8(rider + 0x72u, t1 - 1u);
					if (t1 == 1u)
					{
						io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
						compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &sprite);
						if (io_read8(sprite + 0x12u) == 0u)
							io_write8(rider + 0x73u, 5u);
					}
				}
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates the rider's spawn state, aiming at the screen position and transitioning to the dismount state
   when ready. */
void update_rider_spawn_state(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint16_t angle = (uint16_t)*p_angle;
	uint16_t direction_vector = (uint16_t)*p_direction_vector;
	uint32_t carry = 0;
	uint32_t d5 = 0, d6 = 0;

	carry = check_rider_position_threshold(rider);
	if (carry)
	{
		io_write8(rider + 0x75u, io_read8(rider + 0x75u) + 1u);
		if (io_read8(rider + 0x75u) != 1u)
		{
			io_write8(rider + 0x2Au, 6u);
			io_write8(rider + 0x73u, 0u);
			return;
		}
	}
	aim_rider_at_screen_position(rider, &d5, &d6);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
	io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
	io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
	io_write8(rider + 0x73u, 3u);
	io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Looks up the rider's sprite table, computes the facing angle from a screen offset, clamps the facing
   speed, and stores the angle and direction vector. */
void aim_rider_at_screen_position(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;

	a4 = rider;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(rider, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(rider + 0x28u);
	if (d7 < 0x50u)
		d7 = 0x50u;
	if (d7 > 0xB0u)
		d7 = 0xB0u;
	io_write8(rider + 0x28u, d7);
	io_write8(rider + 0x26u, d7);
	io_write8(rider + 0xA6u, d7);
	io_write8(rider + 0x126u, d7);
	io_write8(rider + 0x1A6u, d7);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Dispatches the rider's dismount state machine through five phases: init, start, screen position, land,
   and movement phase. */
uint32_t run_rider_dismount_state(uint32_t unused_data, uint32_t rider)
{
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		return init_enemy_dismount_state(rider);
	case 1:
		start_enemy_dismount(rider);
		return unused_data;
	case 2:
		update_object_screen_position(rider);
		return unused_data;
	case 3:
		land_enemy_from_horse(rider);
		return unused_data;
	case 4:
		update_rider_movement_phase(rider);
		return unused_data;
	}
	unreachable();
}

/* Resets the enemy's state fields and sets the facing direction for the dismount animation. */
uint32_t init_enemy_dismount_state(uint32_t object)
{
	uint32_t d1 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x7Fu);
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	d1 = 0x40u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d1 = (uint8_t)(0u - d1);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xA6u, d1);
	io_write8(object + 0x126u, d1);
	io_write8(object + 0x1A6u, d1);
	r67 = d1;
	return d1;
}

/* Starts the dismount by setting the facing direction and vertical speed to rise off the horse. */
void start_enemy_dismount(uint32_t object)
{
	uint16_t d0 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d0 = 0x400u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d0 = (uint16_t)(0u - d0);
	io_write16(object + 0x78u, d0);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write16(object + 0x7Cu, 0x180u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	d0 = (uint16_t)(io_read16(object + 0x54u) - 8u);
	r65 = d0;
	io_write16(object + 0x40u, d0);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Compares the object's horizontal position against a target, and when it reaches it, clears velocities,
   nudges the object toward screen center, and clears movement flags. */
void update_object_screen_position(uint32_t object)
{
	uint16_t d0 = 0;

	d0 = io_read16(object + 0x40u);
	if (d0 < io_read16(object + 0x54u))
	{
		r65 = d0;
		return;
	}
	io_write16(object + 0x54u, d0);
	clear_object_velocities(object);
	d0 = 0x20u;
	if (io_read8(object + 0x26u) != 0x40u)
		d0 = (uint16_t)(0u - d0);
	io_write16(object + 0x50u, io_read16(object + 0x50u) + d0);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	r65 = d0;
}

/* Lands the enemy from the horse by setting horizontal speed and facing direction after the dismount. */
void land_enemy_from_horse(uint32_t object)
{
	uint16_t d0 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + 8u);
	d0 = 0x10u;
	r65 = 0x10u;
	if (io_read8(object + 0x26u) != 0x40u)
	{
		d0 = (uint16_t)(0u - d0);
		r65 = d0;
	}
	io_write16(object + 0x50u, io_read16(object + 0x50u) + d0);
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Advances the rider through its movement phases based on its current phase counter, setting the state
   and picking a random wave animation when the phase ends. */
void update_rider_movement_phase(uint32_t rider)
{
	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(rider + 0x75u) == 0u)
	{
		io_write8(rider + 0xF5u, 2u);
		io_write8(rider + 0xF3u, 1u);
		io_write8(rider + 0x2Au, 1u);
		io_write8(rider + 0x73u, 0u);
		return;
	}
	if (io_read8(rider + 0x75u) == 1u)
	{
		io_write8(rider + 0xF5u, 1u);
		io_write8(rider + 0xF3u, 1u);
		io_write8(rider + 0x2Au, 1u);
		io_write8(rider + 0x73u, 0u);
		return;
	}
	io_write8(rider + 0x2Au, 5u);
	io_write8(rider + 0x73u, 0u);
	io_write8(rider + 0x13u, 6u);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 0xF3u, 1u);
	pick_random_wave_animation(rider);
}

/* Dispatches the rider's state at offset 0x73 to the matching scroll, fall, or dismount handler. */
uint32_t dispatch_rider_scroll_state(uint32_t scroll_value, uint32_t rider)
{
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		begin_enemy_fall(rider);
		return scroll_value;
	case 1:
		return advance_rider_scroll_and_check(scroll_value, rider);
	case 2:
		return advance_rider_state_after_scroll(scroll_value, rider);
	case 3:
		trigger_dismount_facing_right(rider);
		return scroll_value;
	case 4:
		tick_dismount_timer(rider);
		return scroll_value;
	case 5:
		dismount_noop();
		return scroll_value;
	}
	unreachable();
}

/* Begins the enemy's fall by resetting movement and setting up the falling animation state. */
void begin_enemy_fall(uint32_t object)
{
	uint16_t d0 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write8(object + 0x13u, 4u);
	io_write8(object + 0x16u, 0u);
	d0 = (uint16_t)(io_read16(object + 0x54u) - 0x18u);
	io_write16(object + 0x1C0u, d0);
	io_write16(object + 0x1FCu, 0u);
	io_write16(object + 0x1FEu, 0xFFC0u);
	r65 = d0;
}

/* Advances the scroll position for the rider's layer and, when a flag is set, clears the movement flags,
   plays a sound, and increments the dismount phase. */
uint32_t advance_rider_scroll_and_check(uint32_t scroll_value, uint32_t rider)
{
	uint8_t sound_byte = 0;

	scroll_value = advance_scroll_with_clamp(scroll_value, rider);
	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		sound_byte = 0x42u;
		queue_or_play_sound(sound_byte, 0u);
		io_write8(rider + 0x72u, 0x42u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	}
	return scroll_value;
}

/* Advances the layer's scroll position, decrements a countdown timer on the object, and when it expires,
   increments the state counter and sets the object's next state. */
uint32_t advance_rider_state_after_scroll(uint32_t scroll_value, uint32_t object)
{
	uint8_t t1 = 0;

	scroll_value = advance_scroll_with_clamp(scroll_value, object);
	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x13u, 5u);
		io_write8(object + 0x16u, 0u);
	}
	return scroll_value;
}

/* Sets the dismount flag and animation frame when the enemy is facing right during dismount. */
void trigger_dismount_facing_right(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		unk_105830 = 1u;
		io_write16(object + 0x34u, 0x12Cu);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Decrements the object's dismount timer and, when it reaches one, advances its state counter and
   increments a global counter. */
void tick_dismount_timer(uint32_t object)
{
	uint16_t t1 = 0;

	t1 = io_read16(object + 0x34u);
	io_write16(object + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		dismount_noop();
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	unk_104007++;
	dismount_noop();
}

/* Empty handler with no operations. */
void dismount_noop(void)
{
}

/* Finds a nearby rider and dispatches the rider's phase action: launch toward rider, group advance, or
   find nearest boss direction. */
void update_rider_phase_action(uint32_t rider, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t direction = *p_direction;
	uint32_t group_offset = *p_group_offset;
	uint16_t d7 = 0;

	*p_count = find_nearby_rider(rider);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		launch_object_toward_rider(d7, rider);
		break;
	case 4:
		update_rider_group_advance(rider, p_spacing, &group_offset);
		break;
	case 8:
		find_nearest_boss_direction(rider, p_count, &direction, p_spacing);
		break;
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Advances the object's state, generates a random seed, finds a nearby rider, and sets the object's
   direction and velocity to fly toward that rider. */
void launch_object_toward_rider(uint32_t seed, uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0, d2 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	seed = generate_random_seed(seed);
	a1 = unk_1061C0(seed & 3u);
	d2 = 0x100u;
	d1 = 0x40u;
	t1 = mem_read16(a1 + 0x50u) - io_read16(object + 0x50u);
	d0 = t1;
	if ((int16_t)t1 < 0)
	{
		d2 = (uint16_t)(0u - d2);
		d1 = (uint8_t)(0u - d1);
		d0 = (uint16_t)(0u - d0);
	}
	if ((uint8_t)d0 == 0u)
		d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
	io_write8(object + 0x72u, (uint8_t)d0);
	io_write16(object + 0x78u, d2);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xA6u, d1);
	io_write8(object + 0x126u, d1);
	io_write8(object + 0x1A6u, d1);
	r49 = a1;
	r65 = d0;
	r67 = d1;
	r70 = d2;
}

/* Manages the rider group's advance, spawning a new group if needed, checking screen proximity, counting
   down a timer to trigger a phase transition or dismount. */
void update_rider_group_advance(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t carry = 0;
	uint32_t d7 = 0;
	uint8_t t1 = 0;

	if (io_read16(rider + 0x34u) == 0u)
	{
		r82 = 0x78u;
		d7 = 0x12Cu;
		group_offset = 0x78u;
		randomise_group_spacing(group_offset, &spacing, &d7);
		io_write16(rider + 0x34u, d7);
		io_write8(rider + 0x2Au, 2u);
		io_write8(rider + 0x73u, 0u);
	}
	else
	{
		carry = check_rider_screen_proximity(rider);
		if (carry)
		{
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(rider + 0x72u);
			io_write8(rider + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write16(rider + 0x78u, 0u);
				if (io_read8(rider + 0x75u) == 2u)
				{
					io_write8(rider + 0x2Au, 5u);
					io_write8(rider + 0x73u, 0u);
					io_write8(rider + 0x13u, 6u);
					io_write8(rider + 0x16u, 0u);
					io_write8(rider + 0xF3u, 1u);
					pick_random_wave_animation(rider);
				}
				else
				{
					io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0xBFu);
					io_write8(rider + 0x2Au, 1u);
					io_write8(rider + 0x73u, 0u);
					io_write8(rider + 0x13u, 0xBu);
					io_write8(rider + 0x16u, 0u);
					io_write8(rider + 0xF3u, 0u);
					pick_random_wave_animation(rider);
				}
			}
		}
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | group_offset;
}

/* Finds the closest boss in the list, sets the object's facing speed and direction toward it, and stores
   the results. */
void find_nearest_boss_direction(uint32_t object, uint32_t *p_count, uint32_t *p_direction, uint32_t *p_nearest_boss_x)
{
	uint16_t direction = (uint16_t)*p_direction;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, count = 0, nearest_boss_x = 0;
	uint16_t t1 = 0;

	io_write8(object + 0x73u, io_read8(object + 0x73u) - 1u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	a1 = unk_1061C0_ADDRESS;
	count = 3u;
	d1 = 0xFFFFu;
	nearest_boss_x = 0u;
	do
	{
		a2 = mem_read32(a1);
		a1 += 4u;
		if (mem_read8(a2 + 0x20u) == 0xEAu && mem_read8(a2 + 2u) != 0u)
		{
			d2 = (uint16_t)(mem_read16(a2 + 0x50u) - io_read16(object + 0x50u));
			direction = (uint16_t)d2;
			r74 = direction;
			if ((int16_t)d2 < 0)
				d2 = (uint16_t)(0u - d2);
			if (d2 < d1)
			{
				d1 = (uint16_t)d2;
				nearest_boss_x = direction;
			}
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d2 = 0x100u;
	count = (count & ~0xFFu) | 0x40u;
	if ((int16_t)nearest_boss_x < 0)
	{
		d2 = (uint16_t)(0u - d2);
		count = (count & ~0xFFu) | (uint8_t)(0u - count);
	}
	if ((uint8_t)d1 == 0u)
		d1 = (uint16_t)((d1 & ~0xFFu) | (uint8_t)(d1 + 1u));
	io_write8(object + 0x72u, (uint8_t)d1);
	io_write16(object + 0x78u, d2);
	io_write8(object + 0x26u, count);
	io_write8(object + 0xA6u, count);
	io_write8(object + 0x126u, count);
	io_write8(object + 0x1A6u, count);
	r49 = a1;
	r50 = a2;
	r65 = count;
	r67 = d1;
	r70 = d2;
	r79 = nearest_boss_x;
	*p_count = count;
	*p_direction = (*p_direction & 0xFFFF0000u) | direction;
	*p_nearest_boss_x = nearest_boss_x;
}

/* Steps a Smith brother's current state, handling pre-spawning, aiming, proximity checks, delay
   countdown, and state flag transitions, and writing back the speed values. */
void step_brother_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(brother + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		update_brother_pre_spawning(d7, brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 4:
		aim_rider_with_proximity_check(brother, &speed_x, &speed_y);
		break;
	case 8:
		check_boss_state_flags(brother);
		break;
	case 12:
		force_boss_state_four(brother);
		break;
	case 16:
		check_rider_proximity_reanimate(brother);
		break;
	case 20:
		update_brother_delay_countdown(d7, brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 24:
		aim_rider_and_face_forward(brother, &speed_x, &speed_y);
		break;
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Updates the Smith brothers' pre-spawning phase, resetting the timer and spacing or checking screen
   proximity and advancing the sprite speed counters. */
void update_brother_pre_spawning(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_x_low = *p_speed_x_low;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t d7 = 0, sprite = 0;

	if (io_read16(brother + 0x34u) == 0u)
	{
		r82 = 0x78u;
		d7 = 0x12Cu;
		speed_y = 0x78u;
		randomise_group_spacing((uint16_t)speed_y, &speed_x_low, &d7);
		io_write16(brother + 0x34u, d7);
		io_write8(brother + 0x2Au, 2u);
		io_write8(brother + 0x73u, 0u);
	}
	else
	{
		carry = check_rider_screen_proximity(brother);
		if (carry)
		{
			io_write8(brother + 0x2Au, 2u);
			io_write8(brother + 0x73u, 0u);
		}
		else
		{
			compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &sprite);
			if (io_read8(sprite + 0x12u) != 0u)
				io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
		}
	}
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Aims the rider at the screen position, then sets its facing flags and movement state based on a
   proximity check or a countdown timer. */
void aim_rider_with_proximity_check(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t carry = 0;
	uint32_t d5 = 0, direction_vector = 0;
	uint8_t t1 = 0;

	aim_rider_at_screen_position_wide(rider, &d5, &direction_vector);
	if (io_read8(rider + 0xF3u) != 0u)
	{
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
		io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
	}
	else
	{
		carry = check_rider_screen_proximity(rider);
		if (carry)
		{
			io_write8(rider + 0x2Au, 2u);
			io_write8(rider + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(rider + 0x72u);
			io_write8(rider + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
				io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
				io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
				io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
				io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
			}
			else
			{
				io_write8(rider + 0x73u, io_read8(rider + 0x73u) - 1u);
				io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
				io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
				io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
				io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
			}
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Checks the object's state flags at offset 0x39 and updates the state byte at 0x73 accordingly,
   clearing movement flags and resetting facing when needed. */
void check_boss_state_flags(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x73u, 4u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
	io_write8(object + 0xF3u, 0u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x73u, 5u);
		io_write8(object + 0x72u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
}

/* Forces the object's state byte at 0x73 to 4 when the flag at offset 0x16 bit 2 is set. */
void force_boss_state_four(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
		io_write8(object + 0x73u, 4u);
}

/* Checks whether the rider is close to any active sprite on screen and, if not, re-picks a random wave
   animation to keep the rider moving. */
void check_rider_proximity_reanimate(uint32_t rider)
{
	uint32_t carry = 0;

	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	carry = check_rider_screen_proximity(rider);
	if (carry)
	{
		io_write8(rider + 0x2Au, 2u);
		io_write8(rider + 0x73u, 0u);
		return;
	}
	io_write8(rider + 0x73u, 0u);
	pick_random_wave_animation(rider);
}

/* Counts down the brothers' entry delay while the animation flag is set, checking screen proximity and
   advancing the sub-state when the delay expires. */
void update_brother_delay_countdown(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_x_low = *p_speed_x_low;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if ((io_read8(brother + 0x16u) & 4u) != 0u)
	{
		carry = check_rider_screen_proximity(brother);
		if (carry)
		{
			io_write8(brother + 0x2Au, 2u);
			io_write8(brother + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(brother + 0x72u);
			io_write8(brother + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(brother + 0x73u, io_read8(brother + 0x73u) + 1u);
				compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &sprite);
				if (io_read8(sprite + 0x12u) == 0u)
					io_write8(brother + 0x73u, 4u);
			}
		}
	}
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Aims the rider at the screen position, forces its facing flags, and sets its movement state to 2. */
void aim_rider_and_face_forward(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t d5 = 0, direction_vector = 0;

	aim_rider_at_screen_position_wide(rider, &d5, &direction_vector);
	io_write8(rider + 0x16u, io_read8(rider + 0x16u) | 1u);
	io_write8(rider + 0x96u, io_read8(rider + 0x96u) | 1u);
	io_write8(rider + 0x116u, io_read8(rider + 0x116u) | 1u);
	io_write8(rider + 0x196u, io_read8(rider + 0x196u) | 1u);
	io_write8(rider + 0x73u, 2u);
	io_write8(rider + 0x39u, io_read8(rider + 0x39u) | 0x10u);
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Looks up the rider's sprite table, computes the facing angle from a screen offset, clamps the facing
   speed to a wider range, and stores the angle and direction vector. */
void aim_rider_at_screen_position_wide(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, combined_angle = 0, d6 = 0, ignored = 0;

	a4 = rider;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(rider, a4, a6, &combined_angle, &d6, &ignored);
	d7 = io_read8(rider + 0x28u);
	if (d7 >= 0x80u)
	{
		if (d7 < 0xC0u)
			d7 = 0xC0u;
	}
	else if ((int8_t)d7 > 0x40)
		d7 = 0x40u;
	io_write8(rider + 0x28u, d7);
	io_write8(rider + 0x26u, d7);
	io_write8(rider + 0xA6u, d7);
	io_write8(rider + 0x126u, d7);
	io_write8(rider + 0x1A6u, d7);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Runs the rider object's current state, dispatching to the matching handler for dismount, walking,
   jumping or stopping. */
uint32_t run_rider_state(uint32_t return_value, uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_boss_screen_speed(object);
		return return_value;
	case 1:
		return check_rider_screen_edge(object);
	case 2:
		begin_dismount_transition(object);
		return return_value;
	case 3:
		activate_boss_walk_state(object);
		return return_value;
	case 4:
		return advance_rider_frame(object);
	case 5:
		stop_rider_movement(object);
		return return_value;
	case 6:
		start_rider_jump(object);
		return return_value;
	}
	unreachable();
}

/* Sets the boss object's facing direction and movement speed based on its screen position, or resets to
   state 2 if too far left. */
void set_boss_screen_speed(uint32_t object)
{
	uint8_t d1 = 0;
	uint16_t d2 = 0;

	if (io_read16(object + 0x50u) < 0x118u)
	{
		io_write16(object + 0x78u, 0u);
		io_write8(object + 0x73u, 2u);
		return;
	}
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	d2 = 0x100u;
	d1 = 0x40u;
	if (io_read16(object + 0x50u) >= 0x100u)
	{
		d2 = (uint16_t)(0u - d2);
		d1 = (uint8_t)(0u - d1);
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write16(object + 0x78u, d2);
	io_write8(object + 0x26u, d1);
	io_write8(object + 0xA6u, d1);
	io_write8(object + 0x126u, d1);
	io_write8(object + 0x1A6u, d1);
	r67 = d1;
	r70 = d2;
}

/* Finds a nearby rider and, if the object's x position is past the left screen edge, stops horizontal
   movement and advances its state, otherwise sets it moving left. */
uint32_t check_rider_screen_edge(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = find_nearby_rider(object);
	if (io_read16(object + 0x50u) < 0x118u)
	{
		io_write16(object + 0x78u, 0u);
		io_write8(object + 0x73u, 2u);
		return d0;
	}
	io_write16(object + 0x78u, 0xFF00u);
	io_write8(object + 0x26u, 0xC0u);
	io_write8(object + 0xA6u, 0xC0u);
	io_write8(object + 0x126u, 0xC0u);
	io_write8(object + 0x1A6u, 0xC0u);
	r67 = (r67 & ~0xFFu) | 0xC0u;
	return d0;
}

/* Advances the object's state, sets animation frame to eight, clears its velocities, and disables a
   movement flag bit. */
void begin_dismount_transition(uint32_t object)
{
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 8u);
	io_write8(object + 0x16u, 0u);
	clear_object_velocities(object);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
}

/* Activates the boss's walk state by setting animation frames, clearing movement flags, positioning the
   sprite, and advancing the state counter. */
void activate_boss_walk_state(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		io_write8(object + 0x106u, 0x20u);
		io_write8(object + 0x186u, 0x20u);
		io_write32(object + 0xD4u, io_read32(object + 0x54u));
		io_write16(object + 0xC2u, 0u);
		io_write16(object + 0xC0u, 0u);
		io_write16(object + 0xFEu, 0xFFC0u);
		io_write16(object + 0xFCu, 0x240u);
		io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
		io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
		io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
		io_write8(object + 0x196u, io_read8(object + 0x196u) & ~4u);
		io_write16(object + 0x40u, 0x64u);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	}
}

/* Advances the rider's horizontal scroll, accumulates the sub-pixel fraction, clamps the position to
   zero, and stops the rider when it reaches the stage end. */
uint32_t advance_rider_frame(uint32_t rider)
{
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0;

	t1 = io_read32(rider + 0x50u) + 0x20000u;
	io_write16(rider + 0x52u, t1);
	io_write16(rider + 0x50u, t1 >> 16);
	io_write16(rider + 0xD4u, io_read16(rider + 0xD4u) - 4u);
	io_write16(rider + 0xFCu, io_read16(rider + 0xFCu) + io_read16(rider + 0xFEu));
	d0 = (uint32_t)(int16_t)io_read16(rider + 0xFCu) << 8;
	t2 = io_read32(rider + 0xC0u) + d0;
	io_write16(rider + 0xC2u, t2);
	io_write16(rider + 0xC0u, t2 >> 16);
	if ((int32_t)t2 < 0)
	{
		io_write16(rider + 0xC2u, 0u);
		io_write16(rider + 0xC0u, 0u);
	}
	d0 = (d0 & ~0xFFFFu) | io_read16(rider + 0xD4u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + io_read16(rider + 0xC0u));
	io_write16(rider + 0x54u, d0);
	d0 = (d0 & ~0xFFFFu) | io_read16(rider + 0x40u);
	if (io_read16(rider + 0xD4u) <= (uint16_t)d0)
	{
		io_write16(rider + 0x54u, d0);
		io_write16(rider + 0xFEu, 0u);
		io_write16(rider + 0xFCu, 0u);
		io_write16(rider + 0xC2u, 0u);
		io_write16(rider + 0xC0u, 0u);
		io_write16(rider + 0xD6u, 0u);
		io_write16(rider + 0xD4u, 0u);
		io_write16(rider + 0x78u, 0x200u);
		io_write16(rider + 0x7Cu, 0xFC00u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) & ~4u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	}
	r65 = d0;
	return d0;
}

/* Stops the rider's movement when the active flag is set, clears the flag on all four sprite layers, and
   increments the frame counter. */
void stop_rider_movement(uint32_t rider)
{
	if ((io_read8(rider + 0x16u) & 4u) != 0u)
	{
		io_write16(rider + 0x78u, 0u);
		io_write16(rider + 0x7Cu, 0u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) & ~4u);
		io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
	}
}

/* Launches the rider into a jump, setting the jump state, facing direction based on travel, and sprite
   animation frames. */
void start_rider_jump(uint32_t rider)
{
	uint8_t d7 = 0;

	if ((io_read8(rider + 0x16u) & 4u) == 0u)
		return;
	io_write8(rider + 0x43u, 1u);
	io_write8(rider + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	d7 = 0x40u;
	if (io_read16(rider + 0x50u) >= 0x100u)
		d7 = (uint8_t)(0u - d7);
	io_write8(rider + 0x26u, d7);
	io_write8(rider + 0xA6u, d7);
	io_write8(rider + 0x126u, d7);
	io_write8(rider + 0x1A6u, d7);
	io_write8(rider + 0x2Au, 5u);
	io_write8(rider + 0x73u, 0u);
	io_write8(rider + 0x13u, 6u);
	io_write8(rider + 0x16u, 0u);
	io_write8(rider + 3u, io_read8(rider + 3u) & 0xDFu);
	io_write8(rider + 3u, io_read8(rider + 3u) | 0x10u);
}

/* Scans three candidate riders to find one within close horizontal range, returning its table entry or
   clearing the nearby flag if none is found. */
uint32_t find_nearby_rider(uint32_t rider)
{
	uint16_t d1 = 0;
	uint32_t a1 = 0, a2 = 0, count = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	a1 = unk_1061C0_ADDRESS;
	count = 3u;
	for (;;)
	{
		a2 = mem_read32(a1);
		a1 += 4u;
		if (mem_read8(a2 + 0x20u) == 0xEAu && mem_read8(a2 + 2u) != 0u)
		{
			t1 = mem_read16(a2 + 0x50u);
			t2 = io_read16(rider + 0x50u) + 8u;
			d1 = (uint16_t)(t2 - t1);
			r67 = d1;
			if (t1 <= t2 && d1 < 0x20u)
				break;
		}
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
			r49 = a1;
			r50 = a2;
			r65 = count;
			return count;
		}
	}
	io_write8(rider + 0x60u, io_read8(rider + 0x60u) & 0xBFu);
	r49 = a1;
	r50 = a2;
	r65 = count;
	return count;
}

/* Reads the source object's position, offsets the x by twenty and the y by minus one, and writes the
   result as the destination's target coordinates. */
uint32_t stream_handler_028506(uint32_t target_position, uint32_t source, uint32_t destination)
{
	target_position = (target_position & ~0xFFFFu) | io_read16(source + 0x50u);
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position + 0x14u);
	io_write16(destination + 0xCu, target_position);
	target_position = (target_position & ~0xFFFFu) | io_read16(source + 0x54u);
	target_position = (target_position & ~0xFFFFu) | (uint16_t)(target_position - 1u);
	io_write16(destination + 8u, target_position);
	io_write16(destination + 0x54u, target_position);
	r65 = target_position;
	stream_handler_0136ca(destination);
	return target_position;
}

/* Checks whether any active sprite in the sprite RAM is within a short distance of the rider's position
   on screen. */
uint32_t check_rider_screen_proximity(uint32_t rider)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0;

	carry = 0u;
	if (io_read8(rider + 0xF3u) != 0u)
		return carry;
	a1 = SPRITE_RAM + 0x2880u;
	r49 = SPRITE_RAM + 0x2880u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(rider + 0x3Cu) + 0x28u);
			r65 = d0;
			if (d0 < 0x50u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x54u) - io_read16(rider + 0x3Eu) + 0x28u);
				r65 = d0;
				carry = d0 < 0x50u;
				if (d0 < 0x50u)
					break;
			}
		}
		a1 += 0x80u;
		r49 = a1;
		carry = a1 < SPRITE_RAM + 0x3880u;
	} while (a1 < SPRITE_RAM + 0x3880u);
	return carry;
}

/* Tests whether the rider's position is below a distance threshold, using a tighter limit when a
   secondary flag is set. */
uint32_t check_rider_position_threshold(uint32_t rider)
{
	uint32_t carry = 0;

	if (io_read8(rider + 0x75u) != 0u)
	{
		carry = io_read16(rider + 0xAu) < 0x50u;
		return carry;
	}
	carry = io_read16(rider + 0xAu) < 0x100u;
	return carry;
}

/* Checks whether the destination's facing direction is in the expected range; if not, copies state from
   the source, otherwise sets the destination's direction byte. */
void stream_handler_028580(uint32_t source, uint32_t destination)
{
	if ((uint8_t)(((uint8_t)(io_read8(destination + 0x26u) - 0x38u) >> 4) - 3u) >= 3u)
	{
		stream_handler_02859a(source, destination);
		return;
	}
	io_write8(destination + 6u, 0x10u);
}

/* Copies one byte of state from the source to the destination at offset six. */
void stream_handler_02859a(uint32_t source, uint32_t destination)
{
	io_write8(destination + 6u, io_read8(source + 6u));
}

/* Advances a layer's horizontal scroll position by its speed, clamps it, and resets when it reaches the
   end. */
uint32_t advance_scroll_with_clamp(uint32_t scroll_value, uint32_t layer)
{
	uint32_t t1 = 0;

	if ((io_read8(layer + 0x182u) & 0x40u) != 0u || io_read16(layer + 0x1FEu) == 0u)
		return scroll_value;
	io_write16(layer + 0x1FCu, io_read16(layer + 0x1FCu) + io_read16(layer + 0x1FEu));
	if (io_read16(layer + 0x1FCu) < 0xF900u)
		io_write16(layer + 0x1FCu, 0xF900u);
	scroll_value = (uint32_t)(int16_t)io_read16(layer + 0x1FCu) << 8;
	t1 = io_read32(layer + 0x1D4u) + scroll_value;
	io_write16(layer + 0x1D6u, t1);
	io_write16(layer + 0x1D4u, t1 >> 16);
	io_write16(layer + 0x188u, io_read16(layer + 0x1D4u));
	scroll_value = (scroll_value & ~0xFFFFu) | io_read16(layer + 0x1C0u);
	r65 = scroll_value;
	if (io_read16(layer + 0x1D4u) <= (uint16_t)scroll_value)
	{
		io_write16(layer + 0x188u, scroll_value);
		io_write16(layer + 0x1FEu, 0u);
		io_write16(layer + 0x1FCu, 0u);
	}
	return scroll_value;
}

/* Clears the sprite table and fills it with the addresses of sprites whose animation matches a
   particular code. */
uint32_t collect_active_sprites(void)
{
	uint32_t a1 = 0, a3 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = unk_1061C0_ADDRESS;
	count = 7u;
	do
	{
		mem_write16(a1 + 2u, 0u);
		mem_write16(a1, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 4u;
	} while (t1 != 0xFFFFu);
	a1 = unk_1061C0_ADDRESS;
	a3 = SPRITE_RAM + 0x200u;
	do
	{
		if (io_read8(a3 + 2u) != 0u && io_read8(a3 + 0x20u) == 0xEAu)
		{
			mem_write32(a1, a3);
			a1 += 4u;
		}
		a3 += 0x80u;
	} while (a3 < SPRITE_RAM + 0x900u);
	r49 = a1;
	r65 = count;
	return count;
}

/* Dispatches on the object's sub-type to the routine that loads its parts, resets it and clears the
   stage, or clears the stage data. */
uint32_t dispatch_type_minus_22(uint32_t return_value, uint16_t sub_type, uint32_t object)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02862e, 0x8u + (uint32_t)(int16_t)sub_type);
	switch (jump_target)
	{
	case load_type_minus_22_parts_ADDRESS:
		return load_type_minus_22_parts(object);
	case reset_object_and_clear_stage_ADDRESS:
		reset_object_and_clear_stage(object);
		return return_value;
	case clear_stage_data_ADDRESS:
		clear_stage_data();
		return return_value;
	}
	unreachable();
}

/* Loads the type minus 22 parts from its ROM table into the object, sets its state bytes, and advances
   the part counter. */
uint32_t load_type_minus_22_parts(uint32_t object)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3BD4Cu);
	data_pointer = type_minus_22_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &data_pointer);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets the object's part counter to one and clears the sprite list table. */
void reset_object_and_clear_stage(uint32_t object)
{
	io_write8(object + 0x31u, 1u);
	clear_stage_data();
}

/* Clears the sprite list table so it can be filled again. */
void clear_stage_data(void)
{
}

/* Dispatches the left Smith brother's state, calling init_brother_left, reset_stage_flags,
   set_object_hit_state or clear_player_shot_animation. */
uint32_t run_brother_left_state(uint32_t return_value, uint16_t state_index, uint32_t brother)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028680, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_brother_left_ADDRESS:
		return init_brother_left(brother);
	case reset_stage_flags_ADDRESS:
		reset_stage_flags();
		return return_value;
	case set_object_hit_state_ADDRESS:
		set_object_hit_state(brother);
		return return_value;
	case clear_player_shot_animation_ADDRESS:
		clear_player_shot_animation();
		return return_value;
	}
	unreachable();
}

/* Dispatches the right Smith brother's state, calling init_brother_right, reset_stage_flags,
   set_object_hit_state or clear_player_shot_animation. */
uint32_t run_brother_right_state(uint32_t return_value, uint16_t state_index, uint32_t brother)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02869c, 0x8u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case init_brother_right_ADDRESS:
		return init_brother_right(brother);
	case reset_stage_flags_ADDRESS:
		reset_stage_flags();
		return return_value;
	case set_object_hit_state_ADDRESS:
		set_object_hit_state(brother);
		return return_value;
	case clear_player_shot_animation_ADDRESS:
		clear_player_shot_animation();
		return return_value;
	}
	unreachable();
}

/* Initialises the left Smith brother by clearing the facing flag, setting all sprite layer part numbers
   to the left variant, and calling load_smith_bros_parts. */
uint32_t init_brother_left(uint32_t object)
{
	io_write8(object + 0x43u, 0u);
	io_write8(object + 0x6Cu, 0x56u);
	io_write8(object + 0xECu, 0x56u);
	io_write8(object + 0x16Cu, 0x56u);
	io_write8(object + 0x1ECu, 0x56u);
	io_write8(object + 0x13u, 0u);
	return load_smith_bros_parts(object);
}

/* Initialises the right Smith brother by setting the facing flag, setting all sprite layer part numbers
   to the right variant, and calling load_smith_bros_parts. */
uint32_t init_brother_right(uint32_t object)
{
	io_write8(object + 0x13u, 1u);
	io_write8(object + 0x6Cu, 0x57u);
	io_write8(object + 0xECu, 0x57u);
	io_write8(object + 0x16Cu, 0x57u);
	io_write8(object + 0x1ECu, 0x57u);
	io_write8(object + 0x43u, 1u);
	return load_smith_bros_parts(object);
}

/* Loads the Smith brothers parts from its ROM table into the object, sets facing direction, and
   initialises their movement speed and part counter. */
uint32_t load_smith_bros_parts(uint32_t object)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(object + 0x4Cu, 0x3D4AAu);
	unk_104318 = 1u;
	unk_106185 = 0u;
	a6 = smith_bros_parts_ADDRESS;
	load_object_data_from_table(object, &d4, &ignored, &a6);
	set_object_initial_direction(object, a6);
	io_write8(object + 0x75u, 0u);
	io_write16(object + 0x34u, 0x4B0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return d4;
}

/* Resets stage state by clearing a table and setting flags. */
void reset_stage_flags(void)
{
}

/* Decrements the object's hit counter and sets its state to three, resetting its animation frame. */
void set_object_hit_state(uint32_t object)
{
	io_write8(object + 0x31u, io_read8(object + 0x31u) - 1u);
	if (unk_106185 != 0u)
	{
		unk_104317 = 1u;
		unk_104308 = 1u;
		unk_104007++;
	}
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
}

/* Resets the player's shot animation state by clearing the relevant animation fields. */
void clear_player_shot_animation(void)
{
}

/* Dispatches the object's sub-state at offset 0x2A to the matching handler for hit, fall-fire, brother
   scroll, or brother state machine. */
void dispatch_object_state_machine(uint32_t object, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	switch (io_read8(object + 0x2Au))
	{
	case 0:
		handle_object_hit_state(object);
		break;
	case 1:
		handle_object_fall_fire_state(object);
		break;
	case 2:
		step_brother_scroll_state(object, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		break;
	case 3:
		step_brother_state_machine(object, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		break;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}

/* Dispatches the object's hit state through four phases: set hit state, trigger hit animation, decrement
   hit timer, and set knockback. */
void handle_object_hit_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_player_hit_state(object);
		return;
	case 1:
		trigger_player_hit_animation(object);
		return;
	case 2:
		decrement_player_hit_timer(object);
		return;
	case 3:
		set_player_knockback(object);
		return;
	}
}
