/**
 *    Name:        enemies/riders.c
 *    Description: the outlaws on horseback and their actions
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Dispatches the rider's sub-state at offset 0x2A to the matching handler for collect, step, dismount,
   scroll, phase action, brother step, or walk. */
void dispatch_rider_state_machine(uint32_t rider, uint32_t *p_sprite_count, uint32_t *p_dismount_result, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_direction_vector)
{
	uint32_t sprite_count = *p_sprite_count;
	uint32_t direction_vector = *p_direction_vector;

	if (OBJECT(rider)->delay != 0u)
		OBJECT(rider)->delay--;
	switch (OBJECT(rider)->action)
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

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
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
	if (push_scroll_mode == 0u)
	{
		sprite_count = collect_active_sprites();
		OBJECT(object)->wait = 0x30u;
		OBJECT(object)->step++;
	}
	return sprite_count;
}

/* Decrements the rider's dismount timer and, when it reaches zero, increments the dismount phase, clears
   the movement flags, and plays a sound. */
void tick_rider_dismount_timer(uint32_t rider)
{
	uint8_t sound_byte = 0;
	uint8_t wait = 0;

	wait = OBJECT(rider)->wait;
	OBJECT(rider)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		sound_byte = 0x28u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(rider)->wait = 0x48u;
	}
}

/* Decrements the enemy's state timer at offset 0x72 and, when it reaches zero, sets the animation type
   to 0x80 on four frames, resets the facing direction, and advances the sub-state counter. */
void countdown_enemy_state_timer(uint32_t enemy)
{
	uint8_t wait = 0;

	wait = OBJECT(enemy)->wait;
	OBJECT(enemy)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(enemy)->angle = 0x80u;
		OBJECT(enemy + 0x80u)->angle = 0x80u;
		OBJECT(enemy + 0x100u)->angle = 0x80u;
		OBJECT(enemy + 0x180u)->angle = 0x80u;
		OBJECT(enemy)->animation = 2u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* Spawns a new group of riders by randomising their spacing, setting the rider's state to entering and
   clearing its sub-state. */
void spawn_rider_group(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t spacing = (uint16_t)*p_spacing;
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint16_t randomized_group_offset = 0;
	uint32_t delay = 0, randomized_spacing = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	boss_active = 0u;
	OBJECT(rider)->combat |= 0x40u;
	OBJECT(rider)->table = 0x152C8u;
	fetch_x_offset_0_7 = 0x78u;
	delay = 0x12Cu;
	randomized_group_offset = 0x78u;
	randomise_group_spacing(randomized_group_offset, &randomized_spacing, &delay);
	OBJECT(rider)->delay = delay;
	OBJECT(rider)->action = 2u;
	OBJECT(rider)->step = 0u;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (randomized_spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | randomized_group_offset;
}

/* Steps a rider's current state, updating aim, movement, firing, group behaviour, or damage handling,
   and writing back the speed values. */
void step_rider_state(uint32_t rider, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint16_t state_step = 0;

	state_step = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch ((uint32_t)(int16_t)state_step)
	{
	case 0:
		rider_aim_and_move(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
		break;
	case 4:
		update_rider_group_state(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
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
		update_rider_firing_state(state_step, rider);
		break;
	case 24:
		update_rider_timed_group(state_step, rider, p_screen_x, p_screen_y, p_speed_flag, &speed_x, &speed_y);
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
	uint32_t delay = 0, object = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &unused_data, &object);
				if (OBJECT(object)->mode == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
				{
					aim_rider_at_screen_position(rider, &speed_x, &speed_y);
					OBJECT(rider + 0x80u)->step = 1u;
					OBJECT(rider)->step++;
					OBJECT(rider)->combat |= 0x40u;
					OBJECT(rider)->animation = 3u;
					OBJECT(rider)->animation_flags = 0u;
				}
			}
		}
	}
	else
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
		}
		else if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry == 0u)
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &unused_data, &object);
				if (OBJECT(object)->mode == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
				{
					aim_rider_at_screen_position(rider, &speed_x, &speed_y);
					OBJECT(rider + 0x80u)->step = 1u;
					OBJECT(rider)->step++;
					OBJECT(rider)->combat |= 0x40u;
					OBJECT(rider)->animation = 3u;
					OBJECT(rider)->animation_flags = 0u;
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
	uint32_t delay = 0, object = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &object);
				if (OBJECT(object)->mode == 0u || (OBJECT(object)->combat & 0x40u) == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
					OBJECT(rider)->step++;
			}
		}
	}
	else
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
		}
		else if (OBJECT(rider)->delay == 0u)
		{
			fetch_x_offset_0_7 = 0x78u;
			delay = 0x12Cu;
			speed_y = 0x78u;
			randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
			OBJECT(rider)->delay = delay;
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &object);
				if (OBJECT(object)->mode == 0u || (OBJECT(object)->combat & 0x40u) == 0u)
				{
					fetch_x_offset_0_7 = 0x78u;
					delay = 0x12Cu;
					speed_y = 0x78u;
					randomise_group_spacing((uint16_t)speed_y, &speed_x, &delay);
					OBJECT(rider)->delay = delay;
					OBJECT(rider)->action = 2u;
					OBJECT(rider)->step = 0u;
				}
				else
					OBJECT(rider)->step++;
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
		OBJECT(object)->action = 2u;
		OBJECT(object)->step = 0u;
		return;
	}
	OBJECT(object)->combat &= 0xBFu;
	OBJECT(object)->animation = 0xBu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 0u;
	OBJECT(object + 0x80u)->step = 0u;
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
	uint8_t wait = 0;

	carry = check_rider_position_threshold(rider);
	if (carry == 0u)
	{
		aim_rider_at_screen_position(rider, &angle, &direction_vector);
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
	else
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
		}
		else
		{
			aim_rider_at_screen_position(rider, &angle, &direction_vector);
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
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Processes the enemy's damage flags, clearing the knockback flag on four frames and moving to state 5
   or 6 as the flags require. */
void handle_enemy_damage_and_knockback(uint32_t enemy)
{
	uint8_t saved_damage_flags = 0, saved_knockback_flags = 0, saved_state_flags = 0;

	saved_damage_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_damage_flags & ~2u;
	if ((saved_damage_flags & 2u) != 0u)
	{
		OBJECT(enemy)->step = 5u;
		return;
	}
	saved_knockback_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_knockback_flags & ~1u;
	if ((saved_knockback_flags & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->step = 0u;
	saved_state_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_state_flags & 0xEFu;
	if ((saved_state_flags & 0x10u) != 0u)
	{
		OBJECT(enemy)->step = 6u;
		OBJECT(enemy)->wait = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->step++;
}

/* If the enemy's knockback flag is set at offset 0x16, it transitions the enemy to state 5. */
void check_enemy_knockback_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->step = 5u;
}

/* Updates the rider's firing state each frame, using a random seed to decide whether to enter, shoot, or
   transition based on the rider's current phase. */
void update_rider_firing_state(uint32_t seed, uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(rider + 0x80u)->sub_step == 0u)
	{
		seed = generate_random_seed(seed);
		if ((seed & 0xFu) >= 8u)
		{
			OBJECT(rider)->action = 2u;
			OBJECT(rider)->step = 0u;
			return;
		}
		OBJECT(rider)->step = 1u;
		pick_random_wave_animation(rider);
		return;
	}
	if (OBJECT(rider + 0x80u)->sub_step == 1u)
	{
		OBJECT(rider)->action = 4u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider + 0x80u)->sub_step = 0u;
		return;
	}
	OBJECT(rider)->action = 4u;
	OBJECT(rider)->step = 2u;
	OBJECT(rider + 0x80u)->sub_step = 0u;
}

/* Reads a direction index, looks up a base animation code from a table, adds a random offset to it, and
   stores the result as the object's animation. */
void pick_random_wave_animation(uint32_t object)
{
	uint32_t rank_pair_index = 0;

	rank_pair_index = (uint16_t)((uint32_t)(int8_t)difficulty_rank << 1);
	OBJECT(object)->wait = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)rank_pair_index);
	rank_pair_index = generate_random_seed(rank_pair_index);
	OBJECT(object)->wait += (rank_pair_index & 0xFu) + 6u;
}

/* Updates a rider's timed group state by decrementing a countdown and advancing the group counter when
   it expires, resetting the group state when the rider is off screen. */
void update_rider_timed_group(uint32_t seed, uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t carry = 0;
	uint32_t object = 0;
	uint8_t wait = 0;

	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		carry = check_rider_position_threshold(rider);
		if (carry == 0u)
		{
			carry = check_rider_screen_proximity(rider);
			if (carry)
				randomize_enemy_direction(seed, rider);
			else
			{
				wait = OBJECT(rider)->wait;
				OBJECT(rider)->wait = wait - 1u;
				if (wait == 1u)
				{
					OBJECT(rider)->step++;
					compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &object);
					if (OBJECT(object)->mode == 0u)
						OBJECT(rider)->step = 5u;
				}
			}
		}
		else
		{
			OBJECT(rider)->sub_step++;
			if (OBJECT(rider)->sub_step != 1u)
			{
				OBJECT(rider)->action = 6u;
				OBJECT(rider)->step = 0u;
			}
			else
			{
				carry = check_rider_screen_proximity(rider);
				if (carry)
					randomize_enemy_direction(seed, rider);
				else
				{
					wait = OBJECT(rider)->wait;
					OBJECT(rider)->wait = wait - 1u;
					if (wait == 1u)
					{
						OBJECT(rider)->step++;
						compute_entity_sprite_speeds(rider, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &seed, &object);
						if (OBJECT(object)->mode == 0u)
							OBJECT(rider)->step = 5u;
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
	uint32_t aim_angle = 0, aim_direction_vector = 0;

	carry = check_rider_position_threshold(rider);
	if (carry)
	{
		OBJECT(rider)->sub_step++;
		if (OBJECT(rider)->sub_step != 1u)
		{
			OBJECT(rider)->action = 6u;
			OBJECT(rider)->step = 0u;
			return;
		}
	}
	aim_rider_at_screen_position(rider, &aim_angle, &aim_direction_vector);
	OBJECT(rider)->animation_flags |= 1u;
	OBJECT(rider + 0x80u)->animation_flags |= 1u;
	OBJECT(rider + 0x100u)->animation_flags |= 1u;
	OBJECT(rider + 0x180u)->animation_flags |= 1u;
	OBJECT(rider)->step = 3u;
	OBJECT(rider)->script_flags |= 0x10u;
	*p_angle = (*p_angle & 0xFFFF0000u) | (aim_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (aim_direction_vector & 0xFFFFu);
}

/* Looks up the rider's sprite table, computes the facing angle from a screen offset, clamps the facing
   speed, and stores the angle and direction vector. */
void aim_rider_at_screen_position(uint32_t rider, uint32_t *p_combined_angle, uint32_t *p_direction_vector)
{
	uint32_t zero = 0;
	uint8_t clamped_aim_angle = 0;
	uint32_t combined_angle = 0, direction_vector = 0, ignored = 0, rider_object = 0, sprite_table_pointer = 0;

	rider_object = rider;
	lookup_sprite_table(rider_object, &ignored, &sprite_table_pointer, &zero);
	compute_sprite_facing_from_offset(rider, rider_object, sprite_table_pointer, &combined_angle, &direction_vector, &ignored);
	clamped_aim_angle = OBJECT(rider)->aim_angle;
	if (clamped_aim_angle < 0x50u)
		clamped_aim_angle = 0x50u;
	if (clamped_aim_angle > 0xB0u)
		clamped_aim_angle = 0xB0u;
	OBJECT(rider)->aim_angle = clamped_aim_angle;
	OBJECT(rider)->angle = clamped_aim_angle;
	OBJECT(rider + 0x80u)->angle = clamped_aim_angle;
	OBJECT(rider + 0x100u)->angle = clamped_aim_angle;
	OBJECT(rider + 0x180u)->angle = clamped_aim_angle;
	*p_combined_angle = (*p_combined_angle & 0xFFFF0000u) | (combined_angle & 0xFFFFu);
	*p_direction_vector = (*p_direction_vector & 0xFFFF0000u) | (direction_vector & 0xFFFFu);
}

/* Dispatches the rider's dismount state machine through five phases: init, start, screen position, land,
   and movement phase. */
uint32_t run_rider_dismount_state(uint32_t unused_data, uint32_t rider)
{
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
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
	uint32_t angle = 0;

	OBJECT(object)->step++;
	OBJECT(object)->combat &= 0x7Fu;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	angle = 0x40u;
	if (OBJECT(object)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	probe_y_0_15 = angle;
	return angle;
}

/* Starts the dismount by setting the facing direction and vertical speed to rise off the horse. */
void start_enemy_dismount(uint32_t object)
{
	uint16_t link = 0, x_speed = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	x_speed = 0x400u;
	if (OBJECT(object)->x >= 0x100u)
		x_speed = (uint16_t)(0u - x_speed);
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->y_speed = 0x180;
	OBJECT(object)->y_acceleration = -0x40;
	link = (uint16_t)(OBJECT(object)->y - 8u);
	probe_x_8_15 = link;
	OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | ((link & 0xFFFFu) << 16u);
	OBJECT(object)->combat &= 0xBFu;
	OBJECT(object)->step++;
}

/* Compares the object's horizontal position against a target, and when it reaches it, clears velocities,
   nudges the object toward screen center, and clears movement flags. */
void update_object_screen_position(uint32_t object)
{
	uint16_t y = 0;

	y = (uint16_t)(OBJECT(object)->link >> 16u);
	if (y < OBJECT(object)->y)
	{
		probe_x_8_15 = y;
		return;
	}
	OBJECT(object)->y = y;
	clear_object_velocities(object);
	y = 0x20u;
	if (OBJECT(object)->angle != 0x40u)
		y = (uint16_t)(0u - y);
	OBJECT(object)->x += y;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	probe_x_8_15 = y;
}

/* Lands the enemy from the horse by setting horizontal speed and facing direction after the dismount. */
void land_enemy_from_horse(uint32_t object)
{
	uint16_t horizontal_speed = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object + 0x180u)->animation_flags &= ~4u;
	OBJECT(object)->y += 8u;
	horizontal_speed = 0x10u;
	probe_x_8_15 = 0x10u;
	if (OBJECT(object)->angle != 0x40u)
	{
		horizontal_speed = (uint16_t)(0u - horizontal_speed);
		probe_x_8_15 = horizontal_speed;
	}
	OBJECT(object)->x += horizontal_speed;
	OBJECT(object)->combat |= 0x40u;
	OBJECT(object)->step++;
}

/* Advances the rider through its movement phases based on its current phase counter, setting the state
   and picking a random wave animation when the phase ends. */
void update_rider_movement_phase(uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(rider)->sub_step == 0u)
	{
		OBJECT(rider + 0x80u)->sub_step = 2u;
		OBJECT(rider + 0x80u)->step = 1u;
		OBJECT(rider)->action = 1u;
		OBJECT(rider)->step = 0u;
		return;
	}
	if (OBJECT(rider)->sub_step == 1u)
	{
		OBJECT(rider + 0x80u)->sub_step = 1u;
		OBJECT(rider + 0x80u)->step = 1u;
		OBJECT(rider)->action = 1u;
		OBJECT(rider)->step = 0u;
		return;
	}
	OBJECT(rider)->action = 5u;
	OBJECT(rider)->step = 0u;
	OBJECT(rider)->animation = 6u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider + 0x80u)->step = 1u;
	pick_random_wave_animation(rider);
}

/* Dispatches the rider's state at offset 0x73 to the matching scroll, fall, or dismount handler. */
uint32_t dispatch_rider_scroll_state(uint32_t scroll_value, uint32_t rider)
{
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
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
	uint16_t link = 0;

	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation = 4u;
	OBJECT(object)->animation_flags = 0u;
	link = (uint16_t)(OBJECT(object)->y - 0x18u);
	OBJECT(object + 0x180u)->link = (OBJECT(object + 0x180u)->link & 0xFFFFu) | ((link & 0xFFFFu) << 16u);
	OBJECT(object + 0x180u)->y_speed = 0;
	OBJECT(object + 0x180u)->y_acceleration = -0x40;
	probe_x_8_15 = link;
}

/* Advances the scroll position for the rider's layer and, when a flag is set, clears the movement flags,
   plays a sound, and increments the dismount phase. */
uint32_t advance_rider_scroll_and_check(uint32_t scroll_value, uint32_t rider)
{
	uint8_t sound_byte = 0;

	scroll_value = advance_scroll_with_clamp(scroll_value, rider);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		sound_byte = 0x42u;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(rider)->wait = 0x42u;
		OBJECT(rider)->step++;
	}
	return scroll_value;
}

/* Advances the layer's scroll position, decrements a countdown timer on the object, and when it expires,
   increments the state counter and sets the object's next state. */
uint32_t advance_rider_state_after_scroll(uint32_t scroll_value, uint32_t object)
{
	uint8_t wait = 0;

	scroll_value = advance_scroll_with_clamp(scroll_value, object);
	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait == 1u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
	}
	return scroll_value;
}

/* Sets the dismount flag and animation frame when the enemy is facing right during dismount. */
void trigger_dismount_facing_right(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		boss_phase_armed = 1u;
		OBJECT(object)->delay = 0x12Cu;
		OBJECT(object)->step++;
	}
}

/* Decrements the object's dismount timer and, when it reaches one, advances its state counter and
   increments a global counter. */
void tick_dismount_timer(uint32_t object)
{
	uint16_t delay = 0;

	delay = OBJECT(object)->delay;
	OBJECT(object)->delay = delay - 1u;
	if (delay != 1u)
	{
		dismount_noop();
		return;
	}
	OBJECT(object)->step++;
	scene_step++;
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
	uint16_t step_phase = 0;

	*p_count = find_nearby_rider(rider);
	step_phase = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch ((uint32_t)(int16_t)step_phase)
	{
	case 0:
		launch_object_toward_rider(step_phase, rider);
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
	uint8_t angle = 0;
	uint16_t wait = 0, x_speed = 0;
	uint32_t target_boss = 0;
	uint16_t horizontal_distance = 0;

	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	seed = generate_random_seed(seed);
	target_boss = boss_objects(seed & 3u);
	x_speed = 0x100u;
	angle = 0x40u;
	horizontal_distance = mem_read16(target_boss + 0x50u) - OBJECT(object)->x;
	wait = horizontal_distance;
	if ((int16_t)horizontal_distance < 0)
	{
		x_speed = (uint16_t)(0u - x_speed);
		angle = (uint8_t)(0u - angle);
		wait = (uint16_t)(0u - wait);
	}
	if ((uint8_t)wait == 0u)
		wait = (uint16_t)((wait & ~0xFFu) | (uint8_t)(wait + 1u));
	OBJECT(object)->wait = (uint8_t)wait;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object + 0x180u)->angle = angle;
	nearby_player = target_boss;
	probe_x_8_15 = wait;
	probe_y_0_15 = angle;
	second_probe_x_0_15 = x_speed;
}

/* Manages the rider group's advance, spawning a new group if needed, checking screen proximity, counting
   down a timer to trigger a phase transition or dismount. */
void update_rider_group_advance(uint32_t rider, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint16_t group_offset = (uint16_t)*p_group_offset;
	uint32_t sprite_nearby = 0;
	uint32_t delay = 0;
	uint8_t wait = 0;

	if (OBJECT(rider)->delay == 0u)
	{
		fetch_x_offset_0_7 = 0x78u;
		delay = 0x12Cu;
		group_offset = 0x78u;
		randomise_group_spacing(group_offset, &spacing, &delay);
		OBJECT(rider)->delay = delay;
		OBJECT(rider)->action = 2u;
		OBJECT(rider)->step = 0u;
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
				OBJECT(rider)->x_speed = 0;
				if (OBJECT(rider)->sub_step == 2u)
				{
					OBJECT(rider)->action = 5u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->animation = 6u;
					OBJECT(rider)->animation_flags = 0u;
					OBJECT(rider + 0x80u)->step = 1u;
					pick_random_wave_animation(rider);
				}
				else
				{
					OBJECT(rider)->combat &= 0xBFu;
					OBJECT(rider)->action = 1u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->animation = 0xBu;
					OBJECT(rider)->animation_flags = 0u;
					OBJECT(rider + 0x80u)->step = 0u;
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
	uint16_t horizontal_distance = 0, wait = 0, x_speed = 0;
	uint32_t boss_list_pointer = 0, boss_object = 0, count = 0, nearest_boss_x = 0;
	uint16_t boss_slot_remaining = 0;

	OBJECT(object)->step--;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	boss_list_pointer = boss_objects_ADDRESS;
	count = 3u;
	wait = 0xFFFFu;
	nearest_boss_x = 0u;
	do
	{
		boss_object = mem_read32(boss_list_pointer);
		boss_list_pointer += 4u;
		if (mem_read8(boss_object + 0x20u) == 0xEAu && mem_read8(boss_object + 2u) != 0u)
		{
			horizontal_distance = (uint16_t)(mem_read16(boss_object + 0x50u) - OBJECT(object)->x);
			direction = (uint16_t)horizontal_distance;
			probe_tile_number_8_15 = direction;
			if ((int16_t)horizontal_distance < 0)
				horizontal_distance = (uint16_t)(0u - horizontal_distance);
			if (horizontal_distance < wait)
			{
				wait = (uint16_t)horizontal_distance;
				nearest_boss_x = direction;
			}
		}
		boss_slot_remaining = count - 1u;
		count = boss_slot_remaining;
	} while (boss_slot_remaining != 0xFFFFu);
	x_speed = 0x100u;
	count = (count & ~0xFFu) | 0x40u;
	if ((int16_t)nearest_boss_x < 0)
	{
		x_speed = (uint16_t)(0u - x_speed);
		count = (count & ~0xFFu) | (uint8_t)(0u - count);
	}
	if ((uint8_t)wait == 0u)
		wait = (uint16_t)((wait & ~0xFFu) | (uint8_t)(wait + 1u));
	OBJECT(object)->wait = (uint8_t)wait;
	OBJECT(object)->x_speed = x_speed;
	OBJECT(object)->angle = count;
	OBJECT(object + 0x80u)->angle = count;
	OBJECT(object + 0x100u)->angle = count;
	OBJECT(object + 0x180u)->angle = count;
	nearby_player = boss_list_pointer;
	script_arguments = boss_object;
	probe_x_8_15 = count;
	probe_y_0_15 = wait;
	second_probe_x_0_15 = x_speed;
	ground_distance_0_7 = nearest_boss_x;
	*p_count = count;
	*p_direction = (*p_direction & 0xFFFF0000u) | direction;
	*p_nearest_boss_x = nearest_boss_x;
}

/* Activates the boss's walk state by setting animation frames, clearing movement flags, positioning the
   sprite, and advancing the state counter. */
void activate_boss_walk_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		OBJECT(object + 0x180u)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->y_fixed = OBJECT(object)->y_fixed;
		OBJECT(object + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(object + 0x80u)->link &= 0xFFFFu;
		OBJECT(object + 0x80u)->y_acceleration = -0x40;
		OBJECT(object + 0x80u)->y_speed = 0x240;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object + 0x180u)->animation_flags &= ~4u;
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFu) | 0x640000u;
		OBJECT(object)->step++;
	}
}

/* Advances the rider's horizontal scroll, accumulates the sub-pixel fraction, clamps the position to
   zero, and stops the rider when it reaches the stage end. */
uint32_t advance_rider_frame(uint32_t rider)
{
	uint32_t y = 0;
	uint32_t x_fixed_accumulated = 0, link_accumulated = 0;

	x_fixed_accumulated = OBJECT(rider)->x_fixed + 0x20000u;
	OBJECT(rider)->x_fraction = x_fixed_accumulated;
	OBJECT(rider)->x = x_fixed_accumulated >> 16;
	OBJECT(rider + 0x80u)->y -= 4u;
	OBJECT(rider + 0x80u)->y_speed += OBJECT(rider + 0x80u)->y_acceleration;
	y = (uint32_t)OBJECT(rider + 0x80u)->y_speed << 8;
	link_accumulated = OBJECT(rider + 0x80u)->link + y;
	OBJECT(rider + 0x80u)->link = (OBJECT(rider + 0x80u)->link & 0xFFFF0000u) | (link_accumulated & 0xFFFFu);
	OBJECT(rider + 0x80u)->link = (OBJECT(rider + 0x80u)->link & 0xFFFFu) | ((link_accumulated >> 16 & 0xFFFFu) << 16u);
	if ((int32_t)link_accumulated < 0)
	{
		OBJECT(rider + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(rider + 0x80u)->link &= 0xFFFFu;
	}
	y = (y & ~0xFFFFu) | OBJECT(rider + 0x80u)->y;
	y = (y & ~0xFFFFu) | (uint16_t)(y + (uint16_t)(OBJECT(rider + 0x80u)->link >> 16u));
	OBJECT(rider)->y = y;
	y = (y & ~0xFFFFu) | (uint16_t)(OBJECT(rider)->link >> 16u);
	if (OBJECT(rider + 0x80u)->y <= (uint16_t)y)
	{
		OBJECT(rider)->y = y;
		OBJECT(rider + 0x80u)->y_acceleration = 0;
		OBJECT(rider + 0x80u)->y_speed = 0;
		OBJECT(rider + 0x80u)->link &= 0xFFFF0000u;
		OBJECT(rider + 0x80u)->link &= 0xFFFFu;
		OBJECT(rider + 0x80u)->y_fraction = 0u;
		OBJECT(rider + 0x80u)->y = 0u;
		OBJECT(rider)->x_speed = 0x200;
		OBJECT(rider)->y_speed = -0x400;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		OBJECT(rider)->step++;
	}
	probe_x_8_15 = y;
	return y;
}

/* Stops the rider's movement when the active flag is set, clears the flag on all four sprite layers, and
   increments the frame counter. */
void stop_rider_movement(uint32_t rider)
{
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_speed = 0;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		OBJECT(rider)->combat |= 0x40u;
		OBJECT(rider)->step++;
	}
}

/* Launches the rider into a jump, setting the jump state, facing direction based on travel, and sprite
   animation frames. */
void start_rider_jump(uint32_t rider)
{
	uint8_t angle = 0;

	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		return;
	OBJECT(rider)->link = (OBJECT(rider)->link & 0xFFFFFF00u) | 0x1u;
	OBJECT(rider)->wait = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	angle = 0x40u;
	if (OBJECT(rider)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(rider)->angle = angle;
	OBJECT(rider + 0x80u)->angle = angle;
	OBJECT(rider + 0x100u)->angle = angle;
	OBJECT(rider + 0x180u)->angle = angle;
	OBJECT(rider)->action = 5u;
	OBJECT(rider)->step = 0u;
	OBJECT(rider)->animation = 6u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->contact_mask &= 0xDFu;
	OBJECT(rider)->contact_mask |= 0x10u;
}

/* Scans three candidate riders to find one within close horizontal range, returning its table entry or
   clearing the nearby flag if none is found. */
uint32_t find_nearby_rider(uint32_t rider)
{
	uint16_t horizontal_distance = 0;
	uint32_t candidate_rider_object = 0, candidate_table_base = 0, count = 0;
	uint16_t candidate_rider_x = 0, rider_x_with_offset = 0, remaining_candidates = 0;

	candidate_table_base = boss_objects_ADDRESS;
	count = 3u;
	for (;;)
	{
		candidate_rider_object = mem_read32(candidate_table_base);
		candidate_table_base += 4u;
		if (mem_read8(candidate_rider_object + 0x20u) == 0xEAu && mem_read8(candidate_rider_object + 2u) != 0u)
		{
			candidate_rider_x = mem_read16(candidate_rider_object + 0x50u);
			rider_x_with_offset = OBJECT(rider)->x + 8u;
			horizontal_distance = (uint16_t)(rider_x_with_offset - candidate_rider_x);
			probe_y_0_15 = horizontal_distance;
			if (candidate_rider_x <= rider_x_with_offset && horizontal_distance < 0x20u)
				break;
		}
		remaining_candidates = count - 1u;
		count = remaining_candidates;
		if (remaining_candidates == 0xFFFFu)
		{
			OBJECT(rider)->combat |= 0x40u;
			nearby_player = candidate_table_base;
			script_arguments = candidate_rider_object;
			probe_x_8_15 = count;
			return count;
		}
	}
	OBJECT(rider)->combat &= 0xBFu;
	nearby_player = candidate_table_base;
	script_arguments = candidate_rider_object;
	probe_x_8_15 = count;
	return count;
}

/* Sets the active flag on the rider's sub-objects, spawns its follow-up group, and resets its
   animations. */
void activate_rider_group(uint32_t *p_direction_byte, uint32_t *p_speed_byte, uint32_t *p_sprite_index, uint32_t *p_sprite_attributes, uint32_t *p_source_data, uint32_t *p_object_slot)
{
	uint32_t horse_rider = 0, ignored = 0;

	if (OBJECT(nearby_player)->flags == 0u)
		return;
	horse_rider = nearby_player;
	OBJECT(nearby_player)->flags |= 0x80u;
	OBJECT(nearby_player + 0x80u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x100u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x180u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x200u)->flags |= 0x80u;
	OBJECT(nearby_player + 0x280u)->flags |= 0x80u;
	horse_rider_spawn_followup_group(horse_rider, p_direction_byte, p_speed_byte, p_sprite_index, p_sprite_attributes, p_source_data, p_object_slot, &ignored);
	horse_rider_reset_animations(horse_rider);
}

/* Decrements the enemy's timer byte, and when it reaches one, increments a counter and a global tally. */
void decrement_enemy_timer(uint32_t enemy)
{
	uint8_t delay_byte = 0;

	delay_byte = OBJECT(enemy)->delay_byte;
	OBJECT(enemy)->delay_byte = delay_byte - 1u;
	if (delay_byte == 1u)
	{
		OBJECT(enemy)->step++;
		scene_step++;
	}
}

/* Empty handler for an enemy type that does nothing each frame. */
void skip_rider_state_step(void)
{
}

/* Updates the rider enemy's map direction then dispatches on its state to set walk direction, check
   ground landing, check platform snap, or force idle. */
void update_rider_enemy_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_walk_speed, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t walk_speed = *p_walk_speed;
	uint32_t collision_distance = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	walk_speed = (walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_distance, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 0:
		walk_speed = set_enemy_walk_direction(enemy);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		walk_speed = (walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
		check_enemy_ground_landing(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_distance, p_target_slot);
		break;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		walk_speed = (walk_speed & ~0xFFFFu) | (probe_y_0_15 & 0xFFFFu);
		check_enemy_platform_snap(x_position, (uint16_t)walk_speed, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_distance, p_target_slot);
		break;
	case 3:
		force_player_idle_state(enemy);
		break;
	}
	*p_walk_speed = walk_speed;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (collision_distance & 0xFFFFu);
}

/* Sets the enemy's facing direction and speed based on its screen position, and resets several movement
   fields. */
uint32_t set_enemy_walk_direction(uint32_t enemy)
{
	uint16_t x_speed = 0;
	uint32_t mirrored = 0;

	OBJECT(enemy)->combat &= 0x3Fu;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0xEu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	mirrored = 1u;
	x_speed = 0x180u;
	if (OBJECT(enemy)->x >= 0x100u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		mirrored = (uint8_t)(mirrored - 1u);
	}
	OBJECT(enemy)->x_speed = x_speed;
	OBJECT(enemy)->mirrored = mirrored;
	OBJECT(enemy)->y_speed = 0x600;
	OBJECT(enemy)->y_acceleration = -0x40;
	probe_x_8_15 = x_speed;
	probe_y_0_15 = mirrored;
	return mirrored;
}

/* Stops the enemy at the screen edge, then checks ground collision when falling and lands the enemy on
   the surface. */
void check_enemy_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	stop_enemy_at_screen_edge(enemy);
	if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
	}
	else if (OBJECT(enemy)->y_speed < 0)
	{
		clamp_object_y_position(enemy);
		tile_line = (uint16_t)x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->step++;
			OBJECT(enemy)->y_speed = 0x300;
			OBJECT(enemy)->y_acceleration = -0x40;
			OBJECT(enemy)->animation_flags &= ~4u;
			OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Checks the falling enemy's collision with the platform below and snaps the enemy onto it, clearing all
   velocities. */
void check_enemy_platform_snap(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if (OBJECT(enemy)->y_speed < 0)
	{
		clamp_object_y_position(enemy);
		tile_line = (uint16_t)x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = (uint16_t)(y_position + 0x10u);
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->y += 0x10u;
			OBJECT(enemy)->step++;
			clear_object_velocities(enemy);
			OBJECT(enemy)->animation_flags &= ~4u;
			OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x180u)->animation_flags &= ~4u;
			OBJECT(enemy + 0x200u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Resets the player to idle state when the player's state flags have bit 2 set, by clearing animation
   state, restoring the screen position, and resetting movement flags. */
void force_player_idle_state(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->combat |= 0x40u;
	OBJECT(player)->state = 2u;
	OBJECT(player)->health = OBJECT(player)->start_health;
	OBJECT(player + 0x80u)->link = (OBJECT(player + 0x80u)->link & 0xFFFFFF00u) | 0x1u;
	boss_death_cleanup = 0u;
	boss_defeated = 0u;
	reset_player_to_idle(player);
}

/* Stops the enemy's horizontal movement when it reaches the edge of the screen on either side. */
void stop_enemy_at_screen_edge(uint32_t enemy)
{
	if (OBJECT(enemy)->x < 0x80u)
	{
		if (OBJECT(enemy)->x_speed >= 0)
			return;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		return;
	}
	if (OBJECT(enemy)->x < 0x180u || OBJECT(enemy)->x_speed < 0)
		return;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
}

/* Checks whether the object is near any of four fixed screen positions in sprite RAM, returning the
   first one found or zero if none match. */
uint32_t check_screen_proximity_four(uint32_t object)
{
	uint32_t carry = 0;
	uint32_t other_object = 0;

	nearby_player = SPRITE_RAM + 0x1C80u;
	other_object = SPRITE_RAM + 0x1C80u;
	carry = check_object_screen_proximity(object, other_object);
	if (carry == 0u)
	{
		nearby_player = SPRITE_RAM + 0x1F80u;
		other_object = SPRITE_RAM + 0x1F80u;
		carry = check_object_screen_proximity(object, other_object);
		if (carry == 0u)
		{
			nearby_player = SPRITE_RAM + 0x2280u;
			other_object = SPRITE_RAM + 0x2280u;
			carry = check_object_screen_proximity(object, other_object);
			if (carry == 0u)
			{
				nearby_player = SPRITE_RAM + 0x2580u;
				other_object = SPRITE_RAM + 0x2580u;
				return check_object_screen_proximity(object, other_object);
			}
		}
	}
	return carry;
}

/* Checks whether one object is within a small screen-distance of another by comparing their screen
   coordinates, returning whether it is close. */
uint32_t check_object_screen_proximity(uint32_t object, uint32_t other_object)
{
	uint32_t carry = 0;
	uint16_t screen_distance = 0;

	screen_distance = (uint16_t)(OBJECT(object)->y - OBJECT(other_object)->y + 0x28u);
	carry = screen_distance < 0x51u;
	if (screen_distance < 0x51u)
	{
		screen_distance = (uint16_t)(OBJECT(object)->x - OBJECT(other_object)->x + 0x28u);
		carry = screen_distance < 0x51u;
	}
	probe_x_8_15 = screen_distance;
	return carry;
}

/* Scans the sprite RAM for an unused slot near the given object's screen position and, if found, marks
   it and advances the object's counter. */
uint32_t find_nearby_sprite_slot(uint32_t object)
{
	uint32_t carry = 0;
	uint16_t x_distance = 0, y_distance = 0;
	uint32_t object_2 = 0;

	object_2 = SPRITE_RAM + 0x2880u;
	for (;;)
	{
		if (OBJECT(object_2)->flags != 0u)
		{
			x_distance = (uint16_t)(OBJECT(object_2)->x - OBJECT(object)->box_x + 0x38u);
			probe_x_8_15 = x_distance;
			if (x_distance < 0x70u)
			{
				y_distance = (uint16_t)(OBJECT(object_2)->y - OBJECT(object)->box_y + 0x38u);
				probe_y_0_15 = y_distance;
				if (y_distance < 0x70u)
					break;
			}
		}
		object_2 += 0x80u;
		carry = object_2 < SPRITE_RAM + 0x3880u;
		if (object_2 >= SPRITE_RAM + 0x3880u)
		{
			nearby_player = object_2;
			return carry;
		}
	}
	OBJECT(object)->link &= 0xFFFFFFu;
	if (y_distance >= 0x38u)
		OBJECT(object)->link = (OBJECT(object)->link & 0xFFFFFFu) | (((uint8_t)(OBJECT(object)->link >> 24u) + 1u & 0xFFu) << 24u);
	carry = 1u;
	nearby_player = object_2;
	return carry;
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to check ground ahead or run
   the idle state machine. */
void mounted_ground_walk_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_ground_ahead_for_flip_enemy((uint16_t)x_position, y_position_2, *p_tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_idle_state_dispatch(enemy, &x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for ground ahead of an enemy, flips the enemy's facing direction when no ground is found or
   advances its position and animation counter when ground exists. */
void check_ground_ahead_for_flip_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Dispatches the mounted enemy's idle state by reading its state byte, calling the appropriate reset,
   shoot, window-facing, or hurt handler. */
void mounted_idle_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t direction = *p_direction;
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_step_index)
	{
	case 0:
		reset_sprite_after_rank_change(enemy);
		break;
	case 4:
		mounted_shoot_advance(sub_step_index, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 8:
		update_group_window_facing_on_tick(enemy, &y_distance, &direction);
		break;
	case 12:
		tick_mounted_shoot_anim(enemy);
		break;
	case 16:
		handle_sprite_state_transitions(enemy);
		break;
	case 20:
		transition_to_wanted_state(enemy);
		break;
	case 24:
		enemy_clear_hurt_state(enemy);
		break;
	case 28:
		mounted_aim_step(sub_step_index, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 32:
		set_group_window_facing_state(enemy, &y_distance, &direction);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Resets the object's timer, sets its rank-pair sprite, and advances the frame counter. */
void reset_sprite_after_rank_change(uint32_t object)
{
	OBJECT(object)->table = 0x156CCu;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->sub_step++;
}

/* Counts down the mounted enemy's shoot timer and on expiry advances its shooting animation, or resets
   the frame if the sprite is gone. */
void mounted_shoot_advance(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint8_t angle = 0;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(enemy)->sub_step = 0u;
		else
		{
			angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
			OBJECT(enemy)->angle = angle;
			OBJECT(enemy + 0x80u)->angle = angle;
			OBJECT(enemy + 0x100u)->angle = angle;
			OBJECT(enemy)->animation = 0x19u;
			OBJECT(enemy)->animation_flags = 0u;
			OBJECT(enemy)->action_time_byte = 0x10u;
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Decrements the group's window timer and when it reaches one, looks up the sprite facing toward the
   target and either clears the window counter or enters the window-facing state. */
void update_group_window_facing_on_tick(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;
	uint32_t direction_result = *p_direction_result;
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, sprite_object = 0, target_object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(group_object)->action_time_byte;
	OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		sprite_object = group_object;
		lookup_sprite_table(sprite_object, &ignored, &target_object, &zero);
		compute_sprite_facing_from_offset(group_object, sprite_object, target_object, &speed, &direction_result, &ignored);
		check_group_in_window(group_object, &direction_result, &ignored, &inside_window);
		if (inside_window == 0u)
			OBJECT(group_object)->sub_step = 0u;
		else
		{
			OBJECT(group_object)->sub_step++;
			aim_angle = OBJECT(group_object)->aim_angle;
			OBJECT(group_object)->angle = aim_angle;
			OBJECT(group_object + 0x80u)->angle = aim_angle;
			OBJECT(group_object + 0x100u)->angle = aim_angle;
			OBJECT(group_object)->animation = 0x19u;
			OBJECT(group_object)->animation_flags = 0u;
		}
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_direction_result = (*p_direction_result & 0xFFFF0000u) | (direction_result & 0xFFFFu);
}

/* Advances the mounted-shooting animation frame and keeps the shooting flag set for this object. */
void tick_mounted_shoot_anim(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Steps the object through its state machine, transitioning to the wanted-poster state or advancing to
   the next frame. */
void handle_sprite_state_transitions(uint32_t object)
{
	uint8_t saved_object_flags = 0, saved_object_flags_again = 0, saved_transition_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	saved_object_flags_again = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags_again & ~1u;
	if ((saved_object_flags_again & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	saved_transition_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_transition_flags & 0xEFu;
	if ((saved_transition_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* Switches the object to the wanted-poster state when the wanted-poster flag is already set. */
void transition_to_wanted_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Clears the enemy's hurt or knocked-down state when the corresponding flag is set. */
void enemy_clear_hurt_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->sub_step = 0u;
}

/* Counts down the mounted enemy's aim timer and on expiry resets the frame to state six with action type
   ten. */
void mounted_aim_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
		{
			OBJECT(enemy)->sub_step = 6u;
			OBJECT(enemy)->animation = 0xAu;
			OBJECT(enemy)->animation_flags = 0u;
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Looks up the sprite facing toward the target and sets the group's window-facing state, either exiting
   or entering the window-facing animation. */
void set_group_window_facing_state(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, graphic_entry = 0, heading = 0, ignored = 0, velocity = 0;

	enemy_object = group_object;
	lookup_sprite_table(enemy_object, &ignored, &graphic_entry, &zero);
	compute_sprite_facing_from_offset(group_object, enemy_object, graphic_entry, &velocity, &heading, &ignored);
	check_group_in_window(group_object, &heading, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(group_object)->sub_step = 6u;
		OBJECT(group_object)->animation = 0xAu;
		OBJECT(group_object)->animation_flags = 0u;
	}
	else
	{
		aim_angle = OBJECT(group_object)->aim_angle;
		OBJECT(group_object)->angle = aim_angle;
		OBJECT(group_object + 0x80u)->angle = aim_angle;
		OBJECT(group_object + 0x100u)->angle = aim_angle;
		OBJECT(group_object)->animation = 0x19u;
		OBJECT(group_object)->animation_flags = 0u;
		OBJECT(group_object)->sub_step = 3u;
	}
	*p_speed = (*p_speed & 0xFFFF0000u) | (velocity & 0xFFFFu);
	*p_direction_result = (*p_direction_result & 0xFFFF0000u) | (heading & 0xFFFFu);
}

/* Checks whether the mounted enemy has transitioned and dispatches to the platform snap, active step, or
   spawn init handler based on its state byte. */
void update_mounted_state(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)OBJECT(mounted_enemy)->step)
		{
		case 0:
			mounted_platform_snap_handler((uint16_t)*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_step_active_state(mounted_enemy, p_x_position, p_tile_line, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			mounted_init_spawn_state((uint16_t)*p_x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Refreshes sprite visibility, advances the enemy's sub-state, resets its state and animation fields,
   then checks for a ground platform to snap onto. */
void mounted_platform_snap_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, platform_y_position = 0;

	refresh_sprite_visibility(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->animation = 0x18u;
	OBJECT(enemy)->animation_flags = 0u;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &platform_y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (platform_y_position & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted enemy's position and, on hitting tile type eleven or
   twelve, snaps the enemy onto the platform and adjusts its facing flags. */
void mounted_check_ground_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, target_slot = 0, y_position_2 = 0;
	uint32_t fixed_point_x = 0, fixed_point_y = 0;

	adjusted_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &adjusted_x, &y_position_2, &target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
		{
			OBJECT(enemy)->contact_mask &= 0xCFu;
			OBJECT(enemy)->contact_mask |= 0x20u;
			OBJECT(enemy)->draw_order = 8u;
			OBJECT(enemy + 0x80u)->draw_order = 8u;
			OBJECT(enemy + 0x100u)->draw_order = 8u;
			fixed_point_x = OBJECT(enemy)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
			OBJECT(enemy)->x_fraction = fixed_point_x;
			OBJECT(enemy)->x = fixed_point_x >> 16;
			fixed_point_y = OBJECT(enemy)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
			OBJECT(enemy)->y_fraction = fixed_point_y;
			OBJECT(enemy)->y = fixed_point_y >> 16;
		}
		else if ((uint8_t)probe_tile_kind_0_15 == 0xCu)
		{
			OBJECT(enemy)->contact_mask &= 0xCFu;
			OBJECT(enemy)->contact_mask |= 0x10u;
			OBJECT(enemy)->draw_order = 0x20u;
			OBJECT(enemy + 0x80u)->draw_order = 0x20u;
			OBJECT(enemy + 0x100u)->draw_order = 0x20u;
			fixed_point_x = OBJECT(enemy)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
			OBJECT(enemy)->x_fraction = fixed_point_x;
			OBJECT(enemy)->x = fixed_point_x >> 16;
			fixed_point_y = OBJECT(enemy)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
			OBJECT(enemy)->y_fraction = fixed_point_y;
			OBJECT(enemy)->y = fixed_point_y >> 16;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Checks the ground platform, then dispatches the mounted enemy's active sub-state (shoot, walk, hurt,
   or facing) and returns the adjusted x position. */
void mounted_step_active_state(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint16_t sub_step_index = 0, y_position = 0;
	uint32_t adjusted_x_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	mounted_check_ground_platform((uint16_t)x_position, y_position, *p_y_position, enemy, p_tile_line, p_y_distance, &adjusted_x_position, p_target_slot);
	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_step_index)
	{
	case 0:
		adjusted_x_position = enter_mounted_shoot_state(adjusted_x_position, enemy);
		break;
	case 4:
		mounted_walk_cycle(sub_step_index, enemy, &x_position, p_y_position, p_tile_line, p_y_distance, &adjusted_x_position);
		break;
	case 8:
		mounted_walk_step(enemy, p_y_distance, &adjusted_x_position);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		enemy_update_hurt_timer(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		enemy_set_facing_right(enemy);
		break;
	}
	*p_x_position = x_position;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x_position & 0xFFFFu);
}

/* Checks the ground platform for a spawning mounted enemy, sets its sound and sub-state to one, and
   returns the adjusted x position. */
void mounted_init_spawn_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t adjusted_x = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	mounted_check_ground_platform(x_position, y_position, tile_number, enemy, p_tile_line, p_y_distance, &adjusted_x, p_target_slot);
	OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->step = 1u;
	OBJECT(enemy)->sub_step = 1u;
	OBJECT(enemy)->wait = 0u;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* When the object is in the shoot window, enters the mounted-shooting state by selecting the animation
   table and clearing the shooting flag. */
uint32_t enter_mounted_shoot_state(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	if (second_loop != 0u || stage_number != 0u || layer_a_progress > 0x600u)
	{
		OBJECT(object)->table = 0x15694u;
		if ((OBJECT(object)->flags & 0x20u) != 0u)
			OBJECT(object)->table = 0x156B0u;
	}
	else
		OBJECT(object)->table = 0x156E8u;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->wait = 0u;
	OBJECT(object)->sub_step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	return x_position;
}

/* Steps the mounted enemy's walk animation on a two-phase timer, setting facing right and resetting the
   state counter when the sprite disappears. */
void mounted_walk_cycle(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(enemy)->wait == 0u)
	{
		OBJECT(enemy)->action_time_byte--;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
			enemy_set_facing_right(enemy);
		else
			OBJECT(enemy)->sub_step++;
	}
	else
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(enemy)->action_time_byte--;
			compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
			if (OBJECT(object)->mode == 0u)
				enemy_set_facing_right(enemy);
			else
				OBJECT(enemy)->sub_step++;
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted enemy's walk animation, turning to face the player when outside the shoot window. */
void mounted_walk_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, facing_x = 0, facing_y = 0, ignored = 0, sprite_offset = 0;
	uint8_t action_time_byte = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, &facing_x, &facing_y, &ignored);
	aim_angle = OBJECT(enemy)->aim_angle;
	OBJECT(enemy)->angle = aim_angle;
	OBJECT(enemy + 0x80u)->angle = aim_angle;
	OBJECT(enemy + 0x100u)->angle = aim_angle;
	OBJECT(enemy)->animation = 0x19u;
	OBJECT(enemy)->animation_flags = 0u;
	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte > 1u)
		OBJECT(enemy)->sub_step--;
	else
	{
		check_group_in_window(enemy, &facing_y, &ignored, &inside_window);
		if (inside_window == 0u)
			enemy_set_facing_right(enemy);
		else
			OBJECT(enemy)->sub_step++;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (facing_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (facing_y & 0xFFFFu);
}

/* Advances the mounted-shooting animation frame and keeps the shooting flag set for this object. */
void advance_shoot_timer(uint32_t object)
{
	advance_mounted_shoot_timer(object);
}

/* Counts down the enemy's hurt timer, clearing knockdown and invisible flags when it expires, and may
   trigger a rank-pair sound and state transition. */
void enemy_update_hurt_timer(uint32_t enemy)
{
	uint8_t saved_flags = 0, saved_knockdown_flags = 0, saved_knockdown_and_hurt_flags = 0;

	saved_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_flags & ~2u;
	if ((saved_flags & 2u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		return;
	}
	saved_knockdown_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_knockdown_flags & ~1u;
	if ((saved_knockdown_flags & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	saved_knockdown_and_hurt_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_knockdown_and_hurt_flags & 0xEFu;
	if ((saved_knockdown_and_hurt_flags & 0x10u) != 0u)
	{
		OBJECT(enemy)->sub_step = 1u;
		OBJECT(enemy)->wait = 0x10u;
		OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->sub_step++;
}

/* Forces the enemy into the knocked-down hurt state when the flag at offset 0x16 is set. */
void enemy_force_hurt_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
		OBJECT(enemy)->sub_step = 6u;
}

/* Sets the enemy's facing direction to right and resets its state counter to zero. */
void enemy_set_facing_right(uint32_t enemy)
{
	OBJECT(enemy)->step = 2u;
	OBJECT(enemy)->sub_step = 0u;
}

/* Updates the mounted enemy's map animations and dispatches to the platform snap, walk state, or shoot
   state handler based on its state byte. */
void update_mounted_walk_cycle(uint32_t mounted_enemy, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t step_offset = 0, y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(mounted_enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(mounted_enemy)->step << 2);
		switch ((uint32_t)(int16_t)step_offset)
		{
		case 0:
			mounted_platform_snap_handler((uint16_t)x_position, *p_tile_line, mounted_enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 4:
			mounted_walk_state_dispatch(mounted_enemy, &x_position, p_tile_line, p_collision_tile, p_y_distance, &y_position);
			break;
		case 8:
			init_mounted_shoot_state(step_offset, mounted_enemy);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches the mounted enemy's walk state by reading its state byte, calling the appropriate
   walk-cycle, shoot, hurt, or facing-right handler. */
void mounted_walk_state_dispatch(uint32_t enemy, uint32_t *p_player_x, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t direction = *p_direction;
	uint16_t walk_cycle_step = 0;

	walk_cycle_step = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)walk_cycle_step)
	{
	case 4:
		mounted_walk_cycle(walk_cycle_step, enemy, p_player_x, p_tile_number, p_tile_line, &y_distance, &direction);
		break;
	case 8:
		mounted_walk_step(enemy, &y_distance, &direction);
		break;
	case 12:
		advance_shoot_timer(enemy);
		break;
	case 16:
		enemy_update_hurt_timer(enemy);
		break;
	case 20:
		enemy_force_hurt_state(enemy);
		break;
	case 24:
		enemy_set_facing_right(enemy);
		break;
	case 0:
		direction = mounted_enter_shoot_state(direction, enemy);
		break;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Initializes the mounted-shooting state by setting direction, clearing timers, and generating a random
   animation frame delay. */
void init_mounted_shoot_state(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | 0x40u;
	if ((int8_t)OBJECT(object)->angle < 0)
		flags = (flags & ~0xFFu) | (uint8_t)(0u - flags);
	OBJECT(object)->angle = flags;
	OBJECT(object + 0x80u)->angle = flags;
	OBJECT(object + 0x100u)->angle = flags;
	flags = generate_random_seed(flags);
	OBJECT(object)->wait = ((uint8_t)flags >> 2) + 0x40u;
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->action_time = 0u;
}

/* Sets the facing direction based on the player's position and enters the mounted shooting state. */
uint32_t mounted_enter_shoot_state(uint32_t x_position, uint32_t enemy)
{
	uint8_t angle = 0;

	angle = 0x40u;
	if (OBJECT(enemy)->x >= 0x100u)
		angle = (uint8_t)(0u - angle);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->animation_flags |= 1u;
	OBJECT(enemy + 0x80u)->animation_flags |= 1u;
	OBJECT(enemy + 0x100u)->animation_flags |= 1u;
	return enter_mounted_shoot_state(x_position, enemy);
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to walk with collision, shoot
   with collision stepping, or check sprite collision. */
void mounted_walk_shoot_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			mounted_walk_collision_check((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			mounted_check_collision_and_step(enemy, &x_position, &tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			mounted_check_sprite_collision((uint16_t)x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision during the mounted enemy's walk, flipping direction when nothing is
   found or applying the platform offset and resetting to idle state on contact. */
void mounted_walk_collision_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, y_position_2 = 0;

	adjusted_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = adjusted_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &tile_line, p_y_distance, &adjusted_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, enemy, *p_target_slot);
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0x18u;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_tile_line = tile_line;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Checks the mounted enemy for a sprite collision, flips it away when clear or applies the offset and
   steps its mounted-shoot state machine when hit. */
void mounted_check_collision_and_step(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint16_t shoot_sub_step = 0;
	uint32_t computed_x_position = 0, y_position = 0;

	computed_x_position = (uint16_t)((*p_position_flags & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = computed_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, enemy, 0u, &collision_tile, p_y_distance, &computed_x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, enemy, *p_target_slot);
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		shoot_sub_step = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
		switch ((uint32_t)(int16_t)shoot_sub_step)
		{
		case 0:
			enemy_set_sound_and_advance(enemy);
			break;
		case 4:
			mounted_shoot_cycle_step(shoot_sub_step, enemy, p_position_flags, p_tile_number, &collision_tile, p_y_distance, &computed_x_position);
			break;
		case 8:
			mounted_shoot_step(enemy, p_y_distance, &computed_x_position);
			break;
		case 12:
			advance_mounted_shoot_timer(enemy);
			break;
		case 16:
			handle_mounted_shoot_release(enemy);
			break;
		case 20:
			force_mounted_shoot_cancel(enemy);
			break;
		case 24:
			advance_mounted_shoot_frame(shoot_sub_step, enemy);
			break;
		case 28:
			mounted_aim_cycle_step(shoot_sub_step, enemy, p_position_flags, p_tile_number, &collision_tile, p_y_distance, &computed_x_position);
			break;
		case 32:
			mounted_draw_weapon_step(enemy, p_y_distance, &computed_x_position);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (computed_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted enemy's position, flips its facing on a miss, or applies
   the offset and transitions its state on a hit. */
void mounted_check_sprite_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t collision_x_position = 0, y_position_2 = 0;

	collision_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &tile_line, p_y_distance, &collision_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, enemy, *p_target_slot);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 3:
			y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_rider_landing_surface(x_position, y_position, y_low, tile_number, enemy, &tile_line, p_y_distance, &collision_x_position, p_target_slot);
			break;
		case 1:
			set_object_state_facing_right(enemy);
			break;
		case 2:
			set_object_state_facing_left(enemy);
			break;
		case 4:
			set_object_state_two(enemy);
			break;
		case 5:
			set_object_state_seventeen(enemy);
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
		case 15:
			set_object_state_one(enemy);
			break;
		case 8:
			set_object_state_38(enemy);
			break;
		}
	}
	*p_tile_line = tile_line;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Sets the enemy's object type to 7 and flips the facing direction of the enemy and its shadow sprites. */
void enemy_set_flip_direction(uint32_t enemy)
{
	uint8_t angle = 0;

	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
}

/* Selects a sound command based on game state and enemy position, plays it, and advances the enemy's
   state counter. */
void enemy_set_sound_and_advance(uint32_t enemy)
{
	if (second_loop != 0u || stage_number != 0u || layer_a_progress > 0x600u)
	{
		OBJECT(enemy)->table = 0x15694u;
		if (OBJECT(enemy)->kind != 6u)
			OBJECT(enemy)->table = 0x156CCu;
	}
	else
		OBJECT(enemy)->table = 0x15704u;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
	OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->sub_step++;
}

/* Counts down the mounted enemy's shoot-cycle timer and on expiry cycles to the next shooting frame. */
void mounted_shoot_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
			cycle_mounted_shoot_frame(flags, enemy);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted shooting animation, cycling frames or turning to face the player when outside the
   shoot window. */
void mounted_shoot_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_base_address = 0, sprite_frame_index = 0, sprite_x_offset = 0, sprite_y_offset = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &sprite_base_address, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_base_address, &sprite_x_offset, &sprite_y_offset, &sprite_frame_index);
	check_group_in_window(enemy, &sprite_y_offset, &sprite_frame_index, &inside_window);
	if (inside_window == 0u)
		cycle_mounted_shoot_frame(sprite_frame_index, enemy);
	else
	{
		OBJECT(enemy)->sub_step++;
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (sprite_x_offset & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (sprite_y_offset & 0xFFFFu);
}

/* While the object is in mounted-shooting state, advances its animation frame and keeps the shooting
   flag set. */
void advance_mounted_shoot_timer(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Handles the mounted shooting release: if the shoot-hold bit is set, enters the dismount state;
   otherwise clears the shooting flag and advances the animation frame or enters the next state. */
void handle_mounted_shoot_release(uint32_t object)
{
	uint8_t prev_flags = 0, shooting_flag = 0, dismount_request = 0;

	prev_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = prev_flags & ~2u;
	if ((prev_flags & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Au;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	shooting_flag = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = shooting_flag & ~1u;
	if ((shooting_flag & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	dismount_request = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = dismount_request & 0xEFu;
	if ((dismount_request & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* Forces the mounted shooting state to cancel immediately, entering the dismount state and clearing the
   shooting flag. */
void force_mounted_shoot_cancel(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Au;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Advances the mounted-shooting animation frame when the object's shooting flag is set. */
void advance_mounted_shoot_frame(uint16_t direction, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	cycle_mounted_shoot_frame(direction, object);
}

/* Advances the mounted-shooting animation to the next frame by cycling the direction byte and generating
   a new random delay. */
void cycle_mounted_shoot_frame(uint32_t flags, uint32_t object)
{
	flags = (flags & ~0xFFu) | OBJECT(object)->angle;
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	OBJECT(object)->angle = flags;
	OBJECT(object + 0x80u)->angle = flags;
	OBJECT(object + 0x100u)->angle = flags;
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	flags = generate_random_seed(flags);
	OBJECT(object)->wait = ((uint8_t)flags >> 2) + 0x20u;
}

/* Counts down the mounted enemy's aim-cycle timer and on expiry resets the frame to state six with
   action type twenty-six. */
void mounted_aim_cycle_step(uint32_t flags, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &flags, &object);
		if (OBJECT(object)->mode == 0u)
		{
			OBJECT(enemy)->sub_step = 6u;
			OBJECT(enemy)->animation = 0x1Au;
			OBJECT(enemy)->animation_flags = 0u;
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted draw-weapon animation, switching between forward and backward facing states based on
   the shoot window. */
void mounted_draw_weapon_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, ignored = 0, sprite_offset = 0, sprite_x_position = 0, sprite_y_position = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, &sprite_x_position, &sprite_y_position, &ignored);
	check_group_in_window(enemy, &sprite_y_position, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Au;
		OBJECT(enemy)->animation_flags = 0u;
	}
	else
	{
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation = 0x19u;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->sub_step = 3u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (sprite_x_position & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (sprite_y_position & 0xFFFFu);
}

/* Updates the first mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, step the first state machine, or count down the shoot timer. */
void mounted_horse_update_first(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t y_distance = *p_y_distance;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			init_enemy_appearance(enemy);
			break;
		case 1:
			mounted_horse_state_step_first(enemy, p_x_position, p_y_position, p_tile_line, &adjusted_x, &y_distance);
			break;
		case 2:
			update_mounted_shoot_countdown(enemy);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Sets the enemy's animation frame, facing direction, and sprite visibility flags, and resets its state
   to the initial spawn configuration. */
void init_enemy_appearance(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->contact_mask |= 0x10u;
	OBJECT(enemy)->colour = 0x40u;
	OBJECT(enemy + 0x80u)->colour = 0x40u;
	OBJECT(enemy + 0x100u)->colour = 0x20u;
	if (stage_number == 4u)
	{
		OBJECT(enemy)->colour = 0x20u;
		OBJECT(enemy + 0x80u)->colour = 0x20u;
	}
	refresh_sprite_visibility(enemy);
	if ((OBJECT(enemy)->flags & 0x20u) != 0u)
	{
		OBJECT(enemy)->draw_order = 1u;
		OBJECT(enemy + 0x80u)->draw_order = 1u;
		OBJECT(enemy + 0x100u)->draw_order = 1u;
		OBJECT(enemy)->colour = 0x20u;
		OBJECT(enemy + 0x80u)->colour = 0x20u;
		OBJECT(enemy + 0x100u)->colour = 0x20u;
	}
	OBJECT(enemy)->animation = 0x1Bu;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Steps the mounted horse enemy through its first state machine, dispatching on the sub-state byte to
   shoot, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_first(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_step_index)
	{
	case 0:
		y_position = start_shoot_in_window(y_position, enemy);
		break;
	case 4:
		update_horse_wave_rider_state(sub_step_index, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, &x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(sub_step_index, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, &x_position, &y_position);
		break;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Counts down the mounted shooting timer each frame; when it reaches zero or the countdown is disabled,
   resets the state to begin dismounting. */
void update_mounted_shoot_countdown(uint32_t object)
{
	uint8_t action_time_byte = 0;

	if (boss_death_cleanup == 0u)
	{
		action_time_byte = OBJECT(object)->action_time_byte;
		OBJECT(object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(object)->step = 1u;
			OBJECT(object)->sub_step = 0u;
		}
		return;
	}
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
}

/* Sets the mounted-shoot animation when the object's position falls inside the shoot window. */
uint32_t start_shoot_in_window(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	set_mounted_shoot_animation(object);
	return x_position;
}

/* Selects the animation table for the mounted shooting state based on game mode and player position,
   then clears the shooting flag and advances the animation frame. */
void set_mounted_shoot_animation(uint32_t object)
{
	if (second_loop != 0u || stage_number != 0u)
	{
		OBJECT(object)->table = 0x1565Cu;
		if (OBJECT(object)->kind == 6u)
			OBJECT(object)->table = 0x15624u;
	}
	else
	{
		if (layer_a_progress > 0x900u)
		{
			OBJECT(object)->table = 0x15624u;
			if ((OBJECT(object)->flags & 0x20u) != 0u)
				OBJECT(object)->table = 0x15640u;
			OBJECT(object)->terrain_flags &= 0xFFu;
			OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
			OBJECT(object)->sub_step++;
			return;
		}
		OBJECT(object)->table = 0x15678u;
	}
	if ((OBJECT(object)->flags & 0x20u) != 0u)
		OBJECT(object)->table = 0x15640u;
	OBJECT(object)->terrain_flags &= 0xFFu;
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->sub_step++;
}

/* Advances the horse's wave-rider spawn timer and computes sprite speeds, resetting the state when the
   last rider's sprite is free. */
void update_horse_wave_rider_state(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	if ((OBJECT(horse)->animation_flags & 4u) != 0u)
	{
		if (boss_death_cleanup != 0u)
		{
			OBJECT(horse)->sub_step++;
			compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
			if (OBJECT(object)->mode == 0u)
			{
				OBJECT(horse)->sub_step = 6u;
				OBJECT(horse)->animation = 0x1Cu;
				OBJECT(horse)->animation_flags = 0u;
			}
		}
		else
		{
			action_time_byte = OBJECT(horse)->action_time_byte;
			OBJECT(horse)->action_time_byte = action_time_byte - 1u;
			if (action_time_byte == 1u)
			{
				OBJECT(horse)->sub_step++;
				compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
				if (OBJECT(object)->mode == 0u)
				{
					OBJECT(horse)->sub_step = 6u;
					OBJECT(horse)->animation = 0x1Cu;
					OBJECT(horse)->animation_flags = 0u;
				}
			}
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted crouching animation, clearing the shoot flag or incrementing the frame counter when
   outside the window. */
void mounted_crouch_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t ignored = 0, sprite_base_object = 0, sprite_offset = 0, sprite_x_offset = 0, sprite_y_offset = 0;

	sprite_base_object = enemy;
	lookup_sprite_table(sprite_base_object, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, sprite_base_object, sprite_offset, &sprite_x_offset, &sprite_y_offset, &ignored);
	check_group_in_window(enemy, &sprite_y_offset, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	else
	{
		OBJECT(enemy)->sub_step++;
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (sprite_x_offset & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (sprite_y_offset & 0xFFFFu);
}

/* Advances the mounted enemy's shooting animation timer while it remains in the mounted-shooting state. */
void update_mounted_shoot_state(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Handles the walk-up shooting release: if the shoot-hold bit is set, enters the walk-up dismount state;
   otherwise clears the shooting flag and advances the animation frame or enters the next state. */
void handle_walk_up_shoot_release(uint32_t object)
{
	uint8_t saved_object_flags = 0, saved_shoot_hold_flags = 0, saved_walk_up_flags = 0;

	saved_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_object_flags & ~2u;
	if ((saved_object_flags & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		OBJECT(object)->animation = 0x1Cu;
		OBJECT(object)->animation_flags = 0u;
		return;
	}
	saved_shoot_hold_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_shoot_hold_flags & ~1u;
	if ((saved_shoot_hold_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	saved_walk_up_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = saved_walk_up_flags & 0xEFu;
	if ((saved_walk_up_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* If the enemy's state flag at offset 0x16 has bit 2 set, it switches to state 6, sets its animation
   frame, and clears the flag. */
void enemy_transition_to_next_state(uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
	}
}

/* Resets the mounted-shoot timer and randomises the group spacing and offset when the shooting flag is
   set. */
void reset_mounted_shoot_timer(uint32_t object, uint32_t *p_spacing, uint32_t *p_offset)
{
	uint16_t spacing = (uint16_t)*p_spacing;
	uint16_t offset = (uint16_t)*p_offset;
	uint16_t randomized_offset = 0;
	uint32_t action_time_byte = 0, randomized_spacing = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	fetch_x_offset_0_7 = 0x60u;
	action_time_byte = 0xF0u;
	randomized_offset = 0x60u;
	randomise_group_spacing(randomized_offset, &randomized_spacing, &action_time_byte);
	OBJECT(object)->action_time_byte = action_time_byte;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (randomized_spacing & 0xFFFFu);
	*p_offset = (*p_offset & 0xFFFF0000u) | randomized_offset;
}

/* Decrements the horse's jump timer and computes sprite speeds, resetting the horse's state when the
   timer expires and the sprite is free. */
void update_horse_jump_timer(uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(horse)->action_time_byte;
	OBJECT(horse)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(horse)->sub_step++;
		compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
		{
			OBJECT(horse)->sub_step = 6u;
			OBJECT(horse)->animation = 0x1Cu;
			OBJECT(horse)->animation_flags = 0u;
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Steps the mounted lean-back animation, switching between two facing states based on the shoot window. */
void mounted_lean_back_step(uint32_t enemy, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, facing_x_position = 0, facing_y_position = 0, ignored = 0, sprite_offset = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_offset, &facing_x_position, &facing_y_position, &ignored);
	check_group_in_window(enemy, &facing_y_position, &ignored, &inside_window);
	if (inside_window == 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		OBJECT(enemy)->animation = 0x1Cu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	else
	{
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation = 0x1Du;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->sub_step = 3u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (facing_x_position & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (facing_y_position & 0xFFFFu);
}

/* Updates the second mounted horse enemy by checking for state twenty, then dispatching its sub-state to
   initialise, count down the shoot timer, or step the second state machine. */
void mounted_horse_update_second(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_adjusted_x, uint32_t *p_y_distance)
{
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t y_distance = *p_y_distance;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			init_enemy_appearance(enemy);
			break;
		case 2:
			update_mounted_shoot_countdown(enemy);
			break;
		case 1:
			mounted_horse_state_step_second(enemy, p_x_position, p_y_position, p_tile_line, &adjusted_x, &y_distance);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (y_distance & 0xFFFFu);
}

/* Steps the mounted horse enemy through its second state machine, dispatching on the sub-state byte to
   shoot in the second window, crouch, jump, lean back, or transition. */
void mounted_horse_state_step_second(uint32_t enemy, uint32_t *p_position_flags, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_position, uint32_t *p_y_position)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t sub_step_offset = 0;

	sub_step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_step_offset)
	{
	case 4:
		update_horse_wave_rider_state(sub_step_offset, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 8:
		mounted_crouch_step(enemy, &x_position, &y_position);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &x_position, &y_position);
		break;
	case 28:
		update_horse_jump_timer(sub_step_offset, enemy, p_position_flags, p_tile_number, p_collision_tile, &x_position, &y_position);
		break;
	case 32:
		mounted_lean_back_step(enemy, &x_position, &y_position);
		break;
	case 0:
		y_position = start_shoot_in_second_window(y_position, enemy);
		break;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the mounted-shoot animation when the object's position falls inside the second window region. */
uint32_t start_shoot_in_second_window(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;

	check_second_window_bounds(object, &x_position, &inside_window);
	if (inside_window)
	{
		set_mounted_shoot_animation(object);
		return x_position;
	}
	return x_position;
}

/* Updates a mounted enemy each frame, dispatching to its animation, shoot countdown, or sub-state
   handler, and writes back the updated angle fields. */
void mounted_enemy_update(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint32_t left_caller = 0, link = 0;

	link = OBJECT(enemy)->link;
	if (mem_read8(link + 0x2Au) == 1u)
	{
		OBJECT(enemy)->combat &= 0x3Fu;
		OBJECT(enemy)->action = 0x28u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->sub_step = 0u;
		nearby_player = link;
	}
	else
	{
		angle_y = set_enemy_position_and_direction(angle_y, enemy, link);
		left_caller = 0u;
		left_caller = enter_state_20(enemy, left_caller);
		if (left_caller != 0u)
			nearby_player = link;
		else
		{
			switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
			{
			case 2:
				nearby_player = link;
				update_mounted_shoot_countdown(enemy);
				break;
			case 0:
				nearby_player = link;
				enemy_start_animation_cycle(enemy);
				break;
			case 1:
				nearby_player = link;
				mounted_enemy_state_handler(enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
				break;
			}
		}
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Reads position and direction from the source data, adjusts them with table offsets, and writes them to
   the enemy's position and facing fields. */
uint32_t set_enemy_position_and_direction(uint32_t coordinates, uint32_t enemy, uint32_t source_data)
{
	uint16_t y = 0;

	coordinates = (coordinates & ~0xFFFFu) | mem_read16(source_data + 0x50u);
	coordinates = (coordinates & ~0xFFFFu) | (uint16_t)(coordinates + data_047e52);
	y = (uint16_t)(mem_read16(source_data + 0x54u) + rom_047E54);
	OBJECT(enemy)->x = coordinates;
	OBJECT(enemy)->y = y;
	coordinates = (coordinates & ~0xFFu) | mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(source_data + 0x30u) << 2)) + ((uint8_t)vblank_count & 7u));
	OBJECT(enemy)->target = (OBJECT(enemy)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	OBJECT(enemy + 0x80u)->target = (OBJECT(enemy + 0x80u)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	OBJECT(enemy + 0x100u)->target = (OBJECT(enemy + 0x100u)->target & 0xFF00FFFFu) | ((coordinates & 0xFFu) << 16u);
	fetch_x_offset_0_7 = coordinates;
	return coordinates;
}

/* Increments the enemy's animation counter, resets its sub-state, sets animation frames to 0x20, and
   clears the state flag. */
void enemy_start_animation_cycle(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->colour = 0x20u;
	OBJECT(enemy + 0x80u)->colour = 0x20u;
	OBJECT(enemy + 0x100u)->colour = 0x20u;
	OBJECT(enemy)->animation = 0x1Bu;
	OBJECT(enemy)->animation_flags = 0u;
}

/* Dispatches a mounted enemy's sub-state at offset 0x75 to the matching step routine and updates the
   angle fields. */
void mounted_enemy_state_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y)
{
	uint32_t angle_x = *p_angle_x;
	uint32_t angle_y = *p_angle_y;
	uint16_t sub_step_index = 0;

	sub_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(enemy)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_step_index)
	{
	case 4:
		update_horse_wave_rider_state(sub_step_index, enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
		break;
	case 8:
		mounted_crouch_step(enemy, &angle_x, &angle_y);
		break;
	case 12:
		update_mounted_shoot_state(enemy);
		break;
	case 16:
		handle_walk_up_shoot_release(enemy);
		break;
	case 20:
		enemy_transition_to_next_state(enemy);
		break;
	case 24:
		reset_mounted_shoot_timer(enemy, &angle_x, &angle_y);
		break;
	case 28:
		update_horse_jump_timer(sub_step_index, enemy, p_x_position, p_y_position, p_tile_line, &angle_x, &angle_y);
		break;
	case 32:
		mounted_lean_back_step(enemy, &angle_x, &angle_y);
		break;
	case 0:
		angle_y = exit_shoot_window_state(angle_y, enemy);
		break;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (angle_y & 0xFFFFu);
}

/* Exits the shoot window state when the object is inside the window, selecting the animation table and
   clearing the shooting flag. */
uint32_t exit_shoot_window_state(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(object)->table = 0x157C8u;
		OBJECT(object)->terrain_flags &= 0xFFu;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		OBJECT(object)->sub_step++;
	}
	return x_position;
}

/* Updates the mounted enemy's map animations then dispatches its sub-state to face or hit the player,
   run its enemy state machine, or reset its state. */
void mounted_face_hit_handler(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			mounted_enemy_face_or_hit(x_position, y_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			y_position = run_enemy_state(y_position, enemy);
			break;
		case 2:
			enemy_reset_state(enemy);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks sprite collision for a mounted enemy; if hit, increments the hit counter, resets the sub-state,
   offsets the position and enters state 30, otherwise flips the enemy's facing direction. */
void mounted_enemy_face_or_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0x1Eu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Runs the enemy's current state (stored at offset 0x75) by dispatching to the matching handler such as
   countdown, facing, reaction check or stun timer. */
uint32_t run_enemy_state(uint32_t speed_data, uint32_t enemy)
{
	switch ((uint32_t)(int8_t)OBJECT(enemy)->sub_step)
	{
	case 0:
		return check_group_window_set_position(speed_data, enemy);
	case 1:
		enemy_countdown_timer(enemy);
		return speed_data;
	case 2:
		enemy_set_facing_direction(enemy);
		return speed_data;
	case 3:
		tick_mounted_shoot_timer(enemy);
		return speed_data;
	case 4:
		enemy_check_reactions(enemy);
		return speed_data;
	case 5:
		enemy_update_stun_timer(enemy);
		return speed_data;
	case 6:
		enemy_set_state_zero(enemy);
		return speed_data;
	case 7:
		enemy_countdown_and_advance(enemy);
		return speed_data;
	case 8:
		start_enemy_facing_action(enemy);
		return speed_data;
	}
	unreachable();
}

/* Resets the enemy's type, animation counter, sub-state, a timer value, and a flag to zero. */
void enemy_reset_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 0u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->sub_step = 0u;
	OBJECT(enemy)->table = 0x156CCu;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
}

/* Tests whether the group is inside a window region and, if so, sets its position to a fixed coordinate
   and starts a timer. */
uint32_t check_group_window_set_position(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->table = 0x15720u;
		OBJECT(group_object)->terrain_flags &= 0xFFu;
		OBJECT(group_object)->action_time_byte = 1u;
		OBJECT(group_object)->sub_step++;
	}
	return x_position;
}

/* Decrements the enemy's timer at offset 0x74 and increments the sub-state counter when the timer
   reaches 1. */
void enemy_countdown_timer(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(enemy)->sub_step++;
}

/* Increments the enemy's sub-state counter and sets four direction or facing fields to 0xC0. */
void enemy_set_facing_direction(uint32_t enemy)
{
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->aim_angle = 0xC0u;
	OBJECT(enemy)->angle = 0xC0u;
	OBJECT(enemy + 0x80u)->angle = 0xC0u;
	OBJECT(enemy + 0x100u)->angle = 0xC0u;
}

/* Advances the mounted enemy's shooting animation timer while it remains in the mounted-shooting state. */
void tick_mounted_shoot_timer(uint32_t enemy)
{
	advance_mounted_shoot_timer(enemy);
}

/* Checks the enemy's reaction flags and enters state 6 when hit, or clears the facing bit and enters
   state 7 with a reaction value when hit from above. */
void enemy_check_reactions(uint32_t enemy)
{
	uint8_t saved_reaction_flags = 0, saved_hit_from_above_flag = 0, saved_facing_bit = 0;

	saved_reaction_flags = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_reaction_flags & ~2u;
	if ((saved_reaction_flags & 2u) != 0u)
	{
		OBJECT(enemy)->sub_step = 6u;
		return;
	}
	saved_hit_from_above_flag = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_hit_from_above_flag & ~1u;
	if ((saved_hit_from_above_flag & 1u) == 0u)
		return;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy + 0x100u)->animation_flags &= ~4u;
	saved_facing_bit = OBJECT(enemy)->script_flags;
	OBJECT(enemy)->script_flags = saved_facing_bit & 0xEFu;
	if ((saved_facing_bit & 0x10u) != 0u)
	{
		OBJECT(enemy)->sub_step = 7u;
		OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(enemy)->sub_step++;
	OBJECT(enemy)->action_time_byte = 0x10u;
}

/* Decrements the enemy's stun timer each frame and returns it to state 6 when the timer reaches one. */
void enemy_update_stun_timer(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		action_time_byte = OBJECT(enemy)->action_time_byte;
		OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
			OBJECT(enemy)->sub_step = 6u;
	}
}

/* Increments the enemy's counter at offset 0x73 and resets its state to 0. */
void enemy_set_state_zero(uint32_t enemy)
{
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
}

/* Decrements the enemy's timer at offset 0x74 and advances its state by one when the timer reaches one. */
void enemy_countdown_and_advance(uint32_t enemy)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(enemy)->sub_step++;
}

/* Sets the enemy's animation state to 0x1E, clears its sub-state, and forces its facing direction to the
   right. */
void start_enemy_facing_action(uint32_t enemy)
{
	OBJECT(enemy)->animation = 0x1Eu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->sub_step = 2u;
	enemy_set_facing_direction(enemy);
}

/* Fixes the enemy's y-position to a spawn offset then dispatches its sub-state to face or hit the
   player, run the horse spawn handler, or face the player and set state seventeen. */
void mounted_spawn_approach_handler(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t y_position = *p_y_position;
	uint16_t spawn_y_offset = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	spawn_y_offset = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	probe_tile_number_8_15 = tile_number;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		probe_y_0_15 = spawn_y_offset;
	else
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		update_rider_map_animations((uint16_t)x_position, spawn_y_offset, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			probe_y_0_15 = spawn_y_offset;
			mounted_enemy_face_or_hit_b((uint16_t)x_position, spawn_y_offset, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			probe_y_0_15 = spawn_y_offset;
			horse_enemy_spawn_handler(enemy, &x_position, &tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			probe_y_0_15 = spawn_y_offset;
			enemy_face_or_set_state_seventeen((uint16_t)x_position, spawn_y_offset, tile_number, enemy, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks sprite collision for a mounted enemy; if hit, increments the hit counter, resets the sub-state,
   offsets the position and enters state 43, otherwise faces the player's direction. */
void mounted_enemy_face_or_hit_b(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		enemy_face_player_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->sub_step = 0u;
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0x2Bu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Handles a horse enemy's spawn sub-state: checks sprite collision and, if hit, dispatches the sub-state
   at offset 0x75 through spawn, mounting, dismounting, facing and delay steps. */
void horse_enemy_spawn_handler(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_angle_x, uint32_t *p_angle_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t spawn_sub_state_step = 0;
	uint32_t sprite_hit_x_position = 0, y_position = 0;

	sprite_hit_x_position = (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = sprite_hit_x_position;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_y_position, horse, 0u, p_tile_line, p_angle_x, &sprite_hit_x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		enemy_face_player_direction(horse);
	else
	{
		OBJECT(horse)->y += (*p_angle_x & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		spawn_sub_state_step = (uint16_t)((uint32_t)(int8_t)OBJECT(horse)->sub_step << 2);
		switch ((uint32_t)(int16_t)spawn_sub_state_step)
		{
		case 0:
			enemy_set_spawn_animation(horse);
			break;
		case 4:
			advance_enemy_spawn_delay(spawn_sub_state_step, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &sprite_hit_x_position);
			break;
		case 8:
			update_enemy_facing_and_window(horse, p_angle_x, &sprite_hit_x_position);
			break;
		case 12:
			set_mount_state_mounting(horse);
			break;
		case 16:
			set_mount_state_dismounting(horse);
			break;
		case 20:
			set_mount_state_rider_dismount(horse);
			break;
		case 24:
			enemy_facing_update_if_flagged(spawn_sub_state_step, horse);
			break;
		case 28:
			tick_enemy_state_delay(spawn_sub_state_step, horse, p_x_position, p_y_position, p_tile_line, p_angle_x, &sprite_hit_x_position);
			break;
		case 32:
			enemy_window_check_and_shoot(horse, p_angle_x, &sprite_hit_x_position);
			break;
		}
	}
	*p_angle_y = (*p_angle_y & 0xFFFF0000u) | (sprite_hit_x_position & 0xFFFFu);
}

/* Checks sprite collision for an enemy; if no collision or the tile is not 5, faces the player's
   direction, otherwise sets the enemy's state to 17. */
void enemy_face_or_set_state_seventeen(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_angle_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t angle_x = 0, y_position_2 = 0;

	angle_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = angle_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &angle_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		enemy_face_player_direction(enemy);
	else
		set_object_state_seventeen(enemy);
	*p_angle_x = (*p_angle_x & 0xFFFF0000u) | (angle_x & 0xFFFFu);
}

/* Sets the enemy to handler type 7, resets its counter, and flips the facing direction of the enemy and
   its shadow sprites to match the player's side. */
void enemy_face_player_direction(uint32_t enemy)
{
	uint8_t angle = 0;

	OBJECT(enemy)->action = 7u;
	OBJECT(enemy)->step = 0u;
	angle = (uint8_t)((OBJECT(enemy)->angle & 0x80u) + 0x40u);
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
}

/* Sets the enemy's animation pointer based on its type, loads a reaction value from a difficulty table,
   and increments its state counter. */
void enemy_set_spawn_animation(uint32_t enemy)
{
	OBJECT(enemy)->table = 0x1573Cu;
	if (OBJECT(enemy)->kind != 6u)
		OBJECT(enemy)->table = 0x15758u;
	OBJECT(enemy)->terrain_flags &= 0xFFu;
	OBJECT(enemy)->action_time_byte = TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(enemy)->action_time_byte = 1u;
	OBJECT(enemy)->sub_step++;
}

/* Decrements the enemy's spawn delay timer and, when it reaches zero and the sprite is free, updates
   facing and spawns the enemy. */
void advance_enemy_spawn_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			update_enemy_facing_and_spawn(speed_z, enemy);
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing angle toward the player, then either updates its facing and spawn delay
   or, if the enemy is inside a window region, advances its state and sets its animation. */
void update_enemy_facing_and_window(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t enemy_object = 0, enemy_sprite_offset = 0, facing_angle = 0, ignored = 0, speed_component = 0, window_offset = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &enemy_sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, enemy_sprite_offset, &facing_angle, &speed_component, &window_offset);
	check_group_in_window(enemy, &speed_component, &window_offset, &inside_window);
	if (inside_window == 0u)
		update_enemy_facing_and_spawn(window_offset, enemy);
	else
	{
		OBJECT(enemy)->sub_step++;
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation = 0x2Bu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (facing_angle & 0xFFFFu);
	*p_speed_component = (*p_speed_component & 0xFFFF0000u) | (speed_component & 0xFFFFu);
}

/* When the mount is mounting, advances the animation frame and sets the mount flag. */
void set_mount_state_mounting(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step++;
		OBJECT(object)->script_flags |= 0x10u;
	}
}

/* Steps the mount through dismounting: clears movement flags, and when the mount flag is set, sets the
   final dismount state and picks a facing direction. */
void set_mount_state_dismounting(uint32_t object)
{
	uint8_t previous_mount_flags = 0, previous_movement_flags = 0, previous_facing_flags = 0;

	previous_mount_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = previous_mount_flags & ~2u;
	if ((previous_mount_flags & 2u) != 0u)
	{
		OBJECT(object)->sub_step = 6u;
		return;
	}
	previous_movement_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = previous_movement_flags & ~1u;
	if ((previous_movement_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	previous_facing_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = previous_facing_flags & 0xEFu;
	if ((previous_facing_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the mount is mounting, sets the rider's animation state to the dismount frame. */
void set_mount_state_rider_dismount(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
		OBJECT(object)->sub_step = 6u;
}

/* Updates the enemy's facing direction and spawn delay only when the enemy's flag byte has bit 2 set. */
void enemy_facing_update_if_flagged(uint16_t flags, uint32_t enemy)
{
	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	update_enemy_facing_and_spawn(flags, enemy);
}

/* Updates the enemy's facing direction byte, advances its animation, generates a random seed, and sets
   its spawn delay counter. */
void update_enemy_facing_and_spawn(uint32_t flags, uint32_t enemy)
{
	flags = (flags & ~0xFFu) | OBJECT(enemy)->angle;
	flags = flags & ~0x7Fu;
	flags = (flags & ~0xFFu) | (uint8_t)(flags + 0x40u);
	OBJECT(enemy)->angle = flags;
	OBJECT(enemy + 0x80u)->angle = flags;
	OBJECT(enemy + 0x100u)->angle = flags;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->sub_step = 0u;
	flags = generate_random_seed(flags);
	OBJECT(enemy)->wait = ((uint8_t)flags >> 2) + 0x20u;
}

/* Decrements the enemy's state timer and, when it reaches zero and the sprite is free, resets the
   enemy's state byte to its initial value. */
void tick_enemy_state_delay(uint32_t speed_z, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t object = 0;
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(enemy)->action_time_byte;
	OBJECT(enemy)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
	{
		OBJECT(enemy)->sub_step++;
		compute_entity_sprite_speeds(enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
		if (OBJECT(object)->mode == 0u)
			OBJECT(enemy)->sub_step = 6u;
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing toward the player; if outside a window it resets the enemy's state,
   otherwise it copies the facing byte and enters the mounted-shooting state. */
void enemy_window_check_and_shoot(uint32_t enemy, uint32_t *p_facing_angle, uint32_t *p_speed_component)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t aim_angle = 0;
	uint32_t computed_facing_angle = 0, computed_speed_component = 0, enemy_object = 0, ignored = 0, sprite_table_entry = 0;

	enemy_object = enemy;
	lookup_sprite_table(enemy_object, &ignored, &sprite_table_entry, &zero);
	compute_sprite_facing_from_offset(enemy, enemy_object, sprite_table_entry, &computed_facing_angle, &computed_speed_component, &ignored);
	check_group_in_window(enemy, &computed_speed_component, &ignored, &inside_window);
	if (inside_window == 0u)
		OBJECT(enemy)->sub_step = 6u;
	else
	{
		aim_angle = OBJECT(enemy)->aim_angle;
		OBJECT(enemy)->angle = aim_angle;
		OBJECT(enemy + 0x80u)->angle = aim_angle;
		OBJECT(enemy + 0x100u)->angle = aim_angle;
		OBJECT(enemy)->animation = 0x2Bu;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->sub_step = 3u;
	}
	*p_facing_angle = (*p_facing_angle & 0xFFFF0000u) | (computed_facing_angle & 0xFFFFu);
	*p_speed_component = (*p_speed_component & 0xFFFF0000u) | (computed_speed_component & 0xFFFFu);
}

/* If the object has not left, dispatches its state to the mounted rider sprite check or the mounted
   horse draw. */
void mounted_rider_state_dispatch(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t x_position = *p_x_position;
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			mounted_rider_sprite_check((uint16_t)x_position, y_position, *p_tile_number, object, p_tile_line, p_y_distance, &updated_x_position, p_mount);
			break;
		case 1:
			mounted_horse_draw(object, &x_position, p_tile_number, p_tile_line, p_y_distance, &updated_x_position, p_mount);
			break;
		}
	}
	*p_x_position = x_position;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a sprite collision at the mounted rider's position, flips the rider on a miss, or attaches
   the rider to the mount and sets its state on a hit. */
void mounted_rider_sprite_check(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0, ignored_2 = 0, link = 0, updated_x_position = 0, y_position_2 = 0;

	refresh_sprite_visibility(rider);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, &updated_x_position, &y_position_2, &link, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		enemy_set_flip_direction(rider);
	else if ((uint8_t)probe_tile_kind_0_15 != 0xFu)
		mounted_check_sprite_collision(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, &updated_x_position, &link);
	else
	{
		OBJECT(rider)->link = link;
		mem_write8(link + 0x60u, mem_read8(link + 0x60u) & 0xCFu);
		mem_write8(link + 0x31u, 2u);
		mem_write8(link + 0x34u, 0u);
		angle = mem_read8(link + 0x26u);
		OBJECT(rider)->angle = angle;
		OBJECT(rider + 0x80u)->angle = angle;
		OBJECT(rider + 0x100u)->angle = angle;
		OBJECT(rider)->animation = 0x12u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->step++;
		OBJECT(rider)->sub_step = 0u;
		compute_rider_mount_offset(rider, p_y_distance, &updated_x_position, &link);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
	*p_mount = link;
}

/* Computes the rider's position on the mount from the mount's facing and movement, stores the result,
   and returns the facing index, x position, and mount object. */
void compute_rider_mount_offset(uint32_t object, uint32_t *p_facing_index, uint32_t *p_rider_x, uint32_t *p_mount)
{
	uint16_t facing_direction_index = 0, rider_x = 0, y = 0;
	uint32_t facing_index = 0, link = 0;

	link = OBJECT(object)->link;
	mem_write32(link + 0x40u, object);
	facing_direction_index = (uint16_t)((uint32_t)((uint8_t)(OBJECT(object)->angle + 8u) >> 4) << 1);
	rider_x = (uint16_t)((int8_t)data_0483b4[facing_direction_index] + mem_read16(link + 0x50u));
	y = (uint16_t)((int8_t)rom_0483B5[facing_direction_index] + mem_read16(link + 0x54u));
	OBJECT(object)->x = rider_x;
	OBJECT(object)->y = y;
	facing_index = OBJECT(object)->angle;
	facing_index = facing_index >> 4;
	OBJECT(object)->draw_order = data_0483d4[facing_index];
	ground_distance_0_7 = facing_index;
	fetch_x_offset_0_7 = rider_x;
	*p_facing_index = facing_index;
	*p_rider_x = (*p_rider_x & 0xFFFF0000u) | rider_x;
	*p_mount = link;
}

/* Draws a mounted horse by dispatching its state to the horse update routine and computing the rider's
   offset position on the mount, writing back the resulting facing index and y position. */
void mounted_horse_draw(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_line, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_mount)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint16_t speed_y = (uint16_t)*p_speed_y;
	uint32_t rider_offset_x = 0, rider_offset_y = 0;

	dispatch_horse_state(speed_x, speed_y, horse, p_x_position, p_y_position, p_tile_line);
	compute_rider_mount_offset(horse, &rider_offset_x, &rider_offset_y, p_mount);
	*p_speed_x = rider_offset_x;
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (rider_offset_y & 0xFFFFu);
}

/* Reads the horse's state byte and dispatches to the window-clear check, the jump update, or the
   mounted-enemy sprite update. */
void dispatch_horse_state(uint16_t speed_x, uint16_t speed_y, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t sub_state = 0;

	sub_state = (uint16_t)((uint32_t)(int8_t)OBJECT(horse)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_state)
	{
	case 0:
		check_group_window_clear_state(horse);
		return;
	case 4:
		update_horse_jump_state(speed_x, speed_y, sub_state, horse, p_x_position, p_y_position, p_speed_flag);
		return;
	case 8:
		update_mounted_enemy_sprite(horse);
		return;
	}
}

/* Tests whether the group is inside a window region and, if so, clears its state byte at offset 0x72 and
   advances a timer. */
void check_group_window_clear_state(uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	check_group_in_window(group_object, &ignored, &ignored_2, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->wait = 0u;
		OBJECT(group_object)->sub_step++;
	}
}

/* Ticks a hold timer on the horse; each frame computes sprite speeds and advances the state byte when
   the sprite is not yet free. */
void update_horse_jump_state(uint32_t speed_x, uint32_t speed_y, uint32_t speed_z, uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint32_t object = 0;
	uint8_t wait = 0;

	if (OBJECT(horse)->wait != 0u)
	{
		wait = OBJECT(horse)->wait;
		OBJECT(horse)->wait = wait - 1u;
		if (wait == 1u)
		{
			compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
			if (OBJECT(object)->mode != 0u)
				OBJECT(horse)->sub_step++;
		}
		return;
	}
	compute_entity_sprite_speeds(horse, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &speed_z, &object);
	if (OBJECT(object)->mode != 0u)
		OBJECT(horse)->sub_step++;
}

/* Steps the mounted enemy's sprite frame, copies the facing to linked sprites, checks window proximity
   to adjust the animation, and decrements the state counter. */
void update_mounted_enemy_sprite(uint32_t enemy)
{
	uint32_t zero = 0, inside_window = 0;
	uint8_t facing_difference = 0;
	uint32_t frame_index = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, link = 0, object = 0, sprite_offset = 0;
	uint8_t signed_facing_difference = 0;

	object = enemy;
	lookup_sprite_table(object, &ignored, &sprite_offset, &zero);
	compute_sprite_facing_from_offset(enemy, object, sprite_offset, &ignored_2, &ignored_3, &frame_index);
	OBJECT(object)->target_angle = OBJECT(object)->aim_angle;
	OBJECT(object)->turn_speed = 0x10u;
	frame_index = step_group_sprite_frame(frame_index, object);
	OBJECT(enemy)->angle = frame_index;
	OBJECT(enemy + 0x80u)->angle = frame_index;
	OBJECT(enemy + 0x100u)->angle = frame_index;
	OBJECT(enemy)->animation = 0x12u;
	OBJECT(enemy)->animation_flags = 0u;
	link = OBJECT(enemy)->link;
	mem_write8(link + 0x26u, frame_index);
	mem_write8(link + 0xA6u, frame_index);
	mem_write8(link + 0x126u, frame_index);
	mem_write8(link + 0x13u, 0u);
	mem_write8(link + 0x16u, 0u);
	if (mem_read8(link + 0x31u) == 2u)
	{
		check_group_in_window(enemy, &ignored_3, &ignored, &inside_window);
		if (inside_window == 0u)
		{
			OBJECT(enemy)->sub_step--;
			OBJECT(enemy)->wait = 8u;
			return;
		}
		signed_facing_difference = OBJECT(enemy)->target_angle - OBJECT(enemy)->angle;
		facing_difference = signed_facing_difference;
		if ((int8_t)signed_facing_difference < 0)
			facing_difference = (uint8_t)(0u - facing_difference);
		if (facing_difference <= 0x20u)
		{
			OBJECT(enemy)->animation = 0x13u;
			OBJECT(enemy)->animation_flags = 0u;
			mem_write8(OBJECT(enemy)->link + 0x31u, 3u);
		}
	}
	OBJECT(enemy)->sub_step--;
	OBJECT(enemy)->wait = 8u;
}

/* Checks for a sprite collision at the dismounting rider's position and transitions the rider to
   landing, falling, or a direction-based state on a hit. */
void dismount_rider_sprite_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_mount)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x20u;
		OBJECT(rider + 0x80u)->draw_order = 0x20u;
		OBJECT(rider + 0x100u)->draw_order = 0x20u;
		OBJECT(rider)->contact_mask |= 0x30u;
		*p_tile_line = (*p_tile_line & ~0xFFu) | 0x40u;
		OBJECT(rider)->angle = *p_tile_line;
		OBJECT(rider + 0x80u)->angle = *p_tile_line;
		OBJECT(rider + 0x100u)->angle = *p_tile_line;
		*p_tile_line = (*p_tile_line & ~0xFFu) | (uint8_t)(0u - *p_tile_line);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_mount + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(rider)->speed);
		ground_distance_0_7 = *p_y_distance;
		object = rider;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_tile_line, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
	{
		set_object_state_six(rider);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, rider, p_tile_line, p_y_distance, p_updated_x_position, p_mount);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_updated_x_position, &y_position_2, p_mount, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
	{
		reset_object_script_state(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_direction((uint16_t)*p_tile_line, rider);
		return;
	case 1:
		set_object_state_facing_right(rider);
		return;
	case 2:
		set_object_state_facing_left(rider);
		return;
	case 4:
		set_object_state_two(rider);
		return;
	case 5:
		set_object_state_seventeen(rider);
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
		set_object_state_one(rider);
		return;
	case 8:
		reset_mount_rider_data();
		return;
	}
}

/* Clears the mount's rider-related data fields to zero. */
void reset_mount_rider_data(void)
{
}

/* Dispatches a rider's spawn, direction, ground landing, and cart-riding states by the state at offset
   0x73. */
void dispatch_rider_spawn_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_left_caller)
{
	uint32_t carry = 0, extend = 0;
	uint16_t seed = 0, step = 0;

	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		seed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		enemy_start_facing_direction(x_position, seed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		enemy_check_ground_landing(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
	case 16:
		*p_left_caller = start_cart_riding(rider, *p_left_caller);
		return;
	}
}

/* Resets the enemy's animation and speeds, sets its facing direction, and checks for a collision to
   possibly randomise a secondary action. */
void enemy_start_facing_direction(uint16_t angle, uint16_t seed, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t angle_2 = 0;
	uint16_t y = 0;
	uint32_t random_seed = 0, y_position = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	OBJECT(enemy)->mirrored = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	angle_2 = 0x40u;
	if ((OBJECT(enemy)->hit & 0x80u) == 0u)
		angle_2 = (uint8_t)(0u - angle_2);
	OBJECT(enemy)->angle = angle_2;
	OBJECT(enemy + 0x80u)->angle = angle_2;
	OBJECT(enemy + 0x100u)->angle = angle_2;
	OBJECT(enemy)->sub_step = 0u;
	y_position = (uint16_t)angle;
	fetch_x_offset_0_7 = y_position;
	random_seed = seed;
	check_sprite_collision(map_tile, enemy, 0u, &collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		random_seed = generate_random_seed(random_seed);
		if ((uint8_t)random_seed >= 0x60u)
		{
			collision_tile = (collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
			probe_tile_kind_0_15 = collision_tile;
			OBJECT(enemy)->sub_step = collision_tile;
			y = OBJECT(enemy)->y;
			carry = y < 0x18u;
			extend = carry;
			OBJECT(enemy)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x18u), 4u, extend, 16);
		}
	}
	OBJECT(enemy)->animation = 0x24u;
	OBJECT(enemy)->animation_flags = 0u;
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks the rider's map collision and updates the facing direction, and when the pending flag is set,
   resets the rider's motion and recomputes the sprite direction vector. */
void update_rider_direction(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, &collision_tile, &y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy)->sub_step = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(enemy)->angle < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->y_acceleration = -0x40;
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
		object = enemy;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Checks the enemy's map and sprite collisions to land it on valid ground, falling and resetting its
   velocity when none is found. */
void enemy_check_ground_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t frame_counter = *p_frame_counter;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) >= 0)
	{
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = frame_counter;
		sprite_flags = 0xFFF0u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &collision_distance, &frame_counter, p_target_slot);
	}
	else if (OBJECT(enemy)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, extend, 16) < OBJECT(enemy)->action_time_byte)
	{
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = frame_counter;
		sprite_flags = 0xFFF0u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &collision_distance, &frame_counter, &ignored);
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = frame_counter;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &frame_counter, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(enemy)->x_speed = 0;
				saved_probe_tile_kind_0 = probe_tile_kind_0_15;
				stack = (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
				fetch_x_offset_0_7 = frame_counter;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &frame_counter, &y_position, p_target_slot, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = collision_tile;
					collision_distance = (int16_t)stack;
					ground_distance_0_7 = collision_distance;
					if ((uint8_t)probe_tile_kind_0_15 != 4u)
						OBJECT(enemy)->animation = 0x25u;
					else
						OBJECT(enemy)->animation = 0x21u;
					OBJECT(enemy)->animation_flags = 0u;
					OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->step++;
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->y_acceleration = -0x40;
					collision_tile &= ~0xFFu;
					collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
					ground_distance_0_7 = collision_distance;
					object = enemy;
					frame_counter = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
				}
				else
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = collision_tile;
					collision_distance = (int16_t)stack;
					ground_distance_0_7 = collision_distance;
				}
			}
			else if (OBJECT(enemy)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 4u)
					OBJECT(enemy)->animation = 0x25u;
				else
					OBJECT(enemy)->animation = 0x21u;
				OBJECT(enemy)->animation_flags = 0u;
				OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->step++;
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->y_acceleration = -0x40;
				collision_tile &= ~0xFFu;
				collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = collision_distance;
				object = enemy;
				frame_counter = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
			}
		}
	}
	else
		frame_counter = update_sprite_frame_counter(frame_counter, enemy);
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_frame_counter = frame_counter;
}

/* Starts the cart-riding state on an object that has the riding flag set, resetting its animation frame
   and timers. */
uint32_t start_cart_riding(uint32_t object, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((OBJECT(object)->flags & 8u) == 0u)
		return left_caller;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Finds the nearest cart to the object from a table of positions and sets the object's direction to face
   it. */
void find_nearest_cart(uint32_t object, uint32_t *p_nearest_offset, uint32_t *p_count)
{
	uint8_t draw_order = 0;
	uint16_t count = 0, y = 0;
	uint32_t nearest_offset = 0;
	uint16_t rows_left = 0;

	y = OBJECT(object)->y;
	nearest_offset = 0u;
	count = 5u;
	do
	{
		if ((int16_t)TABLE16(data_04b834, 0x2u + (uint32_t)(int16_t)nearest_offset) <= (int16_t)y)
			break;
		nearest_offset = (uint16_t)(nearest_offset + 4u);
		rows_left = count - 1u;
		count = rows_left;
	} while (rows_left != 0xFFFFu);
	draw_order = (uint8_t)TABLE16(data_04b834, (uint32_t)(int16_t)nearest_offset);
	OBJECT(object)->draw_order = draw_order;
	OBJECT(object + 0x80u)->draw_order = draw_order;
	OBJECT(object + 0x100u)->draw_order = draw_order;
	OBJECT(object + 0x180u)->draw_order = draw_order;
	OBJECT(object + 0x200u)->draw_order = draw_order;
	OBJECT(object + 0x280u)->draw_order = draw_order;
	probe_tile_kind_0_15 = y;
	ground_distance_0_7 = nearest_offset;
	fetch_x_offset_0_7 = count;
	*p_nearest_offset = nearest_offset;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Sets the direction and animation flags on all riders on the cart based on the cart's facing and speed. */
void set_riding_directions(uint32_t object)
{
	uint8_t colour = 0;
	uint16_t count = 0;
	uint32_t object_2 = 0;
	uint16_t remaining_parts = 0;

	count = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			colour = OBJECT(object_2)->colour & 0x9Fu;
			if (stage_number != 6u || (int16_t)OBJECT(object)->y < 0x90)
				colour |= 0x20u;
			else
				colour |= 0x40u;
			OBJECT(object_2)->colour = colour;
		}
		object_2 += 0x80u;
		remaining_parts = count - 1u;
		count = remaining_parts;
	} while (remaining_parts != 0xFFFFu);
}

/* Combines the position and tile values into the working registers, negates the horizontal speed when
   the rider faces left, then dispatches the rider's state to the matching collision handler. */
void dispatch_rider_state_collision(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t horizontal_speed = 0;

	x_position = (x_position & ~0xFFFFu) | data_04b8c0;
	probe_x_8_15 = x_position;
	probe_y_0_15 = rom_04B8C2;
	horizontal_speed = rom_04B8C4;
	second_probe_x_0_15 = horizontal_speed;
	tile_number = (tile_number & ~0xFFFFu) | rom_04B8C6;
	probe_tile_number_8_15 = tile_number;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - horizontal_speed);
	switch (OBJECT(rider)->action)
	{
	case 0:
	case 8:
	case 9:
	case 17:
	case 18:
	case 19:
	case 23:
	case 35:
	case 38:
		rider_update_map_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 1:
		rider_check_map_sprite_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 2:
		resolve_rider_wall_contact((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 3:
		resolve_rider_collision_direction((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 4:
		rider_handle_ramp_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 5:
		rider_handle_jump_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 6:
		enemy_rider_check_knockback((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 7:
		enemy_rider_walk_left_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 10:
		update_rider_dispatch_state(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 11:
	case 20:
		dispatch_rider_window_phase(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 12:
		enemy_rider_window_timeout((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 13:
		rider_jump_up((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 14:
		rider_climb_up_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 15:
		rider_climb_down_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_substate((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 21:
		dispatch_rider_map_substate(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 22:
		enemy_rider_check_recoil((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 24:
	case 25:
	case 26:
		update_rider_collision(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 27:
	case 28:
	case 29:
		update_explosion_entity(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 30:
	case 31:
		process_rider_collision_substate((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		dispatch_rider_motion_substate((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 34:
		dispatch_rider_action_substate((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_substate_group((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
}

/* Updates the rider's map collision and animation, then checks sprite collisions to decide which state
   to enter. */
void rider_update_map_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0, speed = 0, y_position_2 = 0;
	uint32_t left_caller = 0, random_seed = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, rider, &collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot);
		if (OBJECT(rider)->step != 0u)
		{
			y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				y_position = (uint16_t)second_probe_x_0_15;
				fetch_x_offset_0_7 = y_position;
				y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
				check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry == 0u)
					enemy_set_state_six(rider);
				else if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					enemy_check_collision_react(x_position, speed, initial_angle, tile_number, rider, &collision_tile, p_y_distance, &y_position, p_target_slot);
				}
				else
				{
					y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u)
						enemy_set_state_seven(rider);
					else
					{
						switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
						{
						case 5:
							enemy_set_state_seven(rider);
							break;
						case 3:
							x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
							speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
							initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
							tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
							enemy_check_collision_react(x_position, speed, initial_angle, tile_number, rider, &collision_tile, p_y_distance, &y_position, p_target_slot);
							break;
						case 6:
							enemy_set_state_five(rider);
							break;
						case 1:
							enemy_set_state_by_direction(rider);
							break;
						case 2:
							enemy_set_state_by_direction_reversed(rider);
							break;
						case 4:
							enemy_set_state_two(rider);
							break;
						case 0:
						case 7:
						case 9:
						case 11:
						case 12:
						case 13:
						case 14:
						case 15:
							start_walk_right_state(rider);
							break;
						case 8:
							start_idle_state(rider);
							break;
						case 10:
							start_clone_from_source(rider, *p_target_slot);
							break;
						}
					}
				}
			}
			else
			{
				OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				start_walk_left_state(rider);
			}
		}
		else
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->animation = 0u;
			OBJECT(rider)->animation_flags = 0u;
			random_seed = generate_random_seed(random_seed);
			OBJECT(rider)->wait = ((uint8_t)random_seed >> 4) + 1u;
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its sub-state and speed fields. */
void enemy_set_state_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 6 and clears its sub-state and speed fields. */
void enemy_set_state_six(uint32_t object)
{
	OBJECT(object)->action = 6u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a collision with an obstacle, and if one is found checks again to turn the enemy around or
   reset it. */
void enemy_check_collision_react(uint16_t angle, uint16_t speed, uint16_t initial_angle, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle_2 = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = initial_angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = (uint16_t)(map_tile + 0x48u);
	probe_tile_number_8_15 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
	{
		OBJECT(enemy)->action = 5u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		y_position = (uint16_t)angle;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = speed;
		probe_tile_number_8_15 = map_tile;
		check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			angle_2 = (uint8_t)(0u - OBJECT(enemy)->angle);
			OBJECT(enemy)->angle = angle_2;
			OBJECT(enemy + 0x80u)->angle = angle_2;
			OBJECT(enemy + 0x100u)->angle = angle_2;
			OBJECT(enemy)->action = 1u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 5 and clears its sub-state and speed fields. */
void enemy_set_state_five(uint32_t object)
{
	OBJECT(object)->action = 5u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 4 or 3 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 4u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 3 or 4 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction_reversed(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 4u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 2 and clears its sub-state and speed fields. */
void enemy_set_state_two(uint32_t object)
{
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to walking left and clears its animation timers. */
void start_walk_left_state(uint32_t object)
{
	OBJECT(object)->action = 0x11u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to walking right and clears its animation timers. */
void start_walk_right_state(uint32_t object)
{
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to idle and clears its animation timers. */
void start_idle_state(uint32_t object)
{
	OBJECT(object)->action = 0x26u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Copies position data from the source object into the new object and sets its state to walking left. */
void start_clone_from_source(uint32_t object, uint32_t source_object)
{
	OBJECT(object + 0x80u)->link = source_object;
	OBJECT(object)->x_fraction = OBJECT(source_object)->x_fraction;
	OBJECT(object)->y_fraction = OBJECT(source_object)->y_fraction;
	OBJECT(object)->action = 0xBu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Updates the rider's map animations, then checks for a map or sprite collision and sets the rider's
   state and position accordingly. */
void rider_check_map_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 1u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_six(object);
		return;
	case 3:
	case 6:
		enemy_set_state_five(object);
		return;
	case 1:
		enemy_set_state_by_direction(object);
		return;
	case 2:
		enemy_set_state_by_direction_reversed(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 7:
	case 8:
	case 9:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 0:
	case 11:
	case 12:
		*p_updated_x_position = handle_group_window_position(*p_updated_x_position, object);
		return;
	}
}

/* Checks if the group object is in a window region and updates its state, facing direction, and timers
   based on proximity thresholds. */
uint32_t handle_group_window_position(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u || stage_target_matched != 0u)
	{
		if (timed_spawns_halted == 0u || boss_active != 0u)
			return x_position;
		angle = 0x40u;
		if (OBJECT(object)->x >= 0x50u)
		{
			angle = 0xC0u;
			if (OBJECT(object)->x >= 0x1B0u)
			{
				if (angle == OBJECT(object)->angle)
					return x_position;
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				OBJECT(object)->action = 1u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(object)->angle)
			return x_position;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	if (OBJECT(object)->wait == 0u)
	{
		OBJECT(object)->action = 0x18u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	wait = OBJECT(object)->wait;
	OBJECT(object)->wait = wait - 1u;
	if (wait != 1u)
	{
		if (timed_spawns_halted == 0u || boss_active != 0u)
			return x_position;
		angle = 0x40u;
		if (OBJECT(object)->x >= 0x50u)
		{
			angle = 0xC0u;
			if (OBJECT(object)->x >= 0x1B0u)
			{
				if (angle == OBJECT(object)->angle)
					return x_position;
				OBJECT(object)->angle = angle;
				OBJECT(object + 0x80u)->angle = angle;
				OBJECT(object + 0x100u)->angle = angle;
				OBJECT(object)->action = 1u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(object)->angle)
			return x_position;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return x_position;
	}
	OBJECT(object)->action = 0x18u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	return x_position;
}

/* Resolves the rider's map collision by checking sprite and map hits at several probe points and sets
   the object's state, direction and position accordingly. */
void resolve_rider_wall_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(object)->action = 6u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
			{
				enemy_set_state_seven(object);
				return;
			}
			angle = (uint8_t)(0u - OBJECT(object)->angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->action = 2u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 0x16u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 1:
		enemy_set_state_by_direction(object);
		return;
	case 2:
		enemy_set_state_by_direction_reversed(object);
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 12:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 3:
	case 6:
		start_shoot_state(object);
		return;
	case 4:
		*p_y_position = handle_window_group_position(*p_y_position, object);
		return;
	}
}

/* Sets the object's state to shooting and clears its animation timers. */
void start_shoot_state(uint32_t object)
{
	OBJECT(object)->action = 0x16u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Passes the group object's position through the window position handler. */
uint32_t handle_window_group_position(uint32_t x_position, uint32_t group_object)
{
	return handle_group_window_position(x_position, group_object);
}

/* Checks the rider's landing on a surface or sprite, nudges the position up when no ground is found
   below, and sets the resulting state such as walking, idle, climbing, or cloning. */
void resolve_rider_collision_direction(uint16_t angle, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_probe_y = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	angle = (uint16_t)((angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(angle, y_position, tile_number, object, p_collision_tile, p_distance, p_y_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_distance = (*p_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		angle = (uint16_t)((angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(angle, speed, initial_angle, tile_number, object, p_collision_tile, p_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	OBJECT(object)->y += (*p_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 3:
	case 6:
		enemy_set_state_five(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 1:
		*p_y_position = handle_left_window_group(*p_y_position, object);
		return;
	case 2:
		*p_y_position = handle_right_window_group(*p_y_position, object);
		return;
	}
}

/* When the group faces left, resets its state and timers; otherwise delegates to the window position
   handler. */
uint32_t handle_left_window_group(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle >= 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 4u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* When the group faces right, resets its state and timers; otherwise delegates to the window position
   handler. */
uint32_t handle_right_window_group(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle < 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 4u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Handles the rider's ramp state by checking map and sprite collisions, adjusting position and speed,
   and transitioning to walking, idle, jumping, or a window group based on the collision type. */
void rider_handle_ramp_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_y_position = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 4u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, object_2);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		adjusted_y_position = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_y_position;
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = adjusted_y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	OBJECT(object)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 6:
		enemy_set_state_five(object);
		return;
	case 4:
		enemy_set_state_two(object);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		start_walk_right_state(object);
		return;
	case 8:
		start_idle_state(object);
		return;
	case 10:
		start_clone_from_source(object, *p_target_slot);
		return;
	case 1:
		*p_updated_x_position = handle_right_window_group_slow(*p_updated_x_position, object);
		return;
	case 2:
		*p_updated_x_position = handle_left_window_group_slow(*p_updated_x_position, object);
		return;
	}
}

/* When the group faces right, sets state 3 and resets timers; otherwise delegates to the window position
   handler. */
uint32_t handle_right_window_group_slow(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle < 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 3u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* When the group faces left, sets state 3 and resets timers; otherwise delegates to the window position
   handler. */
uint32_t handle_left_window_group_slow(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)OBJECT(group_object)->angle >= 0)
		return handle_group_window_position(x_position, group_object);
	OBJECT(group_object)->action = 3u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Handles the rider's jump state by checking map and sprite collisions at the current position, then
   initiating a jump, checking for landing, or resolving the landing based on the jump phase counter. */
void rider_handle_jump_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t fallback_x = 0, secondary_angle = 0, speed = 0, target_y = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		secondary_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_collision_jump(x_position, speed, secondary_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		target_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		fallback_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_jump_landing(x_position, target_y, fallback_x, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		target_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		enemy_resolve_landing(x_position, target_y, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a collision and if one is found checks for a second obstacle ahead, then jumps upward with
   the appropriate speed. */
void enemy_check_collision_jump(uint16_t angle, uint16_t speed, uint16_t secondary_angle, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object = 0, second_check_angle = 0, y_position_2 = 0;

	y_position = (y_position & ~0xFFFFu) | (uint16_t)angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = speed;
	probe_tile_number_8_15 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, &collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 5u;
		OBJECT(enemy)->animation_flags = 0u;
		second_check_angle = secondary_angle;
		fetch_x_offset_0_7 = second_check_angle;
		y_position_2 = (uint16_t)(map_tile + 0x28u);
		check_sprite_collision(map_tile, enemy, 0u, &collision_tile, &y_distance, &second_check_angle, &y_position_2, p_target_slot, &carry, &extend);
		if (carry)
		{
			collision_tile = (collision_tile & ~0xFFu) | 8u;
			if ((int8_t)OBJECT(enemy)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
			object = enemy;
			y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 8u;
			if ((int8_t)OBJECT(enemy)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x540u;
			ground_distance_0_7 = y_distance;
			object = enemy;
			y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_y_position = y_position;
}

/* Checks the enemy's jump arc against the map and sprites, landing on valid tiles or falling to the
   ground and resetting its velocity. */
void enemy_check_jump_landing(uint16_t target_x, uint16_t target_y, uint16_t fallback_x, uint32_t target_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t collision_distance = *p_collision_distance;
	uint32_t adjusted_x = *p_adjusted_x;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, y_position = 0;
	uint16_t stack = 0;

	check_group_in_window(enemy, &adjusted_x, &ignored, &carry);
	if (carry && OBJECT(enemy)->wait != 0u)
		OBJECT(enemy)->wait--;
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		adjusted_x = (uint16_t)target_x;
		fetch_x_offset_0_7 = adjusted_x;
		y_position = 0x25u;
		probe_tile_number_8_15 = target_tile;
		check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			adjusted_x = fallback_x;
			fetch_x_offset_0_7 = adjusted_x;
			y_position = (uint16_t)target_tile;
			probe_tile_number_8_15 = target_tile;
			check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
				OBJECT(enemy)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
			{
				adjusted_x = (uint16_t)target_x;
				fetch_x_offset_0_7 = adjusted_x;
				y_position = target_y;
				probe_tile_number_8_15 = target_tile;
				check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
					{
						stack = (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						adjusted_x = (uint16_t)target_x;
						fetch_x_offset_0_7 = adjusted_x;
						y_position = (uint16_t)(target_y - 8u);
						probe_tile_number_8_15 = target_tile;
						check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = collision_tile;
						if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 6u && (uint8_t)probe_tile_kind_0_15 != 3u))
						{
							collision_distance = (collision_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = collision_distance;
							OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(enemy)->x_acceleration = 0;
							OBJECT(enemy)->x_speed = 0;
							OBJECT(enemy)->y_acceleration = 0;
							OBJECT(enemy)->y_speed = 0;
							OBJECT(enemy)->step++;
							OBJECT(enemy + 0x100u)->flags |= 0x40u;
						}
						else
						{
							collision_distance = (collision_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = collision_distance;
						}
					}
					else
					{
						OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->x_speed = 0;
						OBJECT(enemy)->y_acceleration = 0;
						OBJECT(enemy)->y_speed = 0;
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			OBJECT(enemy)->y += (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			start_walk_left_state(enemy);
		}
	}
	*p_collision_tile = collision_tile;
	*p_collision_distance = collision_distance;
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Sets up the object's flags and animation frame for a special state and clears its animation timers. */
void start_special_state(uint32_t object)
{
	OBJECT(object)->y = 0x10u;
	OBJECT(object)->flags |= 0x20u;
	OBJECT(object)->combat &= 0x3Fu;
	OBJECT(object)->combat_detail &= ~0xFu;
	OBJECT(object)->hit = (OBJECT(object)->angle & ~0xFu) | 1u;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks the tile the enemy lands on and sets its next state accordingly, such as idle, walking left, or
   a special state. */
void enemy_resolve_landing(uint16_t target_x, uint16_t target_y, uint32_t target_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, y_position = 0;

	adjusted_x = (uint16_t)target_x;
	fetch_x_offset_0_7 = adjusted_x;
	y_position = target_y;
	check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(enemy);
			break;
		case 8:
			start_idle_state(enemy);
			break;
		case 10:
			start_clone_from_source(enemy, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_eighteen(enemy);
			break;
		case 4:
			set_state_nineteen(enemy);
			break;
		}
	}
	*p_adjusted_x = (*p_adjusted_x & 0xFFFF0000u) | (adjusted_x & 0xFFFFu);
}

/* Sets the object's state byte to eighteen and clears its sub-state, velocity and position fields. */
void set_state_eighteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state byte to nineteen and clears its sub-state, velocity and position fields. */
void set_state_nineteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Updates the rider's map direction, then checks for a sprite hit with recoil or drifts and sets landing
   state depending on its sub-state. */
void enemy_rider_check_recoil(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_sprite_hit_recoil(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_drift_and_check_landing(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		enemy_set_landing_state(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision at the given position; on a hit it sets the object's state to 22 and applies
   a recoil with speed 100, otherwise sets its state to 7. */
void check_sprite_hit_recoil(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_target, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_target = *p_x_target;
	uint32_t carry = 0, extend = 0;
	uint32_t object_2 = 0, y_position_2 = 0;

	x_target = (x_target & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, &y_distance, &x_target, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_line;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x16u;
		OBJECT(object)->animation_flags = 0u;
		tile_line = (tile_line & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(object)->angle < 0)
			tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
		object_2 = object;
		x_target = set_sprite_direction_vector((uint8_t)tile_line, (uint16_t)y_distance, object_2);
	}
	*p_tile_line = tile_line;
	*p_y_distance = y_distance;
	*p_x_target = x_target;
}

/* Moves the enemy with drift and checks its jump arc against the map and sprites to find a landing
   position. */
void enemy_drift_and_check_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t frame_counter = *p_frame_counter;
	uint16_t fallback_x = 0, target_y = 0;

	move_object_with_drift(enemy);
	direction = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	target_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	fallback_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	enemy_check_jump_landing(direction, target_y, fallback_x, tile_number, enemy, p_collision_tile, p_collision_distance, &frame_counter, p_target_slot);
	*p_frame_counter = (*p_frame_counter & 0xFFFF0000u) | (frame_counter & 0xFFFFu);
}

/* Moves the object's position by a drift velocity, choosing a different drift when a facing flag is set,
   unless a movement lock is active. */
void move_object_with_drift(uint32_t object)
{
	if ((OBJECT(object + 0x100u)->flags & 0x40u) != 0u)
		return;
	if ((OBJECT(object)->contact_mask & 0x20u) == 0u)
	{
		OBJECT(object + 0x100u)->sprite_y += layer_a_moved_y;
		OBJECT(object + 0x100u)->sprite_x += 0u - layer_a_moved_x;
		return;
	}
	OBJECT(object + 0x100u)->sprite_y += layer_b_moved_y;
	OBJECT(object + 0x100u)->sprite_x += 0u - layer_b_moved_x;
}

/* Resolves the enemy's landing state based on the tile it lands on, setting it to idle, walking, or a
   special state. */
void enemy_set_landing_state(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint16_t target_y = 0;
	uint32_t enemy_animation_frame = 0;

	direction = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	target_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	enemy_resolve_landing(direction, target_y, tile_number, enemy, p_collision_tile, p_collision_distance, &enemy_animation_frame, p_target_slot);
	*p_frame_counter = (*p_frame_counter & 0xFFFF0000u) | (enemy_animation_frame & 0xFFFFu);
}

/* Updates the rider's map direction, then checks for a sprite hit with knockback, checks windows and
   collisions, or sets state based on the tile hit. */
void enemy_rider_check_knockback(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t alternate_x = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_sprite_hit_knockback(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		alternate_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		enemy_check_window_and_collide(x_position, y_position, alternate_x, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		enemy_check_collision_set_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision at the given position; on a hit it sets the object's state to 6 and applies
   knockback with speed 56 or 100 depending on game flags, otherwise sets its state to 7. */
void check_sprite_hit_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_target, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_target = *p_x_target;
	uint32_t carry = 0, extend = 0;
	uint32_t object_2 = 0, y_position_2 = 0;

	x_target = (x_target & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, &y_distance, &x_target, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_line;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 6u;
		OBJECT(object)->animation_flags = 0u;
		if (stage_number != 5u || stage_target_matched == 0u)
		{
			tile_line = (tile_line & ~0xFFu) | 0xCu;
			if ((int8_t)OBJECT(object)->angle < 0)
				tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			ground_distance_0_7 = y_distance;
			object_2 = object;
			x_target = set_sprite_direction_vector((uint8_t)tile_line, (uint16_t)y_distance, object_2);
		}
		else
		{
			tile_line = (tile_line & ~0xFFu) | 0x10u;
			if ((int8_t)OBJECT(object)->angle < 0)
				tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
			object_2 = object;
			x_target = set_sprite_direction_vector((uint8_t)tile_line, (uint16_t)y_distance, object_2);
		}
	}
	*p_tile_line = tile_line;
	*p_y_distance = y_distance;
	*p_x_target = x_target;
}

/* Checks whether the enemy is in a window region and performs sprite collision checks at several
   offsets, adjusting its movement and landing state based on what it hits. */
void enemy_check_window_and_collide(uint16_t x_position, uint16_t y_position, uint16_t alternate_x, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t y_distance = *p_y_distance;
	uint32_t collision_y = *p_collision_y;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	check_group_in_window(enemy, &collision_y, &ignored, &carry);
	if (carry && OBJECT(enemy)->wait != 0u)
		OBJECT(enemy)->wait--;
	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if (OBJECT(enemy)->y_speed < 0)
	{
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		collision_y = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_y;
		y_position_2 = 0x25u;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = tile_line;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			collision_y = alternate_x;
			fetch_x_offset_0_7 = collision_y;
			y_position_2 = (uint16_t)tile_number;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = tile_line;
			if (carry && ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u))
				OBJECT(enemy)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
			{
				collision_y = (uint16_t)x_position;
				fetch_x_offset_0_7 = collision_y;
				y_position_2 = y_position;
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = tile_line;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 6u || (uint8_t)probe_tile_kind_0_15 == 3u)
					{
						stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						collision_y = (uint16_t)x_position;
						fetch_x_offset_0_7 = collision_y;
						y_position_2 = (uint16_t)(y_position - 8u);
						probe_tile_number_8_15 = tile_number;
						check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = tile_line;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
							OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(enemy)->x_acceleration = 0;
							OBJECT(enemy)->x_speed = 0;
							OBJECT(enemy)->y_acceleration = 0;
							OBJECT(enemy)->y_speed = 0;
							OBJECT(enemy)->step++;
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
						}
					}
					else
					{
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(enemy)->x_acceleration = 0;
						OBJECT(enemy)->x_speed = 0;
						OBJECT(enemy)->y_acceleration = 0;
						OBJECT(enemy)->y_speed = 0;
						OBJECT(enemy)->step++;
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			start_walk_left_state(enemy);
		}
	}
	*p_tile_line = tile_line;
	*p_y_distance = y_distance;
	*p_collision_y = (*p_collision_y & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Performs a single sprite collision check at the enemy's position and sets its state based on the tile
   type hit, such as idle, walking left, or landing on a platform. */
void enemy_check_collision_set_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_y = 0, y_position_2 = 0;

	collision_y = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(enemy);
			break;
		case 8:
			start_idle_state(enemy);
			break;
		case 10:
			start_clone_from_source(enemy, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_eighteen(enemy);
			break;
		case 4:
			set_state_nineteen(enemy);
			break;
		}
	}
	*p_collision_y = (*p_collision_y & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Updates the rider's map direction while walking left, then sets state forty-three, checks for a
   platform, or transitions based on the tile type. */
void enemy_rider_walk_left_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			set_state_forty_three(enemy);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_walk_left_platform(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_transition_tile(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state to forty-three, increments its sub-state, clears its velocity fields and sets
   a vertical offset. */
void set_state_forty_three(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks for a platform under the object walking left, resetting its timer or falling through if none is
   found. */
void check_walk_left_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		result_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = result_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		start_walk_left_state(object);
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Checks the collision tile the object is standing on and transitions its state based on the tile type. */
void check_transition_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			enemy_set_state_seven(object);
			break;
		case 8:
			start_idle_state(object);
			break;
		case 10:
			start_clone_from_source(object, *p_target_slot);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_eighteen(object);
			break;
		case 4:
			set_state_nineteen(object);
			break;
		}
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* When the window flag is set, checks for a sprite collision; on a hit it resets the rider state,
   otherwise calls handle_group_window_timeout. When the flag is clear, it increments the timer,
   generates a random direction, and launches the rider with a direction vector. */
void enemy_rider_window_timeout(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_offset = 0;
	uint32_t left_caller = 0, object = 0, random_seed = 0, y_position = 0;

	y_offset = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = y_offset;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	update_rider_map_animations(x_position, y_offset, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, &random_seed, p_target_slot);
	if (OBJECT(enemy)->step != 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position = y_offset;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			probe_y_0_15 = y_offset;
			*p_updated_x_position = handle_group_window_timeout(*p_updated_x_position, enemy);
			return;
		}
		OBJECT(enemy)->action = 0x10u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		probe_y_0_15 = y_offset;
		return;
	}
	OBJECT(enemy)->step++;
	random_seed = generate_random_seed(random_seed);
	OBJECT(enemy)->wait = ((uint8_t)random_seed >> 4) + 0x18u;
	OBJECT(enemy)->animation = 0xCu;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = 0;
	*p_collision_tile &= ~0xFFu;
	OBJECT(enemy)->angle = *p_collision_tile;
	OBJECT(enemy)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object = enemy;
	probe_y_0_15 = y_offset;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
}

/* Decrements a timer while the group object remains in a window and transitions its state when the timer
   expires. */
uint32_t handle_group_window_timeout(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u)
		return x_position;
	if (OBJECT(object)->wait != 0u)
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait != 1u)
			return x_position;
	}
	OBJECT(object)->action = 0x1Bu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	return x_position;
}

/* Checks the state transition, updates map animations, checks for a sprite collision to land on, or
   launches the rider upward with a randomised animation and speed. */
void rider_jump_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint16_t rider_y_position = 0;
	uint32_t left_caller = 0, object_2 = 0, random_seed = 0, y_position = 0;

	rider_y_position = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = rider_y_position;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	update_rider_map_animations(x_position, rider_y_position, tile_number, object, p_collision_tile, p_y_distance, p_x_result, &random_seed, p_target_slot);
	if (OBJECT(object)->step != 0u)
	{
		*p_x_result = (*p_x_result & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_x_result;
		y_position = rider_y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_result, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			probe_y_0_15 = rider_y_position;
			*p_x_result = handle_group_window_timeout(*p_x_result, object);
			return;
		}
		angle = 0xC0u;
		if (OBJECT(object)->x < 0x100u)
			angle = 0x40u;
		OBJECT(object)->angle = angle;
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->action = 6u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		probe_y_0_15 = rider_y_position;
		return;
	}
	OBJECT(object)->step++;
	random_seed = generate_random_seed(random_seed);
	OBJECT(object)->wait = ((uint8_t)random_seed >> 4) + 0x18u;
	OBJECT(object)->animation = 0xDu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = 0;
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	OBJECT(object)->angle = *p_collision_tile;
	OBJECT(object)->target_angle = *p_collision_tile;
	*p_y_distance = 0x140u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	probe_y_0_15 = rider_y_position;
	*p_x_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Updates map animations then checks the tile above for climbing up or reacts to an enemy collision
   based on the rider's sub-state. */
void rider_climb_up_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_result = *p_x_result;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_climb_up_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_enemy_collision_react(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Checks the collision tile above the object, applies a positional offset to climb onto it, and sets the
   animation type. */
void check_climb_up_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xEu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_collision_tile = collision_tile;
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Checks for a collision at the enemy's position and, when the enemy is in a window, transitions it to a
   new state based on the collision type. */
void check_enemy_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0;
	uint32_t adjusted_x_position = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, enemy, 0u, p_collision_tile, p_y_distance, &adjusted_x_position, p_target_slot);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		adjusted_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = adjusted_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &adjusted_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, enemy, p_collision_tile, p_y_distance, &adjusted_x_position, p_target_slot);
				break;
			case 6:
				enemy_set_state_five(enemy);
				break;
			case 1:
				enemy_set_state_by_direction(enemy);
				break;
			case 2:
				enemy_set_state_by_direction_reversed(enemy);
				break;
			case 4:
				enemy_set_state_two(enemy);
				break;
			case 0:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				start_walk_right_state(enemy);
				break;
			case 8:
				start_idle_state(enemy);
				break;
			case 10:
				start_clone_from_source(enemy, *p_target_slot);
				break;
			}
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (adjusted_x_position & 0xFFFFu);
}

/* Updates map animations then checks the tile below for climbing down or reacts to a window collision
   based on the rider's sub-state. */
void rider_climb_down_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_result = *p_x_result;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_climb_down_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_window_collision_react(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Checks the collision tile below the object, resets its vertical timers, and sets the animation type
   for climbing down. */
void check_climb_down_tile(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xFu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Checks for a collision at the enemy's position and, when the enemy is inside a window, transitions it
   to a new state based on the collision type. */
void check_window_collision_react(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_result = *p_x_result;
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		x_result = (uint16_t)x_position;
		fetch_x_offset_0_7 = x_result;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &x_result, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, enemy, p_collision_tile, p_y_distance, &x_result, p_target_slot);
				break;
			case 6:
				enemy_set_state_five(enemy);
				break;
			case 1:
				enemy_set_state_by_direction(enemy);
				break;
			case 2:
				enemy_set_state_by_direction_reversed(enemy);
				break;
			case 4:
				enemy_set_state_two(enemy);
				break;
			case 0:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				start_walk_right_state(enemy);
				break;
			case 8:
				start_idle_state(enemy);
				break;
			case 10:
				start_clone_from_source(enemy, *p_target_slot);
				break;
			}
		}
	}
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Dispatches the rider's sub-state to the matching handler for landing, launching a projectile, sprite
   collision, or grab collision. */
void dispatch_rider_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		rider_land_on_map(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_substate_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_sprite_in_substate(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_sprite_collision_grab(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the map direction, advances the sub-state timer, and sets the rider's animation facing
   direction after landing on a surface. */
void rider_land_on_map(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint8_t angle = 0;
	uint16_t y_position = 0;
	uint32_t map_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &map_x_position, p_target_slot);
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x10u;
	OBJECT(object)->animation_flags = 0u;
	angle = 0xC0u;
	if (OBJECT(object)->x < 0x100u)
		angle = 0x40u;
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object + 0x80u)->draw_order = 0x40u;
	OBJECT(object + 0x100u)->draw_order = 0x40u;
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (map_x_position & 0xFFFFu);
}

/* If the projectile flag is set, updates map direction, clears the flag, resets velocities, and sets the
   sprite direction vector to launch a projectile. */
void rider_substate_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t ignored = 0, object_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, &y_distance, &ignored, p_target_slot);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	y_distance = (y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = y_distance;
	object_2 = object;
	*p_x_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)y_distance, object_2);
	*p_y_distance = y_distance;
}

/* Checks the rider's map direction and sprite collision, and when a sprite is hit it adjusts the
   object's position, clears its movement, and increments a counter. */
void check_rider_sprite_in_substate(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* When the grab flag is set, checks sprite collision and transitions the object's state based on the
   collision tile type (grab, idle, clone, or state eighteen or nineteen). */
void check_rider_sprite_collision_grab(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(object);
		else
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 5:
				enemy_set_state_seven(object);
				break;
			case 8:
				start_idle_state(object);
				break;
			case 10:
				start_clone_from_source(object, *p_target_slot);
				break;
			case 0:
			case 1:
			case 2:
			case 3:
			case 6:
			case 7:
			case 9:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				set_state_eighteen(object);
				break;
			case 4:
				set_state_nineteen(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Unused: Checks the rider for map and sprite collisions and, on a hit, adjusts its position, sets a
   facing byte, and transitions it to state forty-three or seven depending on the collision result. */
void unreached_04c9fc(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint8_t direction = 0;
	uint16_t map_animation_row = 0, speed = 0;
	uint32_t collision_y_offset = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;
	uint8_t hit_counter = 0;

	map_animation_row = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	update_rider_map_animations(x_position, map_animation_row, tile_number, object, &collision_tile, &y_distance, &ignored_2, &ignored_3, &ignored);
	if (mem_read8(object + 0x73u) == 0u)
	{
		collision_y_offset = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_y_offset;
		y_position_2 = map_animation_row;
		check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &collision_y_offset, &y_position_2, &ignored, &carry, &extend);
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		mem_write16(object + 0x54u, mem_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu)));
		mem_write8(object + 0x13u, 0x11u);
		mem_write8(object + 0x16u, 0u);
		direction = mem_read8(object + 0x26u);
		speed = 0x100u;
		ground_distance_0_7 = 0x100u;
		object_2 = object;
		set_sprite_direction_vector(direction, speed, object_2);
		return;
	}
	d6 = (uint16_t)y_position;
	fetch_x_offset_0_7 = d6;
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry == 0u || (uint8_t)collision_tile != 5u)
	{
		mem_write16(object + 0x54u, mem_read16(object + 0x54u) - 8u);
		enemy_set_state_seven(object);
		return;
	}
	d6 = (uint16_t)x_position;
	fetch_x_offset_0_7 = d6;
	y_position_2 = map_animation_row;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	mem_write16(object + 0x54u, mem_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu)));
	if ((uint8_t)collision_tile != 5u)
	{
		enemy_set_state_seven(object);
		return;
	}
	check_group_in_window(object, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
		return;
	if (mem_read8(object + 0x72u) != 0u)
	{
		hit_counter = mem_read8(object + 0x72u);
		mem_write8(object + 0x72u, hit_counter - 1u);
		if (hit_counter == 1u)
		{
			mem_write8(object + 0x2Au, 0x2Bu);
			mem_write8(object + 0x73u, 0u);
			mem_write16(object + 0x7Au, 0u);
			mem_write16(object + 0x78u, 0u);
			mem_write16(object + 0x7Eu, 0u);
			mem_write16(object + 0x7Cu, 0u);
		}
		return;
	}
	mem_write8(object + 0x2Au, 0x2Bu);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Checks the rider's state-20 flag and, if not entered, dispatches to ledge walking, window frame
   update, entity state dispatch, or state forty-four based on its state byte. */
void update_rider_dispatch_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, object, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_walk_left_ledge((uint16_t)x_position, y_position_2, *p_tile_number, object, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			y_position = update_group_window_frame(y_position, object);
			break;
		case 2:
			dispatch_entity_phase_state(object, &x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position);
			break;
		case 3:
			set_state_forty_four(object);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a ledge under the object walking left, flips its facing direction if there is no ground, or
   sets the animation type if ground is found. */
void check_walk_left_ledge(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	result_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time_byte = 1u;
		OBJECT(object)->sub_step = 0u;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = OBJECT(object)->angle;
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Decrements a frame timer for the group object in a window and advances its animation frame when the
   timer reaches one. */
uint32_t update_group_window_frame(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t action_time_byte = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		action_time_byte = OBJECT(object)->action_time_byte;
		OBJECT(object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	return x_position;
}

/* Reads the object's state byte and dispatches to the matching handler for that state (explosion init,
   delayed sprite, window group, explosion frame, cleanup, or direction flip). */
void dispatch_entity_phase_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t angle = *p_angle;
	uint32_t direction = *p_direction;
	uint16_t phase_state = 0;

	phase_state = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch ((uint32_t)(int16_t)phase_state)
	{
	case 0:
		init_explosion_object(object);
		break;
	case 4:
		tick_entity_delayed_sprite(phase_state, object, p_x_position, p_tile_number, p_tile_line, &angle, &direction);
		break;
	case 8:
		update_window_group(object, &angle, &direction);
		break;
	case 12:
		advance_explosion_frame(object);
		break;
	case 16:
		start_explosion_state(object);
		break;
	case 20:
		force_explosion_final_frame(object);
		break;
	case 24:
		start_explosion_cleanup(object);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Sets the object's state to forty-four, loads a facing byte from a rank table, sets its sub-state and
   resets its animation counter. */
void set_state_forty_four(uint32_t object)
{
	OBJECT(object)->action_time_byte = TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	OBJECT(object)->animation = 0xAu;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 1u;
}

/* Dispatches the rider's window phase to advance the entry, update the window group, or check the window
   and set direction. */
void dispatch_rider_window_phase(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			advance_rider_window_entry((uint16_t)*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 1:
			update_window_group_state(rider, p_x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 2:
			check_window_and_set_direction((uint16_t)*p_x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Refreshes the rider's sprite visibility, increments its state byte, sets its facing and animation
   bytes, and checks for a window offset to apply. */
void advance_rider_window_entry(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, window_y_position = 0;

	refresh_sprite_visibility(object);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &window_y_position, &ignored, &ignored_2);
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	if (OBJECT(object)->kind == 0x31u)
		OBJECT(object + 0x180u)->angle = OBJECT(object)->angle;
	OBJECT(object)->animation = 0x18u;
	OBJECT(object)->animation_flags = 0u;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &window_y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (window_y_position & 0xFFFFu);
}

/* Checks whether the object is in a window (type 11) or finds a sprite collision; if so, sets the
   object's facing flags and timer, and applies the window's position offset. */
void check_window_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position_2 = 0;
	uint32_t x_fixed_offset = 0, y_fixed_offset = 0;

	if (OBJECT(object)->action == 0xBu)
	{
		target_slot = OBJECT(object + 0x80u)->link;
		x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
		OBJECT(object)->x_fraction = x_fixed_offset;
		OBJECT(object)->x = x_fixed_offset >> 16;
		y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
		OBJECT(object)->y_fraction = y_fixed_offset;
		OBJECT(object)->y = y_fixed_offset >> 16;
	}
	else
	{
		direction = (uint16_t)x_position;
		fetch_x_offset_0_7 = direction;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, &direction, &y_position_2, &target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
			{
				OBJECT(object)->contact_mask &= 0xCFu;
				OBJECT(object)->contact_mask |= 0x20u;
				OBJECT(object)->draw_order = 8u;
				OBJECT(object + 0x80u)->draw_order = 8u;
				OBJECT(object + 0x100u)->draw_order = 8u;
				x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
				OBJECT(object)->x_fraction = x_fixed_offset;
				OBJECT(object)->x = x_fixed_offset >> 16;
				y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
				OBJECT(object)->y_fraction = y_fixed_offset;
				OBJECT(object)->y = y_fixed_offset >> 16;
			}
			else if ((uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				OBJECT(object)->contact_mask &= 0xCFu;
				OBJECT(object)->contact_mask |= 0x10u;
				OBJECT(object)->draw_order = 0x20u;
				OBJECT(object + 0x80u)->draw_order = 0x20u;
				OBJECT(object + 0x100u)->draw_order = 0x20u;
				if (OBJECT(object)->kind != 0x31u)
				{
					x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
					OBJECT(object)->x_fraction = x_fixed_offset;
					OBJECT(object)->x = x_fixed_offset >> 16;
					y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
					OBJECT(object)->y_fraction = y_fixed_offset;
					OBJECT(object)->y = y_fixed_offset >> 16;
				}
				else
				{
					OBJECT(object + 0x180u)->draw_order = 0x20u;
					x_fixed_offset = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
					OBJECT(object)->x_fraction = x_fixed_offset;
					OBJECT(object)->x = x_fixed_offset >> 16;
					y_fixed_offset = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
					OBJECT(object)->y_fraction = y_fixed_offset;
					OBJECT(object)->y = y_fixed_offset >> 16;
				}
			}
		}
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
	*p_target_slot = target_slot;
}

/* Checks the window group for collisions and dispatches its state machine through explosion, sprite, and
   update phases based on the group's sub-state. */
void update_window_group_state(uint32_t group_object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t x_result = *p_x_result;
	uint16_t sub_state_index = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_window_offset((uint16_t)x_position, y_position, *p_y_position, group_object, p_tile_number, p_collision_tile, &x_result, p_target_slot);
	sub_state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(group_object)->sub_step << 2);
	switch ((uint32_t)(int16_t)sub_state_index)
	{
	case 0:
		x_result = trigger_group_window_explosion(x_result, group_object);
		break;
	case 4:
		tick_entity_delayed_sprite(sub_state_index, group_object, &x_position, p_y_position, p_tile_number, p_collision_tile, &x_result);
		break;
	case 8:
		update_window_group(group_object, p_collision_tile, &x_result);
		break;
	case 12:
		advance_explosion_frame(group_object);
		break;
	case 16:
		start_explosion_state(group_object);
		break;
	case 20:
		force_explosion_final_frame(group_object);
		break;
	case 24:
		start_explosion_cleanup(group_object);
		break;
	}
	*p_x_position = x_position;
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (x_result & 0xFFFFu);
}

/* Checks whether the enemy is in a window or collides with a sprite, then sets its facing flags and
   clears its timers. */
void check_window_and_set_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
	OBJECT(object)->animation = 0x18u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Spawns an explosion object at the group object's position if it is currently inside a window region. */
uint32_t trigger_group_window_explosion(uint32_t x_position, uint32_t object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		init_explosion_object(object);
		return x_position;
	}
	return x_position;
}

/* Updates the rider's map animations and dispatches the map sub-state to window entry, window group
   update, or enemy spawn. */
void dispatch_rider_map_substate(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint16_t window_step_index = 0, y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		window_step_index = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
		switch ((uint32_t)(int16_t)window_step_index)
		{
		case 0:
			advance_rider_window_entry((uint16_t)x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 4:
			update_window_group_state(rider, &x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 8:
			spawn_enemy_with_direction(window_step_index, rider);
			break;
		}
	}
	*p_x_position = x_position;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the enemy's facing direction based on its velocity sign, generates a random action delay, and
   resets its action state. */
void spawn_enemy_with_direction(uint32_t random_seed, uint32_t enemy)
{
	random_seed = (random_seed & ~0xFFu) | 0x40u;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		random_seed = (random_seed & ~0xFFu) | (uint8_t)(0u - random_seed);
	OBJECT(enemy)->angle = random_seed;
	OBJECT(enemy + 0x80u)->angle = random_seed;
	OBJECT(enemy + 0x100u)->angle = random_seed;
	if (OBJECT(enemy)->kind == 0x31u)
		OBJECT(enemy + 0x180u)->angle = random_seed;
	random_seed = generate_random_seed(random_seed);
	OBJECT(enemy)->wait = ((uint8_t)random_seed >> 2) + 0x40u;
	OBJECT(enemy)->action = 1u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->action_time = 0u;
}

/* Checks the rider's map collision and animation, then dispatches a hit explosion, enemy state machine,
   or boss animation start based on its sub-state. */
void process_rider_collision_substate(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint16_t y_position = 0, y_speed = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			collide_hit_set_explosion(x_position, y_speed, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 1:
			direction = run_enemy_state_machine(direction, object);
			break;
		case 2:
			start_boss_object_animation(object);
			break;
		}
	}
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks sprite collision for the object, flips direction on miss, and on hit increments the hit counter
   and resets the explosion state. */
void collide_hit_set_explosion(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_component = 0, y_position = 0;

	y_component = (uint16_t)direction;
	fetch_x_offset_0_7 = y_component;
	y_position = y_speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_component, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->sub_step = 0u;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (y_component & 0xFFFFu);
}

/* Dispatches the enemy's state by reading its state byte, running the matching explosion, speed,
   animation, or window check routine. */
uint32_t run_enemy_state_machine(uint32_t unused_data, uint32_t object)
{
	uint16_t state_shifted = 0;

	state_shifted = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->sub_step << 2);
	switch ((uint32_t)(int16_t)state_shifted)
	{
	case 12:
		advance_explosion_frame(object);
		return unused_data;
	case 20:
		force_explosion_final_frame(object);
		return unused_data;
	case 24:
		start_explosion_cleanup(object);
		return unused_data;
	case 0:
		return init_window_group(unused_data, object);
	case 4:
		set_object_speed(state_shifted, object);
		return unused_data;
	case 8:
		advance_boss_animation_frame(object);
		return unused_data;
	case 16:
		start_explosion_large(object);
		return unused_data;
	case 28:
		check_boss_reached_player(object);
		return unused_data;
	}
	unreachable();
}

/* Activates the boss object's animation by setting its active flag and resetting its animation frame
   counter to zero. */
void start_boss_object_animation(uint32_t object)
{
	OBJECT(object)->step = 1u;
	OBJECT(object)->sub_step = 0u;
}

/* Sets up a group object's state, reads its tile from a table indexed by a global, and checks whether
   its position falls inside a window region. */
uint32_t init_window_group(uint32_t camera_x, uint32_t group)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	OBJECT(group)->table = 0x15838u;
	if (OBJECT(group)->kind == 0x31u)
		OBJECT(group)->table = 0x1588Cu;
	OBJECT(group)->terrain_flags &= 0xFFu;
	OBJECT(group)->action_time_byte = TABLE8(data_015a1c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
	check_group_in_window(group, &camera_x, &ignored, &inside_window);
	if (inside_window == 0u)
		OBJECT(group)->action_time_byte = 1u;
	OBJECT(group)->wait = 0u;
	OBJECT(group)->sub_step++;
	OBJECT(group)->animation = 0x1Eu;
	OBJECT(group)->animation_flags = 0u;
	return camera_x;
}

/* Picks a random direction from a table and sets it on the object's speed fields, respecting the facing
   direction and a countdown timer. */
void set_object_speed(uint32_t seed, uint32_t object)
{
	uint8_t facing_direction = 0;
	uint8_t wait = 0;

	if (OBJECT(object)->wait == 0u)
	{
		if ((OBJECT(object)->animation_flags & 4u) == 0u)
			return;
		seed = generate_random_seed(seed);
		facing_direction = data_04d296[seed & 7u];
		if ((OBJECT(object)->angle & 0x80u) != 0u)
			facing_direction = (uint8_t)(0u - facing_direction);
		OBJECT(object)->aim_angle = facing_direction;
		OBJECT(object)->angle = facing_direction;
		OBJECT(object + 0x80u)->angle = facing_direction;
		OBJECT(object + 0x100u)->angle = facing_direction;
		if (OBJECT(object)->kind == 0x31u)
			OBJECT(object + 0x180u)->angle = facing_direction;
		OBJECT(object)->animation = 0x1Fu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->sub_step++;
	}
	else
	{
		wait = OBJECT(object)->wait;
		OBJECT(object)->wait = wait - 1u;
		if (wait == 1u)
		{
			if ((OBJECT(object)->animation_flags & 4u) == 0u)
				return;
			seed = generate_random_seed(seed);
			facing_direction = data_04d296[seed & 7u];
			if ((OBJECT(object)->angle & 0x80u) != 0u)
				facing_direction = (uint8_t)(0u - facing_direction);
			OBJECT(object)->aim_angle = facing_direction;
			OBJECT(object)->angle = facing_direction;
			OBJECT(object + 0x80u)->angle = facing_direction;
			OBJECT(object + 0x100u)->angle = facing_direction;
			if (OBJECT(object)->kind == 0x31u)
				OBJECT(object + 0x180u)->angle = facing_direction;
			OBJECT(object)->animation = 0x1Fu;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->sub_step++;
			return;
		}
	}
}

/* Decrements the boss object's animation frame countdown and, when it reaches one, increments the frame
   index to step to the next animation frame. */
void advance_boss_animation_frame(uint32_t object)
{
	uint8_t action_time_byte = 0;

	action_time_byte = OBJECT(object)->action_time_byte;
	OBJECT(object)->action_time_byte = action_time_byte - 1u;
	if (action_time_byte == 1u)
		OBJECT(object)->sub_step++;
}

/* Starts a large explosion on an object using a different state and animation table, with the same
   explosion-cleanup check. */
void start_explosion_large(uint32_t object)
{
	uint8_t object_flags = 0, active_object_flags = 0, animation_object_flags = 0;

	object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = object_flags & ~2u;
	if ((object_flags & 2u) != 0u)
	{
		start_explosion_cleanup(object);
		return;
	}
	active_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = active_object_flags & ~1u;
	if ((active_object_flags & 1u) == 0u)
		return;
	OBJECT(object)->animation = 0xBu;
	OBJECT(object)->animation_flags = 0u;
	animation_object_flags = OBJECT(object)->script_flags;
	OBJECT(object)->script_flags = animation_object_flags & 0xEFu;
	if ((animation_object_flags & 0x10u) != 0u)
	{
		OBJECT(object)->sub_step = 7u;
		OBJECT(object)->action_time_byte = TABLE8(data_015a1c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		return;
	}
	OBJECT(object)->sub_step++;
}

/* When the boss object's flag bit 2 is set (it has reached the player), starts its attack animation,
   clears its direction, and sets its state to 0x1E. */
void check_boss_reached_player(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->sub_step = 1u;
		OBJECT(object)->wait = 0u;
		OBJECT(object)->animation = 0x1Eu;
		OBJECT(object)->animation_flags = 0u;
	}
}

/* Dispatches the rider's motion sub-state to landing, knockback, sprite collision, ground snap, or
   platform contact. */
void dispatch_rider_motion_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		process_rider_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 4:
		update_rider_knockback(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_motion_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		snap_object_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	case 16:
		update_rider_platform_contact((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_speed, p_target_slot);
		return;
	}
}

/* Processes the rider object's landing on a surface, checking map and sprite collisions and
   transitioning its state to land, fall, or slide depending on the current action. */
void process_rider_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_y_position = *p_updated_y_position;
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0, hit_type = 0, sound_byte = 0;
	uint16_t status = 0, y = 0;
	uint32_t ignored = 0, ignored_2 = 0, random_number = 0, y_position_2 = 0;

	status = OBJECT(object)->status;
	if (status == 0x15u || status == 0x16u)
	{
		OBJECT(object)->action = 0x28u;
		OBJECT(object)->step = 0u;
	}
	else if (stage_number == 4u || (OBJECT(object)->flags & 0x20u) == 0u)
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_y_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, extend, 8);
		hit_type = OBJECT(object)->hit & 0xFu;
		if (hit_type == 3u)
		{
			OBJECT(object)->action = 0x22u;
			OBJECT(object)->step = 0u;
		}
		else if (hit_type == 5u)
		{
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->action = 0x24u;
			OBJECT(object)->step = 0u;
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->flags &= ~8u;
			OBJECT(object)->mirrored = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			angle = 0x40u;
			if ((OBJECT(object)->hit & 0x80u) == 0u)
				angle = (uint8_t)(0u - angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->sub_step = 0u;
			updated_y_position = (uint16_t)x_position;
			fetch_x_offset_0_7 = updated_y_position;
			random_number = y_position;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_y_position, &random_number, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry)
			{
				random_number = generate_random_seed(random_number);
				if ((uint8_t)random_number >= 0x60u)
				{
					collision_tile = (collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
					collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
					probe_tile_kind_0_15 = collision_tile;
					OBJECT(object)->sub_step = collision_tile;
					y = OBJECT(object)->y;
					carry = y < 0x18u;
					extend = carry;
					OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x18u), 4u, extend, 16);
				}
			}
			sound_byte = 6u;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->animation = 0x20u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->action = 0x2Au;
		OBJECT(object)->step = 0u;
	}
	*p_collision_tile = collision_tile;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Unused: Sets the object's type byte to 0x23 and clears its active flag, likely a reset or removal path
   that is never reached. */
void unreached_04d412(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x23u);
	mem_write8(object + 0x73u, 0u);
}

/* Updates the rider's map collision and applies a knockback velocity vector upward when the object is in
   a knocked-back state. */
void update_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_speed, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		if ((OBJECT(object)->hit & 0xFu) == 5u)
		{
			OBJECT(object)->sub_step = 0u;
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if ((int8_t)OBJECT(object)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
			object_2 = object;
			*p_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if ((int8_t)OBJECT(object)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			ground_distance_0_7 = y_distance;
			object_2 = object;
			*p_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's collision with the map and other sprites, stopping it or bouncing it back with a
   forced direction vector when it hits a solid tile. */
void resolve_motion_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t distance = *p_distance;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		*p_distance = distance;
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, object);
		*p_distance = distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &distance, p_frame_counter, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_distance = distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 4u)
		{
			OBJECT(object)->animation = 0x21u;
			OBJECT(object)->animation_flags = 0u;
		}
		OBJECT(object)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		*p_distance = distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		if (stage_number == 5u && layer_a_progress >= 0x9E0u)
		{
			*p_distance = distance;
			return;
		}
	}
	else if ((uint8_t)probe_tile_kind_0_15 != 6u)
	{
		if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			*p_distance = distance;
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 4u)
		{
			OBJECT(object)->animation = 0x21u;
			OBJECT(object)->animation_flags = 0u;
		}
		OBJECT(object)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		distance = (distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = distance;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
		*p_distance = distance;
		return;
	}
	OBJECT(object)->x_speed = 0;
	saved_probe_tile_kind_0 = probe_tile_kind_0_15;
	stack = (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = 0xFFE8u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
	{
		*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_tile;
		distance = (int16_t)stack;
		ground_distance_0_7 = distance;
		*p_distance = distance;
		return;
	}
	*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
	probe_tile_kind_0_15 = *p_collision_tile;
	distance = (int16_t)stack;
	ground_distance_0_7 = distance;
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
	}
	OBJECT(object)->y += (distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	distance = (distance & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = distance;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)distance, object_2);
	*p_distance = distance;
}

/* Checks for a map collision and then a sprite collision to detect ground landing, snaps the object to
   the surface, clears its vertical state, and increments its landing counter. */
void snap_object_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint16_t sprite_flags = 0;
	uint32_t count = 0, y_position = 0;
	uint16_t stack = 0;

	count = (uint16_t)x_position;
	fetch_x_offset_0_7 = count;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &y_distance, &count, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
		{
			count = (uint16_t)x_position;
			fetch_x_offset_0_7 = count;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &count, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(object)->x_acceleration = 0;
					OBJECT(object)->x_speed = 0;
					OBJECT(object)->y_acceleration = 0;
					OBJECT(object)->y_speed = 0;
					OBJECT(object)->animation_flags &= ~4u;
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						count = (uint16_t)x_position;
						fetch_x_offset_0_7 = count;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &count, &y_position, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
							OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->animation_flags &= ~4u;
							OBJECT(object + 0x80u)->animation_flags &= ~4u;
							OBJECT(object)->step++;
							OBJECT(object)->action_time = 0x3Fu;
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
						}
					}
					else
					{
						OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->animation_flags &= ~4u;
						OBJECT(object + 0x80u)->animation_flags &= ~4u;
						OBJECT(object)->step++;
						OBJECT(object)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(object)->y = 0x10u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->action_time = 0x3Fu;
		}
	}
	*p_y_distance = y_distance;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

/* Updates the rider's map collision animations and checks for contact with a platform surface. */
void update_rider_platform_contact(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, map_x_position = 0, sprite_flags = 0;

	map_x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = map_x_position;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &map_x_position, &sprite_flags, &ignored);
	*p_speed = fetch_x_offset_16_31 & ~0xFFFFu;
	probe_y_0_15 = palettes_00fff0_ADDRESS;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}

/* Checks for a sprite collision at the object's position, sets or clears the object's contact flag from
   the platform data, decrements the platform timer, and resets the object when the timer expires. */
void check_object_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint32_t platform_flags = *p_platform_flags;
	uint8_t contact_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &platform_flags, p_target_slot);
	platform_flags = LINKED(platform_flags, OBJECT(object)->action_time);
	contact_bit_index = (uint8_t)(uint16_t)platform_flags;
	platform_flags = LINKED(platform_flags, (uint16_t)platform_flags >> 4);
	platform_flags = LINKED(platform_flags, (uint16_t)(platform_flags << 1));
	platform_flags = LINKED(platform_flags, data_04d71c[(uint16_t)platform_flags / 2u]);
	if ((platform_flags & shl32(1u, (int)(contact_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(object)->action_time;
	OBJECT(object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = platform_flags;
	*p_platform_flags = (*p_platform_flags & 0xFFFF0000u) | (platform_flags & 0xFFFFu);
}

/* Dispatches the rider's action sub-state to landing, ground check, shooting, state update, or platform
   contact. */
void dispatch_rider_action_substate(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_rider_map_direction(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_ground_below(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		rider_shoot_and_check_hit(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_update_state_and_check(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_check_platform_contact(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks map direction and sprite collision for a rider, snaps position to the ground on a hit, or
   nudges the rider upward and resets velocities when airborne. */
void resolve_rider_map_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, rider_y_position = 0, updated_x_position = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	rider_y_position = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->step += 2u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		push_wave_command(rider_y_position, object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		push_wave_command(rider_y_position, object);
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map direction and resets velocity when the rider's vertical speed is too negative, then checks
   sprite collision to land the rider on a surface. */
void rider_check_ground_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates rider animations, plays a gunshot sound, and checks for a sprite collision to apply an offset
   from the hit target. */
void rider_shoot_and_check_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x22u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates rider animations, sets a platform contact flag when a state bit is active, and checks for a
   sprite collision to apply an offset. */
void rider_update_state_and_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_tile = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Updates rider animations and checks for platform contact beneath the rider, storing the platform flags
   and target slot. */
void rider_check_platform_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_platform_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_platform_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	check_object_platform_contact(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_platform_flags, p_target_slot);
}

/* Unused: Dispatches the rider's sub-state at offset 0x73 to the landing check, ground check, disembark
   state, boss hit animation, or platform contact handler. */
void unreached_04d824(uint8_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t rider, uint8_t sr_system)
{
	switch ((uint32_t)(int8_t)mem_read8(rider + 0x73u))
	{
	case 0:
		check_rider_landing_for_system(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 1:
		check_rider_ground(x_position, tile_number, collision_tile, y_distance, rider, sr_system);
		return;
	case 2:
		rider_set_disembark_state(x_position, tile_number, collision_tile, y_distance, rider);
		return;
	case 3:
		update_boss_hit_animation(rider);
		return;
	case 4:
		check_rider_platform_contact(x_position, tile_number, collision_tile, y_distance, platform_flags, rider, sr_system);
		return;
	}
}

/* Checks whether the rider lands on a surface for the given system, passing through the collision and
   distance values. */
void check_rider_landing_for_system(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t rider, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	resolve_rider_map_direction(x_position, y_position, tile_number, rider, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Combines the high byte of the x position with the given low byte and calls rider_check_ground_below to
   test the rider's landing surface. */
void check_rider_ground(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_check_ground_below(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
}

/* Updates rider animations and sets the object's animation and state fields to transition the rider to a
   disembarking or walking state. */
void rider_set_disembark_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	mem_write8(object + 0x13u, 0x23u);
	mem_write8(object + 0x16u, 0u);
	mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
	mem_write8(object + 6u, 2u);
	mem_write8(object + 0x86u, 2u);
	mem_write8(object + 0x106u, 2u);
}

/* When the boss object's flag bit 2 is set, increments its hit-state counter and resets its animation
   frame timer to trigger the hit reaction animation. */
void update_boss_hit_animation(uint32_t object)
{
	if ((mem_read8(object + 0x16u) & 4u) != 0u)
	{
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		mem_write16(object + 0x74u, 0x3Fu);
	}
}

/* Checks whether the rider's object is standing on a platform and updates the collision tile, vertical
   distance, and platform flags. */
void check_rider_platform_contact(uint8_t direction, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t platform_flags, uint32_t object, uint8_t sr_system)
{
	uint32_t ignored = 0;

	check_object_platform_contact(direction, tile_number, object, sr_system, &collision_tile, &y_distance, &platform_flags, &ignored);
}

/* Reads the rider's sub-state from offset 0x73 and dispatches to the explosion init, dismount, sprite
   collision, ground snap, or platform update handler. */
void dispatch_rider_substate_group(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_speed = 0;

	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_hit_init_explosion(x_position, y_speed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		handle_rider_dismount(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_substate_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		snap_rider_to_ground(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 16:
		update_rider_platform((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Resets the object's timers and facing, checks sprite collision, randomly selects a hit effect when one
   is found, and enqueues a wave command. */
void collide_hit_init_explosion(uint16_t direction, uint16_t y_speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_component, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint32_t facing_direction = 0, vertical_speed = 0;

	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->sub_step = 0u;
	facing_direction = (uint16_t)direction;
	fetch_x_offset_0_7 = facing_direction;
	vertical_speed = y_speed;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &facing_direction, &vertical_speed, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		vertical_speed = generate_random_seed(vertical_speed);
		if ((uint8_t)vertical_speed >= 0x60u)
		{
			collision_tile = (collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
			probe_tile_kind_0_15 = collision_tile;
			OBJECT(object)->sub_step = collision_tile;
			vertical_speed = OBJECT(object)->y;
			carry = vertical_speed < 0x18u;
			extend = carry;
			OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(vertical_speed - 0x18u), 4u, extend, 16);
		}
	}
	OBJECT(object)->animation = 0x24u;
	OBJECT(object)->animation_flags = 0u;
	push_wave_command(vertical_speed, object);
	*p_collision_tile = collision_tile;
	*p_y_component = (*p_y_component & 0xFFFF0000u) | (facing_direction & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions and handles dismounting by clearing vertical
   state and resetting movement when the dismount flag is set. */
void handle_rider_dismount(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_landing_count, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->sub_step = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)OBJECT(object)->angle < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
		object_2 = object;
		*p_landing_count = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's map and sprite collisions, pushing it off ledges or into a knockback state when
   it hits a solid tile. */
void resolve_substate_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t speed = *p_speed;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		*p_speed = speed;
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_speed, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, object);
		*p_speed = speed;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, &speed, p_frame_counter, &ignored);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 != 4u)
			OBJECT(object)->animation = 0x25u;
		else
			OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
	{
		OBJECT(object)->x_speed = 0;
		saved_probe_tile_kind_0 = probe_tile_kind_0_15;
		stack = (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
		{
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			speed = (int16_t)stack;
			ground_distance_0_7 = speed;
			*p_speed = speed;
			return;
		}
		*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_tile;
		speed = (int16_t)stack;
		ground_distance_0_7 = speed;
		if ((uint8_t)probe_tile_kind_0_15 != 4u)
			OBJECT(object)->animation = 0x25u;
		else
			OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 4u)
		OBJECT(object)->animation = 0x25u;
	else
		OBJECT(object)->animation = 0x21u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	speed = (speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = speed;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)speed, object_2);
	*p_speed = speed;
}

/* Snaps the rider's object to the ground surface using map and sprite collision checks, clearing
   vertical state and updating the landing counter. */
void snap_rider_to_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_count, uint32_t *p_target_slot)
{
	uint32_t landing_count_low = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	snap_object_to_ground(x_position, tile_number, object, p_collision_tile, p_y_distance, &landing_count_low, p_target_slot);
	*p_landing_count = (*p_landing_count & 0xFFFF0000u) | (landing_count_low & 0xFFFFu);
}

/* Forwards the rider's position and object to update_rider_platform_contact to refresh platform
   collision state and map animations. */
void update_rider_platform(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	update_rider_platform_contact(x_position, tile_number, object, p_collision_tile, p_y_distance, p_speed, p_target_slot);
}
