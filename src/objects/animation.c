/**
 *    Name:        objects/animation.c
 *    Description: the objects' animations and their commands
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	OBJECT(object)->link &= 0xFFFFu;
}

/* Sets the object's animation state and sprite offsets from lookup tables indexed by the object's state
   field, handling the idle and playing branches differently. */
void apply_animation_phase(uint32_t object)
{
	uint16_t angle = 0, link_flags = 0, palette_index = 0, sprite_offset = 0, status = 0;
	uint32_t sprite_base_offset = 0;
	uint8_t tile_flip = 0;

	angle = (uint8_t)(OBJECT(object)->link >> 24u) & 0xFu;
	OBJECT(object)->angle = (uint8_t)angle;
	if (angle == 0u)
	{
		OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)OBJECT(object)->status << 2));
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		probe_tile_kind_0_15 = angle;
		return;
	}
	if (animation_phase_skip != 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->timer = 4u;
		probe_tile_kind_0_15 = angle;
		return;
	}
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags |= 0x80u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	status = OBJECT(object)->status;
	sprite_base_offset = TABLE32(data_0076f4, (uint32_t)(int16_t)((uint32_t)status << 2));
	sprite_offset = (uint16_t)((uint32_t)data_0077ce[angle] << 2);
	OBJECT(object)->x = mem_read16(sprite_base_offset + sprite_offset);
	OBJECT(object)->y = mem_read16(sprite_base_offset + 2u + sprite_offset);
	OBJECT(object)->scale = 0x20u;
	OBJECT(object + 0x80u)->scale = 0x20u;
	palette_index = OBJECT(object)->speed;
	OBJECT(object)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)palette_index);
	OBJECT(object + 0x80u)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)palette_index);
	OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)status << 2));
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	link_flags = (uint8_t)(OBJECT(object)->link >> 24u);
	link_flags = link_flags ^ (uint8_t)(OBJECT(object)->link >> 16u);
	link_flags = link_flags & (uint8_t)(OBJECT(object)->link >> 16u);
	tile_flip = link_flags & 0x10u;
	probe_tile_kind_0_15 = tile_flip;
	if (tile_flip != 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->timer = 1u;
	}
	probe_x_8_15 = status;
	second_probe_x_0_15 = palette_index & 0xFF00u;
}

/* Counts down the object's footstep timer and, when it reaches one, plays the appropriate footstep sound
   based on the surface type. */
uint32_t play_footstep_sound(uint32_t fallback_sound, uint32_t object)
{
	uint8_t sound_byte = 0;
	uint32_t surface_type = 0;
	uint8_t timer = 0, tile_kind = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer != 1u)
		return fallback_sound;
	surface_type = (uint8_t)(OBJECT(object)->link >> 24u);
	surface_type = surface_type & (uint8_t)(OBJECT(object)->link >> 16u);
	tile_kind = surface_type & 0xFu;
	fallback_sound = tile_kind;
	probe_tile_kind_0_15 = fallback_sound;
	if (tile_kind == 0u)
	{
		fallback_sound = OBJECT(object)->angle;
		probe_tile_kind_0_15 = fallback_sound;
	}
	OBJECT(object)->angle = fallback_sound;
	OBJECT(object)->angle = data_0077ce[fallback_sound];
	sound_byte = (uint8_t)TABLE16(data_0077de, (uint32_t)(int16_t)((uint32_t)OBJECT(object)->speed << 1));
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(object)->state++;
	return fallback_sound;
}

/* Transitions the object to its next animation state by selecting sprite offsets and animation bases
   from lookup tables, returning the related object address. */
uint32_t transition_object_animation(uint32_t object)
{
	uint16_t angle_byte_offset = 0, angle_scale_index = 0, colour_palette_index = 0, d6 = 0, d7 = 0, speed = 0, status = 0;
	uint32_t a6 = 0, animation_base_pointer = 0, object_2 = 0;

	object_2 = 0x180000u + (int16_t)((uint32_t)OBJECT(object)->angle << 8);
	if (OBJECT(object_2)->countdown_byte == 0u)
	{
		OBJECT(object)->state++;
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		status = OBJECT(object)->status;
		a6 = TABLE32(data_0079a8, (uint32_t)(int16_t)((uint32_t)status << 2));
		d6 = (uint16_t)((uint32_t)OBJECT(object)->angle << 2);
		OBJECT(object)->x = mem_read16(a6 + d6);
		OBJECT(object)->y = mem_read16(a6 + 2u + d6);
		d7 = data_007b56[OBJECT(object)->angle];
		OBJECT(object)->scale = data_0078e6[d7];
		OBJECT(object + 0x80u)->scale = data_0078e6[d7];
		speed = OBJECT(object)->speed;
		OBJECT(object)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)speed);
		OBJECT(object + 0x80u)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)speed);
		OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)status << 2));
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		probe_x_8_15 = status;
		second_probe_x_0_15 = speed & 0xFF00u;
		return object_2;
	}
	OBJECT(object)->state++;
	OBJECT(object)->flags |= 0x80u;
	OBJECT(object + 0x80u)->flags &= 0x7Fu;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	angle_byte_offset = (uint16_t)((uint32_t)OBJECT(object)->angle << 2);
	OBJECT(object)->x = data_0078ec[angle_byte_offset / 2u];
	OBJECT(object)->y = rom_0078EE[angle_byte_offset / 2u];
	angle_scale_index = data_007b56[OBJECT(object)->angle];
	OBJECT(object)->scale = data_0078e6[angle_scale_index];
	OBJECT(object + 0x80u)->scale = data_0078e6[angle_scale_index];
	colour_palette_index = OBJECT(object)->speed;
	OBJECT(object)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)colour_palette_index);
	OBJECT(object + 0x80u)->colour_override = TABLE8(data_00790c, (uint32_t)(int16_t)colour_palette_index);
	status = OBJECT(object)->status;
	d7 = (uint16_t)((uint32_t)status << 2);
	OBJECT(object)->animations = TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)d7);
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	animation_base_pointer = TABLE32(data_0078c6, (uint32_t)(int16_t)d7);
	mem_write8(animation_base_pointer, mem_read8(animation_base_pointer) + 1u);
	mem_write8(TABLE32(data_0078d6, (uint32_t)(int16_t)d7) + 0x31u, 2u);
	OBJECT(object_2)->state = 0xFFu;
	OBJECT(object_2)->countdown_byte = 0u;
	probe_x_8_15 = status;
	second_probe_x_0_15 = colour_palette_index & 0xFF00u;
	return object_2;
}

/* Stops the object's animation and clears its animation pointer and frame counter when the
   animation-stop flag is set. */
void stop_object_animation(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object)->animations &= 0xFFFF0000u;
		OBJECT(object)->animations &= 0xFFFFu;
		OBJECT(object)->state++;
		OBJECT(object)->timer = 1u;
	}
}

/* Decrements the object's timer at offset 0x30 and resets the frame counter at offset 0x31 to zero when
   the timer reaches one. */
void countdown_object_timer(uint32_t object)
{
	uint8_t timer = 0;

	timer = OBJECT(object)->timer;
	OBJECT(object)->timer = timer - 1u;
	if (timer == 1u)
		OBJECT(object)->state = 0u;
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
	uint32_t record_pointer = 0;

	record_pointer = TABLE32(base_records_007dea, (uint32_t)(int16_t)((uint32_t)OBJECT(object)->status << 2));
	OBJECT(object)->parts = 1u;
	OBJECT(object)->draw_order = (uint8_t)mem_read16(record_pointer);
	record_pointer += 2u;
	OBJECT(object)->x = mem_read16(record_pointer);
	record_pointer += 2u;
	OBJECT(object)->y = mem_read16(record_pointer);
	OBJECT(object)->animations = mem_read32(record_pointer + 2u);
	OBJECT(object)->state++;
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
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object)->x = 0x100u;
	OBJECT(object)->y = 0x68u;
	OBJECT(object)->animations = animation_table_00801c_ADDRESS + 0x4u;
	OBJECT(object)->sprite_mirror = 1u;
	OBJECT(object)->state++;
}

/* Updates the object's current state or advances its logic. */
void update_object_state(void)
{
}

/* Writes zero to the word at offset two of the object, clearing it. */
void clear_object_offset_two(uint32_t object)
{
	OBJECT(object)->flags = 0u;
	OBJECT(object)->contact_mask = 0u;
}
