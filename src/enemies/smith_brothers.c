/**
 *    Name:        enemies/smith_brothers.c
 *    Description: the Smith Brothers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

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

/* When the hit flag is set, increments the player's animation frame, clears the hit bit in the state and
   animation bytes, and sets the invulnerability flag. */
void set_player_hit_state(uint32_t player)
{
	if (unk_106185 != 0u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
		io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
		io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
		io_write8(player + 0x2Bu, 1u);
	}
}

/* When the hit bit is set in the player's state, resets the animation state to 7, clears the hit bit,
   increments the animation frame and sets the frame delay. */
void trigger_player_hit_animation(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x13u, 7u);
		io_write8(player + 0x16u, 0u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		io_write8(player + 0x72u, 0x10u);
	}
}

/* Decrements the player's hit timer; when it reaches 1, increments the animation frame and clears the
   hit flag. */
void decrement_player_hit_timer(uint32_t player)
{
	uint8_t t1 = 0;

	t1 = io_read8(player + 0x72u);
	io_write8(player + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
		unk_106185 = 0u;
	}
}

/* When knockback is not active, sets the player's movement flags to 0xC0, advances the animation state
   by 2, resets the frame counter and clears the hit bit. */
void set_player_knockback(uint32_t player)
{
	if (unk_104318 == 0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) | 0xC0u);
		io_write8(player + 0x2Au, io_read8(player + 0x2Au) + 2u);
		io_write8(player + 0x73u, 0u);
		io_write8(player + 0x13u, 2u);
		io_write8(player + 0x16u, 0u);
	}
}

/* Dispatches the object's action state through four phases: set fall speed, check fire and set state,
   set global action flag, and reset to idle. */
void handle_object_fall_fire_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		set_player_fall_speed(object);
		return;
	case 1:
		check_enemy_fire_and_set_state(object);
		return;
	case 2:
		set_global_action_flag(object);
		return;
	case 3:
		reset_enemy_to_idle(object);
		return;
	}
}

/* Increments the player's animation frame and sets the vertical speed to 0x40 in the player and its
   three shadow copies. */
void set_player_fall_speed(uint32_t player)
{
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write8(player + 0x26u, 0x40u);
	io_write8(player + 0xA6u, 0x40u);
	io_write8(player + 0x126u, 0x40u);
	io_write8(player + 0x1A6u, 0x40u);
}

/* When the enemy's action flag is set, sets its state byte to 8, clears the flag, and advances the frame
   counter. */
void check_enemy_fire_and_set_state(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x13u, 8u);
		io_write8(enemy + 0x16u, 0u);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* When the enemy's action flag is set, sets a global action flag and advances the enemy's frame counter. */
void set_global_action_flag(uint32_t enemy)
{
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		unk_106185 = 1u;
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}

/* Resets the enemy to its idle state by clearing the global action flag, setting animation flags,
   advancing the state, and zeroing the frame counter. */
void reset_enemy_to_idle(uint32_t enemy)
{
	if (unk_106185 == 0u)
	{
		unk_104318 = 0u;
		io_write8(enemy + 0x60u, io_read8(enemy + 0x60u) | 0xC0u);
		io_write8(enemy + 0x2Au, io_read8(enemy + 0x2Au) + 1u);
		io_write8(enemy + 0x73u, 0u);
		io_write8(enemy + 0x13u, 3u);
		io_write8(enemy + 0x16u, 0u);
	}
}

/* Steps a Smith brother's scroll and spawn state, setting sprite scroll, checking sprite slots, spawning
   wave batches, or clearing the frame counter on action. */
void step_brother_scroll_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	switch ((uint32_t)(int8_t)io_read8(brother + 0x73u))
	{
	case 0:
		set_brother_sprite_scroll(brother, p_speed_x, p_scroll_tile);
		break;
	case 1:
		check_sprite_slots_and_advance(brother);
		break;
	case 2:
		spawn_brother_wave_on_flag(brother, p_screen_x, &screen_y, p_speed_flag, p_speed_x, p_scroll_tile, p_wave_data);
		break;
	case 3:
		clear_frame_counter_on_action(brother);
		break;
	}
	*p_screen_y = (*p_screen_y & 0xFFFF0000u) | (screen_y & 0xFFFFu);
}
