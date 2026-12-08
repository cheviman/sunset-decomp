/**
 *    Name:        player/states.c
 *    Description: the cowboys' states: standing, sliding, jumping and the controls that change them
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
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
	uint32_t d2 = 0, d3 = 0;

	zero = check_player1_input();
	update_player2_input_flags(&d2, &zero);
	update_player3_input_flags(&d3, &zero);
	zero = check_player4_input();
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_player3_flags = (*p_player3_flags & 0xFFFFFF00u) | (d3 & 0xFFu);
}

/* Tests the player 1 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player1_input(void)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = (unk_104058 ^ unk_10405C) & unk_104058 & 0x30u;
	zero = t1 == 0u;
	r67 = t1;
	return zero;
}

/* Tests the player 2 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player2_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t t1 = 0;

	t1 = (unk_104059 ^ unk_10405D) & unk_104059 & 0x30u;
	zero = t1 == 0u;
	input_flags = t1;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 3 input bits for a specific combination, stores the masked result in the low byte of
   the flags word, and returns whether the result is zero. */
void update_player3_input_flags(uint32_t *p_input_flags, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint8_t input_flags = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405A ^ unk_10405E) & unk_10405A & 0x30u;
	zero = t1 == 0u;
	input_flags = t1;
	*p_input_flags = (*p_input_flags & 0xFFFFFF00u) | input_flags;
	*p_zero = zero;
}

/* Tests the player 4 input bits for a specific combination and returns whether the result is zero,
   storing the masked value. */
uint32_t check_player4_input(void)
{
	uint32_t zero = 0;
	uint8_t t1 = 0;

	t1 = (unk_10405B ^ unk_10405F) & unk_10405B & 0x30u;
	zero = t1 == 0u;
	r76 = t1;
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
	uint8_t d0 = 0;
	uint16_t value = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	unk_1041E0 = 0u;
	zero = check_player1_input();
	if (zero == 0u && (unk_104380 != 0u || unk_104044 != 0u))
		check_wave_button_a();
	update_player2_input_flags(&ignored, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104046 != 0u))
		check_wave_button_b();
	update_player3_input_flags(&ignored_2, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104048 != 0u))
		check_wave_button_c();
	zero = check_player4_input();
	if (zero == 0u && (unk_104380 != 0u || unk_10404A != 0u))
		check_wave_button_d();
	t1 = unk_1041E0;
	d0 = t1;
	if (t1 == 0u)
		return;
	unk_10404D = d0;
	unk_104170 = d0;
	unk_104172 = d0;
	unk_104173 = 0u;
	unk_10418C = 1u;
	unk_104171 = 1u;
	unk_1041A0 = 0u;
	value = 0x501u;
	advance_wave_buffer(value);
	value = 0x502u;
	advance_wave_buffer(value);
	value = 0x504u;
	advance_wave_buffer(value);
	value = 0x508u;
	advance_wave_buffer(value);
	unk_104202 = unk_10439A;
	unk_10420A = 0u;
	unk_104242 = unk_10439A;
	unk_10424A = 0u;
	unk_104282 = unk_10439A;
	unk_10428A = 0u;
	unk_1042C2 = unk_10439A;
	unk_1042CA = 0u;
	if ((unk_1041E0 & 1u) == 0u)
		fill_first_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 2u) == 0u)
		fill_second_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 4u) == 0u)
		fill_third_data_block(&ignored_3, &ignored_4);
	if ((unk_1041E0 & 8u) == 0u)
		fill_fourth_data_block(&ignored_3, &ignored_4);
}

/* Checks the wave button A state and sets the corresponding flag in the wave input status. */
void check_wave_button_a(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_first_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 1u;
}

/* Checks the wave button B state and sets the corresponding flag in the wave input status. */
void check_wave_button_b(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_second_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 2u;
}

/* Checks the wave button C state and sets the corresponding flag in the wave input status. */
void check_wave_button_c(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_third_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 4u;
}

/* Checks the wave button D state and sets the corresponding flag in the wave input status. */
void check_wave_button_d(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	update_fourth_block_scroll_speed(&ignored, &ignored_2);
	unk_1041E0 |= 8u;
}

/* Checks each player's input for a join, inserts their high score if needed, records which players
   joined, and updates the display state. */
void process_player_joins(uint32_t *p_player_flags, uint32_t *p_display_state, uint32_t *p_high_score_table, uint32_t *p_score_slot_count)
{
	uint32_t player_flags = *p_player_flags;
	uint32_t zero = 0;
	uint16_t value = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	unk_1041E0 = 0u;
	if (unk_10418C != 0u && unk_1041A0 == 0u)
	{
		zero = check_player1_input();
		if (zero == 0u && (unk_104170 & 1u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104044;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 1u;
				t1 = unk_104175;
				unk_104175 = t1 & ~1u;
				if ((t1 & 1u) == 0u)
				{
					insert_player_one_high_score(p_high_score_table, p_score_slot_count);
					value = 0x501u;
					advance_wave_buffer(value);
					unk_104202 = unk_10439A;
					unk_10420A = 0u;
				}
				update_first_block_scroll_speed(&player_flags, p_display_state);
				enter_monitor_mode();
			}
		}
		update_player2_input_flags(&ignored, &zero);
		if (zero == 0u && (unk_104170 & 2u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104046;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 2u;
				t2 = unk_104175;
				unk_104175 = t2 & ~2u;
				if ((t2 & 2u) == 0u)
				{
					insert_player_two_high_score(p_high_score_table, p_score_slot_count);
					value = 0x502u;
					advance_wave_buffer(value);
					unk_104242 = unk_10439A;
					unk_10424A = 0u;
				}
				update_second_block_scroll_speed(&player_flags, p_display_state);
				reset_wave_state();
			}
		}
		update_player3_input_flags(p_high_score_table, &zero);
		if (zero == 0u && (unk_104170 & 4u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_104048;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 4u;
				t3 = unk_104175;
				unk_104175 = t3 & ~4u;
				if ((t3 & 4u) == 0u)
				{
					insert_player_three_high_score(p_high_score_table, p_score_slot_count);
					value = 0x504u;
					advance_wave_buffer(value);
					unk_104282 = unk_10439A;
					unk_10428A = 0u;
				}
				update_third_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		zero = check_player4_input();
		if (zero == 0u && (unk_104170 & 8u) == 0u)
		{
			player_flags = (player_flags & ~0xFFu) | unk_10404A;
			if ((uint8_t)(player_flags | unk_104380) != 0u)
			{
				unk_1041E0 |= 8u;
				t4 = unk_104175;
				unk_104175 = t4 & ~8u;
				if ((t4 & 8u) == 0u)
				{
					insert_game_high_score(p_high_score_table, p_score_slot_count);
					value = 0x508u;
					advance_wave_buffer(value);
					unk_1042C2 = unk_10439A;
					unk_1042CA = 0u;
				}
				update_fourth_block_scroll_speed(&player_flags, p_display_state);
			}
		}
		t5 = unk_1041E0;
		player_flags = (player_flags & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			unk_10404D |= player_flags;
			unk_104170 |= player_flags;
			unk_104172 |= player_flags;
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
	io_write16(player + 0x78u, 0xFD00u);
	io_write8(player + 0x2Bu, 1u);
	return init_slide_data(player);
}

/* Sets the object's speed to the slide value and initialises its slide data. */
uint32_t set_object_slide_speed(uint32_t object)
{
	io_write16(object + 0x78u, 0x300u);
	return init_slide_data(object);
}

/* Initialises the player's slide by setting vertical speed and position, then loads slide animation data
   from a table. */
uint32_t init_slide_data(uint32_t player)
{
	uint32_t d4 = 0, data_pointer = 0, ignored = 0;

	io_write16(player + 0x7Cu, 0x500u);
	io_write16(player + 0x7Eu, 0xFFC0u);
	io_write16(player + 0x26u, 0x40u);
	io_write8(player + 6u, 0x40u);
	io_write32(player + 0x4Cu, 0x3DCB0u);
	io_write8(player + 0x31u, io_read8(player + 0x31u) + 1u);
	data_pointer = part_records_02909c_ADDRESS;
	load_object_data_from_table(player, &d4, &ignored, &data_pointer);
	return d4;
}

/* Updates the rider's map collision and then dispatches its action state to fire collision, ground
   collision, direction, or step timer. */
void dispatch_rider_action_state(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;

	*p_count = 0u;
	r82 = 0u;
	r84 = 0u;
	sprite_flags = 0xFFDFu;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_count, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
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
	if ((io_read8(player + 0x16u) & 4u) != 0u)
		io_write8(player + 0x73u, 8u);
}

/* Resets the player object to its idle state by clearing the state fields and setting the animation
   state to 0. */
void reset_player_to_idle(uint32_t player)
{
	io_write8(player + 0x13u, 3u);
	io_write8(player + 0x16u, 0u);
	io_write8(player + 0x2Au, 1u);
	io_write8(player + 0x73u, 0u);
}

/* Updates the boss's map animations, then dispatches on state to either aim at a target with a random
   angle or update vertical movement with a sprite collision check. */
void handle_boss_vertical_state(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0;

	*p_target_x |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_target_x, y_position, *p_tile_number, boss, p_y_speed, p_y_distance, p_facing_offset, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(boss + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		aim_object_at_target(d7, boss, p_y_distance, p_facing_offset);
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
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	seed = generate_random_seed(seed);
	io_write8(object + 0x72u, (seed & 0xFu) + 0x20u);
	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
	d4 = io_read8(object + 0x26u);
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_speed = (*p_speed & 0xFFFF0000u) | d5;
}

/* Checks the boss's vertical bounds, decrements a timer, and when expired performs a sprite collision
   check to decide whether the boss transitions to a new state or computes entity sprite speeds. */
void update_boss_vertical_movement(uint32_t boss, uint32_t *p_target_x, uint32_t *p_tile_number, uint32_t *p_y_speed, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t y_speed = *p_y_speed;
	uint32_t facing_offset = *p_facing_offset;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, lookup_result = 0, object = 0, sprite = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(boss + 0x50u);
	y_speed = (y_speed & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0)
	{
		r76 = y_speed;
		reset_player_to_idle(boss);
	}
	else
	{
		y_speed = (y_speed & ~0xFFFFu) | (uint16_t)(y_speed - 0x80u);
		if ((uint16_t)y_speed >= 0x101u)
		{
			r76 = y_speed;
			reset_player_to_idle(boss);
		}
		else
		{
			t2 = io_read8(boss + 0x72u);
			io_write8(boss + 0x72u, t2 - 1u);
			if (t2 == 1u)
			{
				r76 = y_speed;
				reset_player_to_idle(boss);
			}
			else
			{
				facing_offset = (uint16_t)((*p_target_x & ~0xFF00u) | (r65 & 0xFF00u));
				r82 = facing_offset;
				d7 = (uint16_t)r67;
				check_sprite_collision(*p_tile_number, boss, 0u, &y_speed, p_y_distance, &facing_offset, &d7, p_target_slot, &carry, &extend);
				r76 = y_speed;
				if (carry == 0u || (uint8_t)r76 == 3u)
				{
					if ((io_read8(boss + 3u) & 0x20u) == 0u)
					{
						io_write8(boss + 0x2Au, 6u);
						clear_player_state_and_velocities(boss);
					}
					else
					{
						compute_entity_sprite_speeds(boss, p_target_x, p_tile_number, &y_speed, p_y_distance, &facing_offset, &d7, &sprite);
						if (io_read8(sprite + 0x12u) == 0u)
						{
							io_write8(boss + 0x2Bu, 0u);
							io_write8(boss + 0x2Au, 9u);
							clear_player_state_and_velocities(boss);
						}
						else
						{
							object = boss;
							lookup_sprite_table(object, &ignored, &lookup_result, &zero);
							if ((mem_read8(lookup_result + 3u) & 0x20u) != 0u)
							{
								io_write8(boss + 0x2Bu, 0u);
								io_write8(boss + 0x2Au, 9u);
								clear_player_state_and_velocities(boss);
							}
							else
							{
								io_write8(boss + 0x2Au, 6u);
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

	*p_direction_flag |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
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
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0, d0 = 0;

	io_write8(object + 0x13u, 2u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x26u, 0x40u);
	io_write8(object + 0xA6u, 0x40u);
	io_write8(object + 0x126u, 0x40u);
	io_write8(object + 0x1A6u, 0x40u);
	io_write8(object + 0x226u, 0x40u);
	io_write8(object + 0x2A6u, 0x40u);
	io_write8(object + 0x326u, 0x40u);
	io_write8(object + 0x3A6u, 0x40u);
	d0 = 0u;
	r65 = 0u;
	if (io_read16(object + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(object + 0x2Bu, d0);
	d4 = io_read8(object + 0x26u);
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = object;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	*p_direction_vector = set_sprite_direction_vector(d4, d5, a4);
	*p_direction_flag = d0;
	*p_speed_low = (*p_speed_low & 0xFFFF0000u) | d5;
}

/* Resets the player to idle if the speed at offset 0x50 is out of range, otherwise computes bullet speed
   and clears state if carry is set. */
uint32_t check_player_speed_bounds(uint32_t result_carry, uint32_t player)
{
	uint32_t carry = 0;
	uint16_t d4 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(player + 0x50u);
	d4 = t1;
	if ((int16_t)t1 < 0)
	{
		r76 = d4;
		reset_player_to_idle(player);
		return result_carry;
	}
	d4 -= 0x80u;
	if (d4 >= 0x101u)
	{
		r76 = d4;
		reset_player_to_idle(player);
		return result_carry;
	}
	compute_bullet_speed(player, &result_carry, &carry);
	if (carry == 0u)
	{
		r76 = d4;
		return result_carry;
	}
	io_write8(player + 0x2Bu, 0u);
	io_write8(player + 0x2Au, 8u);
	r76 = d4;
	clear_player_state_and_velocities(player);
	return result_carry;
}

/* Updates the rider's map animations, then dispatches on state to set the facing state, apply upward
   knockback, or clamp the boss's Y position and check collision. */
void handle_rider_facing_knockback(uint32_t tile_number, uint32_t object, uint32_t *p_direction_flag, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed_low, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	*p_direction_flag |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		*p_direction_flag = set_object_facing_state(object);
		return;
	case 1:
		apply_upward_knockback(object, p_y_distance, p_speed_low);
		return;
	case 2:
		*p_direction_flag = (*p_direction_flag & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		clamp_boss_y_and_check_collision((uint16_t)*p_direction_flag, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, p_target_slot);
		return;
	}
}

/* Sets the object's facing direction by position and changes its state to 9. */
uint32_t set_object_facing_state(uint32_t object)
{
	uint32_t d0 = 0;

	d0 = set_object_direction_by_position(object);
	io_write8(object + 0x13u, 9u);
	io_write8(object + 0x16u, 0u);
	return d0;
}

/* Checks the knockback flag on the object, sets a fixed upward speed with the correct sign from the
   facing byte, calls set_object_direction_vector, and moves the object to state seven. */
void apply_upward_knockback(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint16_t speed_x = (uint16_t)*p_speed_x;
	uint8_t d4 = 0;
	uint16_t d5 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 0x20u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	d5 = 0x640u;
	r79 = 0x640u;
	*p_speed_y = set_object_direction_vector(d4, d5, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | d5;
}

/* Clamps the boss's Y position if it has gone too far negative, then performs a sprite collision check
   and transitions the boss to state 10 with adjusted position on a hit. */
void clamp_boss_y_and_check_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t boss, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_facing_offset, uint32_t *p_target_slot)
{
	uint32_t facing_offset = *p_facing_offset;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	if ((int16_t)io_read16(boss + 0x7Cu) < 0)
	{
		clamp_object_y_position(boss);
		facing_offset = (uint16_t)x_position;
		r82 = facing_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, boss, 0u, p_tile_line, p_y_distance, &facing_offset, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write16(boss + 0x54u, io_read16(boss + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(boss + 0x2Au, 0xAu);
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

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_speed_low, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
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
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	io_write8(player + 0x13u, 9u);
	io_write8(player + 0x16u, 0u);
}

/* Starts a fast move in a facing direction when the move-pending flag is set, sets the object's state to
   7, and clears the flag. */
void start_fast_facing_move(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t d4 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 8u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x640u;
	r79 = 0x640u;
	*p_direction_vector = set_object_direction_vector(d4, speed, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map animations, then switches on the rider's state to advance it, start a slow
   facing move, or clamp and check collision. */
void update_rider_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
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
	uint8_t d4 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	d4 = 8u;
	if (io_read8(object + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	speed = 0x280u;
	r79 = 0x280u;
	*p_direction_vector = set_object_direction_vector(d4, speed, object);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Steps through the rider's states zero to four, advancing the animation, starting a run, checking map
   direction or falling, or starting a centered move. */
void run_rider_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		player_start_running(rider);
		return;
	case 2:
		x_position |= r65 & 0xFF00u;
		rider_check_map_direction(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		start_centered_move(rider, p_speed, p_direction_vector);
		return;
	case 4:
		x_position |= r65 & 0xFF00u;
		y_position = (uint16_t)(r67 & 0xFFFFu);
		rider_update_direction_or_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* If the player is running, clears a movement flag, sets a speed value, changes the player's state to 5,
   and advances the animation state. */
void player_start_running(uint32_t player)
{
	if ((io_read8(player + 0x16u) & 4u) != 0u)
	{
		io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xBFu);
		io_write16(player + 0x7Cu, 0x400u);
		io_write8(player + 0x13u, 5u);
		io_write8(player + 0x16u, 0u);
		io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
	}
}

/* Updates the rider's map direction, checks for a sprite collision, and on a hit adjusts position and
   advances the rider's state. */
void rider_check_map_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	r82 = updated_x_position;
	y_position_2 = 0x28u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry && (r76 & 0x800u) != 0u)
	{
		io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write16(rider + 0x7Eu, 0u);
		io_write16(rider + 0x7Cu, 0u);
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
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
	if ((io_read8(object + 0x16u) & 4u) == 0u)
	{
		return;
	}
	direction = 0u;
	speed = 0x640u;
	r79 = 0x640u;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	io_write8(object + 0x116u, io_read8(object + 0x116u) & ~4u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's direction when above ground, or when falling checks for a collision and on a hit
   generates a random speed and clears state. */
void rider_update_direction_or_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		d7 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
			generate_random_object_speed(d7, rider);
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(rider + 0x2Au, 0xAu);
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

	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		advance_player_state(rider);
		return;
	case 1:
		start_slow_facing_move_with_flags(rider, p_speed, p_direction_vector);
		return;
	case 2:
		x_position |= r65 & 0xFF00u;
		y_position = (uint16_t)(r67 & 0xFFFFu);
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

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0xBFu);
	direction = 0u;
	speed = 0x400u;
	r79 = fill_000400_ADDRESS;
	*p_direction_vector = set_object_direction_vector(direction, speed, object);
	io_write8(object + 0x13u, 6u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 6u, 0x10u);
	io_write8(object + 0x86u, 0x10u);
	io_write8(object + 0x106u, 0x10u);
	io_write8(object + 0x186u, 0x10u);
	io_write8(object + 0x206u, 0x10u);
	io_write8(object + 0x286u, 0x10u);
	io_write8(object + 0x306u, 0x10u);
	io_write8(object + 0x386u, 0x10u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Updates the rider's map direction when on or above ground, or when falling checks for a collision and
   on a hit generates speed and clears state. */
void rider_ground_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, updated_x_position = 0;

	if (io_read16(rider + 0x7Cu) == 0u)
	{
		io_write8(rider + 0x16u, io_read8(rider + 0x16u) & ~4u);
		io_write8(rider + 0x96u, io_read8(rider + 0x96u) & ~4u);
		io_write8(rider + 0x116u, io_read8(rider + 0x116u) & ~4u);
		io_write8(rider + 0x196u, io_read8(rider + 0x196u) & ~4u);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	}
	else if ((int16_t)io_read16(rider + 0x7Cu) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else
	{
		update_sprite_frame_counter(updated_x_position, rider);
		clamp_object_y_position(rider);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		d7 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &d7, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u && (r76 & 0x800u) == 0u)
		{
			generate_random_object_speed(d7, rider);
			if (io_read8(rider + 0x41u) == 1u)
			{
				io_write8(rider + 0x60u, io_read8(rider + 0x60u) | 0x40u);
				io_write8(rider + 0x41u, io_read8(rider + 0x41u) + 1u);
			}
			io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write8(rider + 0x2Au, 0xAu);
			clear_player_state_and_velocities(rider);
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map animations, then switches on the rider's state to advance it or start a random
   facing move. */
void rider_update_state_animations(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		advance_player_state(rider);
		break;
	case 4:
		start_facing_move_random(d7, rider);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Starts a facing move when the move-pending flag is set, generates a random speed, and sets the
   object's facing direction. */
void start_facing_move_random(uint32_t seed, uint32_t object)
{
	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x60u, io_read8(object + 0x60u) | 0x40u);
	generate_random_object_speed(seed, object);
	set_object_facing(object);
}

/* Updates the rider's map animations then dispatches on the player's animation state to advance, shoot,
   check ground landing, update or decrement a timer, or start a facing move. */
void update_rider_player_state(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t d7 = 0, y_position = 0;
	uint32_t d6 = 0, ignored = 0;

	x_position |= r65 & 0xFF00u;
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &d6, &ignored, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(player + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		advance_player_state(player);
		break;
	case 4:
		player_start_shooting(player);
		break;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_player_ground_landing(x_position, y_position, tile_number, player, p_collision_tile, p_collision_distance, &d6, p_target_slot);
		break;
	case 12:
		update_enemy_state_timer(player);
		break;
	case 16:
		decrement_enemy_state_timer(player);
		break;
	case 20:
		start_facing_move_random_reset_speed(d7, player);
		break;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* If the player is shooting, clears a movement flag, sets horizontal speed by facing direction, changes
   the state to 8, stores a position, and advances the animation state. */
void player_start_shooting(uint32_t player)
{
	uint16_t d4 = 0;

	if ((io_read8(player + 0x16u) & 4u) == 0u)
		return;
	io_write8(player + 0x60u, io_read8(player + 0x60u) & 0xBFu);
	d4 = 0x300u;
	r76 = 0x300u;
	if (io_read8(player + 0x2Bu) != 0u)
	{
		d4 = (uint16_t)(0u - d4);
		r76 = d4;
	}
	io_write16(player + 0x7Cu, 0x340u);
	io_write16(player + 0x78u, d4);
	io_write16(player + 0x7Eu, 0xFFC0u);
	io_write8(player + 0x13u, 8u);
	io_write8(player + 0x16u, 0u);
	io_write16(player + 0x1D4u, io_read16(player + 0x54u));
	io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
}

/* Checks the player's ground collision when falling and snaps the player onto the surface, clearing
   movement flags. */
void check_player_ground_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position_2 = 0;

	copy_player_position(player);
	if ((int16_t)io_read16(player + 0x7Cu) < 0)
	{
		clamp_object_y_position(player);
		tile_line = (uint16_t)x_position;
		r82 = tile_line;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_collision_distance, &tile_line, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 3u)
		{
			io_write16(player + 0x54u, io_read16(player + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(player + 0x7Eu, 0u);
			io_write16(player + 0x7Cu, 0u);
			io_write8(player + 0x73u, io_read8(player + 0x73u) + 1u);
			io_write8(player + 0x16u, io_read8(player + 0x16u) & ~4u);
			io_write8(player + 0x96u, io_read8(player + 0x96u) & ~4u);
			io_write8(player + 0x116u, io_read8(player + 0x116u) & ~4u);
			io_write8(player + 0x196u, io_read8(player + 0x196u) & ~4u);
		}
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Copies the player's position, then increments the enemy's state timer if the enemy's state flags at
   offset 0x16 have bit 2 set. */
void update_enemy_state_timer(uint32_t enemy)
{
	copy_player_position(enemy);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x72u, 0xCu);
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	}
}
