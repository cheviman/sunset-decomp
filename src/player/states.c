/**
 *    Name:        player/states.c
 *    Description: the cowboys' states: standing, sliding, jumping and the controls that change them
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Reads the player 1 through 4 input buttons and stores the masked player 2 and 3 input flags into the
   low bytes of the given flag words. */
void update_player23_input_flags(uint32_t *p_input_flags, uint32_t *p_player3_flags)
{
	uint32_t zero = 0;
	uint32_t player2_input_flags = 0, player3_input_flags = 0;

	zero = check_player1_input();
	update_player2_input_flags(&player2_input_flags, &zero);
	update_player3_input_flags(&player3_input_flags, &zero);
	zero = check_player4_input();
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (player2_input_flags & 0xFFu);
	*p_player3_flags = (*p_player3_flags & 0xFFFFFF00u) | (player3_input_flags & 0xFFu);
}

/* Tests the player 1 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player1_input(void)
{
	uint32_t zero = 0;
	uint8_t player1_button_bits = 0;

	player1_button_bits = (p1_controls ^ p1_controls_last) & p1_controls & 0x30u;
	zero = player1_button_bits == 0u;
	probe_y_0_15 = player1_button_bits;
	return zero;
}

/* Tests the player 2 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player2_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t player2_button_bits = 0;

	player2_button_bits = (p2_controls ^ p2_controls_last) & p2_controls & 0x30u;
	zero = player2_button_bits == 0u;
	input_flags = player2_button_bits;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 3 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player3_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t player3_button_bits = 0;

	player3_button_bits = (p3_controls ^ p3_controls_last) & p3_controls & 0x30u;
	zero = player3_button_bits == 0u;
	input_flags = player3_button_bits;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 4 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player4_input(void)
{
	uint32_t zero = 0;
	uint8_t player4_button_bits = 0;

	player4_button_bits = (p4_controls ^ p4_controls_last) & p4_controls & 0x30u;
	zero = player4_button_bits == 0u;
	probe_tile_kind_0_15 = player4_button_bits;
	return zero;
}

/* Unused: Calls clear_unused_state, a placeholder with no effect; nothing in the program calls this
   function. */
void unreached_003f38(void)
{
	no_op_stub();
}

/* Empty function with no effect, likely a placeholder or unused stub. */
void no_op_stub(void)
{
}

/* Unused: an empty function body with no effect. */
void unreached_003f72(void)
{
}

/* Unused: an empty function body with no effect. */
void unreached_003f8c(void)
{
}

/* Checks all four players' wave button inputs, sets the active player flags, initializes wave buffer
   positions, and fills data blocks for players who pressed a button. */
void process_wave_player_input(void)
{
	uint32_t zero = 0;
	uint8_t joined_player_mask = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t start_pressed_mask = 0;

	start_pressed = 0u;
	zero = check_player1_input();
	if (zero == 0u && (free_play != 0u || p1_credits != 0u))
		check_wave_button_a();
	update_player2_input_flags(&ignored, &zero);
	if (zero == 0u && (free_play != 0u || p2_credits != 0u))
		check_wave_button_b();
	update_player3_input_flags(&ignored_2, &zero);
	if (zero == 0u && (free_play != 0u || p3_credits != 0u))
		check_wave_button_c();
	zero = check_player4_input();
	if (zero == 0u && (free_play != 0u || p4_credits != 0u))
		check_wave_button_d();
	start_pressed_mask = start_pressed;
	joined_player_mask = start_pressed_mask;
	if (start_pressed_mask == 0u)
		return;
	players_in_game = joined_player_mask;
	players_playing = joined_player_mask;
	players_entering = joined_player_mask;
	players_spawning = 0u;
	game_on = 1u;
	gameplay_started = 1u;
	continues_closed = 0u;
	value = 0x501u;
	advance_wave_buffer(value);
	value = 0x502u;
	advance_wave_buffer(value);
	value = 0x504u;
	advance_wave_buffer(value);
	value = 0x508u;
	advance_wave_buffer(value);
	p1_next_extend = first_extend_at;
	p1_extends = 0u;
	p2_next_extend = first_extend_at;
	p2_extends = 0u;
	p3_next_extend = first_extend_at;
	p3_extends = 0u;
	p4_next_extend = first_extend_at;
	p4_extends = 0u;
	if ((start_pressed & 1u) == 0u)
		fill_first_data_block(&ignored_3, &ignored_4);
	if ((start_pressed & 2u) == 0u)
		fill_second_data_block(&ignored_3, &ignored_4);
	if ((start_pressed & 4u) == 0u)
		fill_third_data_block(&ignored_3, &ignored_4);
	if ((start_pressed & 8u) == 0u)
		fill_fourth_data_block(&ignored_3, &ignored_4);
}

/* Checks the wave button A state and sets the corresponding flag in the wave input status. */
void check_wave_button_a(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_first_block_scroll_speed(&ignored, &ignored_2);
	start_pressed |= 1u;
}

/* Checks the wave button B state and sets the corresponding flag in the wave input status. */
void check_wave_button_b(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_second_block_scroll_speed(&ignored, &ignored_2);
	start_pressed |= 2u;
}

/* Checks the wave button C state and sets the corresponding flag in the wave input status. */
void check_wave_button_c(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_third_block_scroll_speed(&ignored, &ignored_2);
	start_pressed |= 4u;
}

/* Checks the wave button D state and sets the corresponding flag in the wave input status. */
void check_wave_button_d(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_fourth_block_scroll_speed(&ignored, &ignored_2);
	start_pressed |= 8u;
}

/* Checks each player's input for a join, inserts their high score if needed, records which players
   joined, and updates the display state. */
void process_player_joins(uint32_t *p_player_flags, uint32_t *p_display_state, uint32_t *p_high_score_table, uint32_t *p_score_slot_count)
{
	uint32_t player_flags = *p_player_flags;
	uint32_t zero = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;
	uint8_t player1_join_flags = 0, player2_join_flags = 0, player3_join_flags = 0, player4_join_flags = 0, joined_player_mask = 0;

	start_pressed = 0u;
	if (game_on != 0u && continues_closed == 0u)
	{
		zero = check_player1_input();
		if (zero == 0u && (players_playing & 1u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | p1_credits;
			if ((uint8_t)(player_flags | free_play) != 0u)
			{
				start_pressed |= 1u;
				player1_join_flags = players_continuing;
				players_continuing = player1_join_flags & ~1u;
				if ((player1_join_flags & 1u) == 0u)
				{
					insert_player_one_high_score(p_high_score_table, p_score_slot_count);
					value = 0x501u;
					advance_wave_buffer(value);
					p1_next_extend = first_extend_at;
					p1_extends = 0u;
				}
				update_first_block_scroll_speed(&player_flags, p_display_state);
				enter_monitor_mode();
			}
		}
		update_player2_input_flags(&ignored, &zero);
		if (zero == 0u && (players_playing & 2u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | p2_credits;
			if ((uint8_t)(player_flags | free_play) != 0u)
			{
				start_pressed |= 2u;
				player2_join_flags = players_continuing;
				players_continuing = player2_join_flags & ~2u;
				if ((player2_join_flags & 2u) == 0u)
				{
					insert_player_two_high_score(p_high_score_table, p_score_slot_count);
					value = 0x502u;
					advance_wave_buffer(value);
					p2_next_extend = first_extend_at;
					p2_extends = 0u;
				}
				update_second_block_scroll_speed(&player_flags, p_display_state);
				reset_wave_state();
			}
		}
		update_player3_input_flags(p_high_score_table, &zero);
		if (zero == 0u && (players_playing & 4u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | p3_credits;
			if ((uint8_t)(player_flags | free_play) != 0u)
			{
				start_pressed |= 4u;
				player3_join_flags = players_continuing;
				players_continuing = player3_join_flags & ~4u;
				if ((player3_join_flags & 4u) == 0u)
				{
					insert_player_three_high_score(p_high_score_table, p_score_slot_count);
					value = 0x504u;
					advance_wave_buffer(value);
					p3_next_extend = first_extend_at;
					p3_extends = 0u;
				}
				update_third_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		zero = check_player4_input();
		if (zero == 0u && (players_playing & 8u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | p4_credits;
			if ((uint8_t)(player_flags | free_play) != 0u)
			{
				start_pressed |= 8u;
				player4_join_flags = players_continuing;
				players_continuing = player4_join_flags & ~8u;
				if ((player4_join_flags & 8u) == 0u)
				{
					insert_game_high_score(p_high_score_table, p_score_slot_count);
					value = 0x508u;
					advance_wave_buffer(value);
					p4_next_extend = first_extend_at;
					p4_extends = 0u;
				}
				update_fourth_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		joined_player_mask = start_pressed;
		player_flags = (player_flags & ~0xFFu) | joined_player_mask;
		if (joined_player_mask != 0u)
		{
			players_in_game |= player_flags;
			players_playing |= player_flags;
			players_entering |= player_flags;
		}
	}
	*p_player_flags = player_flags;
}

/* Dispatches the player's state to start a slide or to dispatch the rider action state for collision and
   movement. */
void dispatch_player_slide_state(uint8_t x_position, uint32_t tile_number, uint16_t state, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_029032, 0x4u + (uint32_t)(int16_t)state);
	switch (jump_target)
	{
	case start_player_slide_ADDRESS:
		*p_collision_tile = start_player_slide(player);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
}

/* Looks up the rider's state handler from the state index in a jump table and calls it to set slide
   speed or dispatch the rider's action state. */
void dispatch_rider_jump_table(uint8_t x_position, uint32_t tile_number, uint16_t state_index, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02904a, 0x4u + (uint32_t)(int16_t)state_index);
	switch (jump_target)
	{
	case set_object_slide_speed_ADDRESS:
		*p_collision_tile = set_object_slide_speed(object);
		break;
	case dispatch_rider_action_state_ADDRESS:
		dispatch_rider_action_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_count, p_target_slot);
		break;
	}
}

/* Starts the player's slide by setting the slide flags and initialising the slide data. */
uint32_t start_player_slide(uint32_t player)
{
	OBJECT(player)->x_speed = -0x300;
	OBJECT(player)->mirrored = 1u;
	return init_slide_data(player);
}

/* Sets the object's speed to the slide value and initialises its slide data. */
uint32_t set_object_slide_speed(uint32_t object)
{
	OBJECT(object)->x_speed = 0x300;
	return init_slide_data(object);
}

/* Initialises the player's slide by setting vertical speed and position, then loads slide animation data
   from a table. */
uint32_t init_slide_data(uint32_t player)
{
	uint32_t data_pointer = 0, ignored = 0, parts_remaining = 0;

	OBJECT(player)->y_speed = 0x500;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->angle = 0u;
	OBJECT(player)->target_angle = 0x40u;
	OBJECT(player)->draw_order = 0x40u;
	OBJECT(player)->animations = 0x3DCB0u;
	OBJECT(player)->state++;
	data_pointer = part_records_02909c_ADDRESS;
	load_object_data_from_table(player, &parts_remaining, &ignored, &data_pointer);
	return parts_remaining;
}

/* Updates the rider's map collision and then dispatches its action state to fire collision, ground
   collision, direction, or step timer. */
void dispatch_rider_action_state(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;

	*p_count = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFDFu;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 3:
		check_rider_fire_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 0:
		check_rider_ground_collision(tile_number, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
		return;
	case 1:
		enemy_set_direction(rider);
		return;
	case 2:
		enemy_step_timer_update(rider);
		return;
	}
}

/* If the player is no longer holding duck, sets the player's animation state byte at offset 0x73 to 8. */
void check_player_duck_release(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
		OBJECT(player)->step = 8u;
}

/* Resets the player object to its idle state by clearing the state fields and setting the animation
   state to 0. */
void reset_player_to_idle(uint32_t player)
{
	OBJECT(player)->animation = 3u;
	OBJECT(player)->animation_flags = 0u;
	OBJECT(player)->action = 1u;
	OBJECT(player)->step = 0u;
}

/* Updates the boss's map animations, then dispatches on state to either aim at a target with a random
   angle or update vertical movement with a sprite collision check. */
void handle_boss_vertical_state(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint16_t step_angle = 0, y_position = 0;
	uint32_t ignored = 0;

	*p_target_x |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_target_x, y_position, *p_tile_number, boss, p_y_speed, p_y_distance, p_facing_offset, &ignored, p_target_slot);
	step_angle = (uint16_t)((uint32_t)(int8_t)OBJECT(boss)->step << 2);
	switch ((uint32_t)(int16_t)step_angle)
	{
	case 0:
		aim_object_at_target(step_angle, boss, p_y_distance, p_facing_offset);
		return;
	case 4:
		update_boss_vertical_movement(boss, p_target_x, p_tile_number, p_y_speed, p_y_distance, p_facing_offset, p_target_slot);
		return;
	}
}

/* Generates a random facing angle, writes it into eight offset fields, computes the sprite direction
   vector, and returns the speed and vector through the output pointers. */
void aim_object_at_target(uint32_t seed, uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	seed = generate_random_seed(seed);
	OBJECT(object)->wait = (seed & 0xFu) + 0x20u;
	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
	facing_angle = OBJECT(object)->angle;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Checks the boss's vertical bounds, decrements a timer, and when expired performs a sprite collision
   check to decide whether the boss transitions to a new state or computes entity sprite speeds. */
void update_boss_vertical_movement(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t collision_y = 0, ignored = 0, lookup_result = 0, object = 0;
	uint8_t wait = 0;
	uint16_t x = 0;

	x = OBJECT(boss)->x;
	y_speed = (y_speed & ~0xFFFFu) | x;
	if ((int16_t)x < 0)
	{
		probe_tile_kind_0_15 = y_speed;
		reset_player_to_idle(boss);
	}
	else
	{
		y_speed = (y_speed & ~0xFFFFu) | (uint16_t)(y_speed - 0x80u);
		if ((uint16_t)y_speed >= 0x101u)
		{
			probe_tile_kind_0_15 = y_speed;
			reset_player_to_idle(boss);
		}
		else
		{
			wait = OBJECT(boss)->wait;
			OBJECT(boss)->wait = wait - 1u;
			if (wait == 1u)
			{
				probe_tile_kind_0_15 = y_speed;
				reset_player_to_idle(boss);
			}
			else
			{
				facing_offset = (uint16_t)((*p_target_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = facing_offset;
				collision_y = (uint16_t)probe_y_0_15;
				check_sprite_collision(*p_tile_number, boss, 0u, &y_speed, p_y_distance, &facing_offset, &collision_y, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = y_speed;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
				{
					if ((OBJECT(boss)->contact_mask & 0x20u) == 0u)
					{
						OBJECT(boss)->action = 6u;
						clear_player_state_and_velocities(boss);
					}
					else
					{
						compute_entity_sprite_speeds(boss, p_target_x, p_tile_number, &y_speed, p_y_distance, &facing_offset, &collision_y, &object);
						if (OBJECT(object)->mode == 0u)
						{
							OBJECT(boss)->mirrored = 0u;
							OBJECT(boss)->action = 9u;
							clear_player_state_and_velocities(boss);
						}
						else
						{
							object = boss;
							lookup_sprite_table(object, &ignored, &lookup_result, &zero);
							if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
							{
								OBJECT(boss)->mirrored = 0u;
								OBJECT(boss)->action = 9u;
								clear_player_state_and_velocities(boss);
							}
							else
							{
								OBJECT(boss)->action = 6u;
								clear_player_state_and_velocities(boss);
							}
						}
					}
				}
			}
		}
	}
	*p_y_speed = y_speed;
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the rider's map animations, then dispatches on state to either set direction and speed or
   check the player's speed bounds. */
void handle_rider_direction_state(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		set_direction_and_speed(object, p_direction_flag, p_y_distance, p_speed_low);
		return;
	case 1:
		*p_speed_low = check_player_speed_bounds(*p_speed_low, object);
		return;
	}
}

/* Sets the object's direction flag and speed, computes the direction vector, and writes the results
   back. */
void set_direction_and_speed(uint32_t object, uint32_t *p_direction_flag, uint32_t *p_speed_low, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t mirrored = 0, object_2 = 0;

	OBJECT(object)->animation = 2u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->angle = 0x40u;
	OBJECT(object + 0x80u)->angle = 0x40u;
	OBJECT(object + 0x100u)->angle = 0x40u;
	OBJECT(object + 0x180u)->angle = 0x40u;
	OBJECT(object + 0x200u)->angle = 0x40u;
	OBJECT(object + 0x280u)->angle = 0x40u;
	OBJECT(object + 0x300u)->angle = 0x40u;
	OBJECT(object + 0x380u)->angle = 0x40u;
	mirrored = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x >= 0x100u)
		mirrored = (uint8_t)(mirrored + 1u);
	OBJECT(object)->mirrored = mirrored;
	facing_angle = OBJECT(object)->angle;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object_2);
	*p_direction_flag = mirrored;
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | speed_low;
}

/* Resets the player to idle if the speed at offset 0x50 is out of range, otherwise computes bullet speed
   and clears state if carry is set. */
uint32_t check_player_speed_bounds(uint32_t result_carry, uint32_t player)
{
	uint32_t carry = 0;
	uint16_t y_position = 0;
	uint16_t x = 0;

	x = OBJECT(player)->x;
	y_position = x;
	if ((int16_t)x < 0)
	{
		probe_tile_kind_0_15 = y_position;
		reset_player_to_idle(player);
		return result_carry;
	}
	y_position -= 0x80u;
	if (y_position >= 0x101u)
	{
		probe_tile_kind_0_15 = y_position;
		reset_player_to_idle(player);
		return result_carry;
	}
	compute_bullet_speed(player, &result_carry, &carry);
	if (carry == 0u)
	{
		probe_tile_kind_0_15 = y_position;
		return result_carry;
	}
	OBJECT(player)->mirrored = 0u;
	OBJECT(player)->action = 8u;
	probe_tile_kind_0_15 = y_position;
	clear_player_state_and_velocities(player);
	return result_carry;
}

/* Updates the rider's map animations, then dispatches on state to set the facing state, apply upward
   knockback, or clamp the boss's Y position and check collision. */
void handle_rider_facing_knockback(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		*p_direction_flag = set_object_facing_state(object);
		return;
	case 1:
		apply_upward_knockback(object, p_y_distance, p_speed_low);
		return;
	case 2:
		*p_direction_flag = (*p_direction_flag & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		clamp_boss_y_and_check_collision((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	}
}

/* Sets the object's facing direction by position and changes its state to 9. */
uint32_t set_object_facing_state(uint32_t object)
{
	uint32_t direction_result = 0;

	direction_result = set_object_direction_by_position(object);
	OBJECT(object)->animation = 9u;
	OBJECT(object)->animation_flags = 0u;
	return direction_result;
}

/* Checks the knockback flag on the object, sets a fixed upward speed with the correct sign from the
   facing byte, calls set_object_direction_vector, and moves the object to state seven. */
void apply_upward_knockback(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_angle = 0x20u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed_low = 0x640u;
	ground_distance_0_7 = 0x640u;
	*p_speed_y = set_object_direction_vector(facing_angle, speed_low, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | speed_low;
}

/* Clamps the boss's Y position if it has gone too far negative, then performs a sprite collision check
   and transitions the boss to state 10 with adjusted position on a hit. */
void clamp_boss_y_and_check_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t boss, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if (OBJECT(boss)->y_speed < 0)
	{
		clamp_object_y_position(boss);
		facing_offset = (uint16_t)x_position;
		fetch_x_offset_0_7 = facing_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, boss, 0u, p_tile_line, p_y_distance, &facing_offset, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(boss)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(boss)->action = 0xAu;
			clear_player_state_and_velocities(boss);
		}
	}
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Updates the rider's map animations, then dispatches on state to advance the player state, start a fast
   facing move, or clamp the boss's Y position and check collision. */
void handle_rider_state_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	case 0:
		advance_player_state(object);
		return;
	case 1:
		start_fast_facing_move(object, p_y_distance, p_speed_low);
		return;
	}
}

/* Increments the player's animation state byte at offset 0x73 and sets the state fields to 9 and 0. */
void advance_player_state(uint32_t player)
{
	OBJECT(player)->step++;
	OBJECT(player)->animation = 9u;
	OBJECT(player)->animation_flags = 0u;
}

/* Starts a fast move in a facing direction when the move-pending flag is set, sets the object's state to
   7, and clears the flag. */
void start_fast_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t facing_angle = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_angle = 8u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	*p_direction_vector = set_object_direction_vector(facing_angle, speed, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map animations, then switches on the rider's state to advance it, start a slow
   facing move, or clamp and check collision. */
void update_rider_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		clamp_boss_y_and_check_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move(rider, p_y_distance, p_updated_x_position);
		return;
	}
}

/* Starts a slower move in a facing direction when the move-pending flag is set, sets the object's state
   to 7, and clears the flag. */
void start_slow_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t facing_direction_offset = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	facing_direction_offset = 8u;
	if (OBJECT(object)->mirrored != 0u)
		facing_direction_offset = (uint8_t)(0u - facing_direction_offset);
	speed = 0x280u;
	ground_distance_0_7 = 0x280u;
	*p_direction_vector = set_object_direction_vector(facing_direction_offset, speed, object);
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Steps through the rider's states zero to four, advancing the animation, starting a run, checking map
   direction or falling, or starting a centered move. */
void run_rider_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		player_start_running(rider);
		return;
	case 2:
		x_position |= probe_x_8_15 & 0xFF00u;
		rider_check_map_direction(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		start_centered_move(rider, p_speed, p_direction_vector);
		return;
	case 4:
		x_position |= probe_x_8_15 & 0xFF00u;
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_update_direction_or_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* If the player is running, clears a movement flag, sets a speed value, changes the player's state to 5,
   and advances the animation state. */
void player_start_running(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->combat &= 0xBFu;
		OBJECT(player)->y_speed = 0x400;
		OBJECT(player)->animation = 5u;
		OBJECT(player)->animation_flags = 0u;
		OBJECT(player)->step++;
	}
}

/* Updates the rider's map direction, checks for a sprite collision, and on a hit adjusts position and
   advances the rider's state. */
void rider_check_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x28u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (probe_tile_kind_0_15 & 0x800u) != 0u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider)->step++;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the sprite frame counter, then starts a centered move when the move-pending flag is set,
   clearing the flag from the object and its sub-objects. */
void start_centered_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	*p_direction_vector = update_sprite_frame_counter(*p_direction_vector, object);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	direction = 0u;
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's direction when above ground, or when falling checks for a collision and on a hit
   generates a random speed and clears state. */
void rider_update_direction_or_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, rider_y_position = 0, updated_x_position = 0;

	if (OBJECT(rider)->y_speed >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		rider_y_position = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(rider)->combat |= 0x40u;
			generate_random_object_speed(rider_y_position, rider);
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->action = 0xAu;
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Steps through the rider's walk states zero to two, advancing the animation, starting a slow facing
   move, or checking ground direction and collision. */
void run_rider_walk_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move_with_flags(rider, p_speed, p_direction_vector);
		return;
	case 2:
		x_position |= probe_x_8_15 & 0xFF00u;
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_ground_direction_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Starts a slow move in a facing direction when the move-pending flag is set, sets the object's state to
   6, and writes a flag value to eight sub-object offsets. */
void start_slow_facing_move_with_flags(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->combat &= 0xBFu;
	direction = 0u;
	speed = 0x400u;
	ground_distance_0_7 = fill_000400_ADDRESS;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	OBJECT(object)->animation = 6u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 0x10u;
	OBJECT(object + 0x80u)->draw_order = 0x10u;
	OBJECT(object + 0x100u)->draw_order = 0x10u;
	OBJECT(object + 0x180u)->draw_order = 0x10u;
	OBJECT(object + 0x200u)->draw_order = 0x10u;
	OBJECT(object + 0x280u)->draw_order = 0x10u;
	OBJECT(object + 0x300u)->draw_order = 0x10u;
	OBJECT(object + 0x380u)->draw_order = 0x10u;
	OBJECT(object)->step++;
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map direction when on or above ground, or when falling checks for a collision and
   on a hit generates speed and clears state. */
void rider_ground_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t rider_y_position = 0, updated_x_position = 0;

	if ((uint16_t)OBJECT(rider)->y_speed == 0u)
	{
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		OBJECT(rider + 0x100u)->animation_flags &= ~4u;
		OBJECT(rider + 0x180u)->animation_flags &= ~4u;
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	}
	else if (OBJECT(rider)->y_speed >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else
	{
		update_sprite_frame_counter(updated_x_position, rider);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		rider_y_position = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &rider_y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u && (probe_tile_kind_0_15 & 0x800u) == 0u)
		{
			generate_random_object_speed(rider_y_position, rider);
			if ((uint8_t)(OBJECT(rider)->link >> 16u) == 1u)
			{
				OBJECT(rider)->combat |= 0x40u;
				OBJECT(rider)->link = (OBJECT(rider)->link & 0xFF00FFFFu) | (((uint8_t)(OBJECT(rider)->link >> 16u) + 1u & 0xFFu) << 16u);
			}
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->action = 0xAu;
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, then switches on the rider's state to advance it or start a random
   facing move. */
void rider_update_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t state_index = 0, y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		advance_player_state(rider);
		break;
	case 4:
		start_facing_move_random(state_index, rider);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Starts a facing move when the move-pending flag is set, generates a random speed, and sets the
   object's facing direction. */
void start_facing_move_random(uint32_t seed, uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->combat |= 0x40u;
	generate_random_object_speed(seed, object);
	set_object_facing(object);
}

/* Updates the rider's map animations then dispatches on the player's animation state to advance, shoot,
   check ground landing, update or decrement a timer, or start a facing move. */
void update_rider_player_state(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t state_index = 0, y_position = 0;
	uint32_t ignored = 0, updated_y_position = 0;

	x_position |= probe_x_8_15 & 0xFF00u;
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &updated_y_position, &ignored, p_target_slot);
	state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(player)->step << 2);
	switch ((uint32_t)(int16_t)state_index)
	{
	case 0:
		advance_player_state(player);
		break;
	case 4:
		player_start_shooting(player);
		break;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_player_ground_landing(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 12:
		update_enemy_state_timer(player);
		break;
	case 16:
		decrement_enemy_state_timer(player);
		break;
	case 20:
		start_facing_move_random_reset_speed(state_index, player);
		break;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* If the player is shooting, clears a movement flag, sets horizontal speed by facing direction, changes
   the state to 8, stores a position, and advances the animation state. */
void player_start_shooting(uint32_t player)
{
	uint16_t x_speed = 0;

	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->combat &= 0xBFu;
	x_speed = 0x300u;
	probe_tile_kind_0_15 = 0x300u;
	if (OBJECT(player)->mirrored != 0u)
	{
		x_speed = (uint16_t)(0u - x_speed);
		probe_tile_kind_0_15 = x_speed;
	}
	OBJECT(player)->y_speed = 0x340;
	OBJECT(player)->x_speed = x_speed;
	OBJECT(player)->y_acceleration = -0x40;
	OBJECT(player)->animation = 8u;
	OBJECT(player)->animation_flags = 0u;
	OBJECT(player + 0x180u)->y = OBJECT(player)->y;
	OBJECT(player)->step++;
}

/* Checks the player's ground collision when falling and snaps the player onto the surface, clearing
   movement flags. */
void check_player_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	copy_player_position(player);
	if (OBJECT(player)->y_speed < 0)
	{
		clamp_object_y_position(player);
		tile_line = (uint16_t)x_position;
		fetch_x_offset_0_7 = tile_line;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(player)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(player)->y_acceleration = 0;
			OBJECT(player)->y_speed = 0;
			OBJECT(player)->step++;
			OBJECT(player)->animation_flags &= ~4u;
			OBJECT(player + 0x80u)->animation_flags &= ~4u;
			OBJECT(player + 0x100u)->animation_flags &= ~4u;
			OBJECT(player + 0x180u)->animation_flags &= ~4u;
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Copies the player's position, then increments the enemy's state timer if the enemy's state flags at
   offset 0x16 have bit 2 set. */
void update_enemy_state_timer(uint32_t enemy)
{
	copy_player_position(enemy);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->wait = 0xCu;
		OBJECT(enemy)->step++;
	}
}
