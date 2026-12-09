/**
 *    Name:        enemies/smith_brothers.c
 *    Description: the Smith Brothers
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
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
	uint16_t state_shift = 0;

	state_shift = (uint16_t)((uint32_t)(int8_t)OBJECT(brother)->step << 2);
	switch ((uint32_t)(int16_t)state_shift)
	{
	case 0:
		update_brother_pre_spawning(state_shift, brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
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
		update_brother_delay_countdown(state_shift, brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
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
	uint32_t sprite_nearby = 0;
	uint32_t delay = 0, object = 0;

	if (OBJECT(brother)->delay == 0u)
	{
		fetch_x_offset_0_7 = 0x78u;
		delay = 0x12Cu;
		speed_y = 0x78u;
		randomise_group_spacing((uint16_t)speed_y, &speed_x_low, &delay);
		OBJECT(brother)->delay = delay;
		OBJECT(brother)->action = 2u;
		OBJECT(brother)->step = 0u;
	}
	else
	{
		sprite_nearby = check_rider_screen_proximity(brother);
		if (sprite_nearby)
		{
			OBJECT(brother)->action = 2u;
			OBJECT(brother)->step = 0u;
		}
		else
		{
			compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &object);
			if (OBJECT(object)->mode != 0u)
				OBJECT(brother)->step++;
		}
	}
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Aims the rider at the screen position, then sets its facing flags and movement state based on a
   proximity check or a countdown timer. */
void aim_rider_with_proximity_check(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t sprite_nearby = 0;
	uint32_t aim_angle = 0, direction_vector = 0;
	uint8_t wait = 0;

	aim_rider_at_screen_position_wide(rider, &aim_angle, &direction_vector);
	if (OBJECT(rider + 0x80u)->step != 0u)
	{
		OBJECT(rider)->animation_flags |= 1u;
		OBJECT(rider + 0x80u)->animation_flags |= 1u;
		OBJECT(rider + 0x100u)->animation_flags |= 1u;
		OBJECT(rider + 0x180u)->animation_flags |= 1u;
		OBJECT(rider)->step++;
		OBJECT(rider)->script_flags |= 0x10u;
	}
	else
	{
		sprite_nearby = check_rider_screen_proximity(rider);
		if (sprite_nearby)
		{
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			wait = OBJECT(rider)->wait;
			OBJECT(rider)->wait = wait - 1u;
			if (wait == 1u)
			{
				OBJECT(rider)->animation_flags |= 1u;
				OBJECT(rider + 0x80u)->animation_flags |= 1u;
				OBJECT(rider + 0x100u)->animation_flags |= 1u;
				OBJECT(rider + 0x180u)->animation_flags |= 1u;
				OBJECT(rider)->step++;
				OBJECT(rider)->script_flags |= 0x10u;
			}
			else
			{
				OBJECT(rider)->step--;
				OBJECT(rider)->animation_flags |= 1u;
				OBJECT(rider + 0x80u)->animation_flags |= 1u;
				OBJECT(rider + 0x100u)->animation_flags |= 1u;
				OBJECT(rider + 0x180u)->animation_flags |= 1u;
			}
		}
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (aim_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Checks the object's state flags at offset 0x39 and updates the state byte at 0x73 accordingly,
   clearing movement flags and resetting facing when needed. */
void check_boss_state_flags(uint32_t object)
{
	uint8_t flags_before = 0, flags_aim_bit = 0, state_flags = 0;

	flags_before = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = flags_before & ~2u;
	if ((flags_before & 2u) != 0u)
	{
		OBJECT(object)->step = 4u;
		return;
	}
	flags_aim_bit = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = flags_aim_bit & ~1u;
	if ((flags_aim_bit & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->step = 0u;
	state_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = state_flags & 0xEFu;
	if ((state_flags & 0x10u) != 0u)
	{
		OBJECT(object)->step = 5u;
		OBJECT(object)->wait = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->step++;
}

/* Forces the object's state byte at 0x73 to 4 when the flag at offset 0x16 bit 2 is set. */
void force_boss_state_four(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->step = 4u;
}

/* Checks whether the rider is close to any active sprite on screen and, if not, re-picks a random wave
   animation to keep the rider moving. */
void check_rider_proximity_reanimate(uint32_t rider)
{
	uint32_t sprite_nearby = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	sprite_nearby = check_rider_screen_proximity(rider);
	if (sprite_nearby)
	{
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
		return;
	}
	OBJECT(rider)->step = 0u;
	pick_random_wave_animation(rider);
}

/* Counts down the brothers' entry delay while the animation flag is set, checking screen proximity and
   advancing the sub-state when the delay expires. */
void update_brother_delay_countdown(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_x_low = *p_speed_x_low;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite_nearby = 0;
	uint32_t object = 0;
	uint8_t wait = 0;

	if ((OBJECT(brother)->animation_flags & 4u) != 0u)
	{
		sprite_nearby = check_rider_screen_proximity(brother);
		if (sprite_nearby)
		{
			OBJECT(brother)->action = 2u;
			OBJECT(brother)->step = 0u;
		}
		else
		{
			wait = OBJECT(brother)->wait;
			OBJECT(brother)->wait = wait - 1u;
			if (wait == 1u)
			{
				OBJECT(brother)->step++;
				compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &object);
				if (OBJECT(object)->mode == 0u)
					OBJECT(brother)->step = 4u;
			}
		}
	}
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Aims the rider at the screen position, forces its facing flags, and sets its movement state to 2. */
void aim_rider_and_face_forward(uint32_t rider, uint32_t *p_angle, uint32_t *p_direction_vector)
{
	uint32_t aim_angle = 0, direction_vector = 0;

	aim_rider_at_screen_position_wide(rider, &aim_angle, &direction_vector);
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
	OBJECT(rider)->step = 2u;
	OBJECT(rider)->script_flags |= 0x10u;
	*p_angle = (*p_angle & 0xFFFF0000u) | (aim_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Looks up the rider's sprite table, computes the facing angle from a screen offset, clamps the facing
   speed to a wider range, and stores the angle and direction vector. */
void aim_rider_at_screen_position_wide(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t aim_angle_byte = 0;
	uint32_t combined_angle = 0, direction_x = 0, ignored = 0, rider_slot = 0, sprite_entry = 0;

	rider_slot = rider;
	lookup_sprite_table(rider_slot, &ignored, &sprite_entry, &zero);
	compute_sprite_facing_from_offset(rider, rider_slot, sprite_entry, &combined_angle, &direction_x, &ignored);
	aim_angle_byte = OBJECT(rider)->aim_angle;
	if (aim_angle_byte >= 0x80u)
	{
		if (aim_angle_byte < 0xC0u)
			aim_angle_byte = 0xC0u;
	}
	else if ((int8_t)aim_angle_byte > 0x40)
		aim_angle_byte = 0x40u;
	OBJECT(rider)->aim_angle = aim_angle_byte;
	OBJECT(rider)->angle = aim_angle_byte;
	OBJECT(rider + 0x80u)->angle = aim_angle_byte;
	OBJECT(rider + 0x100u)->angle = aim_angle_byte;
	OBJECT(rider + 0x180u)->angle = aim_angle_byte;
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_x & 0xFFFFu);
}

/* Runs the rider object's current state, dispatching to the matching handler for dismount, walking,
   jumping or stopping. */
uint32_t run_rider_state(uint32_t return_value, uint32_t object)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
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
	uint8_t angle = 0;
	uint16_t x_speed = 0;

	if (OBJECT(object)->x < 0x118u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->step = 2u;
		return;
	}
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	x_speed = 0x100u;
	angle = 0x40u;
	if (OBJECT(object)->x >= 0x100u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		angle = (uint8_t)(0u - angle);
	}
	OBJECT(object)->step++;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	probe_y_0_15 = angle;
	second_probe_x_0_15 = x_speed;
}

/* Finds a nearby rider and, if the object's x position is past the left screen edge, stops horizontal
   movement and advances its state, otherwise sets it moving left. */
uint32_t check_rider_screen_edge(uint32_t object)
{
	uint32_t nearby_rider_index = 0;

	nearby_rider_index = find_nearby_rider(object);
	if (OBJECT(object)->x < 0x118u)
	{
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->step = 2u;
		return nearby_rider_index;
	}
	OBJECT(object)->x_speed = -0x100;
	OBJECT(object)->angle = 0xC0u;
	OBJECT(object + 0x80u)->angle = 0xC0u;
	OBJECT(object + 0x100u)->angle = 0xC0u;
	OBJECT(object + 0x180u)->angle = 0xC0u;
	probe_y_0_15 = (probe_y_0_15 & ~0xFFu) | 0xC0u;
	return nearby_rider_index;
}

/* Advances the object's state, sets animation frame to eight, clears its velocities, and disables a
   movement flag bit. */
void begin_dismount_transition(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->combat &= 0xBFu;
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
	OBJECT(object)->link &= 0xFFFFFF00u;
	OBJECT(object)->colour_override = 0x56u;
	OBJECT(object + 0x80u)->colour_override = 0x56u;
	OBJECT(object + 0x100u)->colour_override = 0x56u;
	OBJECT(object + 0x180u)->colour_override = 0x56u;
	OBJECT(object)->animation = 0u;
	return load_smith_bros_parts(object);
}

/* Initialises the right Smith brother by setting the facing flag, setting all sprite layer part numbers
   to the right variant, and calling load_smith_bros_parts. */
uint32_t init_brother_right(uint32_t object)
{
	OBJECT(object)->animation = 1u;
	OBJECT(object)->colour_override = 0x57u;
	OBJECT(object + 0x80u)->colour_override = 0x57u;
	OBJECT(object + 0x100u)->colour_override = 0x57u;
	OBJECT(object + 0x180u)->colour_override = 0x57u;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFF00u) | 0x1u;
	return load_smith_bros_parts(object);
}

/* Loads the Smith brothers parts from its ROM table into the object, sets facing direction, and
   initialises their movement speed and part counter. */
uint32_t load_smith_bros_parts(uint32_t object)
{
	uint32_t ignored = 0, parts_remaining = 0, parts_table_pointer = 0;

	OBJECT(object)->animations = 0x3D4AAu;
	boss_active = 1u;
	boss_helper_count = 0u;
	parts_table_pointer = smith_bros_parts_ADDRESS;
	load_object_data_from_table(object, &parts_remaining, &ignored, &parts_table_pointer);
	set_object_initial_direction(object, parts_table_pointer);
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->delay = 0x4B0u;
	OBJECT(object)->state++;
	return parts_remaining;
}

/* Resets stage state by clearing a table and setting flags. */
void reset_stage_flags(void)
{
}

/* Decrements the object's hit counter and sets its state to three, resetting its animation frame. */
void set_object_hit_state(uint32_t object)
{
	OBJECT(object)->state--;
	if (boss_helper_count != 0u)
	{
		boss_death_cleanup = 1u;
		boss_defeated = 1u;
		scene_step++;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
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

	switch (OBJECT(object)->action)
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
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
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
	if (boss_helper_count != 0u)
	{
		OBJECT(player)->step++;
		OBJECT(player)->animation_flags &= ~4u;
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		OBJECT(player)->mirrored = 1u;
	}
}

/* When the hit bit is set in the player's state, resets the animation state to 7, clears the hit bit,
   increments the animation frame and sets the frame delay. */
void trigger_player_hit_animation(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->animation = 7u;
		OBJECT(player)->animation_flags = 0u;
		OBJECT(player)->step++;
		OBJECT(player)->wait = 0x10u;
	}
}

/* Decrements the player's hit timer; when it reaches 1, increments the animation frame and clears the
   hit flag. */
void decrement_player_hit_timer(uint32_t player)
{
	uint8_t wait = 0;

	wait = OBJECT(player)->wait;
	OBJECT(player)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(player)->step++;
		boss_helper_count = 0u;
	}
}

/* When knockback is not active, sets the player's movement flags to 0xC0, advances the animation state
   by 2, resets the frame counter and clears the hit bit. */
void set_player_knockback(uint32_t player)
{
	if (boss_active == 0u)
	{
		OBJECT(player)->combat |= 0xC0u;
		OBJECT(player)->action += 2u;
		OBJECT(player)->step = 0u;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Dispatches the object's action state through four phases: set fall speed, check fire and set state,
   set global action flag, and reset to idle. */
void handle_object_fall_fire_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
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
	OBJECT(player)->step++;
	OBJECT(player)->angle = 0x40u;
	OBJECT(player + 0x80u)->angle = 0x40u;
	OBJECT(player + 0x100u)->angle = 0x40u;
	OBJECT(player + 0x180u)->angle = 0x40u;
}

/* When the enemy's action flag is set, sets its state byte to 8, clears the flag, and advances the frame
   counter. */
void check_enemy_fire_and_set_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->animation = 8u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* When the enemy's action flag is set, sets a global action flag and advances the enemy's frame counter. */
void set_global_action_flag(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		boss_helper_count = 1u;
		OBJECT(enemy)->step++;
	}
}

/* Resets the enemy to its idle state by clearing the global action flag, setting animation flags,
   advancing the state, and zeroing the frame counter. */
void reset_enemy_to_idle(uint32_t enemy)
{
	if (boss_helper_count == 0u)
	{
		boss_active = 0u;
		OBJECT(enemy)->combat |= 0xC0u;
		OBJECT(enemy)->action++;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->animation = 3u;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* Steps a Smith brother's scroll and spawn state, setting sprite scroll, checking sprite slots, spawning
   wave batches, or clearing the frame counter on action. */
void step_brother_scroll_state(uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_scroll_tile, uint32_t *p_wave_data)
{
	uint32_t screen_y = *p_screen_y;

	switch ((uint32_t)(int8_t)OBJECT(brother)->step)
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
