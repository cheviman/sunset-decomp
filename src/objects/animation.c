/**
 *    Name:        objects/animation.c
 *    Description: the objects' animations and their commands
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the animation phase action selected by the phase code on the object, then clears the object's
   word at offset 0x40. */
void run_animation_phase_action(uint16_t phase_action, uint32_t object, uint32_t *p_sound_number, uint32_t *p_next_object)
{
	switch ((uint32_t)(int16_t)phase_action)
	{
	case 0:
		apply_animation_phase(object);
		break;
	case 4:
		*p_sound_number = play_footstep_sound(*p_sound_number, object);
		break;
	case 8:
		*p_next_object = transition_object_animation(object);
		break;
	case 12:
		stop_object_animation(object);
		break;
	case 16:
		countdown_object_timer(object);
		break;
	}
	io_write16(object + 0x40u, 0u);
}

/* Sets the object's animation state and sprite offsets from lookup tables indexed by the object's state
   field, handling the idle and playing branches differently. */
void apply_animation_phase(uint32_t object)
{
	uint16_t d0 = 0, d2 = 0, d4 = 0, d6 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(object + 0x40u) & 0xFu;
	io_write8(object + 0x26u, (uint8_t)d4);
	if (d4 == 0u)
	{
		io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2)));
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		r76 = d4;
		return;
	}
	if (unk_10582C != 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 4u);
		r76 = d4;
		return;
	}
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	d0 = io_read16(object + 0x22u);
	a6 = TABLE32(data_0076f4, (uint32_t)(int16_t)((uint32_t)d0 << 2));
	d6 = (uint16_t)((uint32_t)data_0077ce[d4] << 2);
	io_write16(object + 0x50u, mem_read16(a6 + d6));
	io_write16(object + 0x54u, mem_read16(a6 + 2u + d6));
	io_write8(object + 0xFu, 0x20u);
	io_write8(object + 0x8Fu, 0x20u);
	d2 = io_read16(object + 0x76u);
	io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	d4 = io_read8(object + 0x40u);
	d4 = d4 ^ io_read8(object + 0x41u);
	d4 = d4 & io_read8(object + 0x41u);
	t1 = d4 & 0x10u;
	r76 = t1;
	if (t1 != 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 1u);
	}
	r65 = d0;
	r70 = d2 & 0xFF00u;
}

/* Counts down the object's footstep timer and, when it reaches one, plays the appropriate footstep sound
   based on the surface type. */
uint32_t play_footstep_sound(uint32_t fallback_sound, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t d4 = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 != 1u)
		return fallback_sound;
	d4 = io_read8(object + 0x40u);
	d4 = d4 & io_read8(object + 0x41u);
	t2 = d4 & 0xFu;
	fallback_sound = t2;
	r76 = fallback_sound;
	if (t2 == 0u)
	{
		fallback_sound = io_read8(object + 0x26u);
		r76 = fallback_sound;
	}
	io_write8(object + 0x26u, fallback_sound);
	io_write8(object + 0x26u, data_0077ce[fallback_sound]);
	sound_byte = (uint8_t)TABLE16(data_0077de, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x76u) << 1));
	queue_or_play_sound(sound_byte, 0u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	return fallback_sound;
}

/* Transitions the object to its next animation state by selecting sprite offsets and animation bases
   from lookup tables, returning the related object address. */
uint32_t transition_object_animation(uint32_t object)
{
	uint16_t d0 = 0, d2 = 0, d6 = 0, d7 = 0;
	uint32_t a5 = 0, a6 = 0;

	a5 = 0x180000u + (int16_t)((uint32_t)io_read8(object + 0x26u) << 8);
	if (io_read8(a5 + 0x32u) == 0u)
	{
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
		io_write8(object + 0x82u, io_read8(object + 0x82u) | 0x80u);
		io_write8(object + 6u, 0x20u);
		io_write8(object + 0x86u, 0x20u);
		d0 = io_read16(object + 0x22u);
		a6 = TABLE32(data_0079a8, (uint32_t)(int16_t)((uint32_t)d0 << 2));
		d6 = (uint16_t)((uint32_t)io_read8(object + 0x26u) << 2);
		io_write16(object + 0x50u, mem_read16(a6 + d6));
		io_write16(object + 0x54u, mem_read16(a6 + 2u + d6));
		d7 = data_007b56[io_read8(object + 0x26u)];
		io_write8(object + 0xFu, data_0078e6[d7]);
		io_write8(object + 0x8Fu, data_0078e6[d7]);
		d2 = io_read16(object + 0x76u);
		io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		r65 = d0;
		r70 = d2 & 0xFF00u;
		return a5;
	}
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x80u);
	io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	d6 = (uint16_t)((uint32_t)io_read8(object + 0x26u) << 2);
	io_write16(object + 0x50u, data_0078ec[d6 / 2u]);
	io_write16(object + 0x54u, rom_0078EE[d6 / 2u]);
	d7 = data_007b56[io_read8(object + 0x26u)];
	io_write8(object + 0xFu, data_0078e6[d7]);
	io_write8(object + 0x8Fu, data_0078e6[d7]);
	d2 = io_read16(object + 0x76u);
	io_write8(object + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	io_write8(object + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
	d0 = io_read16(object + 0x22u);
	d7 = (uint16_t)((uint32_t)d0 << 2);
	io_write32(object + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)d7));
	io_write8(object + 0x13u, 0u);
	io_write8(object + 0x16u, 0u);
	a6 = TABLE32(data_0078c6, (uint32_t)(int16_t)d7);
	mem_write8(a6, mem_read8(a6) + 1u);
	mem_write8(TABLE32(data_0078d6, (uint32_t)(int16_t)d7) + 0x31u, 2u);
	io_write8(a5 + 0x31u, 0xFFu);
	io_write8(a5 + 0x32u, 0u);
	r65 = d0;
	r70 = d2 & 0xFF00u;
	return a5;
}

/* Stops the object's animation and clears its animation pointer and frame counter when the
   animation-stop flag is set. */
void stop_object_animation(uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		io_write8(object + 2u, io_read8(object + 2u) & 0x7Fu);
		io_write8(object + 0x82u, io_read8(object + 0x82u) & 0x7Fu);
		io_write16(object + 0x4Eu, 0u);
		io_write16(object + 0x4Cu, 0u);
		io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
		io_write8(object + 0x30u, 1u);
	}
}

/* Decrements the object's timer at offset 0x30 and resets the frame counter at offset 0x31 to zero when
   the timer reaches one. */
void countdown_object_timer(uint32_t object)
{
	uint8_t t1 = 0;

	t1 = io_read8(object + 0x30u);
	io_write8(object + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(object + 0x31u, 0u);
}

/* Dispatches an object command, loading the object's record or resetting its position depending on the
   command value. */
void dispatch_object_command(uint16_t command, uint32_t object)
{
	switch ((uint32_t)(int16_t)command)
	{
	case 0:
		load_object_record(object);
		return;
	case 4:
		reset_object_position();
		return;
	}
}

/* Loads the object's state from a record table indexed by the value at offset 0x22, copying speed,
   position and animation data into the object and incrementing its state counter. */
void load_object_record(uint32_t object)
{
	uint32_t a3 = 0;

	a3 = TABLE32(base_records_007dea, (uint32_t)(int16_t)((uint32_t)io_read16(object + 0x22u) << 2));
	io_write8(object + 0x21u, 1u);
	io_write8(object + 6u, (uint8_t)mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(object + 0x54u, mem_read16(a3));
	io_write32(object + 0x4Cu, mem_read32(a3 + 2u));
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Resets the object's position or movement state. */
void reset_object_position(void)
{
}

/* Dispatches an object event, initializing the object's default state, updating its state, or running a
   sub-action depending on the event value. */
void dispatch_object_event(uint16_t event, uint32_t object)
{
	switch ((uint32_t)(int16_t)event)
	{
	case 0:
		init_object_default_state(object);
		return;
	case 4:
		update_object_state();
		return;
	case 8:
		clear_object_offset_two(object);
		return;
	}
}

/* Sets the object to a default state with fixed speed values at offsets 0x50 and 0x54, assigns an
   animation table, sets the byte at offset 0x18 to one, and increments the state counter. */
void init_object_default_state(uint32_t object)
{
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write16(object + 0x50u, 0x100u);
	io_write16(object + 0x54u, 0x68u);
	io_write32(object + 0x4Cu, animation_table_00801c_ADDRESS + 0x4u);
	io_write8(object + 0x18u, 1u);
	io_write8(object + 0x31u, io_read8(object + 0x31u) + 1u);
}

/* Updates the object's current state or advances its logic. */
void update_object_state(void)
{
}

/* Writes zero to the word at offset two of the object, clearing it. */
void clear_object_offset_two(uint32_t object)
{
	io_write16(object + 2u, 0u);
}
