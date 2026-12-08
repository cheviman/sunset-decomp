/**
 *    Name:        engine/maths.c
 *    Description: small maths the game shares: directions, distances, random numbers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Generates a pseudo-random 16-bit seed by rotating and XOR-ing a running state, used for random events
   like enemy spawns. */
uint32_t generate_random_seed(uint32_t seed_value)
{
	uint32_t carry = 0, extend = 0;
	uint16_t t1 = 0;

	if (unk_10418C == 0u)
	{
		seed_value = (uint8_t)(unk_104192 >> 8u);
		carry = (uint16_t)(seed_value + 0x5555u) < seed_value;
		extend = carry;
		seed_value = (uint16_t)(seed_value + 0x5555u);
		seed_value = m68k_shift(M68K_ROR, seed_value, seed_value & 0x3Fu, extend, 16);
		unk_104192 ^= seed_value;
		return seed_value;
	}
	seed_value = (seed_value & ~0xFFu) | unk_104194;
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + unk_104176);
	t1 = unk_104190;
	carry = (uint16_t)(seed_value + t1) < (uint16_t)seed_value;
	extend = carry;
	seed_value = (seed_value & ~0xFFFFu) | (uint16_t)(seed_value + t1);
	seed_value = (seed_value & ~0xFFFFu) | m68k_shift(M68K_ROR, (uint16_t)seed_value, seed_value & 0x3Fu, extend, 16);
	unk_104190 = seed_value;
	return seed_value;
}

/* Unused: Reads a sprite tile index from the sprite data and writes it into the output object's word
   field at offset 0x62. */
void unreached_014560(uint32_t output_object, uint32_t sprite_data)
{
	uint32_t a4 = 0;

	a4 = read_sprite_tile_index(output_object, sprite_data);
	mem_write16(a4 + 0x62u, mem_read16(a4 + 0xAu));
}

/* Reads a 16-bit value from the sprite data at an offset determined by a mode flag, and stores it at
   offset 0xA of the output object. */
uint32_t read_sprite_tile_index(uint32_t output_object, uint32_t sprite_data)
{
	uint16_t d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	a4 = output_object;
	d7 = 0u;
	if (unk_104170 == 3u)
		d7 += 2u;
	d6 = mem_read16(sprite_data + d7);
	d5 = 0u;
	t1 = unk_104316;
	d7 = t1;
	sprite_data += 4u;
	if (t1 != 0u)
		d5 = mem_read16(sprite_data + (uint16_t)((uint32_t)(uint8_t)(d7 - 1u) << 1));
	mem_write16(a4 + 0xAu, d6 + d5);
	return a4;
}

/* Unused: Fills a column of bytes starting at offset 0x21 of the object, writing the fill byte at
   0x80-byte intervals for a count of rows. */
void unreached_0145a2(uint8_t fill_byte, uint16_t row_stride, uint32_t object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		mem_write8(a6 + (int16_t)row_stride, fill_byte);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Builds a wave-buffer command from the entity's page and mode bytes, encodes it with linked-list
   markers, and pushes it into the wave buffer. */
uint32_t push_wave_command(uint32_t command_word, uint32_t entity)
{
	uint32_t a4 = 0;
	uint16_t stack = 0;

	a4 = entity;
	command_word = IN_PAGE(command_word, io_read8(a4 + 0x20u));
	command_word = LINKED(command_word, (uint16_t)(int8_t)command_word);
	command_word = (command_word & ~0xFFu) | DATA8(0x15228u + (int16_t)command_word);
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word | 0x400u));
	stack = command_word;
	command_word = IN_PAGE(command_word, io_read8(a4 + 0x61u));
	command_word = LINKED(command_word, command_word & 0xFu);
	command_word = LINKED(command_word, (uint16_t)(command_word << 4));
	command_word = LINKED(command_word, (uint16_t)(command_word | stack));
	advance_wave_buffer((uint16_t)command_word);
	return command_word;
}

/* Reads the attribute nibble from the object and sends it as a sprite command through the wave buffer. */
void send_sprite_attribute_byte(uint32_t object)
{
	uint16_t d7 = 0, value = 0;
	uint16_t stack = 0;

	d7 = 0x401u;
	stack = d7;
	value = (uint16_t)(((io_read8(object + 0x61u) & 0xFu) << 4) | stack);
	advance_wave_buffer(value);
}

/* Computes the position and speed components for four sprite slots of an entity and writes the results
   back into the output pointers. */
void compute_entity_sprite_speeds(uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_sprite)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;

	*p_sprite = entity;
	update_entity_sprite_speeds(entity, *p_sprite, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Computes speed components for four sprite slots from the entity and writes the combined position and
   speed results into the sprite and output pointers. */
void update_entity_sprite_speeds(uint32_t entity, uint32_t sprite, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;

	compute_multi_sprite_speed(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z);
	io_write8(sprite + 0x12u, *p_x_position);
	io_write16(sprite + 0x5Eu, (*p_y_position & ~0xFF00u) | (r74 & 0xFF00u));
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Computes speed components from the object to four successive sprite slots and stores the combined
   position and speed results. */
void compute_multi_sprite_speed(uint32_t object, uint32_t *p_x_combined, uint32_t *p_y_combined, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z)
{
	uint32_t speed_flag = *p_speed_flag;
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t speed_z = *p_speed_z;
	uint32_t zero = 0;
	uint32_t object_b = 0;

	*p_x_combined = 0u;
	r65 = 0u;
	*p_y_combined = 0xFFFFFFFFu;
	r74 = 0xFFFFFFFFu;
	r76 = (r76 & ~0xFFu) | 1u;
	object_b = SPRITE_RAM + 0x1C80u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
	{
		speed_flag = (speed_flag & ~0xFFFFu) | (r76 & 0xFFFFu);
		speed_x = (speed_x & ~0xFFu) | (r79 & 0xFFu);
		speed_y = (speed_y & ~0xFFu) | (r82 & 0xFFu);
		set_sprite_position_low((uint16_t)speed_flag, (uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	}
	r76 = (r76 & ~0xFFu) | 2u;
	object_b = SPRITE_RAM + 0x1F80u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	r76 = (r76 & ~0xFFu) | 3u;
	object_b = SPRITE_RAM + 0x2280u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	r76 = (r76 & ~0xFFu) | 4u;
	object_b = SPRITE_RAM + 0x2580u;
	calculate_sprite_speed(object, object_b, &speed_flag, &speed_x, &speed_y, &speed_z, &zero);
	if (zero == 0u)
		set_sprite_position_from_saved((uint16_t)speed_x, (uint16_t)speed_y, (uint16_t)speed_z, p_x_combined, p_y_combined);
	*p_speed_flag = speed_flag;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
	*p_speed_z = (*p_speed_z & 0xFFFF0000u) | (speed_z & 0xFFFFu);
}

/* Compares the current Y against a threshold and, if it passes, sets the sprite position from saved
   coordinates through the wave buffer. */
void set_sprite_position_from_saved(uint16_t y_high, uint16_t param_c, uint16_t threshold, uint32_t *p_x_low, uint32_t *p_y_low)
{
	uint16_t x_low = (uint16_t)*p_x_low;
	uint16_t y_low = (uint16_t)*p_y_low;
	uint16_t x_low_2 = 0;
	uint32_t d0 = 0, d3 = 0;

	if ((uint16_t)((y_low & ~0xFF00u) | (r74 & 0xFF00u)) < (uint16_t)threshold)
		return;
	x_low_2 = (uint16_t)(r76 & 0xFFFFu);
	y_high = (uint16_t)((y_high & ~0xFFu) | (r79 & 0xFFu));
	param_c = (uint16_t)((param_c & ~0xFFu) | (r82 & 0xFFu));
	set_sprite_position_low(x_low_2, y_high, param_c, threshold, &d0, &d3);
	*p_x_low = (*p_x_low & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_y_low = (*p_y_low & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

/* Stores four 16-bit values into saved registers and merges the low word of each into the corresponding
   output register. */
void set_sprite_position_low(uint16_t x_low, uint16_t y_low, uint16_t param_c, uint16_t param_d, uint32_t *p_x_combined, uint32_t *p_d_combined)
{
	uint16_t d_combined = 0, x_combined = 0;

	x_combined = (uint16_t)x_low;
	r65 = x_combined;
	r67 = (uint16_t)y_low;
	r70 = (uint16_t)param_c;
	d_combined = (uint16_t)param_d;
	r74 = d_combined;
	*p_x_combined = (*p_x_combined & 0xFFFF0000u) | x_combined;
	*p_d_combined = (*p_d_combined & 0xFFFF0000u) | d_combined;
}

/* Computes the absolute difference in position between two objects to get speed components, or zeros
   them when a mode bit is clear. */
void calculate_sprite_speed(uint32_t object_a, uint32_t object_b, uint32_t *p_speed_flag, uint32_t *p_x_speed, uint32_t *p_y_speed, uint32_t *p_total_speed, uint32_t *p_zero)
{
	uint16_t x_speed = (uint16_t)*p_x_speed;
	uint16_t y_speed = (uint16_t)*p_y_speed;
	uint16_t total_speed = (uint16_t)*p_total_speed;
	uint32_t zero = *p_zero;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	total_speed = (uint16_t)((total_speed & ~0xFFu) | io_read8(object_b + 0x60u));
	t1 = total_speed & 0xC0u;
	total_speed = (uint16_t)((total_speed & ~0xFFu) | t1);
	if (t1 != 0u)
	{
		t2 = io_read16(object_a + 0x3Cu);
		t3 = io_read16(object_b + 0x3Cu);
		x_speed = (uint16_t)(t3 - t2);
		if (t3 < t2)
			x_speed = (uint16_t)(0u - x_speed);
		t4 = io_read16(object_a + 0x3Eu);
		t5 = io_read16(object_b + 0x3Eu);
		y_speed = (uint16_t)(t5 - t4);
		if (t5 < t4)
			y_speed = (uint16_t)(0u - y_speed);
		total_speed = (uint16_t)(x_speed + y_speed);
		zero = (uint8_t)r76 == 0u;
		r79 = x_speed;
		r82 = y_speed;
	}
	else
	{
		zero = 0u == 0u;
		*p_speed_flag = 0u;
		r76 = 0u;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | x_speed;
	*p_y_speed = (*p_y_speed & 0xFFFF0000u) | y_speed;
	*p_total_speed = (*p_total_speed & 0xFFFF0000u) | total_speed;
	*p_zero = zero;
}

/* Looks up a table address from a small dispatch table indexed by a signed byte at offset 0x12 of the
   object. */
void lookup_sprite_table(uint32_t object, uint32_t *p_table_address, uint32_t *p_lookup_result, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint32_t lookup_result = 0;

	lookup_result = TABLE32(ram_addresses_0146ac, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(object + 0x12u) << 2));
	zero = lookup_result == 0u;
	*p_table_address = lookup_result;
	*p_lookup_result = lookup_result;
	*p_zero = zero;
}

/* Reads the four sprite slots and returns a bitmask of those that are enabled and have the given
   attribute bit set. */
uint32_t read_sprite_slot_flags(void)
{
	uint32_t a6 = 0, d7 = 0;

	d7 = 0u;
	a6 = SPRITE_RAM + 0x1C80u;
	if ((io_read8(SPRITES_181CE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 1u;
	a6 = SPRITE_RAM + 0x1F80u;
	if ((io_read8(SPRITES_181FE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 2u;
	a6 = SPRITE_RAM + 0x2280u;
	if ((io_read8(SPRITES_1822E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 4u;
	a6 = SPRITE_RAM + 0x2580u;
	if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 8u;
	return d7;
}

/* Copies the source object's data block, byte by byte, into a destination object at the given offset. */
void copy_object_data(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(source_object + 0x21u) - 1u);
	a6 = source_object;
	do
	{
		mem_write8(a6 + offset, mem_read8(source_object + offset));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Copies the source object's data block, word by word, into a destination object at the given
   offset. */
void unreached_014746(uint16_t offset, uint32_t source_object)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(source_object + 0x21u) - 1u);
	a6 = source_object;
	do
	{
		mem_write16(a6 + (int16_t)offset, mem_read16(source_object + (int16_t)offset));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

/* Unused: Computes the angle from the entity to the target and writes the Y component into the entity's
   direction byte. */
void unreached_014760(uint32_t entity, uint32_t target)
{
	uint32_t turret = 0;

	turret = entity;
	aim_turret_at_object(entity, turret, target);
}

/* Computes the angle from the object to the target and writes the Y component into the turret's
   direction byte. */
void aim_turret_at_object(uint32_t object, uint32_t turret, uint32_t target)
{
	uint32_t d7 = 0, ignored = 0, x_component = 0;

	x_component = (uint16_t)(mem_read16(target + 0x3Cu) - io_read16(object + 0x3Cu));
	d7 = (uint16_t)(mem_read16(target + 0x3Eu) - io_read16(object + 0x3Eu));
	compute_sprite_angle_quadrant(&ignored, &x_component, &d7);
	io_write8(turret + 0x27u, d7);
}

/* Unused: Computes the angle and direction vector from a screen offset to the target position and stores
   the facing byte on the entity. */
void unreached_01477c(uint32_t entity, uint32_t target)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, sprite_object = 0;

	sprite_object = entity;
	compute_sprite_facing_from_offset(entity, sprite_object, target, &ignored, &ignored_2, &ignored_3);
}

/* Computes the angle and direction vector from a screen offset to a target position and stores the
   facing byte on the sprite. */
void compute_sprite_facing_from_offset(uint32_t screen_position, uint32_t sprite_object, uint32_t target_position, uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t combined_angle = 0, x_component = 0, y_component = 0;

	x_component = (uint16_t)(mem_read16(target_position + 0x3Cu) - io_read16(screen_position + 0x3Cu));
	y_component = (uint16_t)(mem_read16(target_position + 0x3Eu) - io_read16(screen_position + 0x3Eu));
	compute_sprite_angle_quadrant(&combined_angle, &x_component, &y_component);
	io_write8(sprite_object + 0x28u, y_component);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Halves the X and Y components, adjusts the angle index for the correct quadrant, and stores the result
   back. */
void compute_sprite_angle_quadrant(uint32_t *p_combined_angle, uint32_t *p_x_component, uint32_t *p_y_component)
{
	uint32_t x_component = *p_x_component;
	uint32_t y_component = *p_y_component;
	uint32_t combined_angle = 0;

	x_component = (uint16_t)((int16_t)x_component >> 1);
	y_component = (uint16_t)((int16_t)y_component >> 1);
	if ((int16_t)x_component < 0)
	{
		if ((int16_t)y_component < 0)
		{
			x_component = (uint16_t)(0u - x_component);
			y_component = (uint16_t)(0u - y_component);
			normalize_angle_pair(&combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
		}
		else
		{
			x_component = (uint16_t)(0u - x_component);
			normalize_angle_pair(&combined_angle, &x_component, &y_component);
			y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		}
	}
	else if ((int16_t)y_component < 0)
	{
		y_component = (uint16_t)(0u - y_component);
		normalize_angle_pair(&combined_angle, &x_component, &y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(0u - y_component);
		y_component = (y_component & ~0xFFu) | (uint8_t)(y_component - 0x80u);
	}
	else
		normalize_angle_pair(&combined_angle, &x_component, &y_component);
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_x_component = (*p_x_component & 0xFFFF0000u) | (x_component & 0xFFFFu);
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Combines two angle values by OR-ing them, normalizes the result to a power of two, and looks up the
   angle table for the combined index. */
void normalize_angle_pair(uint32_t *p_combined_angle, uint32_t *p_base_angle, uint32_t *p_angle_index)
{
	uint16_t base_angle = (uint16_t)*p_base_angle;
	uint16_t angle_index = (uint16_t)*p_angle_index;
	uint16_t combined_angle = 0;
	uint16_t t1 = 0;

	combined_angle = angle_index | base_angle;
	for (;;)
	{
		t1 = combined_angle & 0xF0u;
		combined_angle = t1;
		if (t1 == 0u)
			break;
		combined_angle = combined_angle >> 1;
		base_angle = base_angle >> 1;
		angle_index = angle_index >> 1;
	}
	base_angle = (uint16_t)((uint32_t)base_angle << 4);
	angle_index = angle_table[(angle_index + base_angle) & 0xFFu];
	r79 = combined_angle;
	r82 = base_angle;
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | combined_angle;
	*p_base_angle = (*p_base_angle & 0xFFFF0000u) | base_angle;
	*p_angle_index = (*p_angle_index & 0xFFFF0000u) | angle_index;
}

/* Reads the sprite's direction and speed, sets its direction vector, and returns the speed through the
   result pointer. */
void set_sprite_direction_from_speed(uint32_t sprite_object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t direction_2 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	a4 = sprite_object;
	direction_2 = io_read8(a4 + 0x26u);
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction = set_sprite_direction_vector(direction_2, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Computes the direction vector for a given angle and speed and writes the X and Y components into the
   object's position registers. */
uint32_t set_sprite_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t d6 = 0, ignored = 0, y_component = 0;

	speed = (uint16_t)((speed & ~0xFFu) | (r79 & 0xFFu));
	compute_direction_vector(direction, speed, &d6, &y_component, &ignored);
	r82 = d6;
	r84 = d6;
	io_write16(object + 0x78u, (d6 & ~0xFFu) | (r82 & 0xFFu));
	io_write16(object + 0x7Cu, y_component);
	return d6;
}

/* Looks up a direction vector scaled by speed, stores the x and y components, and returns a pointer to
   the vector's y entry. */
void compute_direction_vector(uint16_t direction, uint16_t speed, uint32_t *p_x_component, uint32_t *p_y_component, uint32_t *p_vector_table_ptr)
{
	uint32_t vector_table_ptr = 0, x_component = 0;

	direction = (uint16_t)((direction & 0xFFu) << 2);
	vector_table_ptr = direction_vectors_ADDRESS + direction;
	x_component = DATA16(vector_table_ptr);
	vector_table_ptr += 2u;
	x_component = (int32_t)((uint32_t)(int16_t)x_component * (int16_t)speed) >> 8;
	*p_y_component = (int32_t)((uint32_t)(int16_t)(0u - DATA16(vector_table_ptr)) * (int16_t)speed) >> 8;
	r76 = direction;
	*p_x_component = x_component;
	*p_vector_table_ptr = vector_table_ptr;
}

/* Unused: Clears six word fields in the object, zeroing out the offsets at 0x22 and 0x76 through 0x7E. */
void unreached_014930(uint32_t object)
{
	mem_write16(object + 0x22u, 0u);
	mem_write16(object + 0x76u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Unused: Clamps the sprite's X position toward a target within a range defined by the object's range
   fields, then writes the result back. */
void unreached_014d42(uint32_t sprite_object)
{
	uint8_t range_size = 0, range_start = 0, target = 0;
	uint32_t a4 = 0, d0 = 0;

	a4 = sprite_object;
	d0 = mem_read8(a4 + 0x26u);
	target = mem_read8(a4 + 0x27u);
	range_start = mem_read8(a4 + 0x2Cu);
	range_size = mem_read8(a4 + 0x2Du);
	r70 = mem_read8(a4 + 0x29u);
	d0 = clamp_sprite_to_range(d0, target, range_start, range_size);
	if ((uint8_t)d0 == mem_read8(a4 + 0x26u))
	{
		mem_write8(a4 + 0x26u, d0);
		return;
	}
	mem_write8(a4 + 0x26u, d0);
}

/* Clamps a position toward a target with a zero range, returning the clamped value and the range start. */
void clamp_sprite_position_zero_range(uint8_t target, uint32_t *p_current_position, uint32_t *p_range_start)
{
	uint32_t current_position = *p_current_position;
	uint8_t range_size = 0, range_start = 0;

	range_start = 0u;
	range_size = 0u;
	current_position = clamp_sprite_to_range(current_position, target, range_start, range_size);
	*p_current_position = (*p_current_position & 0xFFFF0000u) | (current_position & 0xFFFFu);
	*p_range_start = (*p_range_start & 0xFFFFFF00u) | range_start;
}

/* Clamps a position toward a target with a step limit, then snaps it to the nearest edge of a defined
   range when the range check is active. */
uint32_t clamp_sprite_to_range(uint32_t current_pos, uint8_t target, uint16_t range_start, uint8_t range_size)
{
	uint8_t d1 = 0, d2 = 0, d5 = 0, d7 = 0;
	uint32_t d1_2 = 0;
	uint8_t t1 = 0;

	t1 = target;
	d1 = (uint8_t)(t1 - current_pos);
	r67 = d1;
	if (t1 == current_pos)
		return current_pos;
	if ((int8_t)d1 >= 0)
	{
		d7 = (uint8_t)d1;
		if (d7 <= (uint8_t)r70)
			r70 = d7;
		current_pos = (uint8_t)(current_pos + r70);
	}
	else
	{
		d1 = (uint8_t)(0u - d1);
		r67 = d1;
		d7 = (uint8_t)d1;
		if (d7 <= (uint8_t)r70)
			r70 = d7;
		d2 = (uint8_t)(0u - r70);
		current_pos = (uint8_t)(current_pos + d2);
		r70 = (uint8_t)(0u - d2);
	}
	if (range_size != 0u)
	{
		d5 = range_size >> 1;
		d1_2 = (uint8_t)(range_start + d5);
		d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
		r67 = d1_2 & 0xFFu;
		if (d5 < r67)
		{
			d1_2 = range_start;
			d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
			d2 = (uint8_t)d1_2;
			r70 = d2;
			d1_2 = (uint8_t)(range_start + range_size);
			d1_2 = absolute_byte_difference((uint8_t)current_pos, d1_2);
			r67 = d1_2 & 0xFFu;
			if (d2 < r67)
				current_pos = range_start;
			else
			{
				current_pos = range_start;
				current_pos = (uint8_t)(current_pos + range_size);
			}
		}
	}
	return current_pos;
}

/* Returns the absolute difference between two byte values, computing the magnitude regardless of which
   is larger. */
uint32_t absolute_byte_difference(uint8_t first_value, uint32_t second_value)
{
	uint8_t t1 = 0;

	t1 = second_value - first_value;
	second_value = t1;
	if ((int8_t)t1 < 0)
		second_value = (uint8_t)(0u - second_value);
	return second_value;
}
