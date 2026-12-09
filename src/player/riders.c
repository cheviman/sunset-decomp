/**
 *    Name:        player/riders.c
 *    Description: the four cowboys: their moves, shots, hits, deaths and lives
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Runs the rider direction handler by calling the generic handler with the rider's direction box and
   code table. */
void run_rider_direction_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t position_data = 0;

	position_data = box_01bdd0_ADDRESS;
	*p_code_table = code_table_01bdd8_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks map and sprite collisions for a rider, then sets the player's state based on the collision
   result or increments a frame counter when no collision is active. */
void update_rider_map_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t collision_y = 0, ignored = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_tile_line, &collision_y, &ignored, p_target_slot);
	if (OBJECT(player)->step != 0u)
	{
		collision_y = (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = collision_y;
		y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				collision_y = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = collision_y;
				y_position_2 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_tile_line, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u)
					set_player_state_6(player);
				else
				{
					switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
					{
					case 3:
						jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
						tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
						check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &collision_y, p_target_slot);
						break;
					case 1:
						set_player_state_3_or_2(player);
						break;
					case 2:
						set_player_state_2_or_3(player);
						break;
					case 5:
						set_player_state_6(player);
						break;
					case 0:
					case 4:
					case 6:
					case 7:
					case 8:
					case 9:
					case 10:
					case 11:
					case 12:
					case 13:
					case 14:
					case 15:
						set_player_state_1(player);
						break;
					}
				}
			}
			else
			{
				OBJECT(player)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_tile_line, &collision_y, p_target_slot);
			}
		}
		else
			set_player_state_5(player);
	}
	else
	{
		OBJECT(player)->step++;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
	*p_y_distance = (*p_y_distance & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Sets the player's state byte to 5 and clears their state counter and velocities. */
void set_player_state_5(uint32_t player)
{
	OBJECT(player)->action = 5u;
	clear_player_state_and_velocities(player);
}

/* Checks for a collision at the player's jumping position and sets their state to four or, on hitting a
   special tile, toggles a flag and sets state one. */
void check_player_jump_collision(uint16_t jump_x, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t jump_x_result = 0, y_position = 0;

	jump_x_result = jump_x;
	fetch_x_offset_0_7 = jump_x_result;
	y_position = (uint16_t)(jump_y + 0x48u);
	probe_tile_number_8_15 = jump_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &jump_x_result, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		set_player_state_4(player);
	else
	{
		OBJECT(player)->mirrored ^= 1u;
		set_player_state_1(player);
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (jump_x_result & 0xFFFFu);
}

/* Sets the player's state byte to 4 and clears their state counter and velocities. */
void set_player_state_4(uint32_t player)
{
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 if the flag at offset 0x2B is set, otherwise to 2, then clears state
   counter and velocities. */
void set_player_state_3_or_2(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 2 if the flag at offset 0x2B is set, otherwise to 3, then clears state
   counter and velocities. */
void set_player_state_2_or_3(uint32_t player)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 2u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 6 and clears their state counter and velocities. */
void set_player_state_6(uint32_t player)
{
	OBJECT(player)->action = 6u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears their state counter and velocities. */
void set_player_state_1(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Checks for map and sprite collisions around the player riding and sets their state, applies position
   offsets, and adjusts the y position. */
void resolve_player_rider_collisions(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, player, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(player)->step == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			set_player_state_6(player);
			return;
		}
		OBJECT(player)->step++;
		OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		aim_sprite_with_direction(player, p_y_distance, p_y_position);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
	{
		set_player_state_5(player);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, player, *p_target_slot);
	OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		set_player_state_5(player);
		return;
	case 3:
		jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		set_player_state_3_or_2(player);
		return;
	case 2:
		set_player_state_2_or_3(player);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_rider_collision_check();
		return;
	}
}

/* An empty function that does nothing. */
void skip_rider_collision_check(void)
{
}

/* Checks map and sprite collisions around a rider and fires a downward shot when one is found, otherwise
   sets the rider's state from the tile hit. */
void handle_rider_downward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		launch_enemy_downward_shot(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		set_player_state_4(rider);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_three_if_active(rider);
		return;
	case 2:
		begin_state_three_if_inactive(rider);
		return;
	}
}

/* If the object's byte at 0x2B is nonzero, sets its state to 3 and clears its velocities. */
void begin_state_three_if_active(uint32_t object)
{
	if (OBJECT(object)->mirrored == 0u)
		return;
	OBJECT(object)->action = 3u;
	clear_player_state_and_velocities(object);
}

/* If the object's byte at 0x2B is zero, sets its state to 3 and clears its velocities. */
void begin_state_three_if_inactive(uint32_t object)
{
	if (OBJECT(object)->mirrored == 0u)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Checks map and sprite collisions around a rider and fires an upward shot when one is found, otherwise
   sets the rider's state from the tile hit. */
void handle_rider_upward_shooting(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_player_state_6(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		launch_enemy_upward_shot(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, &ignored_2, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_jump_collision(jump_x, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 5:
		set_player_state_6(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_player_state_1(rider);
		return;
	case 1:
		begin_state_two_if_inactive(rider);
		return;
	case 2:
		begin_state_two_if_active(rider);
		return;
	}
}

/* If the object's byte at 0x2B is zero, sets its state to 2 and clears its velocities. */
void begin_state_two_if_inactive(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
		return;
	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
}

/* If the object's byte at 0x2B is nonzero, sets its state to 2 and clears its velocities. */
void begin_state_two_if_active(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 2u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction, then checks for a ledge bounce, ground, or landing collision based
   on the object's state. */
void rider_collision_bounce_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		player_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		landing_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the player's jumping position and, on a hit, bounces the player off
   the ledge. */
void player_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	OBJECT(player)->step++;
	OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(player)->animation = 4u;
	x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Clamps the enemy's vertical offset, checks the ground beneath when falling, and re-checks above to
   decide whether to stop or keep height. */
void enemy_fall_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = (uint16_t)*p_y_position;
	uint16_t distance = 0, x_position_2 = 0;
	uint32_t collision_y = 0, ignored = 0, ignored_2 = 0;

	clamp_object_y_position(enemy);
	if (OBJECT(enemy)->y_speed >= 0)
		return;
	x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	check_enemy_ground_collision(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	collide_check_above(x_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Checks for a collision at the player's landing position, adjusts the vertical offset, and sets state
   six or seven based on the tile type hit. */
void check_player_landing_collision(uint16_t landing_x, uint16_t landing_y, uint32_t jump_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_landing_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t landing_x_result = 0, y_position = 0;

	landing_x_result = (uint16_t)landing_x;
	fetch_x_offset_0_7 = landing_x_result;
	y_position = landing_y;
	check_sprite_collision(jump_y, player, 0u, p_collision_tile, p_tile_line, &landing_x_result, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_player_state_6(player);
	else
	{
		OBJECT(player)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			set_player_state_6(player);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_seven(player);
			break;
		}
	}
	*p_landing_x_result = (*p_landing_x_result & 0xFFFF0000u) | (landing_x_result & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its velocities. */
void set_state_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Updates the rider's map direction, then checks for ground, landing, or sets the player's direction
   away from an obstacle based on state. */
void rider_collision_direction_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t landing_y = 0, y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 1:
		enemy_fall_ground_check(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		landing_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		player_jump_set_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the player's jumping position and, on a hit, sets the player's
   direction and speed away from the obstacle. */
void player_jump_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_player_state_6(player);
		return;
	}
	OBJECT(player)->step++;
	OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(player)->animation = 4u;
	angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, player, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Updates the rider's map direction, then checks for landing collision, resets knockback, or checks for
   ground below based on state. */
void rider_collision_knockback_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, landing_y = 0, y_position = 0;
	uint32_t collision_y = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		landing_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_player_landing_collision(x_position, landing_y, tile_number, object, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
		break;
	case 0:
		reset_object_knockback(object);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Advances the object's animation frame, sets its state to 5, clears its velocities and sets its
   vertical speed to fall. */
void reset_object_knockback(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 5u;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Updates the rider's map animations, then checks for a platform collision or applies a jump collision
   response based on state. */
void rider_platform_jump_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t platform_y = 0, y_position = 0;
	uint32_t collision_y = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		platform_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_player_platform_collision(x_position, platform_y, tile_number, object, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
		break;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		player_jump_collision_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
		break;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Clears velocities and checks for a platform collision, applying a positional offset and advancing a
   counter when a valid platform is found, or setting state six when none is. */
void check_player_platform_collision(uint16_t platform_x, uint16_t platform_y, uint32_t platform_y_base, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_platform_x_result, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t platform_x_result = 0, y_position = 0;

	clear_object_velocities(player);
	platform_x_result = (uint16_t)platform_x;
	fetch_x_offset_0_7 = platform_x_result;
	y_position = platform_y;
	check_sprite_collision(platform_y_base, player, 0u, &collision_tile, p_tile_line, &platform_x_result, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		set_player_state_6(player);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, player, *p_target_slot);
		OBJECT(player)->step++;
		OBJECT(player)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(player)->animation = 5u;
		OBJECT(player)->animation_flags = 0u;
	}
	*p_collision_tile = collision_tile;
	*p_platform_x_result = (*p_platform_x_result & 0xFFFF0000u) | (platform_x_result & 0xFFFFu);
}

/* Checks for a collision at the player's jumping position and, on a hit, sets the player's state based
   on the collision direction. */
void player_jump_collision_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t jump_x = 0;
	uint32_t collision_y = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		collision_y = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_y;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, player, 0u, p_collision_tile, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			set_player_state_6(player);
		else
		{
			OBJECT(player)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 3:
				jump_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_jump_collision(jump_x, tile_number, player, p_collision_tile, p_y_distance, &collision_y, p_target_slot);
				break;
			case 1:
				set_player_state_3_or_2(player);
				break;
			case 2:
				set_player_state_2_or_3(player);
				break;
			case 5:
				set_player_state_6(player);
				break;
			case 0:
			case 4:
			case 6:
			case 7:
			case 8:
			case 9:
			case 10:
			case 11:
			case 12:
			case 13:
			case 14:
			case 15:
				set_player_state_1(player);
				break;
			}
		}
	}
	*p_jump_x_result = (*p_jump_x_result & 0xFFFF0000u) | (collision_y & 0xFFFFu);
}

/* Updates the rider's state by advancing its position and dispatching to the correct handler for
   walking, jumping, landing, or map collision. */
void process_rider_physics(uint32_t object, uint32_t *p_jump_flag, uint32_t *p_tile_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t jump_flag = *p_jump_flag;
	uint32_t tile_position = *p_tile_position;
	uint16_t y_position = 0;

	probe_y_0_15 = (uint16_t)(probe_y_0_15 + 0x10u);
	tile_position = (tile_position & ~0xFFFFu) | (uint16_t)(((tile_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x10u);
	probe_tile_number_8_15 = tile_position;
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_apply_offset_and_reset(tile_position, object, &jump_flag, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 1:
		player_jump_set_vector((uint16_t)jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 2:
		y_position = (uint16_t)probe_y_0_15;
		resolve_physics_landing(jump_flag, y_position, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	case 3:
		resolve_rider_platform_contact(jump_flag, tile_position, object, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		break;
	}
	*p_jump_flag = jump_flag;
	*p_tile_position = (*p_tile_position & 0xFFFF0000u) | (tile_position & 0xFFFFu);
}

/* Updates the rider's map animations, advances the object's state, applies a positional offset, and
   resets the object's vertical motion and velocity fields. */
void rider_apply_offset_and_reset(uint32_t tile_number, uint32_t object, uint32_t *p_jump_flag, uint32_t *p_object_type, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t jump_flag = (uint16_t)*p_jump_flag;
	uint32_t object_type = *p_object_type;
	uint16_t y_position = 0;
	uint32_t ignored = 0, mirror_flag = 0, updated_x_position = 0;

	jump_flag = (uint16_t)((jump_flag & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(jump_flag, y_position, tile_number, object, &object_type, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	OBJECT(object)->step++;
	object_type = (object_type & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)object_type, object, *p_target_slot);
	mirror_flag = 0u;
	probe_x_8_15 = 0u;
	if (OBJECT(object)->x < 0x120u)
		mirror_flag = (uint8_t)(mirror_flag + 1u);
	OBJECT(object)->mirrored = mirror_flag;
	OBJECT(object)->animation = 8u;
	OBJECT(object)->animation_flags = 0u;
	*p_jump_flag = mirror_flag;
	*p_object_type = object_type;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the player's jumping position and, on a hit, sets the player's direction
   vector and upward velocity. */
void player_jump_set_vector(uint16_t x_position, uint32_t tile_number, uint32_t player, uint32_t *p_collision_direction, uint32_t *p_collision_speed, uint32_t *p_target_slot, uint32_t *p_target_slot_result)
{
	uint32_t collision_direction = *p_collision_direction;
	uint32_t collision_speed = *p_collision_speed;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, player, 0u, &collision_direction, &collision_speed, p_target_slot, p_target_slot_result);
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->step++;
		collision_direction = (collision_direction & ~0xFFu) | 0x18u;
		if (OBJECT(player)->mirrored == 0u)
			collision_direction = (collision_direction & ~0xFFu) | (uint8_t)(0u - collision_direction);
		collision_speed = (collision_speed & ~0xFFFFu) | 0x400u;
		ground_distance_0_7 = collision_speed;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->y_acceleration = -0x40;
		object = player;
		*p_target_slot = set_sprite_direction_vector((uint8_t)collision_direction, (uint16_t)collision_speed, object);
	}
	*p_collision_direction = collision_direction;
	*p_collision_speed = collision_speed;
}

/* Resolves the rider's landing by checking collision and map direction, clamping the object's Y position
   and settling it on the ground tile below. */
void resolve_physics_landing(uint32_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint16_t speed = 0, x_position_2 = 0;
	uint32_t animation = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;
	uint16_t stack = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	probe_x_8_15 = x_position;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	check_collision_apply_offset((uint16_t)x_position, y_position, tile_number, object, 0u, p_collision_tile, &y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_direction((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, &y_distance, &animation, p_target_slot);
	clamp_object_y_position(object);
	if (OBJECT(object)->y_speed < 0)
	{
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position_2, tile_number, object, p_collision_tile, &y_distance, &ignored, &ignored_2);
		animation = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = animation;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &animation, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
			{
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				clear_object_velocities(object);
				OBJECT(object)->step++;
				animation = 0xB0Au;
				fetch_x_offset_0_7 = 0xB0Au;
				if ((uint8_t)OBJECT(object)->link != 0xEu)
				{
					animation = animation >> 8;
					fetch_x_offset_0_7 = animation;
				}
				OBJECT(object)->animation = animation;
				OBJECT(object)->animation_flags = 0u;
			}
			else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(object);
					OBJECT(object)->step++;
					animation = 0xB0Au;
					fetch_x_offset_0_7 = 0xB0Au;
					if ((uint8_t)OBJECT(object)->link != 0xEu)
					{
						animation = animation >> 8;
						fetch_x_offset_0_7 = animation;
					}
					OBJECT(object)->animation = animation;
					OBJECT(object)->animation_flags = 0u;
				}
				else
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					animation = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = animation;
					y_position_2 = (uint16_t)(y_position - 8u);
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &animation, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(object);
						OBJECT(object)->step++;
						animation = 0xB0Au;
						fetch_x_offset_0_7 = 0xB0Au;
						if ((uint8_t)OBJECT(object)->link != 0xEu)
						{
							animation = animation >> 8;
							fetch_x_offset_0_7 = animation;
						}
						OBJECT(object)->animation = animation;
						OBJECT(object)->animation_flags = 0u;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (animation & 0xFFFFu);
}

/* Resolves the rider's map collision by checking sprite collision with offset, updating map animations
   and visibility flags, and advancing a frame counter when a specific flag is set. */
void resolve_rider_platform_contact(uint32_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, resolved_y_position = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	speed = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	x_position = apply_rider_sprite_offset(x_position, speed, object);
	probe_x_8_15 = x_position;
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset((uint16_t)x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, p_target_slot);
	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, &ignored_2, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->script_position++;
		OBJECT(object)->sub_step = 0u;
		OBJECT(object)->draw_order = 8u;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Adjusts the position and speed by a small offset that depends on the object's facing direction, to
   centre the sprite on the character. */
uint32_t apply_rider_sprite_offset(uint32_t coord, uint16_t speed, uint32_t object)
{
	uint16_t d6 = 0, facing_offset = 0;

	facing_offset = 0x10u;
	if (OBJECT(object)->mirrored != 0u)
		facing_offset = (uint16_t)(0u - facing_offset);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + facing_offset);
	speed -= facing_offset;
	d6 = 0xFu;
	if (OBJECT(object)->mirrored == 0u)
		d6 = (uint16_t)(0u - d6);
	coord = (coord & ~0xFFFFu) | (uint16_t)(coord + d6);
	second_probe_x_0_15 = (uint16_t)(speed + d6);
	return coord;
}

/* Runs the rider collision handler by calling the generic handler with the rider's collision box and
   code table. */
void run_rider_collision_handler(uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t ignored = 0, position_data = 0;

	position_data = box_01c4d0_ADDRESS;
	*p_code_table = code_table_01c4d8_ADDRESS;
	run_rider_state_logic(object, position_data, &ignored, &tile_number, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_one(void)
{
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_two(void)
{
}

/* Dispatches a rider direction action by the state byte at offset 0x73: knockback resolve, flag clear,
   or map step state. */
void dispatch_rider_direction_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		resolve_rider_direction_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		resolve_rider_direction_clear_flag(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		update_object_map_step_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Resolves the rider's map direction, clears knockback state, and sets the object's animation state
   based on whether a flag at offset 0x40 is zero or not. */
void resolve_rider_direction_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot);
	clear_object_knockback(object);
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
		OBJECT(object)->animation = 5u;
	else
		OBJECT(object)->animation = 0xBu;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Resolves the rider's map direction and clears a flag bit when set, advancing the frame counter and
   setting a Y-position threshold to 0x3F. */
void resolve_rider_direction_clear_flag(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->animation_flags &= ~4u;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
		else
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Dispatches a rider collision action by the state byte at offset 0x73: knockback, bounce, map step
   collision, or Y collision. */
void dispatch_rider_collision_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_bounce(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		check_object_map_step_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		check_object_step_collision_y(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		update_object_map_step_state(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Checks the map collision for the rider, clears its knockback, and sets its speed with a direction
   based on the facing flag. */
void rider_map_step_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint8_t angle = 0;
	uint16_t y_position = 0;
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot_out);
	clear_object_knockback(object);
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) != 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object)->angle = angle;
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
	{
		OBJECT(object + 0x100u)->angle = angle;
		OBJECT(object)->animation = 6u;
	}
	else
	{
		OBJECT(object + 0x80u)->angle = angle;
		OBJECT(object)->animation = 0xCu;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Checks the map collision for the rider and, if the bounce flag is set, increments a counter, clears
   the flag, and reverses the speed. */
void rider_map_step_bounce(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot_out);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		clear_object_bit_two(object);
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Clamps the object's Y position and checks map and sprite collisions along its direction, stopping it
   and incrementing its counter when a collision is found. */
void check_object_map_step_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, p_carry_extend);
	else
	{
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, &ignored);
		target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = target_slot;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
			if (carry == 0u || (uint8_t)collision_tile != 3u)
			{
				collision_tile = (int16_t)saved_probe_tile_kind_0;
				y_distance = (int16_t)stack;
				OBJECT(object)->y += y_distance;
				clear_object_velocities(object);
				clear_object_bit_two(object);
				OBJECT(object)->step++;
				OBJECT(object)->y_acceleration = -0x40;
				collision_tile &= ~0xFFu;
				y_distance = (y_distance & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = y_distance;
				object_2 = object;
				target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
			else
			{
				collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = collision_tile;
				y_distance = (int16_t)stack;
				ground_distance_0_7 = y_distance;
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_target_slot = target_slot;
}

/* Checks the map collision at the object's position and updates its facing direction, forwarding the
   target slot result. */
void map_step_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_map_collision_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot_out);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Checks map and sprite collisions along the object's direction and stops it with a timer when a
   collision tile is found. */
void check_object_step_collision_y(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, &y_distance, &target_slot, p_carry_extend);
	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		target_slot = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				clear_object_velocities(object);
				clear_object_bit_two(object);
				OBJECT(object)->step++;
				OBJECT(object)->action_time = 0x3Fu;
			}
			else
			{
				stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				target_slot = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_carry_extend, &carry, &extend);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = y_distance;
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(object);
					clear_object_bit_two(object);
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = y_distance;
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Steps the object along its map direction, updates its visibility flags from a bit-mask table, and
   clears its fields when the step timer expires. */
void update_object_map_step_state(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_carry_extend)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t visibility_bit_index = 0;
	uint16_t action_time = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_carry_extend);
	target_slot = LINKED(target_slot, OBJECT(object)->action_time);
	visibility_bit_index = (uint8_t)(uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->flags |= 0x80u;
		else
			OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
			OBJECT(object + 0x100u)->flags &= 0x7Fu;
		else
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
	fetch_x_offset_0_7 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Dispatches a rider step action by the state byte at offset 0x73: knockback speed, launch up,
   horizontal or vertical collision, or face and decay. */
void dispatch_rider_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback_speed(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 1:
		rider_map_step_launch_up(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		resolve_horizontal_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 3:
		resolve_vertical_map_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		rider_step_face_and_decay(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	}
}

/* Checks the map collision for the rider and sets its knockback speed to push it away from the obstacle. */
void rider_map_step_knockback_speed(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t resolved_y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &resolved_y_position, p_target_slot_out);
	set_knockback_speed(object);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (resolved_y_position & 0xFFFFu);
}

/* Clears the object's knockback, sets its speed to 0x40 (reversed if a direction bit is set), and writes
   the speed to offsets 0xA6, 0x126, and 0x13. */
void set_knockback_speed(uint32_t object)
{
	uint8_t angle = 0;

	clear_object_knockback(object);
	angle = 0x40u;
	if ((OBJECT(object)->hit & 0x80u) != 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(object + 0x80u)->angle = angle;
	OBJECT(object + 0x100u)->angle = angle;
	OBJECT(object)->animation = 0x14u;
}

/* Checks the map collision for the rider and, if the upward-launch flag is set, fires the object upward
   and returns the direction. */
void rider_map_step_launch_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_direction, p_target_slot_out);
	fire_object_upward(object, p_speed, p_direction);
}

/* Launches an object upward at a fixed speed when its upward-launch flag is set, clearing the flag and
   returning the direction. */
void fire_object_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t launch_direction = 0;
	uint32_t object_2 = 0;

	if ((OBJECT(object + 0x80u)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	launch_direction = 0x10u;
	if (OBJECT(object)->angle != 0u)
		launch_direction = (uint8_t)(0u - launch_direction);
	speed = 0x140u;
	ground_distance_0_7 = 0x140u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(launch_direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Resolves horizontal map and sprite collisions for an object, pushing it out of walls and clearing its
   velocities and state flags when blocked. */
void resolve_horizontal_map_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t target_slot = *p_target_slot;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	clamp_object_y_position(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		if ((uint16_t)OBJECT(object)->y_speed == 0u)
		{
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object + 0x100u)->animation_flags &= ~4u;
		}
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, p_target_slot_out);
	}
	else
	{
		map_step_direction(direction, tile_number, object, &collision_tile, &y_distance, &target_slot, &ignored);
		target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(object)->x_speed = 0;
				saved_probe_tile_kind_0 = probe_tile_kind_0_15;
				stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				target_slot = (target_slot & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					y_distance = (int16_t)stack;
					ground_distance_0_7 = y_distance;
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(object);
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object + 0x100u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->y_acceleration = -0x40;
					collision_tile &= ~0xFFu;
					y_distance = (y_distance & ~0xFFFFu) | 0x240u;
					ground_distance_0_7 = y_distance;
					object_2 = object;
					target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
				}
				else
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = collision_tile;
					y_distance = (int16_t)stack;
					ground_distance_0_7 = y_distance;
				}
			}
			else
			{
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				clear_object_velocities(object);
				OBJECT(object + 0x80u)->animation_flags &= ~4u;
				OBJECT(object + 0x100u)->animation_flags &= ~4u;
				OBJECT(object)->step++;
				OBJECT(object)->y_acceleration = -0x40;
				collision_tile &= ~0xFFu;
				y_distance = (y_distance & ~0xFFFFu) | 0x240u;
				ground_distance_0_7 = y_distance;
				object_2 = object;
				target_slot = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_target_slot = target_slot;
}

/* Resolves vertical map and sprite collisions for an object, pushing it out of walls and clearing its
   velocities and state flags when blocked. */
void resolve_vertical_map_collision(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position = 0;
	uint16_t stack = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, &y_distance, &target_slot, p_target_slot_out);
	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		target_slot = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = target_slot;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				clear_object_velocities(object);
				OBJECT(object + 0x80u)->animation_flags &= ~4u;
				OBJECT(object + 0x100u)->animation_flags &= ~4u;
				OBJECT(object)->step++;
				OBJECT(object)->action_time = 0x3Fu;
			}
			else
			{
				stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				target_slot = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = target_slot;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &target_slot, &y_position, p_target_slot_out, &carry, &extend);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = y_distance;
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(object);
					OBJECT(object + 0x80u)->animation_flags &= ~4u;
					OBJECT(object + 0x100u)->animation_flags &= ~4u;
					OBJECT(object)->step++;
					OBJECT(object)->action_time = 0x3Fu;
				}
				else
				{
					y_distance = (y_distance & ~0xFFFFu) | stack;
					ground_distance_0_7 = y_distance;
				}
			}
		}
	}
	*p_y_distance = y_distance;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Updates the rider's facing direction, sets a facing flag from a bitmask table, and decrements a
   countdown, zeroing all velocities when it reaches zero. */
void rider_step_face_and_decay(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;
	uint8_t visibility_bit_index = 0;
	uint16_t action_time = 0;

	map_step_direction(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	target_slot = LINKED(target_slot, OBJECT(object)->action_time);
	visibility_bit_index = (uint8_t)(uint16_t)target_slot;
	target_slot = LINKED(target_slot, (uint16_t)target_slot >> 4);
	target_slot = LINKED(target_slot, (uint16_t)(target_slot << 1));
	target_slot = LINKED(target_slot, bit_masks_01e57a[(uint16_t)target_slot / 2u]);
	if ((target_slot & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object + 0x80u)->flags |= 0x80u;
		OBJECT(object + 0x100u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object + 0x80u)->flags &= 0x7Fu;
		OBJECT(object + 0x100u)->flags &= 0x7Fu;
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
	fetch_x_offset_0_7 = target_slot;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Dispatches the rider's map step by its sub-state, either setting state sixteen or stopping on
   collision. */
void rider_step_normal(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t step_output_slot = 0;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_map_step_set_state(direction, tile_number, object, p_collision_tile, p_y_distance, &step_output_slot, p_target_slot_out);
		break;
	case 1:
		rider_step_stop_on_collision(direction, tile_number, object, p_collision_tile, p_y_distance, &step_output_slot, p_target_slot_out);
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (step_output_slot & 0xFFFFu);
}

/* Checks the map collision for the rider, clears its knockback, and sets the object's state byte to
   sixteen. */
void rider_map_step_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t step_output_slot = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &step_output_slot, p_target_slot_out);
	clear_object_knockback(object);
	OBJECT(object)->animation = 0x10u;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (step_output_slot & 0xFFFFu);
}

/* Dispatches the rider's knockback step by its sub-state, either clearing knockback and setting state
   twenty-eight or stopping on collision. */
void rider_step_knockback_check(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t step_output_slot = 0;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_step_clear_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, &step_output_slot, p_target_slot_out);
		break;
	case 1:
		rider_step_stop_on_collision(direction, tile_number, object, p_collision_tile, p_y_distance, &step_output_slot, p_target_slot_out);
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (step_output_slot & 0xFFFFu);
}

/* Checks the rider's map collision, clears the object's knockback, and sets its state to 28. */
void rider_step_clear_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clear_object_knockback(object);
	OBJECT(object)->animation = 0x1Cu;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the rider's map collision and zeroes all velocities and movement when the object's flag bit is
   set. */
void rider_step_stop_on_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->flags = 0u;
		OBJECT(object)->contact_mask = 0u;
		OBJECT(object)->rest_y = 0u;
		OBJECT(object)->sprite_control = 0u;
		OBJECT(object)->draw_order = 0u;
		OBJECT(object)->frame_extra = 0u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Clears bit 2 of the object's byte at offset 0x16 and clears the matching bit at offset 0x96 or 0x116
   depending on the flag at offset 0x40. */
void clear_object_bit_two(uint32_t object)
{
	OBJECT(object)->animation_flags &= ~4u;
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0u)
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
	else
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
}

/* Advances the object's animation frame, clears its knockback flag, zeroes a field, and clears its
   velocities and movement. */
void clear_object_knockback(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	clear_object_velocities(object);
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches the player's recovery walk by sub-state, starting recovery, walking right, walking left, or
   handling knockback. */
void rider_step_recovery(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_map_step_knockback(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
		break;
	case 1:
		start_player_recovery_walk(object);
		break;
	case 2:
		player_recovery_walk_right(object);
		break;
	case 3:
		player_recovery_walk_left(object);
		break;
	case 4:
		empty_placeholder_three();
		break;
	}
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Starts the player's recovery walk after being hit, setting the state counter and clearing the hit
   flag. */
void start_player_recovery_walk(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) != 0u)
	{
		OBJECT(player)->step++;
		clear_object_bit_two(player);
		OBJECT(player)->draw_order = 2u;
		OBJECT(player + 0x80u)->draw_order = 2u;
		OBJECT(player)->y_acceleration = -0x40;
	}
}

/* Moves the player right during recovery, flipping the sprite and clearing velocities when the walk
   target is reached. */
void player_recovery_walk_right(uint32_t player)
{
	uint16_t target_y_position = 0;
	uint32_t y = 0;

	clamp_object_y_position(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) >= 0)
		return;
	target_y_position = (uint16_t)(OBJECT(player)->y - 0x10u);
	y = build_word_value(0u);
	probe_x_8_15 = y;
	if ((int16_t)target_y_position <= (int16_t)y)
	{
		y = (uint16_t)(y + 0x10u);
		probe_x_8_15 = y;
		OBJECT(player)->y = y;
		OBJECT(player)->flags ^= 0x20u;
		OBJECT(player)->x_acceleration = 0;
		OBJECT(player)->x_speed = 0;
		clear_object_bit_two(player);
		OBJECT(player)->step++;
		OBJECT(player)->y_acceleration = -0x40;
		OBJECT(player)->y_speed = 0x180;
	}
}

/* Moves the player left during recovery, clearing velocities when the walk target is reached. */
void player_recovery_walk_left(uint32_t player)
{
	uint16_t target_y_position = 0;
	uint32_t y = 0;

	clamp_object_y_position(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) >= 0)
		return;
	target_y_position = (uint16_t)(OBJECT(player)->y - 0x10u);
	y = build_word_value(0u);
	probe_x_8_15 = y;
	if ((int16_t)y < (int16_t)target_y_position)
	{
		empty_placeholder_three();
		return;
	}
	y = (uint16_t)(y + 0x10u);
	OBJECT(player)->y = y;
	clear_object_velocities(player);
	clear_object_bit_two(player);
	OBJECT(player)->step++;
	probe_x_8_15 = y;
	empty_placeholder_three();
}

/* Empty function with no body; a placeholder or stub with no effect. */
void empty_placeholder_three(void)
{
}

/* Builds a word value in the low bits of the input, using 0x68 or 8 depending on whether a global flag
   equals 1. */
uint32_t build_word_value(uint32_t value)
{
	value = (value & ~0xFFFFu) | 0x68u;
	if (stage_number != 1u)
		value = (value & ~0xFFFFu) | 8u;
	return value;
}

/* Dispatches a rider post-step action by the state byte at offset 0x73: knockback speed, launch up,
   clamp to ground, recovery walk stop, or face and decay. */
void dispatch_rider_post_step_action(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_code_table)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		set_knockback_speed(object);
		return;
	case 1:
		fire_object_upward(object, p_y_distance, p_target_slot);
		return;
	case 4:
		*p_target_slot = fetch_x_offset_16_31 & ~0xFFFFu;
		rider_step_face_and_decay(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_code_table);
		return;
	case 2:
		clamp_object_to_ground(object, p_y_distance, p_target_slot);
		return;
	case 3:
		player_recovery_walk_stop(object);
		return;
	}
}

/* Clamps the object's vertical position to the ground and, if it has fallen below, resets it to a fixed
   height with zero velocity and launches it upward. */
void clamp_object_to_ground(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	clamp_object_y_position(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		if ((uint16_t)OBJECT(object)->y_speed != 0u)
			return;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object + 0x100u)->animation_flags &= ~4u;
		return;
	}
	if ((int16_t)(OBJECT(object)->y - 0x10u) > 0x88)
		return;
	OBJECT(object)->y = 0x98u;
	clear_object_velocities(object);
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object + 0x100u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	direction = 0u;
	speed = 0x240u;
	ground_distance_0_7 = 0x240u;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Stops the player's recovery walk when it reaches the walk limit, clearing velocities and the hit flag. */
void player_recovery_walk_stop(uint32_t player)
{
	clamp_object_y_position(player);
	if ((int8_t)(uint8_t)(OBJECT(player)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(player)->y - 0x10u) <= 0x88)
	{
		OBJECT(player)->y = 0x98u;
		clear_object_velocities(player);
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		OBJECT(player)->step++;
		OBJECT(player)->action_time = 0x3Fu;
	}
}

/* Clamps the signed 16-bit value at offset 0x7C of the object to a floor of -0x700, resetting it to
   0xF900 and zeroing offset 0x7E when it goes below. */
void clamp_object_y_position(uint32_t object)
{
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
}

/* Decrements the object's frame timer and draws one frame of a boxed message through the shared text
   display routine. */
void run_box_message_frame(uint32_t object, uint32_t *p_text_number, uint32_t *p_box_flags, uint32_t *p_colour, uint32_t *p_text_position, uint32_t *p_extra_flags, uint32_t *p_code_table)
{
	uint32_t box_flags = *p_box_flags;
	uint32_t position_data = 0;

	if (OBJECT(object + 0x80u)->action_time != 0u)
		OBJECT(object + 0x80u)->action_time--;
	position_data = box_01cb34_ADDRESS;
	*p_code_table = code_table_01cb3c_ADDRESS;
	run_rider_state_dispatch(object, position_data, p_text_number, &box_flags, p_colour, p_text_position, p_extra_flags, p_code_table);
	*p_box_flags = (*p_box_flags & 0xFFFF0000u) | (box_flags & 0xFFFFu);
}

/* Loads the rider's position and speed, then dispatches to the correct collision or movement handler
   based on the rider's state byte at offset 0x2A. */
void run_rider_state_logic(uint32_t rider, uint32_t position_data, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t speed_x = 0;
	uint32_t jump_target = 0;

	x_position = (x_position & ~0xFFFFu) | mem_read16(position_data);
	probe_x_8_15 = x_position;
	position_data += 2u;
	probe_y_0_15 = mem_read16(position_data);
	position_data += 2u;
	speed_x = mem_read16(position_data);
	second_probe_x_0_15 = speed_x;
	tile_number = (tile_number & ~0xFFFFu) | mem_read16(position_data + 2u);
	probe_tile_number_8_15 = tile_number;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - speed_x);
	jump_target = mem_read32(*p_target_slot + (uint16_t)((uint32_t)OBJECT(rider)->action << 2));
	switch (jump_target)
	{
	case update_rider_map_collisions_ADDRESS:
		update_rider_map_collisions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_player_rider_collisions_ADDRESS:
		resolve_player_rider_collisions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_downward_shooting_ADDRESS:
		handle_rider_downward_shooting((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_upward_shooting_ADDRESS:
		handle_rider_upward_shooting((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_bounce_check_ADDRESS:
		rider_collision_bounce_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_direction_check_ADDRESS:
		rider_collision_direction_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_knockback_check_ADDRESS:
		rider_collision_knockback_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_platform_jump_collision_check_ADDRESS:
		rider_platform_jump_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case process_rider_physics_ADDRESS:
		process_rider_physics(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case empty_placeholder_one_ADDRESS:
		empty_placeholder_one();
		break;
	case empty_placeholder_two_ADDRESS:
		empty_placeholder_two();
		break;
	case dispatch_rider_direction_action_ADDRESS:
		dispatch_rider_direction_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_action_ADDRESS:
		dispatch_rider_collision_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_step_action_ADDRESS:
		dispatch_rider_step_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_normal_ADDRESS:
		rider_step_normal((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_knockback_check_ADDRESS:
		rider_step_knockback_check((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_recovery_ADDRESS:
		rider_step_recovery((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_post_step_action_ADDRESS:
		dispatch_rider_post_step_action((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_map_sprite_hit_ADDRESS:
		resolve_rider_map_sprite_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_collision_state_ADDRESS:
		resolve_rider_collision_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_mounted_state_ADDRESS:
		update_rider_mounted_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_platform_state_ADDRESS:
		update_rider_platform_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_map_and_shoot_ADDRESS:
		check_rider_map_and_shoot(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_step_jump_and_landing_ADDRESS:
		rider_step_jump_and_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_collision_substates_ADDRESS:
		rider_dispatch_collision_substates((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case enemy_state_collision_dispatch_ADDRESS:
		enemy_state_collision_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_and_bounce_ADDRESS:
		rider_movement_and_bounce((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_dispatch_ADDRESS:
		rider_collision_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_states_ADDRESS:
		rider_dispatch_platform_states((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_jump_states_ADDRESS:
		rider_dispatch_jump_states((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_walk_ADDRESS:
		rider_check_vertical_proximity_walk((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_vertical_proximity_fall_ADDRESS:
		rider_check_vertical_proximity_fall((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_platform_fall_ADDRESS:
		rider_dispatch_platform_fall((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_update_state_transitions_ADDRESS:
		rider_update_state_transitions((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dispatch_state_with_animations_ADDRESS:
		rider_dispatch_state_with_animations(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_check_ADDRESS:
		dispatch_rider_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_mounted_physics_ADDRESS:
		handle_rider_mounted_physics((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_main_state_ADDRESS:
		dispatch_rider_main_state(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_a_ADDRESS:
		dispatch_rider_hit_type_a((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_hit_type_b_ADDRESS:
		dispatch_rider_hit_type_b((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_shot_hit_types_ADDRESS:
		dispatch_rider_shot_hit_types((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case handle_rider_platform_landing_ADDRESS:
		handle_rider_platform_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_sprite_collisions_ADDRESS:
		resolve_rider_sprite_collisions(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case update_rider_surface_state_ADDRESS:
		update_rider_surface_state(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_check_platform_landing_ADDRESS:
		rider_check_platform_landing(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_platform_collision_ADDRESS:
		resolve_rider_platform_collision(tile_number, rider, &x_position, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_state_landing_ADDRESS:
		resolve_state_landing((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_ground_surface_check_ADDRESS:
		rider_ground_surface_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_bounce_check_ADDRESS:
		rider_map_bounce_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_stop_or_launch_ADDRESS:
		rider_map_stop_or_launch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_collision_state_dispatch_ADDRESS:
		rider_collision_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_state_update_ADDRESS:
		dispatch_rider_state_update((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_movement_state_dispatch_ADDRESS:
		rider_movement_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_mounted_hit_ADDRESS:
		check_rider_mounted_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_on_platform_ADDRESS:
		rider_dismount_on_platform((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_animations_update_ADDRESS:
		rider_map_animations_update((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_animations_ADDRESS:
		rider_landing_animations((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_dismount_handler_ADDRESS:
		rider_dismount_handler((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_landing_collision_check_ADDRESS:
		rider_landing_collision_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_state_twenty_update_ADDRESS:
		rider_state_twenty_update(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_direction_check_ADDRESS:
		rider_walk_direction_check((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_walk_landing_direction_ADDRESS:
		rider_walk_landing_direction((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_multi_state_dispatch_ADDRESS:
		rider_multi_state_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_collision_state_ADDRESS:
		dispatch_rider_collision_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case dispatch_rider_landing_state_ADDRESS:
		dispatch_rider_landing_state((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_anim_sprite_collision_ADDRESS:
		rider_map_anim_sprite_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_mounted_platform_ADDRESS:
		check_rider_mounted_platform((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case check_rider_platform_collision_alt_ADDRESS:
		check_rider_platform_collision_alt((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case resolve_rider_hit_dispatch_ADDRESS:
		resolve_rider_hit_dispatch((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	case rider_map_movement_response_ADDRESS:
		rider_map_movement_response((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks the rider for map and sprite collisions and sets the object's state accordingly, falling back
   to double-jump checks or zone proximity when no sprite is hit. */
void resolve_rider_map_sprite_hit(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t first_y = 0, second_x = 0, y_position_2 = 0;
	uint32_t left_caller = 0, map_sprite_flags = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, object, &collision_tile, p_y_distance, &updated_x_position, &map_sprite_flags, p_target_slot);
		if (OBJECT(object)->step != 0u)
		{
			updated_x_position = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = updated_x_position;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
			check_sprite_collision(y_position, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry || (uint8_t)probe_tile_kind_0_15 == 1u || (uint8_t)probe_tile_kind_0_15 == 2u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					updated_x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = updated_x_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(y_position, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u)
						reset_rider_state_to_seven(object);
					else
					{
						collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
						apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
						OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						carry = check_screen_scroll_position();
						if (carry)
						{
							switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
							{
							case 5:
								reset_rider_state_to_seven(object);
								break;
							case 3:
								x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
								first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
								second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
								y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
								check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
								break;
							case 1:
								toggle_object_state_four_three(object);
								break;
							case 2:
								toggle_object_state_three_four(object);
								break;
							case 4:
								reset_player_state_for_rider(object);
								break;
							case 6:
								clear_rider_state_fields();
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
								reset_rider_state_and_velocities(object);
								break;
							case 8:
								set_player_state_forty_six(object);
								break;
							}
						}
						else
						{
							check_horizontal_proximity_four_zones(object, &updated_x_position, &carry);
							if (carry)
							{
								if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
								{
									OBJECT(object)->action = 0xAu;
									clear_player_state_and_velocities(object);
								}
								else
								{
									OBJECT(object)->action = 0x18u;
									clear_player_state_and_velocities(object);
								}
							}
							else
							{
								switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
								{
								case 5:
									reset_rider_state_to_seven(object);
									break;
								case 3:
									x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
									first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
									second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
									y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
									check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
									break;
								case 1:
									toggle_object_state_four_three(object);
									break;
								case 2:
									toggle_object_state_three_four(object);
									break;
								case 4:
									reset_player_state_for_rider(object);
									break;
								case 6:
									clear_rider_state_fields();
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
									reset_rider_state_and_velocities(object);
									break;
								case 8:
									set_player_state_forty_six(object);
									break;
								}
							}
						}
					}
				}
				else
				{
					OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision(x_position, first_y, second_x, y_position, object, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
				}
			}
			else
			{
				OBJECT(object)->action = 6u;
				clear_player_state_and_velocities(object);
			}
		}
		else
		{
			map_sprite_flags = randomize_sprite_attribute(map_sprite_flags, object);
			OBJECT(object)->step++;
			OBJECT(object)->animation = 2u;
			OBJECT(object)->animation_flags = 0u;
			map_sprite_flags = generate_random_seed(map_sprite_flags);
			OBJECT(object)->wait = ((uint8_t)map_sprite_flags >> 4) + 8u;
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state to seven and clears its state counter and all velocities. */
void reset_rider_state_to_seven(uint32_t object)
{
	OBJECT(object)->action = 7u;
	clear_player_state_and_velocities(object);
}

/* Resets the player's state counter to zero and clears all velocity fields. */
void clear_player_state_and_velocities(uint32_t player)
{
	OBJECT(player)->step = 0u;
	clear_object_velocities(player);
}

/* Clears the object's velocity and movement fields at offsets 0x78 to 0x7E to zero. */
void clear_object_velocities(uint32_t object)
{
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a collision at two positions around the player, setting state five, seven, eight, nine, or
   toggling a flag and setting state one depending on which tile type is hit. */
void check_player_double_jump_collision(uint16_t first_x, uint16_t first_y, uint16_t second_x, uint32_t second_y, uint32_t player, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_second_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t second_x_result = 0, y_position = 0;

	second_x_result = second_x;
	fetch_x_offset_0_7 = second_x_result;
	y_position = (uint16_t)(second_y + 0x48u);
	probe_tile_number_8_15 = second_y;
	check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(player)->action = 5u;
		clear_player_state_and_velocities(player);
	}
	else
	{
		second_x_result = (uint16_t)first_x;
		fetch_x_offset_0_7 = second_x_result;
		y_position = first_y;
		probe_tile_number_8_15 = second_y;
		check_sprite_collision(second_y, player, 0u, p_collision_tile, p_tile_line, &second_x_result, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			reset_rider_state_to_seven(player);
		else if ((probe_tile_kind_0_15 & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			clear_player_state_and_velocities(player);
		}
		else if ((probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			OBJECT(player)->action = 9u;
			clear_player_state_and_velocities(player);
		}
		else
		{
			OBJECT(player)->mirrored ^= 1u;
			reset_rider_state_and_velocities(player);
		}
	}
	*p_second_x_result = (*p_second_x_result & 0xFFFF0000u) | (second_x_result & 0xFFFFu);
}

/* Sets the object's state to eight, nine, or five depending on which of the two flag bits is set,
   clearing velocities each time. */
void set_object_state_by_bit(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		OBJECT(object)->action = 8u;
		clear_player_state_and_velocities(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		OBJECT(object)->action = 9u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 5u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to four if its secondary state byte is nonzero, otherwise to three, clearing
   velocities each time. */
void toggle_object_state_four_three(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 4u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 3u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to three if its secondary state byte is nonzero, otherwise to four, clearing
   velocities each time. */
void toggle_object_state_three_four(uint32_t object)
{
	if (OBJECT(object)->mirrored != 0u)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 and resets the state counter and all velocities. */
void reset_player_state_for_rider(uint32_t player)
{
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* Clears the object's unused state fields to zero. */
void clear_rider_state_fields(void)
{
}

/* Sets the player's state byte to 1 and resets the state counter and all velocities. */
void reset_rider_state_and_velocities(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 38 and resets the state counter and all velocities. */
void set_player_state_forty_six(uint32_t player)
{
	OBJECT(player)->action = 0x26u;
	clear_player_state_and_velocities(player);
}

/* Updates a rider's state each frame by checking map and sprite collisions, adjusting the vertical
   position, and transitioning to the appropriate state based on what the rider lands on or near. */
void resolve_rider_collision_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t first_y = 0, second_x = 0, tile_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
		if (OBJECT(rider)->step != 0u)
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u && (uint8_t)probe_tile_kind_0_15 != 1u && (uint8_t)probe_tile_kind_0_15 != 2u)
			{
				OBJECT(rider)->action = 6u;
				clear_player_state_and_velocities(rider);
				return;
			}
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
				first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
				second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_player_double_jump_collision((uint16_t)*p_x_position, first_y, second_x, tile_number, rider, p_tile_line, p_y_distance, p_y_position, p_target_slot);
				return;
			}
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
			apply_offset_to_position((uint8_t)*p_tile_line, rider, *p_target_slot);
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			carry = check_screen_scroll_position();
			if (carry == 0u)
			{
				check_horizontal_proximity_four_zones(rider, p_y_position, &carry);
				if (carry)
				{
					if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
					{
						OBJECT(rider)->action = 0xAu;
						clear_player_state_and_velocities(rider);
						return;
					}
					OBJECT(rider)->action = 0x18u;
					clear_player_state_and_velocities(rider);
					return;
				}
			}
			tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
			switch ((uint32_t)(int16_t)tile_kind_shifted)
			{
			case 20:
				reset_rider_state_to_seven(rider);
				return;
			case 12:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
				set_object_state_by_bit((uint16_t)*p_tile_line, rider);
				break;
			case 4:
				toggle_object_state_four_three(rider);
				break;
			case 8:
				toggle_object_state_three_four(rider);
				break;
			case 16:
				reset_player_state_for_rider(rider);
				break;
			case 24:
				clear_rider_state_fields();
				break;
			case 28:
			case 32:
			case 36:
			case 40:
			case 52:
			case 56:
			case 60:
				reset_rider_state_and_velocities(rider);
				break;
			case 0:
			case 44:
			case 48:
				*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
				check_player_layer_and_face((uint16_t)*p_tile_line, tile_kind_shifted, rider, p_x_position, p_y_position);
				break;
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(rider)->mirrored = 1u;
			else if (OBJECT(rider + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(rider)->x < 0 || OBJECT(rider)->x < 0x58u)
				{
					OBJECT(rider)->mirrored = 1u;
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = *p_y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_tile_line;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
						reset_rider_state_to_seven(rider);
					else
					{
						OBJECT(rider)->step++;
						OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						if (OBJECT(rider)->animation == 3u)
							aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
						else
							aim_sprite_with_direction(rider, p_y_distance, p_y_position);
					}
					return;
				}
				if (OBJECT(rider)->x < 0x70u)
					OBJECT(rider)->wait = 1u;
				else if (OBJECT(rider)->x >= 0x190u)
				{
					if (OBJECT(rider)->x < 0x1C0u)
					{
						OBJECT(rider)->wait = 1u;
						*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
						fetch_x_offset_0_7 = *p_y_position;
						y_position_3 = (uint16_t)probe_y_0_15;
						check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = *p_tile_line;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
							reset_rider_state_to_seven(rider);
						else
						{
							OBJECT(rider)->step++;
							OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							if (OBJECT(rider)->animation == 3u)
								aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
							else
								aim_sprite_with_direction(rider, p_y_distance, p_y_position);
						}
						return;
					}
					OBJECT(rider)->mirrored = 0u;
				}
			}
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_y_position;
			y_position_3 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, rider, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_tile_line;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(rider);
				return;
			}
			OBJECT(rider)->step++;
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			if (OBJECT(rider)->animation == 3u)
				aim_sprite_no_flag_reset(rider, p_y_distance, p_y_position);
			else
				aim_sprite_with_direction(rider, p_y_distance, p_y_position);
		}
	}
}

/* Resets the aim flags, reads the facing and speed, sets the sprite direction vector, and writes the
   speed into the upper half of the speed result. */
void aim_sprite_with_direction(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	OBJECT(player)->animation = 3u;
	OBJECT(player)->animation_flags = 0u;
	facing_angle = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object = player;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Decides whether the player stays onscreen or goes offscreen based on sprite position and state, and
   sets state 8 or 9 with a reset when the player must be repositioned. */
void check_player_layer_and_face(uint16_t layer_flags, uint32_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	sprite_attribute = (sprite_attribute & ~0xFFu) | (uint8_t)(OBJECT(player)->x_fixed >> 16u);
	sprite_attribute = sprite_attribute & ~0xE0u;
	if ((uint8_t)sprite_attribute < 0x1Eu)
		resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
	else
	{
		sprite_attribute = generate_random_seed(sprite_attribute);
		if ((uint8_t)sprite_attribute >= 0x40u)
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		else if ((uint8_t)sprite_attribute >= 0x20u)
		{
			if ((layer_flags & 0x200u) != 0u)
			{
				OBJECT(player)->action = 8u;
				clear_player_state_and_velocities(player);
			}
			else
				resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		}
		else if ((layer_flags & 0x400u) == 0u)
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		else if (stage_number != 2u || timed_spawns_halted == 0u)
		{
			OBJECT(player)->action = 9u;
			clear_player_state_and_velocities(player);
		}
		else if ((layer_flags & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			clear_player_state_and_velocities(player);
		}
		else
			resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
	}
}

/* Finds a free sprite slot for the player, then resolves its layer priority against the reference player
   to move it on or offscreen. */
void resolve_player_layer_priority(uint16_t layer_flags, uint32_t slot_index, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint32_t carry = 0;
	uint8_t layer_priority = 0;
	uint32_t other_player = 0;
	uint8_t wait = 0;

	find_free_sprite_slot(player, p_slot_offset, &slot_index, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_object_offscreen_by_position(player);
		return;
	}
	if (OBJECT(player)->wait != 0u)
	{
		wait = OBJECT(player)->wait;
		OBJECT(player)->wait = wait - 1u;
		if (wait != 1u)
		{
			*p_offscreen_flag = set_object_offscreen_by_position(player);
			return;
		}
	}
	randomize_sprite_attribute(slot_index, player);
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_slot_offset = (*p_slot_offset & ~0xFFu) | ((uint8_t)*p_slot_offset >> 4);
	*p_slot_offset = *p_slot_offset & ~0xFCu;
	layer_priority = (OBJECT(player)->contact_mask >> 4) & 3u;
	if ((uint8_t)*p_slot_offset == layer_priority)
	{
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if (layer_priority <= (uint8_t)*p_slot_offset)
	{
		if ((layer_flags & 0x200u) != 0u)
		{
			OBJECT(player)->action = 8u;
			fetch_x_offset_0_7 = *p_slot_offset;
			clear_player_state_and_velocities(player);
			return;
		}
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	if ((layer_flags & 0x400u) == 0u)
	{
		other_player = nearby_player;
		fetch_x_offset_0_7 = *p_slot_offset;
		update_player_offscreen_flag(player, other_player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 9u;
	fetch_x_offset_0_7 = *p_slot_offset;
	clear_player_state_and_velocities(player);
}

/* Updates the player's offscreen flag based on screen scroll and position relative to another player,
   resetting the state counter. */
void update_player_offscreen_flag(uint32_t player, uint32_t other_player, uint32_t *p_offscreen_flag, uint32_t *p_scroll_position)
{
	uint32_t offscreen_flag = *p_offscreen_flag;
	uint16_t scroll_position = (uint16_t)*p_scroll_position;

	if (OBJECT(player + 0x80u)->step != 0u)
		OBJECT(player)->step = 0u;
	else
	{
		offscreen_flag = 0u;
		probe_x_8_15 = 0u;
		if ((section_flags & 0x80u) != 0u)
		{
			offscreen_flag = (uint8_t)(offscreen_flag + 1u);
			OBJECT(player)->mirrored = offscreen_flag;
			OBJECT(player)->step = 0u;
		}
		else if (OBJECT(player + 0x80u)->action_time == 0u)
			offscreen_flag = set_player_offscreen_flag(player);
		else
		{
			scroll_position = OBJECT(other_player)->x;
			fetch_x_offset_0_7 = scroll_position;
			if (OBJECT(player)->x <= scroll_position)
			{
				OBJECT(player)->mirrored = offscreen_flag;
				OBJECT(player)->step = 0u;
			}
			else
			{
				offscreen_flag = (uint8_t)(offscreen_flag + 1u);
				OBJECT(player)->mirrored = offscreen_flag;
				OBJECT(player)->step = 0u;
			}
		}
	}
	*p_offscreen_flag = offscreen_flag;
	*p_scroll_position = (*p_scroll_position & 0xFFFF0000u) | scroll_position;
}

/* Sets the object's offscreen flag at offset 0x2B based on its horizontal position and a global
   screen-scroll flag, and clears the state counter at offset 0x73. */
uint32_t set_player_offscreen_flag(uint32_t object)
{
	uint32_t mirrored = 0;

	mirrored = 0u;
	probe_x_8_15 = 0u;
	OBJECT(object + 0x80u)->step = 1u;
	if ((section_flags & 0x80u) != 0u || (int16_t)OBJECT(object)->x < 0 || OBJECT(object)->x < 0x58u || (OBJECT(object)->x < 0x1C0u && OBJECT(object)->x < 0x100u))
		mirrored = (uint8_t)(mirrored + 1u);
	OBJECT(object)->mirrored = mirrored;
	OBJECT(object)->step = 0u;
	return mirrored;
}

/* Sets the object's offscreen flag and resets its state counter based on its horizontal screen position. */
uint32_t set_object_offscreen_by_position(uint32_t object)
{
	uint32_t offscreen_flag = 0;

	offscreen_flag = 0u;
	probe_x_8_15 = 0u;
	if ((section_flags & 0x80u) != 0u)
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return offscreen_flag;
	}
	if (OBJECT(object + 0x80u)->action_time == 0u)
		return set_player_offscreen_flag(object);
	if ((int16_t)OBJECT(object)->x < 0 || OBJECT(object)->x < 0x58u)
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return offscreen_flag;
	}
	if (OBJECT(object)->x < 0x70u || OBJECT(object)->x >= 0x1C0u)
	{
		OBJECT(object)->mirrored = 0u;
		OBJECT(object)->step = 0u;
		return offscreen_flag;
	}
	if (OBJECT(object)->x >= 0x190u)
	{
		OBJECT(object)->mirrored = 1u;
		OBJECT(object)->step = 0u;
		return offscreen_flag;
	}
	return offscreen_flag;
}

/* Updates the rider's mounted state each frame by checking map and sprite collisions, then transitions
   the state based on the collision type and zone. */
void update_rider_mounted_state(uint32_t tile_number, uint32_t rider, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t tile_kind_shifted = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(rider)->mirrored = 1u;
		else if (OBJECT(rider + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(rider)->x < 0 || OBJECT(rider)->x < 0x58u)
			{
				OBJECT(rider)->mirrored = 1u;
				*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = *p_updated_x_position;
				y_position_2 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
				{
					reset_rider_state_to_seven(rider);
					return;
				}
				OBJECT(rider)->step++;
				OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				if (OBJECT(rider)->animation == 4u)
				{
					aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
					return;
				}
				OBJECT(rider)->animation = 4u;
				OBJECT(rider)->animation_flags = 0u;
				aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
				return;
			}
			if (OBJECT(rider)->x < 0x70u)
				OBJECT(rider)->wait = 1u;
			else if (OBJECT(rider)->x >= 0x190u)
			{
				if (OBJECT(rider)->x < 0x1C0u)
				{
					OBJECT(rider)->wait = 1u;
					*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = *p_updated_x_position;
					y_position_2 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
					{
						reset_rider_state_to_seven(rider);
						return;
					}
					OBJECT(rider)->step++;
					OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					if (OBJECT(rider)->animation == 4u)
					{
						aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
						return;
					}
					OBJECT(rider)->animation = 4u;
					OBJECT(rider)->animation_flags = 0u;
					aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
					return;
				}
				OBJECT(rider)->mirrored = 0u;
			}
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_rider_state_to_seven(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(rider)->animation == 4u)
		{
			aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
			return;
		}
		OBJECT(rider)->animation = 4u;
		OBJECT(rider)->animation_flags = 0u;
		aim_sprite_no_flag_reset(rider, p_y_distance, p_updated_x_position);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 6u;
		clear_player_state_and_velocities(rider);
		return;
	}
	carry = check_screen_scroll_position();
	if (carry == 0u)
	{
		check_horizontal_proximity_four_zones(rider, p_updated_x_position, &carry);
		if (carry)
		{
			if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
			{
				OBJECT(rider)->action = 0xAu;
				clear_player_state_and_velocities(rider);
				return;
			}
			OBJECT(rider)->action = 0x18u;
			clear_player_state_and_velocities(rider);
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)(((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(rider)->action = 0x16u;
			clear_player_state_and_velocities(rider);
			return;
		}
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_rider_state_to_seven(rider);
			return;
		}
		if ((probe_tile_kind_0_15 & 0x200u) != 0u)
		{
			OBJECT(rider)->action = 0x17u;
			clear_player_state_and_velocities(rider);
			return;
		}
		if ((probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			OBJECT(rider)->action = 9u;
			clear_player_state_and_velocities(rider);
			return;
		}
		OBJECT(rider)->mirrored ^= 1u;
		OBJECT(rider)->action = 2u;
		clear_player_state_and_velocities(rider);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(rider);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, rider, *p_target_slot);
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)tile_kind_shifted)
	{
	case 20:
		reset_rider_state_to_seven(rider);
		return;
	case 4:
		toggle_object_state_four_three(rider);
		return;
	case 8:
		toggle_object_state_three_four(rider);
		return;
	case 24:
		clear_rider_state_fields();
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
		reset_rider_state_and_velocities(rider);
		return;
	case 32:
		set_player_state_forty_six(rider);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_state_from_action_flags((uint16_t)*p_collision_tile, rider);
		return;
	case 16:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		check_enemy_layer_transition((uint16_t)*p_collision_tile, tile_kind_shifted, rider, p_x_position, p_updated_x_position);
		return;
	}
}

/* Reads the facing and speed and sets the sprite direction vector without resetting the aim flags first. */
void aim_sprite_no_flag_reset(uint32_t player, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object = 0;

	facing_angle = OBJECT(player)->angle;
	if (OBJECT(player)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	object = player;
	speed_low = OBJECT(object)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed_low, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Sets the player's state byte to 23, 9, or 22 depending on which action flags are set, then clears the
   state counter and velocities. */
void set_state_from_action_flags(uint16_t action_flags, uint32_t player)
{
	if ((action_flags & 0x200u) != 0u)
	{
		OBJECT(player)->action = 0x17u;
		clear_player_state_and_velocities(player);
		return;
	}
	if ((action_flags & 0x400u) != 0u)
	{
		OBJECT(player)->action = 9u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 0x16u;
	clear_player_state_and_velocities(player);
}

/* Checks whether the enemy should change layers or go offscreen, comparing its layer to the player's and
   using random chance to decide whether to switch to a different state. */
void check_enemy_layer_transition(uint16_t spawn_flags, uint32_t object_data, uint32_t enemy, uint32_t *p_offscreen_flag, uint32_t *p_sprite_attribute)
{
	uint32_t carry = 0;
	uint8_t layer_priority = 0;
	uint32_t other_player = 0;
	uint8_t wait = 0;

	object_data = (object_data & ~0xFFu) | (uint8_t)(OBJECT(enemy)->x_fixed >> 16u);
	object_data = object_data & ~0xE0u;
	if ((uint8_t)object_data >= 0x1Eu)
	{
		object_data = generate_random_seed(object_data);
		if ((uint8_t)object_data < 0x40u)
		{
			if ((uint8_t)object_data >= 0x20u)
			{
				if ((spawn_flags & 0x200u) != 0u)
				{
					OBJECT(enemy)->action = 0x17u;
					clear_player_state_and_velocities(enemy);
					return;
				}
			}
			else if ((spawn_flags & 0x400u) != 0u)
			{
				OBJECT(enemy)->action = 9u;
				clear_player_state_and_velocities(enemy);
				return;
			}
		}
	}
	find_free_sprite_slot(enemy, p_sprite_attribute, &object_data, &carry);
	if (carry == 0u)
	{
		*p_offscreen_flag = set_object_offscreen_by_position(enemy);
		return;
	}
	if (OBJECT(enemy)->wait != 0u)
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait != 1u)
		{
			*p_offscreen_flag = set_object_offscreen_by_position(enemy);
			return;
		}
	}
	randomize_sprite_attribute(object_data, enemy);
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | OBJECT(nearby_player)->contact_mask;
	*p_sprite_attribute = (*p_sprite_attribute & ~0xFFu) | ((uint8_t)*p_sprite_attribute >> 4);
	*p_sprite_attribute = *p_sprite_attribute & ~0xFCu;
	fetch_x_offset_0_7 = *p_sprite_attribute;
	layer_priority = (OBJECT(enemy)->contact_mask >> 4) & 3u;
	if ((uint8_t)*p_sprite_attribute == layer_priority)
	{
		other_player = nearby_player;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if (layer_priority <= (uint8_t)*p_sprite_attribute)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			OBJECT(enemy)->action = 0x17u;
			clear_player_state_and_velocities(enemy);
			return;
		}
		other_player = nearby_player;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		other_player = nearby_player;
		update_player_offscreen_flag(enemy, other_player, p_offscreen_flag, p_sprite_attribute);
		return;
	}
	OBJECT(enemy)->action = 9u;
	clear_player_state_and_velocities(enemy);
}

/* Checks the rider's platform and sprite collisions each frame, transitions to falling, jumping, or
   landing state, and launches a downward shot when the rider is on a platform. */
void update_rider_platform_state(uint32_t tile_number, uint32_t object, uint32_t *p_x_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t collision_tile_kind_shifted = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations((uint16_t)*p_x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		if ((section_flags & 0x80u) != 0u)
			OBJECT(object)->mirrored = 1u;
		else if (OBJECT(object + 0x80u)->action_time != 0u)
		{
			if ((int16_t)OBJECT(object)->x < 0 || OBJECT(object)->x < 0x58u)
			{
				OBJECT(object)->mirrored = 1u;
				*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = *p_y_position;
				y_position_3 = (uint16_t)probe_y_0_15;
				check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = *p_collision_tile;
				if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
				{
					reset_rider_state_to_seven(object);
					return;
				}
				OBJECT(object)->step++;
				OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				if (OBJECT(object)->animation == 3u)
				{
					launch_downward_projectile(object, p_y_distance, p_y_position);
					return;
				}
				launch_enemy_downward_shot(object, p_y_distance, p_y_position);
				return;
			}
			if (OBJECT(object)->x < 0x70u)
				OBJECT(object)->wait = 1u;
			else if (OBJECT(object)->x >= 0x190u)
			{
				if (OBJECT(object)->x < 0x1C0u)
				{
					OBJECT(object)->wait = 1u;
					*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = *p_y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
					{
						reset_rider_state_to_seven(object);
						return;
					}
					OBJECT(object)->step++;
					OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					if (OBJECT(object)->animation == 3u)
					{
						launch_downward_projectile(object, p_y_distance, p_y_position);
						return;
					}
					launch_enemy_downward_shot(object, p_y_distance, p_y_position);
					return;
				}
				OBJECT(object)->mirrored = 0u;
			}
		}
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_rider_state_to_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if (OBJECT(object)->animation == 3u)
		{
			launch_downward_projectile(object, p_y_distance, p_y_position);
			return;
		}
		launch_enemy_downward_shot(object, p_y_distance, p_y_position);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		carry = check_screen_scroll_position();
		if (carry == 0u)
		{
			check_horizontal_proximity_four_zones(object, p_y_position, &carry);
			if (carry)
			{
				if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
				{
					OBJECT(object)->action = 0xAu;
					clear_player_state_and_velocities(object);
					return;
				}
				OBJECT(object)->action = 0x18u;
				clear_player_state_and_velocities(object);
				return;
			}
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u)
		{
			*p_x_position = (*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
			first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_player_double_jump_collision((uint16_t)*p_x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
			return;
		}
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((*p_x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	collision_tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)collision_tile_kind_shifted)
	{
	case 20:
		reset_rider_state_to_seven(object);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_by_bit((uint16_t)*p_collision_tile, object);
		return;
	case 16:
		reset_player_state_for_rider(object);
		return;
	case 24:
		clear_rider_state_fields();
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
		reset_rider_state_and_velocities(object);
		return;
	case 32:
		set_player_state_forty_six(object);
		return;
	case 4:
		resolve_layer_priority_or_reset(collision_tile_kind_shifted, object, p_x_position, p_y_position);
		return;
	case 8:
		resolve_layer_priority_or_reset_alt(collision_tile_kind_shifted, object, p_x_position, p_y_position);
		return;
	}
}

/* Sets the enemy's animation and launches a projectile downward, storing the resulting speed and
   direction. */
void launch_enemy_downward_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t projectile_speed = 0;

	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	launch_downward_projectile(enemy, &projectile_speed, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (projectile_speed & 0xFFFFu);
}

/* Launches a projectile downward at 0x20 degrees (mirrored when the object faces left), sets the
   object's speed and calls set_sprite_direction_vector. */
void launch_downward_projectile(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t launch_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	launch_angle = 0x20u;
	if (OBJECT(object)->mirrored != 0u)
		launch_angle = (uint8_t)(0u - launch_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction = set_sprite_direction_vector(launch_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Applies the layer priority from the reference player when the player's state byte is zero, otherwise
   resets the player's state to 4 and clears its velocities. */
void resolve_layer_priority_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored == 0u)
	{
		apply_layer_priority_from_r44(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Resolves the player's layer priority against the reference player using the current layer flags from
   the global state. */
void apply_layer_priority_from_r44(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = (uint16_t)(probe_tile_kind_0_15 & 0xFF00u);
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* Applies the layer priority from the reference player when the player's state byte is nonzero,
   otherwise resets the player's state to 4 and clears its velocities. */
void resolve_layer_priority_or_reset_alt(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		apply_layer_priority_from_r44(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Checks the rider's map collision, then checks for a sprite below or beside it and either resets to
   state seven or increments the jump counter and launches an upward shot. */
void check_rider_map_and_shoot(uint32_t tile_number, uint32_t object, uint32_t *p_screen_x, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_screen_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t collision_kind_shifted = 0, first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)*p_screen_x, y_position, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, &ignored, &ignored_2);
		if (OBJECT(object)->step != 0u)
		{
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = *p_screen_y;
			y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				carry = check_screen_scroll_position();
				if (carry == 0u)
				{
					check_horizontal_proximity_four_zones(object, p_screen_y, &carry);
					if (carry)
					{
						if ((OBJECT(nearby_player)->move_flags & 1u) != 0u)
						{
							OBJECT(object)->action = 0xAu;
							clear_player_state_and_velocities(object);
						}
						else
						{
							OBJECT(object)->action = 0x18u;
							clear_player_state_and_velocities(object);
						}
						return;
					}
				}
				if ((uint8_t)probe_tile_kind_0_15 == 3u)
				{
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision((uint16_t)*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				}
			}
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_screen_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u)
				reset_rider_state_to_seven(object);
			else
			{
				OBJECT(object)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				collision_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
				switch ((uint32_t)(int16_t)collision_kind_shifted)
				{
				case 20:
					reset_rider_state_to_seven(object);
					return;
				case 12:
					*p_screen_x = (*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
					first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_player_double_jump_collision((uint16_t)*p_screen_x, first_y, second_x, tile_number, object, p_collision_tile, p_tile_line, p_screen_y, p_target_slot);
					return;
				case 16:
					reset_player_state_for_rider(object);
					break;
				case 24:
					clear_rider_state_fields();
					break;
				case 0:
				case 28:
				case 36:
				case 40:
				case 44:
				case 48:
				case 52:
				case 56:
				case 60:
					reset_rider_state_and_velocities(object);
					break;
				case 32:
					set_player_state_forty_six(object);
					break;
				case 4:
					resolve_priority_alt_or_reset(collision_kind_shifted, object, p_screen_x, p_screen_y);
					break;
				case 8:
					resolve_layer_priority_alt_inverted(collision_kind_shifted, object, p_screen_x, p_screen_y);
					break;
				}
			}
		}
		else
		{
			if ((section_flags & 0x80u) != 0u)
				OBJECT(object)->mirrored = 1u;
			else if (OBJECT(object + 0x80u)->action_time != 0u)
			{
				if ((int16_t)OBJECT(object)->x < 0 || OBJECT(object)->x < 0x58u)
				{
					OBJECT(object)->mirrored = 1u;
					*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = *p_screen_y;
					y_position_2 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
						reset_rider_state_to_seven(object);
					else
					{
						OBJECT(object)->step++;
						OBJECT(object)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						if (OBJECT(object)->animation == 3u)
							aim_rider_upward(object, p_tile_line, p_screen_y);
						else
							launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
					}
					return;
				}
				if (OBJECT(object)->x < 0x70u)
					OBJECT(object)->wait = 1u;
				else if (OBJECT(object)->x >= 0x190u)
				{
					if (OBJECT(object)->x < 0x1C0u)
					{
						OBJECT(object)->wait = 1u;
						*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
						fetch_x_offset_0_7 = *p_screen_y;
						y_position_2 = (uint16_t)probe_y_0_15;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
							reset_rider_state_to_seven(object);
						else
						{
							OBJECT(object)->step++;
							OBJECT(object)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							if (OBJECT(object)->animation == 3u)
								aim_rider_upward(object, p_tile_line, p_screen_y);
							else
								launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
						}
						return;
					}
					OBJECT(object)->mirrored = 0u;
				}
			}
			*p_screen_y = (*p_screen_y & ~0xFFFFu) | (uint16_t)((*p_screen_x & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_screen_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_tile_line, p_screen_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
			{
				reset_rider_state_to_seven(object);
				return;
			}
			OBJECT(object)->step++;
			OBJECT(object)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			if (OBJECT(object)->animation == 3u)
				aim_rider_upward(object, p_tile_line, p_screen_y);
			else
				launch_enemy_upward_shot(object, p_tile_line, p_screen_y);
		}
	}
}

/* Sets the enemy's animation and launches a projectile upward, storing the resulting speed and
   direction. */
void launch_enemy_upward_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t projectile_speed = 0;

	OBJECT(enemy)->animation = 3u;
	OBJECT(enemy)->animation_flags = 0u;
	aim_rider_upward(enemy, &projectile_speed, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (projectile_speed & 0xFFFFu);
}

/* Launches a projectile upward at 0x60 degrees (mirrored when the object faces left), sets the object's
   speed and calls set_sprite_direction_vector. */
void aim_rider_upward(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint8_t launch_angle = 0;
	uint16_t speed_low = 0;
	uint32_t object_2 = 0;

	launch_angle = 0x60u;
	if (OBJECT(object)->mirrored != 0u)
		launch_angle = (uint8_t)(0u - launch_angle);
	object_2 = object;
	speed_low = OBJECT(object_2)->speed;
	ground_distance_0_7 = speed_low;
	*p_direction = set_sprite_direction_vector(launch_angle, speed_low, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed_low;
}

/* Applies the alternate layer priority resolution when the player's state byte is nonzero, otherwise
   sets the player's state to 3 and clears its velocities. */
void resolve_priority_alt_or_reset(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		apply_layer_priority_from_r44_alt(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state to 3 and clears velocities when the state byte is nonzero, otherwise applies
   the alternate layer priority resolution. */
void resolve_layer_priority_alt_inverted(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	if (OBJECT(player)->mirrored != 0u)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
	apply_layer_priority_from_r44_alt(sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* Resolves the player's layer priority against the reference player using the current layer flags from
   the global state. */
void apply_layer_priority_from_r44_alt(uint16_t sprite_attribute, uint32_t player, uint32_t *p_offscreen_flag, uint32_t *p_slot_offset)
{
	uint16_t layer_flags = 0;

	layer_flags = (uint16_t)(probe_tile_kind_0_15 & 0xFF00u);
	resolve_player_layer_priority(layer_flags, sprite_attribute, player, p_offscreen_flag, p_slot_offset);
}

/* Tries to enter state thirty-two, then updates the rider's map direction and dispatches to ledge
   bounce, forward landing, or collision handling by sub-state. */
void rider_step_jump_and_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		enemy_jump_ledge_bounce(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		check_forward_landing_with_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		check_forward_landing_entry(x_position, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Checks for a sprite collision at the enemy's jumping position and, on a hit that is not a wall,
   bounces the enemy off the ledge. */
void enemy_jump_ledge_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_jump_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position_2 = 0;
	uint32_t y_position_2 = 0;

	*p_jump_x_result = (*p_jump_x_result & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_jump_x_result;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_jump_x_result, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->animation = 7u;
	x_position_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position_2, tile_number, enemy, p_collision_tile, p_y_distance, p_jump_x_result, p_target_slot);
}

/* Unused: Sets the object's launch velocity using a direction vector computed from its facing sign, with
   a higher speed when a collision is detected at the launch position. */
void unreached_01d508(uint16_t launch_x, uint32_t launch_y, uint32_t unused_param_d4, uint32_t unused_param_d5, uint32_t object, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint8_t facing_sign = 0;
	uint16_t speed = 0;
	uint32_t ignored = 0, launch_x_truncated = 0, object_2 = 0, y_position = 0;

	mem_write8(object + 0x16u, 0u);
	launch_x_truncated = (uint16_t)launch_x;
	fetch_x_offset_0_7 = launch_x_truncated;
	y_position = (uint16_t)(launch_y + 0x28u);
	check_sprite_collision(launch_y, object, sr_system, &unused_param_d4, &unused_param_d5, &launch_x_truncated, &y_position, &ignored, &carry, &extend);
	if (carry)
	{
		facing_sign = 8u;
		if ((int8_t)mem_read8(object + 0x26u) < 0)
			facing_sign = (uint8_t)(0u - facing_sign);
		speed = 0x640u;
		ground_distance_0_7 = 0x640u;
	}
	else
	{
		facing_sign = 8u;
		if ((int8_t)mem_read8(object + 0x26u) < 0)
			facing_sign = (uint8_t)(0u - facing_sign);
		speed = 0x540u;
		ground_distance_0_7 = 0x540u;
	}
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x7Eu, 0xFFC0u);
	object_2 = object;
	set_sprite_direction_vector(facing_sign, speed, object_2);
}

/* Checks vertical proximity with a timer, then checks for a forward landing surface and stores the
   resulting vertical distance. */
void check_forward_landing_with_timer(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;
	uint16_t x_offset = 0;

	check_vertical_proximity_with_timer(object, &result_y, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	x_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks vertical proximity entry, then checks for a forward landing surface and stores the resulting
   vertical distance. */
void check_forward_landing_entry(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;
	uint16_t x_offset = 0;

	check_vertical_proximity_entry(object, &result_y, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	x_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_forward_landing(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks ground below the falling enemy, then looks for a surface ahead and stops the enemy on it, or
   sets its state to 32 when the stage is not ready. */
void check_forward_landing(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t result_y = *p_result_y;
	uint32_t carry = 0, extend = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;
	uint16_t stack = 0;

	clamp_object_y_position(enemy);
	if (OBJECT(enemy)->y_speed < 0)
	{
		x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, &y_distance, &result_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			result_y = (uint16_t)y_position;
			fetch_x_offset_0_7 = result_y;
			y_position_2 = x_offset;
			check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(enemy);
					OBJECT(enemy)->step++;
					OBJECT(enemy + 0x100u)->flags |= 0x40u;
				}
				else
				{
					stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					result_y = (uint16_t)y_position;
					fetch_x_offset_0_7 = result_y;
					y_position_2 = (uint16_t)(x_offset - 8u);
					check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = *p_collision_tile;
					if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
						OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(enemy);
						OBJECT(enemy)->step++;
						OBJECT(enemy + 0x100u)->flags |= 0x40u;
					}
					else
					{
						y_distance = (y_distance & ~0xFFFFu) | stack;
						ground_distance_0_7 = y_distance;
					}
				}
			}
		}
		else
			set_enemy_state_32(enemy);
	}
	*p_y_distance = y_distance;
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Sets the enemy's state to 32 by clearing its facing, animation, and velocities. */
void set_enemy_state_32(uint32_t enemy)
{
	set_player_state_32(enemy);
}

/* Checks for a sprite collision and, on a hit, adjusts the scroll position and changes the object's
   state according to the tile type. */
void collide_and_change_state(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = (uint16_t)angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 8:
			set_player_state_forty_six(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_fourteen(object);
			break;
		case 4:
			set_object_state_fifteen(object);
			break;
		case 5:
			y_distance = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			subtract_object_scroll_x((uint16_t)y_distance, object);
			break;
		}
	}
	*p_y_distance = y_distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's type byte to 14 and resets its state counter and velocities. */
void set_object_state_fourteen(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	clear_player_state_and_velocities(object);
}

/* Sets the object's type byte to 15 and resets its state counter and velocities. */
void set_object_state_fifteen(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	clear_player_state_and_velocities(object);
}

/* Subtracts the given amount from the object's horizontal scroll position at offset 0x54. */
void subtract_object_scroll_x(uint16_t amount, uint32_t object)
{
	OBJECT(object)->y -= amount;
}

/* Checks state twenty, updates the rider's map direction, then dispatches to a collision or landing
   check based on the rider's sub-state. */
void rider_dispatch_collision_substates(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_and_change_state(x_position, distance, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_forward_bounce(x_position, x_offset, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_step_screen_offset_landing((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_screen_and_check_forward_landing((uint8_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and bounces the enemy off it, or stops it in state 7 when nothing is hit. */
void check_forward_bounce(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t x_position = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | (uint16_t)y_position;
	fetch_x_offset_0_7 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->animation = 0xFu;
	OBJECT(enemy)->animation_flags = 0u;
	x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	bounce_off_ledge(x_position, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset from its velocities, then checks for a forward landing surface with
   a timer. */
void rider_step_screen_offset_landing(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t target_slot = *p_target_slot;

	update_object_screen_offset(object);
	check_forward_landing_with_timer(direction, tile_number, object, p_collision_tile, p_y_distance, &target_slot, p_target_slot_out);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Updates the object's screen offset at offsets 0x108 and 0x10C by adding a velocity pair, choosing
   between two velocity sets based on a facing-direction bit. */
void update_object_screen_offset(uint32_t object)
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

/* Updates the object's screen offset, then checks for a forward landing surface and stores the resulting
   vertical distance. */
void update_screen_and_check_forward_landing(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;

	update_object_screen_offset(object);
	check_forward_landing_entry(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Dispatches enemy collision handling by sub-state, performing map direction update, state change,
   forward redirect, or overhead checks. */
void enemy_state_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t distance = 0, x_offset = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 3:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_forward_redirect(y_position, x_offset, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		check_overhead_with_timer((uint8_t)y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		check_overhead_entry((uint8_t)y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Checks for a surface ahead and redirects the enemy away from it, or stops it in state 7 when nothing
   is hit. */
void check_forward_redirect(uint16_t y_position, uint16_t x_offset, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t angle = 0;
	uint32_t y_position_2 = 0;

	*p_result_y = (*p_result_y & ~0xFFFFu) | (uint16_t)y_position;
	fetch_x_offset_0_7 = *p_result_y;
	y_position_2 = x_offset;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_result_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(enemy);
		return;
	}
	OBJECT(enemy)->step++;
	OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(enemy)->animation = 8u;
	angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	collide_and_set_direction(angle, tile_number, enemy, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Checks for a collision and, whether hit or not, sets the object's direction and speed to move away
   from or toward the obstacle. */
void collide_and_set_direction(uint16_t angle, uint32_t tile_number, uint32_t object, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, direction_vector = 0, y_position = 0;

	OBJECT(object)->animation_flags = 0u;
	if (stage_number != 4u || layer_a_progress < 0x520u || (layer_a_progress < 0x680u && layer_a_progress >= 0x5C0u))
	{
		direction = (direction & ~0xFFu) | 0xCu;
		if (OBJECT(object)->mirrored != 0u)
			direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
		speed = (speed & ~0xFFFFu) | 0x380u;
		ground_distance_0_7 = speed;
		d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
	}
	else
	{
		direction_vector = angle;
		fetch_x_offset_0_7 = direction_vector;
		y_position = (uint16_t)(tile_number - 0x20u);
		check_sprite_collision(tile_number, object, 0u, &direction, &speed, &direction_vector, &y_position, p_target_slot, &carry, &extend);
		if (carry == 0u)
		{
			direction = (direction & ~0xFFu) | 0x20u;
			if (OBJECT(object)->mirrored != 0u)
				direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
			speed = (speed & ~0xFFFFu) | 0x4C0u;
			ground_distance_0_7 = speed;
			d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
		}
		else
		{
			direction = (direction & ~0xFFu) | 0xCu;
			if (OBJECT(object)->mirrored != 0u)
				direction = (direction & ~0xFFu) | (uint8_t)(0u - direction);
			speed = (speed & ~0xFFFFu) | 0x380u;
			ground_distance_0_7 = speed;
			d6 = set_object_direction_vector((uint8_t)direction, (uint16_t)speed, object);
		}
	}
	*p_direction = direction;
	*p_speed = speed;
	*p_direction_vector = d6;
}

/* Checks vertical proximity with a timer, then checks for an overhead ceiling and adjusts the object's
   vertical position. */
void check_overhead_with_timer(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;

	check_vertical_proximity_with_timer(object, &result_y, &extend);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks vertical proximity entry, then checks for an overhead ceiling and adjusts the object's vertical
   position. */
void check_overhead_entry(uint8_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint32_t extend = 0;

	check_vertical_proximity_entry(object, &result_y, &extend);
	check_overhead_clearance(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks ground below the falling enemy, then checks for a ceiling above and adjusts the enemy's
   vertical position accordingly. */
void check_overhead_clearance(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t distance = 0, x_position = 0;

	clamp_object_y_position(enemy);
	if ((uint16_t)OBJECT(enemy)->y_speed == 0u)
	{
		if ((uint16_t)OBJECT(enemy)->y_acceleration == 0u)
			OBJECT(enemy)->y_acceleration = -0x40;
	}
	else if (OBJECT(enemy)->y_speed < 0)
	{
		x_position = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_collision(x_position, tile_number, enemy, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		if (stage_number != 4u || (int16_t)OBJECT(enemy)->y >= 0x10)
		{
			y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			collide_check_above(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		}
		else
			set_enemy_state_32(enemy);
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks for a collision and, on a hit with a non-floor tile, re-checks eight units above to decide
   whether to stop the object or keep its height. */
void collide_check_above(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;
	uint16_t stack = 0;

	y_position = (uint16_t)angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		if ((uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(object);
			OBJECT(object)->step++;
		}
		else
		{
			stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			y_position = (uint16_t)angle;
			fetch_x_offset_0_7 = y_position;
			y_position_2 = (uint16_t)(distance - 8u);
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
			{
				y_distance = (y_distance & ~0xFFFFu) | stack;
				ground_distance_0_7 = y_distance;
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				clear_object_velocities(object);
				OBJECT(object)->step++;
			}
			else
			{
				y_distance = (y_distance & ~0xFFFFu) | stack;
				ground_distance_0_7 = y_distance;
			}
		}
	}
	*p_y_distance = y_distance;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Tries to enter state 20, otherwise updates the rider's map direction and branches on the object's
   sub-state to collide, bounce downward, or stop on ground below. */
void rider_movement_and_bounce(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t result_y = *p_result_y;
	uint16_t distance = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 2:
			y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			collide_and_change_state(y_position, distance, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		case 0:
			result_y = bounce_object_downward(result_y, object);
			break;
		case 1:
			check_below_and_stop(y_position, tile_number, object, p_collision_tile, p_y_distance, &result_y, p_target_slot);
			break;
		}
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Increments the object's bounce counter, checks vertical proximity, sets the object's facing direction
   based on whether it carries, clears its velocities and sets a downward speed. */
uint32_t bounce_object_downward(uint32_t vertical_distance, uint32_t object)
{
	uint32_t carry = 0, extend = 0;

	OBJECT(object)->step++;
	check_vertical_proximity_four_zones(object, &vertical_distance, &carry, &extend);
	if (carry == 0u)
		OBJECT(object)->animation = 9u;
	else
		OBJECT(object)->animation = 0x1Bu;
	OBJECT(object)->animation_flags = 0u;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
	return vertical_distance;
}

/* Checks vertical proximity, then checks for ground below the enemy and stops it if it hits solid
   ground. */
void check_below_and_stop(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t distance = 0;
	uint32_t collision_tile = 0;

	check_vertical_proximity_entry(enemy, &collision_tile, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	collide_check_below(y_position, distance, tile_number, enemy, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Clamps the object's vertical position, checks for a collision with a non-floor tile, and stops the
   object if it hits solid ground. */
void collide_check_below(uint16_t angle, uint16_t distance, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	y_position = (uint16_t)angle;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = distance;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(object);
		OBJECT(object)->step++;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Dispatches rider collision handling by sub-state, covering sprite collision, platform landing,
   overhead, facing direction, and projectile launch. */
void rider_collision_dispatch(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t x_position = 0, y_position_2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_sprite_collision_check(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 1:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 2:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 3:
		*p_result_y = update_object_facing_direction(*p_result_y, object);
		return;
	case 4:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_platform_landing(y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 5:
		launch_horizontal_projectile(object, p_y_distance, p_result_y);
		return;
	case 6:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_platform_below(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	case 7:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_platform_transition(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
		return;
	}
}

/* Updates the rider's map direction, checks for a sprite collision, and either resets the object to
   state seven or advances its sub-state and applies upward velocity offsets. */
void rider_sprite_collision_check(uint16_t y_position, uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, result_y = 0, y_position_2 = 0;

	update_rider_map_direction(y_position, x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	result_y = (uint16_t)y_position;
	fetch_x_offset_0_7 = result_y;
	y_position_2 = x_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xAu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (result_y & 0xFFFFu);
}

/* Checks the rider's map and sprite collision and sets state seven on a miss, or lands the rider on the
   platform with a bounce when the landing flag is set. */
void check_rider_platform_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object + 0x100u)->flags |= 0x40u;
		OBJECT(object)->action = 7u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	clear_object_velocities(object);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks map and sprite collisions above the rider and sets a downward velocity when no blocking tile is
   found at the primary or secondary height. */
void check_rider_platform_overhead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the sprite frame counter and increments the state counter while clearing the facing-direction
   flag when the object is moving left. */
uint32_t update_object_facing_direction(uint32_t count, uint32_t object)
{
	count = update_sprite_frame_counter(count, object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Checks for a platform or surface under the object and, on a hit, increments its landing counter and
   adjusts its vertical position. */
void check_platform_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry)
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* If the object's flag bit is set, increments the bounce counter, clears the flag, and launches a
   projectile horizontally at speed 0x4C0 using set_sprite_direction_vector. */
void launch_horizontal_projectile(uint32_t object, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object_2 = 0;

	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction = set_sprite_direction_vector(direction, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's vertical offset and checks for a platform below, landing on it and clearing
   velocities when the collision is valid. */
void check_rider_platform_below(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(object)->draw_order = 8u;
		OBJECT(object + 0x80u)->draw_order = 8u;
		OBJECT(object + 0x100u)->draw_order = 8u;
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(object);
			OBJECT(object)->step++;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map and sprite collisions for the rider and transitions to the appropriate state based on the
   collision tile type when the landing flag is set. */
void check_rider_platform_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_carry_flag)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_carry_flag, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			collision_tile = (collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
			set_object_state_by_bit((uint16_t)collision_tile, object);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			clear_rider_state_fields();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_forty_six(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's platform-related sub-state to the appropriate
   collision, landing, or surface check. */
void rider_dispatch_platform_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_platform_below(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_platform_transition(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_and_set_state_ten(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 1:
		update_screen_and_check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 2:
		update_screen_and_check_rider_overhead(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 3:
		*p_target_slot = update_object_position_and_facing(*p_target_slot, rider);
		return;
	case 4:
		check_surface_below(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 5:
		launch_enemy_horizontal_shot(rider, p_y_distance, p_target_slot);
		return;
	}
}

/* Checks for a map and sprite collision at the rider's position and sets state seven on no hit or a
   state change with a specific timer value on a hit. */
void rider_check_and_set_state_ten(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x10u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the object's screen offset and then checks for a rider platform landing surface. */
void update_screen_and_check_rider_landing(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;

	update_object_screen_offset(object);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_rider_platform_landing(y_position, y_position_2, tile_number, object, p_collision_tile, p_y_distance, p_result_y, p_target_slot);
}

/* Updates the object's screen offset and then checks for a rider platform overhead ceiling. */
void update_screen_and_check_rider_overhead(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = 0;

	update_object_screen_offset(object);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_rider_platform_overhead(y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Updates the object's screen offset and then its facing direction and state counter. */
uint32_t update_object_position_and_facing(uint32_t count, uint32_t object)
{
	update_object_screen_offset(object);
	return update_object_facing_direction(count, object);
}

/* Updates the object's screen offset and checks for a platform or surface beneath it to land on. */
void check_surface_below(uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = 0;

	update_object_screen_offset(enemy);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_platform_landing(y_position, tile_number, enemy, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Updates the enemy's screen offset and launches a horizontal projectile, storing the resulting speed
   and direction. */
void launch_enemy_horizontal_shot(uint32_t enemy, uint32_t *p_speed_result, uint32_t *p_direction)
{
	uint32_t speed_result = *p_speed_result;

	update_object_screen_offset(enemy);
	launch_horizontal_projectile(enemy, &speed_result, p_direction);
	*p_speed_result = (*p_speed_result & 0xFFFF0000u) | (speed_result & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's jump-related sub-state to the appropriate proximity,
   collision, or map check. */
void rider_dispatch_jump_states(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_and_set_state_eleven(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_collide_and_launch(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 8:
		update_rider_position_with_proximity(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 12:
		rider_check_vertical_proximity_jump(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 16:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Checks for a map and sprite collision at the rider's position and sets state seven on no hit or a
   state change with a different timer value on a hit. */
void rider_check_and_set_state_eleven(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0xBu;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position, and on a hit adjusts the scroll, clears velocities,
   and launches the object in a new direction. */
void rider_collide_and_launch(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	y = OBJECT(object)->y;
	carry = y < 0x10u;
	extend = carry;
	OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x10u), 4u, extend, 16);
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks vertical proximity with a timer, then updates the rider's position and checks for map or sprite
   collisions. */
void update_rider_position_with_proximity(uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_y, uint32_t *p_target_slot)
{
	uint16_t y_position_2 = 0;
	uint32_t collision_tile = 0, ignored = 0;

	check_vertical_proximity_with_timer(object, &ignored, &extend);
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_update_position_and_collide(y_position, y_position_2, tile_number, object, extend, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_result_y = (*p_result_y & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Checks vertical proximity for entry, then updates the rider's position and collision for the jump
   state. */
void rider_check_vertical_proximity_jump(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_tile = 0;

	check_vertical_proximity_entry(rider, &collision_tile, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_update_position_and_collide(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Clamps the object's vertical position, then updates map direction or checks sprite collision depending
   on the vertical state, adjusting the scroll and clearing velocities on a hit. */
void rider_update_position_and_collide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(object);
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Combines the high byte of the x position with globals, then checks for a map collision and changes the
   object's state accordingly. */
void rider_map_collide_and_change_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t collision_tile = 0, ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	collide_and_change_state(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Checks vertical proximity and map animations for the walking state, then checks platform landing or
   sprite collision. */
void rider_check_vertical_proximity_walk(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t jump_height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			jump_height = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_platform_landing_jump(x_position, jump_height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			rider_collide_with_offset_and_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object after a jump, applying a position offset and setting the
   object's animation state on a hit, or resetting it to state seven on a miss. */
void check_platform_landing_jump(uint16_t y_position, uint16_t jump_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = (uint16_t)y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = jump_height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		tile_result = (tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 0xCu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Combines the high byte of the x position with globals, checks for a collision with offset, and sets
   the object's state on a hit when a flag is active. */
void rider_collide_with_offset_and_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_tile = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_sprite_and_set_state(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Checks for a sprite collision and sets the object's state according to the collision type, or state
   seven if nothing was hit. */
void check_sprite_and_set_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t second_x = 0;
	uint32_t collision_tile = 0, y_position_2 = 0;

	collision_tile = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_tile;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_tile, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_rider_state_to_seven(object);
			break;
		case 3:
			second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
			tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
			check_player_double_jump_collision(x_position, y_position, second_x, tile_number, object, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
			break;
		case 1:
			toggle_object_state_four_three(object);
			break;
		case 2:
			toggle_object_state_three_four(object);
			break;
		case 4:
			reset_player_state_for_rider(object);
			break;
		case 6:
			clear_rider_state_fields();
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
			reset_rider_state_and_velocities(object);
			break;
		case 8:
			set_player_state_forty_six(object);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Checks vertical proximity and map animations for the falling state, then checks platform landing or
   sprite landing. */
void rider_check_vertical_proximity_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t walk_height = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			walk_height = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_platform_landing_walk(x_position, walk_height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			check_rider_landing_sprite(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object while walking, incrementing the landing counter and setting the
   object's animation state on a hit, or resetting it to state seven on a miss. */
void check_platform_landing_walk(uint16_t y_position, uint16_t walk_height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	clear_object_velocities(object);
	x_position = (uint16_t)y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = walk_height;
	check_sprite_collision(tile_number, object, 0u, p_tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		reset_rider_state_to_seven(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->combat &= 0x7Fu;
		OBJECT(object)->animation = 0xDu;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a sprite collision and sets the rider's state according to the collision type, or state
   seven if nothing was hit. */
void check_rider_landing_sprite(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t x_position_result = (uint16_t)*p_x_position_result;
	uint16_t y_position = 0;
	uint32_t collision_tile = 0;

	if ((OBJECT(rider + 0x100u)->animation_flags & 4u) == 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_sprite_and_set_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &collision_tile, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (collision_tile & 0xFFFFu);
}

/* Checks state twenty, then dispatches the rider's platform-fall sub-state to the appropriate jump,
   landing, or fall check. */
void rider_dispatch_platform_fall(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_target_slot_out)
{
	uint16_t fall_state_index = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	fall_state_index = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch ((uint32_t)(int16_t)fall_state_index)
	{
	case 16:
		rider_map_collide_and_change_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 0:
		rider_jump_from_platform(x_position, tile_number, fall_state_index, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 4:
		rider_handle_platform_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 8:
		rider_check_platform_fall_timed(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	case 12:
		rider_check_platform_fall_entry(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_target_slot, p_target_slot_out);
		return;
	}
}

/* Generates a random direction, updates the rider's map direction, increments the jump counter, and sets
   the rider's animation states for a jump from a platform. */
void rider_jump_from_platform(uint16_t x_position, uint32_t tile_number, uint32_t seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t map_direction_result = 0;

	seed = generate_random_seed(seed);
	OBJECT(rider)->action_time_byte = (uint16_t)((seed & 0xF0u) + 0x80u) >> 4;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	OBJECT(rider)->step++;
	OBJECT(rider)->animation = 0xEu;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->draw_order = 4u;
	OBJECT(rider + 0x80u)->draw_order = 4u;
	OBJECT(rider + 0x100u)->draw_order = 4u;
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Handles the rider's platform landing state, clearing the landing flag and resetting velocity when the
   platform is reached or the landing times out. */
void rider_handle_platform_landing(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint8_t mirrored = 0;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
	if (OBJECT(rider)->action_time_byte == 0u)
	{
		if ((OBJECT(rider)->animation_flags & 4u) == 0u)
		{
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		*p_collision_tile &= ~0xFFu;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = *p_y_distance;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->y_acceleration = -0x40;
		object = rider;
		*p_x_position_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	if ((uint8_t)(OBJECT(rider)->x >> 4) != OBJECT(rider)->action_time_byte)
	{
		return;
	}
	OBJECT(rider)->action_time_byte = 0u;
	mirrored = 1u;
	if (OBJECT(rider)->x < 0x100u)
		mirrored = 0u;
	OBJECT(rider)->mirrored = mirrored;
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(rider)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(rider)->step++;
	OBJECT(rider)->animation_flags &= ~4u;
	OBJECT(rider + 0x80u)->animation_flags &= ~4u;
	*p_collision_tile &= ~0xFFu;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x640u;
	ground_distance_0_7 = *p_y_distance;
	OBJECT(rider)->x_acceleration = 0;
	OBJECT(rider)->y_acceleration = -0x40;
	object = rider;
	*p_x_position_result = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
}

/* Checks vertical proximity with a timer, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_timed(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, map_direction_result = 0;

	check_vertical_proximity_with_timer(rider, &ignored, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Checks vertical proximity for entry, then checks for a platform fall collision for the rider. */
void rider_check_platform_fall_entry(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t extend = 0;
	uint16_t y_position = 0;
	uint32_t map_direction_result = 0;

	check_vertical_proximity_entry(rider, &map_direction_result, &extend);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_check_platform_fall(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Clamps the rider's vertical position and checks for a sprite collision when falling, adjusting the
   position and clearing velocities on a hit. */
void rider_check_platform_fall(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t map_direction_result = 0, y_position_2 = 0;

	clamp_object_y_position(rider);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		map_direction_result = (uint16_t)x_position;
		fetch_x_offset_0_7 = map_direction_result;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &map_direction_result, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
			OBJECT(rider)->draw_order = 8u;
			OBJECT(rider + 0x80u)->draw_order = 8u;
			OBJECT(rider + 0x100u)->draw_order = 8u;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Checks for a state twenty transition, and otherwise updates the rider's map direction and handles
   platform landing or collision based on the jump counter. */
void rider_update_state_transitions(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint16_t height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			height = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_platform_landing_type18(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		case 1:
			check_collision_and_clear_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Checks for a platform under the object, applying a position offset and playing a sound on a hit, or
   resetting the object to state seven on a miss. */
void check_platform_landing_type18(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		tile_result = (tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x12u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a sprite collision with an offset, and if the object has a flag at offset 0x16, clears its
   state and velocities. */
void check_collision_and_clear_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t map_direction_result = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->action = 0u;
		clear_player_state_and_velocities(object);
	}
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Checks vertical proximity, updates map animations, then dispatches the rider's state transition or
   behaviour. */
void rider_dispatch_state_with_animations(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			start_object_state_transition(rider);
			break;
		case 1:
			rider_dispatch_state(rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Increments the object's state counter at offset 0x73, clears the sub-state at offset 0x75, and sets
   the action flags at offsets 0x13 and 0x16. */
void start_object_state_transition(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->animation_flags = 0u;
}

/* Dispatches the rider's behaviour based on its state byte, checking for collisions, resetting if
   offscreen, or starting a wave batch. */
void rider_dispatch_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;

	switch ((uint32_t)(int8_t)OBJECT(rider)->sub_step)
	{
	case 2:
		check_collision_and_clear_state((uint16_t)*p_x_position, tile_number, rider, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	case 0:
		reset_object_if_offscreen(rider);
		break;
	case 1:
		start_wave_batch(rider, p_x_position, &tile_number, p_collision_tile, p_y_distance, p_x_position_result, p_target_slot);
		break;
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks whether the object is within the visible screen area and resets its state and clears a movement
   flag if it is offscreen. */
void reset_object_if_offscreen(uint32_t object)
{
	uint32_t on_screen = 0;

	on_screen = check_object_screen_position(object);
	if (on_screen == 0u)
		return;
	OBJECT(object)->animation = 0x1Au;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->sub_step++;
}

/* Checks whether the object's screen position falls within the visible range and sets a status flag. */
uint32_t check_object_screen_position(uint32_t object)
{
	uint32_t on_screen = 0;
	uint16_t adjusted_screen_y = 0;
	uint16_t x = 0;

	adjusted_screen_y = (uint16_t)(OBJECT(object)->y - 0x10u);
	if (adjusted_screen_y < 0xD0u)
	{
		x = OBJECT(object)->x;
		adjusted_screen_y = (uint16_t)(x - 0x60u);
		if (x >= 0x60u)
		{
			on_screen = adjusted_screen_y < 0x148u;
			probe_x_8_15 = adjusted_screen_y;
			return on_screen;
		}
	}
	on_screen = 0u;
	probe_x_8_15 = adjusted_screen_y;
	return on_screen;
}

/* If the player's wave-pending flag is set, initialises the next wave batch of enemies with their speeds
   and wave data, then clears the flag and increments the wave counter. */
void start_wave_batch(uint32_t player, uint32_t *p_entity_result, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_extend)
{
	uint32_t y_position = *p_y_position;

	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	initialise_wave_batch_for_player(player, p_entity_result, &y_position, p_speed_x, p_speed_y, p_speed_z, p_extend);
	OBJECT(player)->link &= 0xFFFF00FFu;
	OBJECT(player)->animation_flags &= ~4u;
	OBJECT(player + 0x80u)->animation_flags &= ~4u;
	OBJECT(player + 0x100u)->animation_flags &= ~4u;
	OBJECT(player)->sub_step++;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks state twenty on the rider, then updates map direction and dispatches a platform or ground
   landing check by the rider's sub-state. */
void dispatch_rider_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t height = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)OBJECT(rider)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			height = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_platform_landing_type17(x_position, height, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			check_rider_landing_from_dispatch(x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a platform under the object, applying a position offset and playing a sound on a hit, or
   resetting the object to state seven on a miss. */
void check_platform_landing_type17(uint16_t y_position, uint16_t height, uint32_t tile_number, uint32_t object, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)y_position;
	fetch_x_offset_0_7 = x_position;
	y_position_2 = height;
	check_sprite_collision(tile_number, object, 0u, &tile_result, p_y_distance, &x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		tile_result = (tile_result & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_result, object, *p_target_slot);
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x11u;
		OBJECT(object)->animation_flags = 0u;
		sound_byte = 0x40u;
		queue_or_play_sound(sound_byte, 0u);
	}
	*p_tile_result = tile_result;
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Checks for a ground collision under the rider and sets state seven when no solid ground is found,
   otherwise applies the vertical offset. */
void check_rider_landing_from_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, map_direction_result = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	map_direction_result = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = map_direction_result;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &map_direction_result, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		check_collision_and_clear_state(x_position, tile_number, object, p_collision_tile, p_y_distance, &map_direction_result, p_target_slot);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (map_direction_result & 0xFFFFu);
}

/* Handles the rider's mounted physics by checking map and sprite collisions, applying vertical offsets,
   and transitioning between ground and dismounted states based on the tile hit. */
void handle_rider_mounted_physics(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t first_y = 0, second_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			reset_rider_state_to_seven(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x20u;
		OBJECT(object + 0x80u)->draw_order = 0x20u;
		OBJECT(object + 0x100u)->draw_order = 0x20u;
		OBJECT(object)->contact_mask |= 0x30u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		OBJECT(object)->angle = *p_collision_tile;
		OBJECT(object + 0x80u)->angle = *p_collision_tile;
		OBJECT(object + 0x100u)->angle = *p_collision_tile;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(object)->speed);
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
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
		OBJECT(object)->action = 6u;
		clear_player_state_and_velocities(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		first_y = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		second_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_player_double_jump_collision(x_position, first_y, second_x, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_rider_state_to_seven(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_rider_state_to_seven(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_by_bit((uint16_t)*p_collision_tile, object);
		return;
	case 1:
		toggle_object_state_four_three(object);
		return;
	case 2:
		toggle_object_state_three_four(object);
		return;
	case 4:
		reset_player_state_for_rider(object);
		return;
	case 6:
		clear_rider_state_fields();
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
		reset_rider_state_and_velocities(object);
		return;
	case 8:
		skip_rider_physics_step();
		return;
	}
}

/* Resets the state of the object to its initial values. */
void skip_rider_physics_step(void)
{
}

/* Reads the rider's sub-state and dispatches the matching collision or state handler, saving back the
   updated position and tile number. */
void dispatch_rider_main_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		process_rider_object_state(y_position, rider, &x_position, &tile_number, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 4:
		update_rider_after_hit((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 8:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_object_map_collision((uint16_t)x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 12:
		x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
		resolve_rider_landing_offset((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	case 16:
		check_rider_fire_collision((uint16_t)x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		break;
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
}

/* Checks the rider's map and sprite collisions, transitions its state based on the collision result and
   object flags, and plays sound effects. */
void process_rider_object_state(uint16_t y_position, uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t collision_tile = *p_collision_tile;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint8_t hit_state = 0, mirrored = 0, sound_byte = 0;
	uint16_t y = 0;
	uint32_t collision_y_position = 0, ignored = 0, y_position_2 = 0;

	x_position = (x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u);
	update_rider_map_direction((uint16_t)x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &updated_x_position, &ignored);
	updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, extend, 8);
	if ((uint8_t)(OBJECT(object)->link >> 8u) != 0u)
	{
		initialise_wave_batch_for_player(object, &x_position, &tile_number, &collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		OBJECT(object)->link &= 0xFFFF00FFu;
	}
	OBJECT(object)->combat &= 0x3Fu;
	hit_state = OBJECT(object)->hit & 0xFu;
	if (hit_state == 3u)
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->action = 0x22u;
		OBJECT(object)->step = 0u;
	}
	else if ((uint8_t)fetch_x_offset_0_7 == 0u || hit_state != 4u)
	{
		if (hit_state == 5u)
		{
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->action = 0x24u;
			OBJECT(object)->step = 0u;
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->flags &= ~8u;
			clear_object_velocities(object);
			mirrored = 0u;
			if ((OBJECT(object)->hit & 0x80u) == 0u)
				mirrored++;
			OBJECT(object)->mirrored = mirrored;
			OBJECT(object)->sub_step = 0u;
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = updated_x_position;
			collision_y_position = y_position;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &collision_y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry)
			{
				collision_y_position = generate_random_seed(collision_y_position);
				if ((uint8_t)collision_y_position >= 0x60u)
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
			sound_byte = 0x3Fu;
			queue_or_play_sound(sound_byte, 0u);
			OBJECT(object)->animation = 0x13u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->action = 0x23u;
		OBJECT(object)->step = 0u;
	}
	*p_x_position = x_position;
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_collision_tile = collision_tile;
	*p_updated_x_position = updated_x_position;
}

/* Updates the rider's map direction and, when the hit flag is set, clears it and either launches the
   object toward a direction or sets up a knockback velocity. */
void update_rider_after_hit(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	if ((OBJECT(object)->hit & 0xFu) == 5u)
	{
		launch_object_toward_direction(object, p_y_distance, p_updated_x_position);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0xF0u;
	if (OBJECT(object)->mirrored != 0u)
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x300u;
	ground_distance_0_7 = *p_y_distance;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Clears the object's state, computes a direction vector from its facing flag at speed, and stores the
   result. */
void launch_object_toward_direction(uint32_t object, uint32_t *p_speed, uint32_t *p_direction_vector)
{
	uint8_t facing_angle = 0;
	uint16_t speed = 0;
	uint32_t object_2 = 0;

	OBJECT(object)->sub_step = 0u;
	facing_angle = 0xE0u;
	if (OBJECT(object)->mirrored != 0u)
		facing_angle = (uint8_t)(0u - facing_angle);
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	*p_direction_vector = set_sprite_direction_vector(facing_angle, speed, object_2);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Resolves the object's collision with the map and sprites, clamping its position and bouncing it off
   walls when it hits a solid tile. */
void resolve_object_map_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_distance, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
	{
		*p_distance = update_sprite_frame_counter(*p_distance, object);
		return;
	}
	check_map_collision_direction(direction, tile_number, object, p_collision_tile, p_speed, p_distance, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_speed;
		object_2 = object;
		*p_distance = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object_2);
		return;
	}
	*p_distance = (*p_distance & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_distance;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			stack = (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			*p_distance = (*p_distance & ~0xFFFFu) | (uint16_t)direction;
			fetch_x_offset_0_7 = *p_distance;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, p_distance, &y_position, p_target_slot, &carry, &extend);
			if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_speed = (int16_t)stack;
				ground_distance_0_7 = *p_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_speed = (int16_t)stack;
			ground_distance_0_7 = *p_speed;
		}
		else if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 != 4u)
	{
		if (OBJECT(object)->action != 0x20u)
		{
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
	}
	OBJECT(object)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	clear_object_velocities(object);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	*p_speed = (*p_speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_speed;
	object_2 = object;
	*p_distance = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_speed, object_2);
}

/* Checks for a map collision at the object's position and updates the facing direction bits based on the
   result. */
void check_map_collision_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t map_x_position = 0;

	map_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = map_x_position;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &map_x_position, p_target_slot);
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (map_x_position & 0xFFFFu);
}

/* Checks the map collision, clamps the rider's height, and when the rider is below ground resolves a
   platform collision to adjust the landing offset and clear its velocities. */
void resolve_rider_landing_offset(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t landing_x_position = 0, y_position = 0;
	uint16_t stack = 0;

	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, &y_distance, &landing_x_position, p_target_slot);
	clamp_object_y_position(rider);
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(rider)->y >= 0x10)
		{
			landing_x_position = (uint16_t)x_position;
			fetch_x_offset_0_7 = landing_x_position;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, rider, 0u, p_collision_tile, &y_distance, &landing_x_position, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					OBJECT(rider)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(rider);
					OBJECT(rider)->animation_flags &= ~4u;
					OBJECT(rider + 0x80u)->animation_flags &= ~4u;
					OBJECT(rider)->step++;
					OBJECT(rider)->action_time = 0x3Fu;
				}
				else if ((uint8_t)probe_tile_kind_0_15 < 8u && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
					{
						stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						landing_x_position = (uint16_t)x_position;
						fetch_x_offset_0_7 = landing_x_position;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, rider, 0u, p_collision_tile, &y_distance, &landing_x_position, &y_position, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
							OBJECT(rider)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							clear_object_velocities(rider);
							OBJECT(rider)->animation_flags &= ~4u;
							OBJECT(rider + 0x80u)->animation_flags &= ~4u;
							OBJECT(rider)->step++;
							OBJECT(rider)->action_time = 0x3Fu;
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
						}
					}
					else
					{
						OBJECT(rider)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						clear_object_velocities(rider);
						OBJECT(rider)->animation_flags &= ~4u;
						OBJECT(rider + 0x80u)->animation_flags &= ~4u;
						OBJECT(rider)->step++;
						OBJECT(rider)->action_time = 0x3Fu;
					}
				}
			}
		}
		else
		{
			OBJECT(rider)->y = 0x10u;
			clear_object_velocities(rider);
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
			OBJECT(rider)->step++;
			OBJECT(rider)->action_time = 0x3Fu;
		}
	}
	*p_y_distance = y_distance;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (landing_x_position & 0xFFFFu);
}

/* Merges the high byte of the x position from a saved register, checks the map collision for direction,
   then runs a fire-timer collision check to detect hits and decrement the fire countdown. */
void check_rider_fire_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_map_collision_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	check_collision_update_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Checks for a collision, sets a visibility bit from a lookup table, decrements a timer, and clears the
   object when the timer reaches zero. */
void check_collision_update_fire_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position_result, uint32_t *p_target_slot)
{
	uint32_t x_position_result = *p_x_position_result;
	uint8_t visibility_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position_result, p_target_slot);
	x_position_result = LINKED(x_position_result, OBJECT(object)->action_time);
	visibility_bit_index = (uint8_t)(uint16_t)x_position_result;
	x_position_result = LINKED(x_position_result, (uint16_t)x_position_result >> 4);
	x_position_result = LINKED(x_position_result, (uint16_t)(x_position_result << 1));
	x_position_result = LINKED(x_position_result, bit_masks_01e57a[(uint16_t)x_position_result / 2u]);
	if ((x_position_result & shl32(1u, (int)(visibility_bit_index & 0xFu))) != 0u)
	{
		OBJECT(object)->flags |= 0x80u;
		if (OBJECT(object)->parts != 1u)
			OBJECT(object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(object)->flags &= 0x7Fu;
		if (OBJECT(object)->parts != 1u)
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
	fetch_x_offset_0_7 = x_position_result;
	*p_x_position_result = (*p_x_position_result & 0xFFFF0000u) | (x_position_result & 0xFFFFu);
}

/* Dispatches a sprite-hit, ground-landing, fall-sound, animation-offset or fire-timer handler based on
   the rider's sub-state byte. */
void dispatch_rider_hit_type_a(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		trigger_rider_fall_sound(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks the map collision to update facing direction, clears a movement bit, enqueues a wave command,
   then resolves a sprite hit by applying its offset and adjusting the animation frame. */
void resolve_rider_hit_with_facing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(rider)->flags &= ~8u;
	push_wave_command(0u, rider);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, rider, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
			OBJECT(rider)->step += 2u;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(rider);
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's map direction, clamps the vertical position, and when the rider is below ground
   checks a sprite collision to adjust the landing offset and clear velocities. */
void resolve_hit_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clamp_object_y_position(rider);
	if (OBJECT(rider)->y_speed < 0)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			clear_object_velocities(rider);
			OBJECT(rider)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the rider's state to falling, clears movement flags, advances the animation frame, plays a sound,
   then checks for a sprite collision and applies any positional offset from the hit. */
void trigger_rider_fall_sound(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t collision_hit_flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(rider)->animation = 0x15u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, rider, 0u, p_collision_tile, p_y_distance, &collision_hit_flags, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_hit_flags & 0xFFFFu);
}

/* Updates the rider's map animations, advances the animation timer when a flag is set, and applies a
   collision offset. */
void update_rider_animations_apply_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_hit_flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_hit_flags, p_target_slot);
	*p_result_flags = (*p_result_flags & 0xFFFF0000u) | (collision_hit_flags & 0xFFFFu);
}

/* Updates the rider's map animations and checks for a collision to update a fire timer, clearing the
   object when the timer expires. */
void update_rider_animations_fire_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_result_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	check_collision_update_fire_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
}

/* Like the sprite-hit dispatch but routes sub-state two to the animation set-state handler instead of
   the fall-sound handler. */
void dispatch_rider_hit_type_b(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_rider_hit_with_facing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		resolve_hit_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		update_rider_animations_apply_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_animations_fire_timer(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		update_rider_animations_set_state(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's map animations and sets the object's state bytes to a fixed value, advancing the
   animation timer. */
void update_rider_animations_set_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_hit_flags = 0, ignored = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_hit_flags, &ignored, p_target_slot);
	OBJECT(object)->animation = 0x16u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	*p_result_flags = (*p_result_flags & 0xFFFF0000u) | (collision_hit_flags & 0xFFFFu);
}

/* Dispatches map collision, platform landing, fire collision, enemy shot response or direction launch
   based on the rider's sub-state byte. */
void dispatch_rider_shot_hit_types(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_object_map_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_rider_landing_offset(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		check_rider_fire_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		apply_rider_shot_knockback(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		update_rider_direction_launch_object(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks whether the enemy's shot hits something, and if so randomly assigns a knockback direction and
   speed to the enemy. */
void apply_rider_shot_knockback(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_hit_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t mirrored = 0;
	uint16_t y = 0;
	uint32_t collision_y_probe = 0, hit_y = 0;

	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	push_wave_command(0u, enemy);
	clear_object_velocities(enemy);
	mirrored = 0u;
	if ((OBJECT(enemy)->hit & 0x80u) == 0u)
		mirrored++;
	OBJECT(enemy)->mirrored = mirrored;
	OBJECT(enemy)->sub_step = 0u;
	hit_y = (uint16_t)x_position;
	fetch_x_offset_0_7 = hit_y;
	collision_y_probe = y_position;
	check_sprite_collision(tile_number, enemy, 0u, &collision_tile, p_y_distance, &hit_y, &collision_y_probe, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_y_probe = generate_random_seed(collision_y_probe);
		if ((uint8_t)collision_y_probe >= 0x60u)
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
	OBJECT(enemy)->animation = 0x17u;
	OBJECT(enemy)->animation_flags = 0u;
	*p_collision_tile = collision_tile;
	*p_hit_y = (*p_hit_y & 0xFFFF0000u) | (hit_y & 0xFFFFu);
}

/* Updates the rider's map direction and, when a flag is set, clears it and launches the object toward
   its facing direction. */
void update_rider_direction_launch_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_flags, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		launch_object_toward_direction(object, p_y_distance, p_result_flags);
	}
}

/* Checks for a collision at the rider's position and applies a state-dependent action. */
void rider_collision_apply_state(uint8_t tile_number, uint32_t speed, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t collision_hit_flags = 0;

	check_collision_apply_state(tile_number, speed, object, p_collision_tile, p_y_distance, &collision_hit_flags, p_output_target_slot);
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (collision_hit_flags & 0xFFFFu);
}

/* Dispatches to dismount landing, projectile launch, object landing, platform landing, or direction map
   check based on the rider's state byte shifted left by two. */
void rider_multi_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		rider_dismount_landing(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_state_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_object_landing_collision(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_rider_negative_y_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		check_object_direction_map(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions at the rider's position, then either forces a dismount or sets the
   landing state, plays a sound, and optionally spawns a child. */
void rider_dismount_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t mirrored = 0, sound_byte = 0;
	uint16_t y = 0;
	uint32_t collision_y_probe = 0, ignored = 0, ignored_2 = 0, target_slot = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	target_slot = (uint16_t)x_position;
	fetch_x_offset_0_7 = target_slot;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &target_slot, &y_position_2, p_output_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	fetch_x_offset_0_7 = m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, extend, 8);
	OBJECT(object)->combat &= 0x3Fu;
	if ((OBJECT(object)->hit & 0xFu) == 3u)
	{
		OBJECT(object)->action = 0x22u;
		OBJECT(object)->step = 0u;
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->flags &= ~8u;
		clear_object_velocities(object);
		mirrored = 0u;
		if ((OBJECT(object)->hit & 0x80u) == 0u)
			mirrored++;
		OBJECT(object)->mirrored = mirrored;
		OBJECT(object)->sub_step = 0u;
		target_slot = (uint16_t)x_position;
		fetch_x_offset_0_7 = target_slot;
		collision_y_probe = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &target_slot, &collision_y_probe, p_output_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry)
		{
			collision_y_probe = generate_random_seed(collision_y_probe);
			if ((uint8_t)collision_y_probe >= 0x60u)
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
		sound_byte = 0x3Fu;
		queue_or_play_sound(sound_byte, 0u);
		OBJECT(object)->animation = 0x13u;
		OBJECT(object)->animation_flags = 0u;
	}
	*p_collision_tile = collision_tile;
	*p_target_slot = (*p_target_slot & 0xFFFF0000u) | (target_slot & 0xFFFFu);
}

/* Unused: Sets the object's state byte to 0x23 and resets its timer to zero. */
void unreached_020100(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x23u);
	mem_write8(object + 0x73u, 0u);
}

/* Unused: Sets the object's state byte to 0x24 and resets its timer to zero. */
void unreached_02010c(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x24u);
	mem_write8(object + 0x73u, 0u);
}

/* Updates map collisions for the rider, and when a launch flag is set, clears it and sets a direction
   vector to throw the rider's projectile. */
void rider_state_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;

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
			push_wave_command(0u, object);
			OBJECT(object)->sub_step = 0u;
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if (OBJECT(object)->mirrored != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
			*p_speed = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if (OBJECT(object)->mirrored != 0u)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			ground_distance_0_7 = y_distance;
			*p_speed = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Clears the object's velocity fields and sets its direction vector from the given angle and speed. */
uint32_t set_object_direction_vector(uint8_t direction, uint16_t speed, uint32_t object)
{
	uint32_t object_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	object_2 = object;
	return set_sprite_direction_vector(direction, speed, object_2);
}

/* Clamps the object's vertical position, checks for map and sprite collisions, and when it lands stops
   the object, clears its velocities, and sets its facing direction. */
void check_object_landing_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t object_2 = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
	{
		update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
	if (OBJECT(object)->sub_step != 0u && OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
	{
		*p_facing_direction = update_sprite_frame_counter(*p_facing_direction, object);
		return;
	}
	update_map_facing_direction(direction, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
	if (stage_number == 4u && (int16_t)OBJECT(object)->y < 0x10)
	{
		OBJECT(object)->y = 0x10u;
		clear_object_velocities(object);
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_tile &= ~0xFFu;
		*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = *p_collision_speed;
		object_2 = object;
		*p_facing_direction = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_speed, object_2);
		return;
	}
	*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_facing_direction;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 != 0xBu && (uint8_t)probe_tile_kind_0_15 != 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			return;
		}
		if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
		{
			OBJECT(object)->x_speed = 0;
			saved_probe_tile_kind_0 = probe_tile_kind_0_15;
			stack = (*p_collision_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			*p_facing_direction = (*p_facing_direction & ~0xFFFFu) | (uint16_t)direction;
			fetch_x_offset_0_7 = *p_facing_direction;
			y_position = 0xFFE8u;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_speed, p_facing_direction, &y_position, p_target_slot, &carry, &extend);
			if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
			{
				*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
				probe_tile_kind_0_15 = *p_collision_tile;
				*p_collision_speed = (int16_t)stack;
				ground_distance_0_7 = *p_collision_speed;
				return;
			}
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			*p_collision_speed = (int16_t)stack;
			ground_distance_0_7 = *p_collision_speed;
		}
		else if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)probe_tile_kind_0_15 != 4u)
	{
		if (OBJECT(object)->action != 0x20u)
		{
			OBJECT(object)->animation = 0x18u;
			OBJECT(object)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(object)->animation = 0x14u;
		OBJECT(object)->animation_flags = 0u;
	}
	OBJECT(object)->y += (*p_collision_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	clear_object_velocities(object);
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_tile &= ~0xFFu;
	*p_collision_speed = (*p_collision_speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = *p_collision_speed;
	object_2 = object;
	*p_facing_direction = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_speed, object_2);
}

/* Checks for a map collision at the object's position and updates the facing direction bits of the
   object's sprite group members. */
void update_map_facing_direction(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t collision_hit_flags = 0;

	collision_hit_flags = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_hit_flags;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &collision_hit_flags, p_target_slot);
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (collision_hit_flags & 0xFFFFu);
}

/* Checks for a sprite collision below a rider whose y position is negative, and when one is found
   applies the offset, clears the object's velocities, and increments its counter. */
void check_rider_negative_y_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t collision_probe_x = 0, y_position = 0;
	uint16_t stack = 0;

	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, &y_distance, &collision_probe_x, p_target_slot);
	clamp_object_y_position(object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
		{
			collision_probe_x = (uint16_t)x_position;
			fetch_x_offset_0_7 = collision_probe_x;
			y_position = palettes_00fff0_ADDRESS;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &collision_probe_x, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
				{
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					clear_object_velocities(object);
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
						collision_probe_x = (uint16_t)x_position;
						fetch_x_offset_0_7 = collision_probe_x;
						y_position = 0xFFE8u;
						check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &collision_probe_x, &y_position, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = *p_collision_tile;
						if (carry == 0u || ((uint8_t)probe_tile_kind_0_15 != 3u && (uint8_t)probe_tile_kind_0_15 != 6u))
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							ground_distance_0_7 = y_distance;
							OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							clear_object_velocities(object);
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
						clear_object_velocities(object);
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
			clear_object_velocities(object);
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
			OBJECT(object)->step++;
			OBJECT(object)->action_time = 0x3Fu;
		}
	}
	*p_y_distance = y_distance;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_probe_x & 0xFFFFu);
}

/* Updates the map facing direction and then checks for a collision to set or clear the object's
   direction mask. */
void check_object_direction_map(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	update_map_facing_direction(x_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_direction_mask(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Checks for a collision, updates the object's direction mask from a lookup table to set or clear a
   facing bit, and decrements a timer that clears the object's position fields when it reaches zero. */
void update_object_direction_mask(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x, uint32_t *p_target_slot)
{
	uint32_t updated_x = *p_updated_x;
	uint8_t facing_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &updated_x, p_target_slot);
	updated_x = LINKED(updated_x, OBJECT(object)->action_time);
	facing_bit_index = (uint8_t)(uint16_t)updated_x;
	updated_x = LINKED(updated_x, (uint16_t)updated_x >> 4);
	updated_x = LINKED(updated_x, (uint16_t)(updated_x << 1));
	updated_x = LINKED(updated_x, data_0203a2[(uint16_t)updated_x / 2u]);
	if ((updated_x & shl32(1u, (int)(facing_bit_index & 0xFu))) != 0u)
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
	fetch_x_offset_0_7 = updated_x;
	*p_updated_x = (*p_updated_x & 0xFFFF0000u) | (updated_x & 0xFFFFu);
}

/* Dispatches a rider's collision routine based on the state byte at offset 0x73, handling sprite
   collision, platform checks, and map animation updates. */
void dispatch_rider_collision_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_below_platform(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		check_rider_landing_with_sound(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_map_anim_direction_mask(x_position, tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the rider's position, applies an offset and clears velocities on a
   hit, or increments the object's counter and resets its y velocity on a miss. */
void check_rider_sprite_for_wave(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	push_wave_command(0u, object);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		if ((uint8_t)probe_tile_kind_0_15 != 0xBu)
			OBJECT(object)->step += 2u;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		clear_object_velocities(object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* When the rider's y position is negative, checks for a sprite collision and applies the offset and
   clears velocities if one is found. */
void check_rider_below_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	clamp_object_y_position(object);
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
			clear_object_velocities(object);
			OBJECT(object)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates rider map animations, sets the object's state and animation fields, plays a sound, and checks
   for a collision to apply an offset. */
void check_rider_landing_with_sound(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, post_sound_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	OBJECT(object)->animation = 0x15u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &post_sound_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (post_sound_x_position & 0xFFFFu);
}

/* Updates the rider's map animations and sprite visibility, then applies a collision offset and returns
   the updated x position. */
void rider_map_anim_collision_offset(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, post_anim_x_position = 0;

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
	check_collision_apply_offset(x_position, y_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, &post_anim_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (post_anim_x_position & 0xFFFFu);
}

/* Updates the rider's map animations and sprite visibility, then updates the object's direction mask
   from the collision result. */
void rider_map_anim_direction_mask(uint16_t x_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_direction_mask(x_position, tile_number, object, sr_system, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Unused: Dispatches rider collision logic based on the state at offset 0x73, handling sprite checks,
   platform landing, and map animation updates. */
void unreached_020494(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object, uint8_t sr_system)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	switch ((uint32_t)(int8_t)mem_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_sprite_for_wave(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_below_platform(x_position, y_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 3:
		rider_map_anim_collision_offset(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 4:
		rider_map_anim_direction_mask(x_position, tile_number, object, sr_system, &collision_tile, &y_distance, &ignored, &ignored_2);
		return;
	case 2:
		rider_map_anim_reset_state(x_position, tile_number, collision_tile, y_distance, object);
		return;
	}
}

/* Updates the rider's map animations then writes fixed values to several object fields and increments
   the counter at offset 0x73. */
void rider_map_anim_reset_state(uint16_t x_position, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t object)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, &collision_tile, &y_distance, &ignored, &ignored_2, &ignored_3);
	mem_write8(object + 0x13u, 0x16u);
	mem_write8(object + 0x16u, 0u);
	mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
	mem_write8(object + 6u, 2u);
	mem_write8(object + 0x86u, 2u);
	mem_write8(object + 0x106u, 2u);
}

/* Dispatches rider landing and collision logic based on the state at offset 0x73, handling platform
   landing, direction map updates, and effect spawning. */
void dispatch_rider_landing_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_speed, uint32_t *p_facing_direction, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(object)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_object_landing_collision(x_position, tile_number, object, extend, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_rider_negative_y_landing(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 16:
		check_object_direction_map(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		spawn_effect_at_sprite(x_position, y_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	case 4:
		rider_map_direction_launch(x_position, tile_number, object, p_collision_tile, p_collision_speed, p_facing_direction, p_target_slot);
		return;
	}
}

/* Checks for a sprite collision at the object's position and, when found, sets the object's effect state
   and spawns a random effect variant. */
void spawn_effect_at_sprite(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t mirrored = 0;
	uint16_t y = 0;
	uint32_t collision_probe_y = 0, output_y_position = 0;

	OBJECT(object)->step++;
	OBJECT(object)->flags &= ~8u;
	OBJECT(object)->mirrored = 0u;
	clear_object_velocities(object);
	push_wave_command(0u, object);
	mirrored = 0u;
	if ((OBJECT(object)->hit & 0x80u) == 0u)
		mirrored ^= 1u;
	OBJECT(object)->mirrored = mirrored;
	OBJECT(object)->sub_step = 0u;
	output_y_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = output_y_position;
	collision_probe_y = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &output_y_position, &collision_probe_y, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_probe_y = generate_random_seed(collision_probe_y);
		if ((uint8_t)collision_probe_y >= 0x60u)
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
	OBJECT(object)->animation = 0x17u;
	OBJECT(object)->animation_flags = 0u;
	*p_collision_tile = collision_tile;
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Updates the rider's map direction, and when the object's flag is set, launches it with a fixed
   direction vector and enqueues a wave command. */
void rider_map_direction_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		push_wave_command(0u, object);
		OBJECT(object)->sub_step = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if (OBJECT(object)->mirrored != 0u)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
		*p_updated_x_position = set_object_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Selects a wave script based on the layer flag, then calls initialise_wave_batch to spawn the next
   batch of enemies with their speeds and positions. */
void initialise_wave_enemies(uint32_t wave_data, uint32_t *p_entity_count, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data_out)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	table_address = child_script_0205b6_ADDRESS;
	if (OBJECT(wave_data)->mirrored != 0u)
		table_address = 0x205BEu;
	initialise_wave_batch(wave_data, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data_out, &extend);
	*p_entity_count = probe_x_0_7 & 0xFFu;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Runs the type B group part handler by loading a box table and a code table, then calling the shared
   dispatch routine. */
void run_group_part_type_b_handler(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_slot, uint32_t *p_output_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t position_data = 0;

	position_data = box_0205d8_ADDRESS;
	*p_output_slot = code_table_0205e0_ADDRESS;
	run_rider_state_logic(object, position_data, p_x_position, &y_position, p_collision_tile, p_y_distance, p_target_slot, p_output_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Updates the rider's map animations then checks for a sprite collision and sets the object's state
   based on the collision direction. */
void rider_map_anim_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, updated_x_position = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	updated_x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_state_four_clear(object);
	else
	{
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 3:
			stop_object_and_set_state(object);
			break;
		case 1:
			set_object_state_by_facing(object);
			break;
		case 2:
			set_state_from_facing(object);
			break;
		case 5:
			set_state_four_clear(object);
			break;
		case 0:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_state_one_clear(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Sets the object's state byte to four and clears all its velocities. */
void stop_object_and_set_state(uint32_t object)
{
	OBJECT(object)->action = 4u;
	clear_player_state_and_velocities(object);
}

/* Sets the object's state to three or two depending on whether its facing byte is negative, then clears
   its velocities. */
void set_object_state_by_facing(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 3u;
		clear_player_state_and_velocities(object);
		return;
	}
	OBJECT(object)->action = 2u;
	clear_player_state_and_velocities(object);
}

/* Sets the player's state byte to 2 or 3 depending on the sign of the facing byte, then clears
   velocities. */
void set_state_from_facing(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle < 0)
	{
		OBJECT(player)->action = 2u;
		clear_player_state_and_velocities(player);
		return;
	}
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 4 and clears all velocities. */
void set_state_four_clear(uint32_t player)
{
	OBJECT(player)->action = 4u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 1 and clears all velocities. */
void set_state_one_clear(uint32_t player)
{
	OBJECT(player)->action = 1u;
	clear_player_state_and_velocities(player);
}

/* Checks map and sprite collisions for a rider, stopping it when no platform is found or mounting it
   when one is. */
void check_rider_mounted_platform(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			set_state_four_clear(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, rider, *p_target_slot);
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 1:
		set_object_state_by_facing(rider);
		return;
	case 2:
		set_state_from_facing(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		skip_platform_collision_step();
		return;
	}
}

/* Subtracts a value from the object's timer field at offset 0x54. */
void adjust_object_timer(uint16_t amount, uint32_t object)
{
	OBJECT(object)->y -= amount;
	skip_platform_collision_step();
}

/* An empty function that does nothing, likely a placeholder or unused handler in the object's state
   table. */
void skip_platform_collision_step(void)
{
}

/* Checks map and sprite collisions for a rider in an alternate mode, stopping it when no platform is
   found or applying the platform offset and adjusting its state. */
void check_rider_platform_collision_alt(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object = 0, y_position_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_state_four_clear(rider);
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(rider)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(rider);
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(rider);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(rider);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, rider);
		return;
	case 1:
		set_state_three_if_facing_neg(rider);
		return;
	case 2:
		set_state_three_if_facing_pos(rider);
		return;
	}
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is negative. */
void set_state_three_if_facing_neg(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle >= 0)
		return;
	OBJECT(player)->action = 3u;
	clear_player_state_and_velocities(player);
}

/* Sets the player's state byte to 3 and clears velocities only when the facing byte is non-negative. */
void set_state_three_if_facing_pos(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle >= 0)
	{
		OBJECT(player)->action = 3u;
		clear_player_state_and_velocities(player);
		return;
	}
}

/* Updates the rider's map animations, checks for a sprite collision, and either stops the object or
   bounces it off the hit sprite's surface direction. */
void resolve_rider_hit_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, object_2 = 0, y_position_3 = 0;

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
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 5u)
		{
			set_state_four_clear(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(object)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_state_four_clear(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		stop_object_and_set_state(object);
		return;
	case 0:
	case 4:
	case 6:
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		set_state_one_clear(object);
		return;
	case 5:
		*p_y_distance = (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		adjust_object_timer((uint16_t)*p_y_distance, object);
		return;
	case 1:
		set_state_two_if_facing_pos(object);
		return;
	case 2:
		check_object_facing_reverse(object);
		return;
	}
}

/* Sets the player's state byte to 2 and clears velocities only when the facing byte is non-negative. */
void set_state_two_if_facing_pos(uint32_t player)
{
	if ((int8_t)OBJECT(player)->angle < 0)
		return;
	OBJECT(player)->action = 2u;
	clear_player_state_and_velocities(player);
}

/* If the object's byte at 0x26 is negative (facing the wrong way), sets its state at 0x2A to 2 and
   clears its velocities. */
void check_object_facing_reverse(uint32_t object)
{
	if ((int8_t)OBJECT(object)->angle < 0)
	{
		OBJECT(object)->action = 2u;
		clear_player_state_and_velocities(object);
		return;
	}
}

/* Updates the rider's map direction and then responds based on the object's state: checks for ground
   below, resets the fall, or checks a sprite hit response. */
void rider_map_movement_response(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t distance = 0, y_position = 0;
	uint32_t movement_result_x = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &movement_result_x, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		collide_check_below(x_position, distance, tile_number, object, p_collision_tile, p_y_distance, &movement_result_x, p_target_slot);
		break;
	case 0:
		reset_object_fall(object);
		break;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_sprite_hit_response(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &movement_result_x, p_target_slot);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (movement_result_x & 0xFFFFu);
}

/* Resets the object's frame counter, clears its velocities, and sets a negative vertical speed to make
   it fall. */
void reset_object_fall(uint32_t object)
{
	OBJECT(object)->step++;
	clear_object_velocities(object);
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks for a sprite collision and adjusts the object's timer or resets its state and velocities
   depending on the collision result. */
void check_sprite_hit_response(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_output_y_position, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0, extend = 0;
	uint32_t output_y_position = 0, y_position_2 = 0;

	output_y_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = output_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, &y_distance, &output_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_state_four_clear(object);
	else
	{
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			y_distance = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			adjust_object_timer((uint16_t)y_distance, object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			reset_object_state_and_velocities(object);
			break;
		}
	}
	*p_y_distance = y_distance;
	*p_output_y_position = (*p_output_y_position & 0xFFFF0000u) | (output_y_position & 0xFFFFu);
}

/* Resets the object's state at 0x2A to zero and clears all its velocity fields. */
void reset_object_state_and_velocities(uint32_t object)
{
	OBJECT(object)->action = 0u;
	clear_player_state_and_velocities(object);
}

/* Checks whether a rider has fallen below the ground level and triggers an explosion and death if so. */
void check_rider_fall_death(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t sound_byte = 0;
	uint32_t y_position = 0;
	uint16_t tile_kind_flag = 0;

	check_rider_facing_update(tile_number, object, p_collision_tile, p_y_distance, p_x_position, p_target_slot);
	clamp_object_y_position(object);
	if (OBJECT(object)->y_speed >= 0)
	{
		return;
	}
	*p_x_position = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	y_position = 0xFFF8u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)(OBJECT(object)->link >> 24u) == 0x20u)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
			OBJECT(object)->y -= 4u;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->y -= 8u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->contact_mask |= 0x30u;
		sound_byte = 3u;
		queue_or_play_sound(sound_byte, 0u);
		set_explosion_sequence(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu)
	{
		return;
	}
	tile_kind_flag = probe_tile_kind_0_15 & 0x800u;
	probe_tile_kind_0_15 = tile_kind_flag;
	if (tile_kind_flag != 0u)
	{
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->y -= 8u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->contact_mask |= 0x30u;
	sound_byte = 3u;
	queue_or_play_sound(sound_byte, 0u);
	set_explosion_sequence(object);
}

/* Sets the object's animation to a 56-frame sequence, resets two sub-timers, increments the frame
   counter, and restarts the global explosion timer. */
void set_explosion_sequence(uint32_t object)
{
	OBJECT(object)->animations = 0x38014u;
	OBJECT(object)->animation = 0u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->state++;
	screen_flash_timer = 0x20u;
	if ((int8_t)shake_timer >= 0)
	{
		shake_timer = 0x30u;
		shake_phase = 1u;
	}
}

/* If the rider's state byte at 0x40 is 0x20, sets a facing bit and updates the map collision direction
   flags. */
void check_rider_facing_update(uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_flags, uint32_t *p_sprite_flags)
{
	uint16_t sprite_flags = 0;

	if ((uint8_t)(OBJECT(rider)->link >> 24u) != 0x20u)
		return;
	OBJECT(rider)->flags |= 4u;
	*p_collision_flags = 0u;
	fetch_x_offset_0_7 = 0u;
	fetch_x_offset_16_31 = 0u;
	sprite_flags = 0xFFF8u;
	update_map_collision_direction(tile_number, sprite_flags, rider, p_collision_tile, p_y_distance, p_collision_flags, p_sprite_flags);
}

/* Clears the object's motion fields (speeds and position) only when bit 2 of the action-state byte at
   offset 0x16 is set. */
void clear_motion_on_flag(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	clear_object_motion_fields(object);
}

/* Dispatches the rider's state from its byte at offset 0x2A to the matching handler for slide, group
   movement, phases, entity state, or jump. */
void dispatch_rider_phase(uint32_t object, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;

	switch (OBJECT(object)->action)
	{
	case 0:
		run_object_slide_state(object);
		break;
	case 1:
		update_rider_group_movement(object, p_speed_x, p_speed_y, &angle, &facing_offset);
		break;
	case 2:
		*p_speed_x = process_slide_phases(*p_speed_x, object);
		break;
	case 3:
		dispatch_rider_phase_state(object, p_speed_x, p_speed_y, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 4:
		*p_speed_y = run_enemy_jump_state(*p_speed_y, object);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Dispatches the object's slide state to the matching handler: face left, check landing, check special
   state, or start slide. */
void run_object_slide_state(uint32_t object)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		enemy_set_direction_left(object);
		return;
	case 1:
		update_slide_landing(object);
		return;
	case 2:
		enemy_check_special_state(object);
		return;
	case 3:
		player_start_slide(object);
		return;
	}
}

/* Sets the enemy's direction to face left, resets its state flags, and increments its step counter. */
void enemy_set_direction_left(uint32_t enemy)
{
	OBJECT(enemy)->x_speed = -0x200;
	OBJECT(enemy)->y_speed = 0x400;
	OBJECT(enemy)->y_acceleration = -0x40;
	OBJECT(enemy)->animation = 5u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->step++;
}

/* Checks if the player has landed during a slide and stops the slide if they are moving upward or have
   not reached the target height. */
void update_slide_landing(uint32_t player)
{
	clamp_object_y_position(player);
	if ((uint16_t)OBJECT(player)->y_speed == 0u)
	{
		OBJECT(player)->animation_flags &= ~4u;
		OBJECT(player + 0x80u)->animation_flags &= ~4u;
		OBJECT(player + 0x100u)->animation_flags &= ~4u;
		return;
	}
	if (OBJECT(player)->y_speed < 0 && OBJECT(player)->y < 0x39u)
	{
		OBJECT(player)->y = 0x38u;
		clear_object_velocities(player);
		OBJECT(player)->step++;
		OBJECT(player)->animation = 0u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* If the enemy's special state flag is set, resets its direction and state and increments its step
   counter. */
void enemy_check_special_state(uint32_t enemy)
{
	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
		OBJECT(enemy)->step++;
	}
}

/* Starts a slide when the slide button is held: sets the slide timer, animation frame, and clears the
   slide flag. */
void player_start_slide(uint32_t player)
{
	if ((OBJECT(player + 0x100u)->animation_flags & 4u) != 0u)
	{
		boss_active = 0u;
		OBJECT(player)->combat |= 0x40u;
		OBJECT(player)->table = 0x152E4u;
		OBJECT(player)->action = 1u;
		OBJECT(player)->step = 0u;
		OBJECT(player)->animation = 2u;
		OBJECT(player)->animation_flags = 0u;
	}
}

/* Updates the rider's group movement by decrementing the slide timer and moving the group forward or in
   reverse depending on the rider's state. */
void update_rider_group_movement(uint32_t rider, uint32_t *p_position_x, uint32_t *p_position_y, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;

	decrement_slide_timer(rider);
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		update_object_group_position(rider, p_position_x, p_position_y, &spacing, &group_offset);
		break;
	case 1:
		update_object_group_reverse(rider, p_position_x, p_position_y, &spacing, &group_offset);
		break;
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Updates the object's position each frame: initialises the group spacing when the group is not yet
   active, otherwise finds a nearby sprite slot and adjusts the facing and slide state accordingly. */
void update_object_group_position(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t x_position = *p_x_position;
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;
	uint32_t carry = 0;

	if (OBJECT(object)->wait == 0u)
		initialise_object_group(object, &spacing, &group_offset);
	else
	{
		find_closest_sprite_slot(object, &x_position, p_y_position, &carry);
		if (carry)
		{
			OBJECT(object)->step++;
			OBJECT(object + 0x80u)->combat |= 0xC0u;
			x_position = (x_position & ~0xFFu) | 3u;
			if (OBJECT(object)->y < 0x58u)
				x_position = (x_position & ~0xFFu) | (uint8_t)(x_position + 1u);
			OBJECT(object)->animation = x_position;
			OBJECT(object)->animation_flags = 0u;
		}
		else
		{
			find_nearby_sprite_frame(object, p_y_position, &carry);
			if (carry)
			{
				OBJECT(object)->action = 2u;
				OBJECT(object)->step = 0u;
			}
		}
	}
	*p_x_position = x_position;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Reads the global group index to compute a randomised spacing and offset, sets the object's slide
   state, and writes the results back. */
void initialise_object_group(uint32_t object, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint16_t d6 = 0, difficulty_index = 0;
	uint32_t spacing = 0, wait = 0;

	difficulty_index = difficulty_rank;
	if (difficulty_index >= 8u)
		difficulty_index = 7u;
	difficulty_index &= 7u;
	wait = difficulty_index;
	difficulty_index = (uint8_t)((uint32_t)difficulty_index << 1);
	difficulty_index = (uint8_t)(difficulty_index - 0x14u);
	fetch_x_offset_0_7 = (uint8_t)(0u - difficulty_index);
	wait = (uint8_t)(wait << 3);
	wait = (uint8_t)(wait - 0x60u);
	wait = (uint8_t)(0u - wait);
	d6 = (uint16_t)fetch_x_offset_0_7;
	randomise_group_spacing(d6, &spacing, &wait);
	OBJECT(object)->wait = wait;
	OBJECT(object)->action = 3u;
	OBJECT(object)->step = 0u;
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | d6;
}

/* Decrements the slide timer by one each frame while it is above zero. */
void decrement_slide_timer(uint32_t player)
{
	if (OBJECT(player)->wait != 0u)
		OBJECT(player)->wait--;
}

/* Updates the object's position in reverse: initialises the group spacing when inactive, otherwise finds
   a nearby sprite slot and resets the facing and clears the slide flag when none is found. */
void update_object_group_reverse(uint32_t object, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_spacing, uint32_t *p_group_offset)
{
	uint32_t spacing = *p_spacing;
	uint32_t group_offset = *p_group_offset;
	uint32_t slot_found = 0;

	if (OBJECT(object)->wait == 0u)
		initialise_object_group(object, &spacing, &group_offset);
	else
	{
		find_closest_sprite_slot(object, p_x_position, p_y_position, &slot_found);
		if (slot_found == 0u)
		{
			OBJECT(object + 0x80u)->combat &= 0x3Fu;
			OBJECT(object)->animation = 2u;
			OBJECT(object)->animation_flags = 0u;
			OBJECT(object)->step--;
		}
	}
	*p_spacing = (*p_spacing & 0xFFFF0000u) | (spacing & 0xFFFFu);
	*p_group_offset = (*p_group_offset & 0xFFFF0000u) | (group_offset & 0xFFFFu);
}

/* Processes the player's slide state, transitioning between phases: ending the slide, calculating
   direction, or resetting. */
uint32_t process_slide_phases(uint32_t speed, uint32_t player)
{
	decrement_slide_timer(player);
	switch ((uint32_t)(int8_t)OBJECT(player)->step)
	{
	case 0:
		player_end_slide(player);
		return speed;
	case 1:
		return player_slide_direction(speed, player);
	case 2:
		player_reset_slide(player);
		return speed;
	}
	unreachable();
}

/* Ends the slide by incrementing the slide counter and setting the animation frame and state for
   standing up. */
void player_end_slide(uint32_t player)
{
	OBJECT(player)->step++;
	OBJECT(player)->animation = 6u;
	OBJECT(player)->animation_flags = 0u;
}

/* Returns the slide speed (reversed if the player faces left) and clears the slide flags on the player. */
uint32_t player_slide_direction(uint32_t speed, uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return speed;
	speed = 1u;
	probe_x_8_15 = 1u;
	if (OBJECT(player)->mirrored != 0u)
	{
		speed = (uint16_t)(0u - speed);
		probe_x_8_15 = speed;
	}
	OBJECT(player)->x += speed;
	OBJECT(player)->animation_flags &= ~4u;
	OBJECT(player + 0x80u)->animation_flags &= ~4u;
	OBJECT(player + 0x100u)->animation_flags &= ~4u;
	OBJECT(player + 0x180u)->animation_flags &= ~4u;
	OBJECT(player)->step++;
	return speed;
}

/* Resets the slide state by clearing the slide timer and setting the animation frame and state when the
   slide flag is set. */
void player_reset_slide(uint32_t player)
{
	if ((OBJECT(player)->animation_flags & 4u) == 0u)
		return;
	OBJECT(player)->action = 1u;
	OBJECT(player)->step = 0u;
	OBJECT(player)->animation = 2u;
	OBJECT(player)->animation_flags = 0u;
}

/* Dispatches the entity's state from the byte at offset 0x73, calling the matching update routine and
   passing back the modified angle and facing offset. */
void dispatch_rider_phase_state(uint32_t entity, uint32_t *p_speed_x, uint32_t *p_frame_offset, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_angle, uint32_t *p_facing_offset)
{
	uint32_t angle = *p_angle;
	uint32_t facing_offset = *p_facing_offset;
	uint16_t phase_offset = 0;

	phase_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(entity)->step << 2);
	switch ((uint32_t)(int16_t)phase_offset)
	{
	case 0:
		update_brother_sprite_speeds(phase_offset, entity, p_speed_x, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 4:
		calculate_object_approach(entity, p_speed_x, p_frame_offset, p_screen_x, p_screen_y, &angle, &facing_offset);
		break;
	case 8:
		player_slide_save_position(entity);
		break;
	case 12:
		check_slide_height(entity);
		break;
	case 16:
		update_enemy_aim_and_clamp_y(entity, &angle, &facing_offset);
		break;
	case 20:
		enemy_enter_jump_state(entity);
		break;
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (angle & 0xFFFFu);
	*p_facing_offset = (*p_facing_offset & 0xFFFF0000u) | (facing_offset & 0xFFFFu);
}

/* Computes the brothers' sprite speeds for four slots and advances the sub-state by one. */
void update_brother_sprite_speeds(uint32_t speed_x, uint32_t brother, uint32_t *p_screen_x, uint32_t *p_screen_y, uint32_t *p_speed_flag, uint32_t *p_speed_x_low, uint32_t *p_speed_y)
{
	uint32_t speed_x_low = *p_speed_x_low;
	uint32_t speed_y = *p_speed_y;
	uint32_t ignored = 0;

	compute_entity_sprite_speeds(brother, p_screen_x, p_screen_y, p_speed_flag, &speed_x_low, &speed_y, &speed_x, &ignored);
	OBJECT(brother)->step++;
	*p_speed_x_low = (*p_speed_x_low & 0xFFFF0000u) | (speed_x_low & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* When the rider's state is 1, checks the tile ahead with a simple fetch and transitions to state 2 or 3
   on solid terrain. */
void check_simple_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t screen_offset = 0;
	uint32_t tile_index = 0;

	if (OBJECT(rider)->animation == 1u)
	{
		*p_scroll_flags = 0u;
		probe_x_8_15 = 0u;
		tile_index = 0u;
		screen_offset = 0u;
		find_nearest_active_sprite((uint16_t)tile_index, screen_offset, rider, p_tile_number, p_y_distance, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
		if (carry && (uint8_t)*p_tile_number != 0xBu)
		{
			OBJECT(rider)->combat &= 0x7Fu;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			return;
		}
		fetch_scroll_line_simple((uint8_t)*p_scroll_flags, screen_offset, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &tile_index, p_tile_data_table, &carry);
		if (carry)
		{
			if ((uint8_t)*p_tile_number == 4u)
			{
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 3u;
				OBJECT(rider)->animation_flags = 0u;
			}
			else if ((uint8_t)*p_tile_number != 3u)
			{
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 2u;
				OBJECT(rider)->animation_flags = 0u;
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

	OBJECT(object)->animations = 0x45518u;
	OBJECT(object)->animation = 1u;
	OBJECT(object)->draw_order = 0x40u;
	OBJECT(object)->state++;
	OBJECT(object)->timer = 0x1Au;
	OBJECT(object)->flags = (uint8_t)(start_values_044a2e >> 8u);
	OBJECT(object)->contact_mask = (uint8_t)start_values_044a2e;
	OBJECT(object)->rest_y = rom_044A30;
	OBJECT(object)->attack = rom_044A32;
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* When the rider's state is 1 and within the height range, checks the tile with a full map layer fetch
   and transitions to state 2, 3, or 5 on solid terrain. */
void check_full_rider_transition(uint32_t rider, uint32_t *p_scroll_flags, uint32_t *p_map_base, uint32_t *p_tile_number, uint32_t *p_tile_index, uint32_t *p_y_distance, uint32_t *p_tile_data_table)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t angle = 0;
	uint32_t collision_x = 0, collision_y = 0;

	if (OBJECT(rider)->animation != 1u)
		return;
	angle = OBJECT(rider)->angle;
	if (angle <= 0x47u || angle >= 0xB8u || OBJECT(rider)->y >= 0x80u)
	{
		*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
		return;
	}
	*p_scroll_flags = 0u;
	probe_x_8_15 = 0u;
	collision_x = (uint16_t)OBJECT(rider)->box_offset_x;
	fetch_x_offset_0_7 = collision_x;
	collision_y = (uint16_t)OBJECT(rider)->box_offset_y;
	collision_x = (collision_x & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_nearest_active_sprite((uint16_t)collision_x, (uint16_t)collision_y, rider, p_tile_number, p_y_distance, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_tile_number == 0xAu || (uint8_t)*p_tile_number == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_scroll_flags, rider, p_map_base, p_tile_number, p_tile_index, p_y_distance, &collision_x, &collision_y, p_tile_data_table, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_y_distance = update_sprite_facing_timer(*p_y_distance, rider);
			return;
		}
		if ((uint8_t)*p_tile_number != 4u)
		{
			if ((uint8_t)*p_tile_number == 3u)
			{
				OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
				OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
				OBJECT(rider)->combat &= 0x7Fu;
				OBJECT(rider)->animation = 5u;
				OBJECT(rider)->animation_flags = 0u;
				return;
			}
			OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
			OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
			OBJECT(rider)->combat &= 0x7Fu;
			OBJECT(rider)->animation = 2u;
			OBJECT(rider)->animation_flags = 0u;
			return;
		}
		OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
		OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
		OBJECT(rider)->combat &= 0x7Fu;
		OBJECT(rider)->animation = 3u;
		OBJECT(rider)->animation_flags = 0u;
		return;
	}
	OBJECT(rider)->x += OBJECT(rider)->box_offset_x;
	OBJECT(rider)->y += OBJECT(rider)->box_offset_y;
	OBJECT(rider)->combat &= 0x7Fu;
	OBJECT(rider)->animation = 2u;
	OBJECT(rider)->animation_flags = 0u;
}

/* Counts down the sprite's facing timer and, when it expires, nudges the facing angle toward a target
   and updates the sprite's direction. */
uint32_t update_sprite_facing_timer(uint32_t speed, uint32_t sprite)
{
	uint8_t angle = 0, facing_step = 0;
	uint32_t ignored = 0;
	uint8_t timer = 0;

	timer = OBJECT(sprite)->timer;
	OBJECT(sprite)->timer = timer - 1u;
	if (timer == 1u)
	{
		angle = OBJECT(sprite)->angle;
		probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFFu) | angle;
		if (angle == 0x80u)
			return speed;
		facing_step = 1u;
		if ((int8_t)angle < 0)
			facing_step = (uint8_t)(0u - facing_step);
		angle += facing_step;
		if (((angle + 8u) & 0xF0u) != ((OBJECT(sprite)->angle + 8u) & 0xF0u))
			OBJECT(sprite)->animation_flags = 0u;
		OBJECT(sprite)->angle = angle;
		set_sprite_direction_from_speed(sprite, &speed, &ignored);
		OBJECT(sprite)->timer = 2u;
		if (OBJECT(sprite)->kind == 4u)
			OBJECT(sprite)->timer = 1u;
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

	OBJECT(sprite)->animations = 0x4553Cu;
	OBJECT(sprite)->animation = 1u;
	OBJECT(sprite)->draw_order = 0x40u;
	OBJECT(sprite)->state++;
	OBJECT(sprite)->timer = 0x1Au;
	if (OBJECT(sprite)->kind == 4u)
		OBJECT(sprite)->timer = 1u;
	OBJECT(sprite)->flags = (uint8_t)(data_044d3a >> 8u);
	OBJECT(sprite)->contact_mask = (uint8_t)data_044d3a;
	OBJECT(sprite)->rest_y = rom_044D3C;
	OBJECT(sprite)->attack = rom_044D3E;
	sound_byte = 0x51u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Moves the projectile along its speed, checks for a nearby active sprite or a map hit, and transitions
   it to a new state or spawns a child wave. */
void update_projectile_flight(uint32_t projectile, uint32_t *p_sub_state, uint32_t *p_tile_number, uint32_t *p_target_tile, uint32_t *p_y_distance, uint32_t *p_facing_timer, uint32_t *p_target_slot)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t angle = 0;
	uint16_t box_offset_y = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, table_address = 0, velocity_x = 0, velocity_y = 0;
	uint16_t y = 0;

	if (OBJECT(projectile)->animation != 1u)
		return;
	angle = OBJECT(projectile)->angle;
	if (angle <= 0x47u || angle >= 0xB8u || OBJECT(projectile)->y >= 0x80u)
	{
		*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
		return;
	}
	*p_sub_state = 0u;
	probe_x_8_15 = 0u;
	velocity_x = (uint16_t)OBJECT(projectile)->box_offset_x;
	fetch_x_offset_0_7 = velocity_x;
	velocity_y = (uint16_t)OBJECT(projectile)->box_offset_y;
	velocity_x = (velocity_x & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
	find_nearest_active_sprite((uint16_t)velocity_x, (uint16_t)velocity_y, projectile, p_target_tile, p_facing_timer, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_target_tile == 0xAu || (uint8_t)*p_target_tile == 3u)
	{
		fetch_scroll_line_full_map_layer(*p_sub_state, projectile, p_tile_number, p_target_tile, p_y_distance, p_facing_timer, &velocity_x, &velocity_y, p_target_slot, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_facing_timer = update_sprite_facing_timer(*p_facing_timer, projectile);
			return;
		}
		if ((uint8_t)*p_target_tile == 4u)
		{
			OBJECT(projectile)->x += OBJECT(projectile)->box_offset_x;
			OBJECT(projectile)->y += OBJECT(projectile)->box_offset_y;
			OBJECT(projectile)->combat &= 0x7Fu;
			OBJECT(projectile)->animation = 3u;
			OBJECT(projectile)->animation_flags = 0u;
			return;
		}
		d6 = (uint16_t)OBJECT(projectile)->box_offset_x;
		OBJECT(projectile)->x += d6;
		box_offset_y = (uint16_t)OBJECT(projectile)->box_offset_y;
		y = OBJECT(projectile)->y;
		carry = (uint16_t)(y + box_offset_y) < y;
		extend = carry;
		OBJECT(projectile)->y = y + box_offset_y;
		OBJECT(projectile)->combat &= 0x7Fu;
		OBJECT(projectile)->animation = 2u;
		OBJECT(projectile)->animation_flags = 0u;
		table_address = child_script_044de4_ADDRESS;
		initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &d6, &ignored, &ignored_2, p_target_slot, &extend);
		return;
	}
	d6 = (uint16_t)OBJECT(projectile)->box_offset_x;
	OBJECT(projectile)->x += d6;
	box_offset_y = (uint16_t)OBJECT(projectile)->box_offset_y;
	y = OBJECT(projectile)->y;
	carry = (uint16_t)(y + box_offset_y) < y;
	extend = carry;
	OBJECT(projectile)->y = y + box_offset_y;
	OBJECT(projectile)->combat &= 0x7Fu;
	OBJECT(projectile)->animation = 2u;
	OBJECT(projectile)->animation_flags = 0u;
	table_address = child_script_044de4_ADDRESS;
	initialise_wave_batch(projectile, table_address, p_sub_state, p_target_tile, p_y_distance, p_facing_timer, &d6, &ignored, &ignored_2, p_target_slot, &extend);
}

/* Reads the object's state byte and dispatches to the matching rider, mounted enemy, or horse handler,
   passing the position and collision pointers through. */
void dispatch_rider_physics_state(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t tile_number_low = 0;

	x_position = (x_position & ~0xFFFFu) | box_0459d6;
	probe_x_8_15 = x_position;
	probe_y_0_15 = rom_0459D8;
	tile_number_low = rom_0459DA;
	second_probe_x_0_15 = tile_number_low;
	tile_number = (tile_number & ~0xFFFFu) | rom_0459DC;
	probe_tile_number_8_15 = tile_number;
	if ((int8_t)OBJECT(object)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - tile_number_low);
	switch (OBJECT(object)->action)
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
	uint32_t left_caller = 0, random_seed = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, object, &collision_tile, p_y_distance, &y_position, &random_seed, p_target_slot);
		if (OBJECT(object)->step != 0u)
		{
			y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				y_position = (uint16_t)second_probe_x_0_15;
				fetch_x_offset_0_7 = y_position;
				y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
				check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry == 0u)
					set_object_state_six(object);
				else if ((uint8_t)probe_tile_kind_0_15 != 3u)
				{
					y_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					fetch_x_offset_0_7 = y_position;
					y_position_3 = (uint16_t)probe_y_0_15;
					check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
					probe_tile_kind_0_15 = collision_tile;
					if (carry == 0u)
						reset_object_script_state(object);
					else
					{
						switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
						{
						case 5:
							reset_object_script_state(object);
							break;
						case 3:
							x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
							x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
							y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
							tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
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
					OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
					x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
					y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
					check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, &collision_tile, p_y_distance, &y_position, p_target_slot);
				}
			}
			else
			{
				OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				set_object_state_seventeen(object);
			}
		}
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->animation = 0u;
			OBJECT(object)->animation_flags = 0u;
			random_seed = generate_random_seed(random_seed);
			OBJECT(object)->wait = ((uint8_t)random_seed >> 4) + 1u;
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the object to a fresh state by setting the state byte to seven and zeroing the script cursor,
   delay counter, and associated timers. */
void reset_object_script_state(uint32_t object)
{
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 6 and clears its sub-state and four speed or position fields to zero. */
void set_object_state_six(uint32_t object)
{
	OBJECT(object)->action = 6u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks the tile surface under a rider object at two positions and transitions it to landing, falling,
   or walking state based on the collision result. */
void check_rider_landing_surface(uint16_t x_low, uint16_t x_high, uint16_t y_low, uint32_t y_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_tile_line, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = y_low;
	fetch_x_offset_0_7 = x_position;
	y_position = (uint16_t)(y_high + 0x48u);
	probe_tile_number_8_15 = y_high;
	check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(object)->action = 5u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		x_position = (uint16_t)x_low;
		fetch_x_offset_0_7 = x_position;
		y_position = x_high;
		probe_tile_number_8_15 = y_high;
		check_sprite_collision(y_high, object, 0u, p_tile_result, p_tile_line, &x_position, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_result;
		if (carry == 0u)
			reset_object_script_state(object);
		else if ((probe_tile_kind_0_15 & 0x200u) != 0u)
		{
			OBJECT(object)->action = 8u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
		else if ((probe_tile_kind_0_15 & 0x400u) != 0u)
		{
			OBJECT(object)->action = 9u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
		}
		else
		{
			angle = (uint8_t)(0u - OBJECT(object)->angle);
			OBJECT(object)->angle = angle;
			OBJECT(object + 0x80u)->angle = angle;
			OBJECT(object + 0x100u)->angle = angle;
			OBJECT(object)->action = 1u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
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
			OBJECT(object)->action = 9u;
			OBJECT(object)->step = 0u;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			return;
		}
		OBJECT(object)->action = 5u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		return;
	}
	OBJECT(object)->action = 8u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 4 when facing left or 3 when facing right, and clears its sub-state and
   speed fields. */
void set_object_state_facing_right(uint32_t object)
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

/* Sets the object's state to 3 when facing left or 4 when facing right, the inverse of the facing-right
   state setter. */
void set_object_state_facing_left(uint32_t object)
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

/* Sets the object's state to 2 and clears its sub-state and speed fields to zero. */
void set_object_state_two(uint32_t object)
{
	OBJECT(object)->action = 2u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state to 17 and clears its sub-state and speed fields to zero. */
void set_object_state_seventeen(uint32_t object)
{
	OBJECT(object)->action = 0x11u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Clears the object's four 16-bit fields and the byte at offset 0x73 to zero. */
void clear_object_data(void)
{
}

/* Sets the object's state byte to 1 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_one(uint32_t object)
{
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state byte to 38 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_38(uint32_t object)
{
	OBJECT(object)->action = 0x26u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state byte to 18 and clears its four 16-bit fields and the byte at offset 0x73 to
   zero. */
void set_object_state_18(uint32_t object)
{
	OBJECT(object)->action = 0x12u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks the map and sprite surfaces under a rider, then sets the rider's state to land, walk, fall, or
   carry based on the collision tile type. */
void check_rider_mounting_surface(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t tile_kind_shifted = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_result_x_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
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
		*p_result_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_result_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		set_object_state_six(object);
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_y_distance, p_result_x_position, p_target_slot);
		return;
	}
	*p_result_x_position = (*p_result_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_result_x_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	tile_kind_shifted = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)tile_kind_shifted)
	{
	case 20:
		set_object_state_six(object);
		return;
	case 12:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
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
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		*p_result_x_position = enemy_group_window_check((uint16_t)*p_collision_tile, *p_result_x_position, tile_kind_shifted, object);
		return;
	}
}

/* Checks whether the enemy group is inside a window; if so, rolls random state to decide whether to
   enter a special action state or fall back to window facing. */
uint32_t enemy_group_window_check(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | (uint8_t)(OBJECT(group)->x_fixed >> 16u);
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
		OBJECT(group)->action = 8u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	if (stage_number == 2u && timed_spawns_halted != 0u)
	{
		if ((flags & 0x200u) == 0u)
			return update_group_window_facing(x_position, group);
		OBJECT(group)->action = 8u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	OBJECT(group)->action = 9u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Checks whether the group object is inside a window, counts down its window timer, and sets its facing
   direction and animation state accordingly. */
uint32_t update_group_window_facing(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint8_t angle = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window == 0u || boss_active != 0u)
	{
		if (boss_active != 0u || timed_spawns_halted == 0u)
			return x_position;
		angle = 0x40u;
		if (OBJECT(group_object)->x >= 0x50u)
		{
			angle = 0xC0u;
			if (OBJECT(group_object)->x >= 0x1B0u)
			{
				if (angle == OBJECT(group_object)->angle)
					return x_position;
				OBJECT(group_object)->angle = angle;
				OBJECT(group_object + 0x80u)->angle = angle;
				OBJECT(group_object + 0x100u)->angle = angle;
				OBJECT(group_object)->action = 1u;
				OBJECT(group_object)->step = 0u;
				OBJECT(group_object)->x_acceleration = 0;
				OBJECT(group_object)->x_speed = 0;
				OBJECT(group_object)->y_acceleration = 0;
				OBJECT(group_object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(group_object)->angle)
			return x_position;
		OBJECT(group_object)->angle = angle;
		OBJECT(group_object + 0x80u)->angle = angle;
		OBJECT(group_object + 0x100u)->angle = angle;
		OBJECT(group_object)->action = 1u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	if (OBJECT(group_object)->wait == 0u)
	{
		OBJECT(group_object)->action = 0x18u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	wait = OBJECT(group_object)->wait;
	OBJECT(group_object)->wait = wait - 1u;
	if (wait != 1u)
	{
		if (boss_active != 0u || timed_spawns_halted == 0u)
			return x_position;
		angle = 0x40u;
		if (OBJECT(group_object)->x >= 0x50u)
		{
			angle = 0xC0u;
			if (OBJECT(group_object)->x >= 0x1B0u)
			{
				if (angle == OBJECT(group_object)->angle)
					return x_position;
				OBJECT(group_object)->angle = angle;
				OBJECT(group_object + 0x80u)->angle = angle;
				OBJECT(group_object + 0x100u)->angle = angle;
				OBJECT(group_object)->action = 1u;
				OBJECT(group_object)->step = 0u;
				OBJECT(group_object)->x_acceleration = 0;
				OBJECT(group_object)->x_speed = 0;
				OBJECT(group_object)->y_acceleration = 0;
				OBJECT(group_object)->y_speed = 0;
				return x_position;
			}
			return x_position;
		}
		if (angle == OBJECT(group_object)->angle)
			return x_position;
		OBJECT(group_object)->angle = angle;
		OBJECT(group_object + 0x80u)->angle = angle;
		OBJECT(group_object + 0x100u)->angle = angle;
		OBJECT(group_object)->action = 1u;
		OBJECT(group_object)->step = 0u;
		OBJECT(group_object)->x_acceleration = 0;
		OBJECT(group_object)->x_speed = 0;
		OBJECT(group_object)->y_acceleration = 0;
		OBJECT(group_object)->y_speed = 0;
		return x_position;
	}
	OBJECT(group_object)->action = 0x18u;
	OBJECT(group_object)->step = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->x_speed = 0;
	OBJECT(group_object)->y_acceleration = 0;
	OBJECT(group_object)->y_speed = 0;
	return x_position;
}

/* Checks map and sprite collisions for a rider object, landing on the surface or bouncing off walls and
   obstacles, and sets the object's state and direction accordingly. */
void check_rider_map_sprite_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint16_t tile_kind_offset = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (OBJECT(object)->step == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 2u;
		OBJECT(object)->animation_flags = 0u;
		*p_tile_line = (*p_tile_line & ~0xFFu) | OBJECT(object)->angle;
		object_2 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object_2)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_tile_line, (uint16_t)*p_y_distance, object_2);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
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
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
		{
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
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_line;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		if ((probe_tile_kind_0_15 & 0x200u) == 0u)
		{
			if ((probe_tile_kind_0_15 & 0x400u) != 0u)
			{
				OBJECT(object)->action = 9u;
				OBJECT(object)->step = 0u;
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->x_speed = 0;
				OBJECT(object)->y_acceleration = 0;
				OBJECT(object)->y_speed = 0;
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
		OBJECT(object)->action = 0x17u;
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
	check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	*p_tile_line = (*p_tile_line & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_tile_line, object, *p_target_slot);
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	tile_kind_offset = (uint16_t)((uint32_t)(int8_t)probe_tile_kind_0_15 << 2);
	switch ((uint32_t)(int16_t)tile_kind_offset)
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
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		set_object_state_from_flags((uint16_t)*p_tile_line, object);
		return;
	case 16:
		*p_tile_line = (*p_tile_line & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
		*p_y_position = enemy_group_window_check_alt((uint16_t)*p_tile_line, *p_y_position, tile_kind_offset, object);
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
			OBJECT(object)->action = 9u;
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
	OBJECT(object)->action = 0x17u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Similar to the window check but sets a different action state on the enemy group when the random roll
   selects the special action path. */
uint32_t enemy_group_window_check_alt(uint16_t flags, uint32_t x_position, uint32_t timer, uint32_t group)
{
	timer = (timer & ~0xFFu) | (uint8_t)(OBJECT(group)->x_fixed >> 16u);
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
		OBJECT(group)->action = 0x17u;
		OBJECT(group)->step = 0u;
		OBJECT(group)->x_acceleration = 0;
		OBJECT(group)->x_speed = 0;
		OBJECT(group)->y_acceleration = 0;
		OBJECT(group)->y_speed = 0;
		return x_position;
	}
	if ((flags & 0x400u) == 0u)
		return update_group_window_facing(x_position, group);
	OBJECT(group)->action = 9u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Checks the map and sprites under a rider for a landing surface, transitions to the appropriate state,
   or resets the script when no surface is found. */
void rider_check_landing_target(uint16_t x_position, uint32_t y_position, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_probe_y = 0, x_high = 0, y_low = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position_2, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 3u;
		OBJECT(object)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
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
	y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, y_position, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_x_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(y_position, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	OBJECT(object)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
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
	if ((int8_t)OBJECT(group)->angle >= 0)
		return refresh_group_window_facing(x_position, group);
	OBJECT(group)->action = 4u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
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
	if ((int8_t)OBJECT(group)->angle < 0)
		return refresh_group_window_facing(x_position, group);
	OBJECT(group)->action = 4u;
	OBJECT(group)->step = 0u;
	OBJECT(group)->x_acceleration = 0;
	OBJECT(group)->x_speed = 0;
	OBJECT(group)->y_acceleration = 0;
	OBJECT(group)->y_speed = 0;
	return x_position;
}

/* Checks map and sprite collisions for a rider, updates animations, and transitions the object's state
   based on the collision tile type. */
void check_rider_map_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_probe_y = 0, x_high = 0, y_low = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, &ignored_2, &ignored);
	if (OBJECT(object)->step == 0u)
	{
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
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
		*p_updated_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, object_2);
		return;
	}
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_updated_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_landing_surface(x_position, x_high, y_low, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
	*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_updated_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		*p_updated_position = (*p_updated_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_updated_position;
		y_position_2 = adjusted_probe_y;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			reset_object_script_state(object);
			return;
		}
		OBJECT(object)->y -= 8u;
	}
	OBJECT(object)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 5:
		reset_object_script_state(object);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		x_high = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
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
	if ((int8_t)OBJECT(enemy)->angle < 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	return speed_data;
}

/* Stops the enemy facing right by clearing its state and animation fields, or refreshes its facing if it
   is not facing right. */
uint32_t stop_facing_right_window_enemy(uint32_t speed_data, uint32_t enemy)
{
	if ((int8_t)OBJECT(enemy)->angle >= 0)
		return refresh_group_window_facing_alias(speed_data, enemy);
	OBJECT(enemy)->action = 3u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		tile_high = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_rider_direction_hit(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		tile_high = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_group_window_response(x_position, distance, tile_high, tile_number, object, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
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
	uint32_t collision_angle_offset = 0, object_2 = 0, y_position = 0;

	tile_high_result = (tile_high_result & ~0xFFFFu) | (uint16_t)tile_low;
	fetch_x_offset_0_7 = tile_high_result;
	y_position = distance;
	probe_tile_number_8_15 = screen_x;
	check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 5u;
		OBJECT(object)->animation_flags = 0u;
		collision_angle_offset = tile_high;
		fetch_x_offset_0_7 = collision_angle_offset;
		y_position = (uint16_t)(screen_x + 0x28u);
		check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &collision_angle_offset, &y_position, p_target_slot, &carry, &extend);
		if (carry)
		{
			tile_result = (tile_result & ~0xFFu) | 8u;
			if ((int8_t)OBJECT(object)->angle < 0)
				tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			distance_result = (distance_result & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = distance_result;
			object_2 = object;
			tile_high_result = set_sprite_direction_vector((uint8_t)tile_result, (uint16_t)distance_result, object_2);
		}
		else
		{
			tile_result = (tile_result & ~0xFFu) | 8u;
			if ((int8_t)OBJECT(object)->angle < 0)
				tile_result = (tile_result & ~0xFFu) | (uint8_t)(0u - tile_result);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			distance_result = (distance_result & ~0xFFFFu) | 0x540u;
			ground_distance_0_7 = distance_result;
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
	if (carry && OBJECT(object)->wait != 0u)
		OBJECT(object)->wait--;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		tile_high_result = (uint16_t)tile_low;
		fetch_x_offset_0_7 = tile_high_result;
		y_position = 0x25u;
		probe_tile_number_8_15 = screen_x;
		check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = tile_result;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			tile_high_result = tile_high;
			fetch_x_offset_0_7 = tile_high_result;
			y_position = (uint16_t)screen_x;
			probe_tile_number_8_15 = screen_x;
			check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = tile_result;
			if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
				OBJECT(object)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
			{
				tile_high_result = (uint16_t)tile_low;
				fetch_x_offset_0_7 = tile_high_result;
				y_position = distance;
				probe_tile_number_8_15 = screen_x;
				check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = tile_result;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 3u)
					{
						OBJECT(object)->y += (distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->step++;
						OBJECT(object + 0x100u)->flags |= 0x40u;
					}
					else
					{
						stack = (distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						tile_high_result = (uint16_t)tile_low;
						fetch_x_offset_0_7 = tile_high_result;
						y_position = (uint16_t)(distance - 8u);
						probe_tile_number_8_15 = screen_x;
						check_sprite_collision(screen_x, object, 0u, &tile_result, &distance_result, &tile_high_result, &y_position, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = tile_result;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							distance_result = (distance_result & ~0xFFFFu) | stack;
							ground_distance_0_7 = distance_result;
							OBJECT(object)->y += (distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->step++;
							OBJECT(object + 0x100u)->flags |= 0x40u;
						}
						else
						{
							distance_result = (distance_result & ~0xFFFFu) | stack;
							ground_distance_0_7 = distance_result;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			OBJECT(object)->y += (distance_result & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			set_object_state_seventeen(object);
		}
	}
	*p_tile_result = tile_result;
	*p_distance_result = distance_result;
	*p_tile_high_result = (*p_tile_high_result & 0xFFFF0000u) | (tile_high_result & 0xFFFFu);
}

/* Sets the object's state byte to 32, sets a word field to 16, applies several bit-masking operations on
   its flags and colours, and clears its four 16-bit fields and the byte at offset 0x73. */
void set_object_state_32(uint32_t object)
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

/* Checks a sprite collision for the object and, on a hit, advances its timer and sets its state by the
   collision tile's low byte, resetting the script state on a miss. */
void check_collision_set_state(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position = 0, y_position = 0;

	x_position = (uint16_t)angle;
	fetch_x_offset_0_7 = x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (x_position & 0xFFFFu);
}

/* Sets the object's state byte to 14 and clears its timer, animation counter and speed fields. */
void set_object_state_e(uint32_t object)
{
	OBJECT(object)->action = 0xEu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Sets the object's state byte to 15 and clears its timer, animation counter and speed fields. */
void set_object_state_f(uint32_t object)
{
	OBJECT(object)->action = 0xFu;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks rider map direction, then dispatches on the object's sub-state to check knock-back collision,
   window collision, or sprite collision. */
void rider_map_knock_move(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_collision_knock_back(x_position, speed, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		move_and_check_window_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		move_and_check_sprite_collision(x_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the object and on a hit launches it backwards at speed 100 in the
   collision direction, mirroring the angle when the object faces left. */
void check_collision_knock_back(uint16_t angle, uint16_t speed, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t object_2 = 0, y_position = 0;

	x_position = (x_position & ~0xFFFFu) | (uint16_t)angle;
	fetch_x_offset_0_7 = x_position;
	y_position = speed;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x16u;
		OBJECT(object)->animation_flags = 0u;
		collision_tile = (collision_tile & ~0xFFu) | 8u;
		if ((int8_t)OBJECT(object)->angle < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		ground_distance_0_7 = y_distance;
		object_2 = object;
		x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_x_position = x_position;
}

/* Moves the object by its velocity, then tests whether it is inside a window region and runs sprite
   collision checks to advance its state. */
void move_and_check_window_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_tile_result, uint32_t *p_distance_result, uint32_t *p_tile_high_result, uint32_t *p_target_slot)
{
	uint32_t tile_high_result = *p_tile_high_result;
	uint16_t distance = 0, tile_high_2 = 0;

	advance_position_from_speed_table(object);
	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	distance = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	tile_high_2 = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
	tile_high = (tile_high & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
	check_group_window_response(tile_low, distance, tile_high_2, tile_high, object, p_tile_result, p_distance_result, &tile_high_result, p_target_slot);
	*p_tile_high_result = (*p_tile_high_result & 0xFFFF0000u) | (tile_high_result & 0xFFFFu);
}

/* Adds the object's velocity values from a speed table to its position, choosing one table or another
   based on a direction flag. */
void advance_position_from_speed_table(uint32_t object)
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

/* Checks a sprite collision for the object using the tile bounds and advances its timer and state on a
   hit or resets the script state on a miss. */
void move_and_check_sprite_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint16_t speed = 0;
	uint32_t updated_x_position = 0;

	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_set_state(tile_low, speed, tile_high, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	*p_x_position = (*p_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks rider map direction, then dispatches on the object's sub-state to check aimed knock-back,
   ground ahead, or front collision. */
void rider_aimed_knock_ground(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t alternate_angle = 0, center_x_offset = 0, right_x_offset = 0, speed = 0, y_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		speed = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		alternate_angle = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_collision_aimed_knock(x_position, speed, alternate_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		right_x_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		center_x_offset = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_enemy_ground_ahead(x_position, right_x_offset, center_x_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_offset = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_enemy_front_collision(x_position, y_offset, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the object and on a hit either launches it backwards or, in a specific
   screen region, re-checks at an alternate angle to pick the knock-back direction. */
void check_collision_aimed_knock(uint16_t angle, uint16_t speed, uint16_t alternate_angle, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t x_position = *p_x_position;
	uint32_t carry = 0, extend = 0;
	uint32_t alternate_angle_offset = 0, object_2 = 0, y_position = 0;

	x_position = (x_position & ~0xFFFFu) | (uint16_t)angle;
	fetch_x_offset_0_7 = x_position;
	y_position = speed;
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &x_position, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 6u;
		OBJECT(object)->animation_flags = 0u;
		if (stage_number != 4u || layer_a_progress < 0x520u || (layer_a_progress < 0x680u && layer_a_progress >= 0x5C0u))
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xCu;
			if ((int8_t)OBJECT(object)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			ground_distance_0_7 = y_distance;
			object_2 = object;
			x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
		else
		{
			alternate_angle_offset = alternate_angle;
			fetch_x_offset_0_7 = alternate_angle_offset;
			y_position = (uint16_t)(tile_number - 0x20u);
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &alternate_angle_offset, &y_position, p_target_slot, &carry, &extend);
			if (carry == 0u)
			{
				collision_tile = (collision_tile & ~0xFFu) | 0x20u;
				if ((int8_t)OBJECT(object)->angle < 0)
					collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->y_acceleration = -0x40;
				y_distance = (y_distance & ~0xFFFFu) | 0x4C0u;
				ground_distance_0_7 = y_distance;
				object_2 = object;
				x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
			else
			{
				collision_tile = (collision_tile & ~0xFFu) | 0xCu;
				if ((int8_t)OBJECT(object)->angle < 0)
					collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
				OBJECT(object)->x_acceleration = 0;
				OBJECT(object)->y_acceleration = -0x40;
				y_distance = (y_distance & ~0xFFFFu) | 0x380u;
				ground_distance_0_7 = y_distance;
				object_2 = object;
				x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_x_position = x_position;
}

/* Checks sprite collision ahead of the enemy to find safe ground, resets speed fields when no ground is
   found, and advances the object's counter on solid footing. */
void check_enemy_ground_ahead(uint16_t left_x_offset, uint16_t right_x_offset, uint16_t center_x_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t tile_line = *p_tile_line;
	uint32_t y_position = *p_y_position;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, y_position_2 = 0;
	uint16_t stack = 0;

	check_group_in_window(object, &y_position, &ignored, &carry);
	if (carry && OBJECT(object)->wait != 0u)
		OBJECT(object)->wait--;
	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if (OBJECT(object)->y_speed < 0)
	{
		y_position = (uint16_t)left_x_offset;
		fetch_x_offset_0_7 = y_position;
		y_position_2 = 0x25u;
		probe_tile_number_8_15 = map_tile_base;
		check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			y_position = center_x_offset;
			fetch_x_offset_0_7 = y_position;
			y_position_2 = (uint16_t)map_tile_base;
			probe_tile_number_8_15 = map_tile_base;
			check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
				OBJECT(object)->x_speed = 0;
			if (stage_number != 4u || (int16_t)OBJECT(object)->y >= 0x10)
			{
				y_position = (uint16_t)left_x_offset;
				fetch_x_offset_0_7 = y_position;
				y_position_2 = right_x_offset;
				probe_tile_number_8_15 = map_tile_base;
				check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
				{
					if ((uint8_t)probe_tile_kind_0_15 != 3u)
					{
						OBJECT(object)->y += (tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						OBJECT(object)->x_acceleration = 0;
						OBJECT(object)->x_speed = 0;
						OBJECT(object)->y_acceleration = 0;
						OBJECT(object)->y_speed = 0;
						OBJECT(object)->step++;
					}
					else
					{
						stack = (tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
						y_position = (uint16_t)left_x_offset;
						fetch_x_offset_0_7 = y_position;
						y_position_2 = (uint16_t)(right_x_offset - 8u);
						probe_tile_number_8_15 = map_tile_base;
						check_sprite_collision(map_tile_base, object, 0u, &collision_tile, &tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
						probe_tile_kind_0_15 = collision_tile;
						if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
						{
							tile_line = (tile_line & ~0xFFFFu) | stack;
							ground_distance_0_7 = tile_line;
							OBJECT(object)->y += (tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
							OBJECT(object)->x_acceleration = 0;
							OBJECT(object)->x_speed = 0;
							OBJECT(object)->y_acceleration = 0;
							OBJECT(object)->y_speed = 0;
							OBJECT(object)->step++;
						}
						else
						{
							tile_line = (tile_line & ~0xFFFFu) | stack;
							ground_distance_0_7 = tile_line;
						}
					}
				}
			}
			else
				set_object_state_32(object);
		}
		else
		{
			OBJECT(object)->y += (tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			set_object_state_seventeen(object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_tile_line = tile_line;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks for a sprite collision directly in front of the enemy and transitions the object to the
   appropriate state based on the collision tile type. */
void check_enemy_front_collision(uint16_t x_offset, uint16_t y_offset, uint32_t map_tile_base, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_tile_line, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = (uint16_t)x_offset;
	fetch_x_offset_0_7 = y_position;
	y_position_2 = y_offset;
	check_sprite_collision(map_tile_base, object, 0u, p_collision_tile, p_tile_line, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->y += (*p_tile_line & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Checks rider map direction, then dispatches on the object's sub-state to set left-facing, check
   landing from above, or check head collision. */
void rider_landing_head_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			init_object_facing_left(object);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_landing_from_above(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_object_head_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Increments the object's timer, sets its facing direction and animation frame, and sets its vertical
   speed to negative for a leftward launch. */
void init_object_facing_left(uint32_t object)
{
	OBJECT(object)->step++;
	OBJECT(object)->animation = 7u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->y_acceleration = -0x40;
}

/* Checks for a sprite below the object, and on landing bumps the counter, clears the fall timers, and
   sets state seventeen. */
void check_landing_from_above(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	collision_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
	{
		collision_x = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_x;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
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
		set_object_state_seventeen(object);
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for a sprite at the object's position and sets a new state based on the tile type hit, or
   resets the script if nothing is found. */
void check_object_head_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	collision_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Steps through the rider's script states zero to seven, checking collisions at each step, updating the
   sprite frame, launching upward, and checking dismount and ground landing. */
void run_rider_script_state_machine(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_script_collision_step(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 3:
		*p_direction_vector = update_group_sprite_frame(*p_direction_vector, rider);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_object_low_collision(x_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 5:
		launch_group_upward(rider, p_speed, p_direction_vector);
		return;
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_dismount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_landing_on_mount(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
		return;
	}
}

/* Checks a sprite collision for the rider object, resets the script state on a miss, or advances the
   sub-state and launches it on a hit. */
void rider_script_collision_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 8u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks a sprite collision for the rider, advances the sub-state and redirects on a hit with the right
   flag, or resets the object on a miss. */
void rider_directional_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if ((OBJECT(object)->animation_flags & 4u) == 0u)
		{
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		*p_collision_tile &= ~0xFFu;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = 0;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	OBJECT(object + 0x100u)->flags |= 0x40u;
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for a rider map collision and then a sprite collision at two vertical offsets, advancing the
   object's sub-state when one is found. */
void check_rider_landing(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(object)->step++;
			OBJECT(object)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the group's sprite frame counter and advances the animation timer when the sprite is facing
   left. */
uint32_t update_group_sprite_frame(uint32_t count, uint32_t group_object)
{
	count = update_sprite_frame_counter(count, group_object);
	if ((int8_t)(uint8_t)(OBJECT(group_object)->y_speed >> 8u) < 0)
	{
		OBJECT(group_object)->step++;
		OBJECT(group_object)->animation_flags &= ~4u;
		OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Checks for a sprite at a low offset from the object and bumps the counter or sets state seventeen on
   hit. */
void check_object_low_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position = 0;

	collision_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position = 0x18u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if ((uint8_t)probe_tile_kind_0_15 == 5u)
			set_object_state_seventeen(object);
		else
		{
			OBJECT(object)->step++;
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->animation_flags &= ~4u;
			OBJECT(object + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* If the group object has the upward-launch flag set, increments its frame counter, sets a fast upward
   speed, and computes its direction vector. */
void launch_group_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(group_object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(group_object)->step++;
	direction = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->y_acceleration = -0x40;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Checks whether the rider has fallen off the platform or collided with a surface, resetting the
   object's movement and clearing the mounted flag when landing. */
void check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(object)->draw_order = 8u;
		OBJECT(object + 0x80u)->draw_order = 8u;
		OBJECT(object + 0x100u)->draw_order = 8u;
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
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a rider ground collision and transitions the object to the appropriate state based on the
   collision tile type when the mounted flag is set. */
void check_rider_landing_on_mount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 3:
			collision_tile = (collision_tile & ~0xFF00u) | (probe_tile_kind_0_15 & 0xFF00u);
			set_object_state_from_direction((uint16_t)collision_tile, object);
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
		case 15:
			set_object_state_one(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		}
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Dispatches the rider object's phase-a sub-state to move, check collision, or animate the group. */
void dispatch_rider_phase_a(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_dismount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_landing_on_mount(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_phase_platform(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		move_rider_and_check_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		update_rider_movement_step(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		*p_animation_frame = move_and_animate_group(*p_animation_frame, object);
		return;
	case 4:
		move_and_check_low_collision(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 5:
		move_group_launching_upward(object, p_speed, p_animation_frame);
		return;
	}
}

/* Checks for a rider platform collision, resetting the object on no collision or advancing its sub-state
   and clearing the mounted flag on contact. */
void check_rider_phase_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 0x17u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Moves the rider by its current velocity and then checks for a directional collision. */
void move_rider_and_check_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_direction_vector, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	advance_position_from_speed_table(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	rider_directional_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_speed, p_direction_vector, p_target_slot);
}

/* Moves the rider by its velocity and checks for landing, merging the resulting y position back into the
   caller's value. */
void update_rider_movement_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = 0;

	advance_position_from_speed_table(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_rider_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_y_position, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Moves the group object by its current velocity and then updates its sprite animation frame. */
uint32_t move_and_animate_group(uint32_t count, uint32_t group_object)
{
	advance_position_from_speed_table(group_object);
	return update_group_sprite_frame(count, group_object);
}

/* Moves the object by its velocity, then checks for a sprite at a low offset and bumps the counter or
   sets state seventeen on hit. */
void move_and_check_low_collision(uint16_t tile_low, uint32_t tile_high, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t updated_collision_x = 0;

	advance_position_from_speed_table(object);
	tile_low = (uint16_t)((tile_low & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_object_low_collision(tile_low, tile_high, object, p_collision_tile, p_y_distance, &updated_collision_x, p_target_slot);
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (updated_collision_x & 0xFFFFu);
}

/* Moves the group object by its velocity and attempts to launch it upward, writing back the updated
   speed. */
void move_group_launching_upward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;

	advance_position_from_speed_table(group_object);
	launch_group_upward(group_object, &speed, p_direction_result);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Checks whether the rider has transitioned to a new state and dispatches to the appropriate handler
   (map-and-sprite hit, direction set, climb progress, or state switch). */
void dispatch_rider_contact_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_map_and_sprite_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_hit_and_set_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_climb_progress(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_hit_and_switch_state(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks the map and sprites at the rider's position, resets the object's script when nothing is hit, or
   advances its step and sets its animation when a collision is found. */
void check_rider_map_and_sprite_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position and when a flag is set, sets the object's direction
   vector and clears its speed fields. */
void check_rider_hit_and_set_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		reset_object_script_state(object);
		return;
	}
	OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
	{
		return;
	}
	OBJECT(object)->step++;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	y = OBJECT(object)->y;
	carry = y < 0x10u;
	extend = carry;
	OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x10u), 4u, extend, 16);
	*p_collision_tile &= ~0xFFu;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
	ground_distance_0_7 = *p_y_distance;
	object_2 = object;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
}

/* Checks the rider's vertical speed and climb progress, advancing the animation frame counter or
   checking for a map collision to advance the step counter and set the animation. */
void check_rider_climb_progress(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 5u)
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position and transitions the object to a new state based on the
   collision tile type. */
void check_rider_hit_and_switch_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map animations and ground or script collisions for a rider, advancing the collision counter on
   hit. */
void update_rider_ground_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_x = *p_collision_x;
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
			check_object_ground_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_rider_script_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Clears fall timers, checks for a sprite at the object's position, and on hit applies an offset to the
   position and resets the animation. */
void check_object_ground_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, y_position_2 = 0;

	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	collision_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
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
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for a collision at the rider's position when the script flag is set, applies the offset, and
   transitions the object to the state given by the collision result. */
void check_rider_script_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			reset_object_script_state(object);
		else
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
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
			case 15:
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map animations and ground ahead or secondary script collisions for a rider, advancing the
   collision counter on hit. */
void update_rider_ground_ahead(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t collision_x = *p_collision_x;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(object)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_ground_ahead_for_enemy(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			check_rider_secondary_collision(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x, p_target_slot);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Checks for ground ahead of an enemy using a sprite collision check, resets the enemy's script state
   when no ground is found or advances its position and animation counter when ground exists. */
void check_ground_ahead_for_enemy(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	target_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* Checks for a collision at the rider's position using the secondary script flag at offset 0x116, and
   transitions the object to the state given by the collision result. */
void check_rider_secondary_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t y_low = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(object + 0x100u)->animation_flags & 4u) != 0u)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
			reset_object_script_state(object);
		else
		{
			OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 5:
				reset_object_script_state(object);
				break;
			case 3:
				y_low = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_rider_landing_surface(x_position, y_position, y_low, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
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
			case 15:
				set_object_state_one(object);
				break;
			case 8:
				set_object_state_38(object);
				break;
			}
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Dispatches the rider object's phase-b sub-state to randomize direction, launch, or resolve landing. */
void dispatch_rider_phase_b(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t step_shifted_index = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	step_shifted_index = (uint16_t)((uint32_t)(int8_t)OBJECT(object)->step << 2);
	switch ((uint32_t)(int16_t)step_shifted_index)
	{
	case 0:
		randomize_rider_direction((uint8_t)x_position, tile_number, step_shifted_index, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		update_rider_direction_launch_check(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Generates a random seed, writes a direction value to the rider, and updates the map direction and
   step. */
void randomize_rider_direction(uint8_t x_position, uint32_t tile_number, uint32_t random_seed, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t direction_step = 0;

	random_seed = generate_random_seed(random_seed);
	OBJECT(rider)->action_time_byte = (uint16_t)((random_seed & 0x70u) + 0xC0u) >> 4;
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, &direction_step, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (direction_step & 0xFFFFu);
}

/* Updates the rider's map direction, increments the collision counter, and resets several animation and
   speed fields. */
void update_rider_map_direction_step(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_x_offset = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &collision_x_offset, p_target_slot);
	OBJECT(object)->step++;
	OBJECT(object)->animation = 0x10u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->draw_order = 4u;
	OBJECT(object + 0x80u)->draw_order = 4u;
	OBJECT(object + 0x100u)->draw_order = 4u;
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x_offset & 0xFFFFu);
}

/* Updates the rider's map direction and attempts to launch the group downward when the launch condition
   is met. */
void update_rider_direction_launch_check(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_collision_x, p_target_slot);
	if (OBJECT(object)->action_time_byte == 0u)
		launch_group_downward(object, p_speed, p_collision_x);
	else if ((uint8_t)(OBJECT(object)->x >> 4) == OBJECT(object)->action_time_byte)
		move_group_launching_downward(object, p_speed, p_collision_x);
}

/* Resets the group object's facing flags, clears its facing bit, and attempts to launch it downward. */
void move_group_launching_downward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_direction_result)
{
	uint32_t speed = *p_speed;
	uint8_t angle = 0;

	OBJECT(group_object)->action_time_byte = 0u;
	angle = 0xC0u;
	if (OBJECT(group_object)->x < 0x100u)
		angle = 0x40u;
	OBJECT(group_object)->angle = angle;
	OBJECT(group_object + 0x80u)->angle = angle;
	OBJECT(group_object + 0x100u)->angle = angle;
	OBJECT(group_object)->animation_flags &= ~4u;
	OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	launch_group_downward(group_object, &speed, p_direction_result);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* If the group object has the downward-launch flag set, clears the flag, increments its frame counter,
   sets a fast downward speed, and computes its direction vector. */
void launch_group_downward(uint32_t group_object, uint32_t *p_speed, uint32_t *p_result)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(group_object)->animation_flags & 4u) == 0u)
		return;
	OBJECT(group_object)->step++;
	OBJECT(group_object)->animation_flags &= ~4u;
	OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	OBJECT(group_object)->x_acceleration = 0;
	OBJECT(group_object)->y_acceleration = -0x40;
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	object = group_object;
	*p_result = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the rider's speed, updates map direction, and checks for ground contact to advance the
   collision counter and reset speeds on landing. */
void update_rider_speed_and_landing(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x_offset = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &collision_x_offset, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0 && OBJECT(object)->y <= 0xD0u)
	{
		collision_x_offset = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_x_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &collision_x_offset, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(object)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(object)->x_acceleration = 0;
			OBJECT(object)->x_speed = 0;
			OBJECT(object)->y_acceleration = 0;
			OBJECT(object)->y_speed = 0;
			OBJECT(object)->step++;
			OBJECT(object)->draw_order = 8u;
			OBJECT(object + 0x80u)->draw_order = 8u;
			OBJECT(object + 0x100u)->draw_order = 8u;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x_offset & 0xFFFFu);
}

/* Checks for a sprite collision at the rider's position and transitions the object to the appropriate
   state based on the collision tile type. */
void update_rider_collision_transition(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_collision_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_x = 0, ignored = 0, ignored_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_speed, &ignored, &ignored_2);
	collision_x = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_speed, &collision_x, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		reset_object_script_state(object);
	else
	{
		OBJECT(object)->y += (*p_speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 5:
			reset_object_script_state(object);
			break;
		case 8:
			set_object_state_38(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_object_state_e(object);
			break;
		case 4:
			set_object_state_f(object);
			break;
		}
	}
	*p_collision_x = (*p_collision_x & 0xFFFF0000u) | (collision_x & 0xFFFFu);
}

/* Dispatches the rider object's phase-c sub-state to force direction, launch, or resolve collision. */
void dispatch_rider_phase_c(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_speed_and_landing(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_collision_transition(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 0:
		force_rider_direction_reset((uint8_t)x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		update_rider_map_and_launch(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Forces the rider's direction field to a fixed value and updates the map direction and step. */
void force_rider_direction_reset(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t direction_step = 0;

	OBJECT(rider)->action_time_byte = 1u;
	update_rider_map_direction_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, &direction_step, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (direction_step & 0xFFFFu);
}

/* Checks the map at the rider's position for a collision and then launches the group downward. */
void update_rider_map_and_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	if (OBJECT(object)->action_time_byte == 0u)
		launch_group_downward(object, p_y_distance, p_updated_x_position);
	else
		move_group_launching_downward(object, p_y_distance, p_updated_x_position);
}

/* Steps the rider's map collision and animation, resetting the script state or advancing the group when
   a collision is found. */
void update_rider_map_animations_step(uint16_t x_position, uint32_t object, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t tile_number = *p_tile_number;
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t updated_x_position = *p_updated_x_position;
	uint32_t carry = 0, extend = 0;
	uint16_t map_y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object_2 = 0, y_position = 0;
	uint8_t wait = 0;

	map_y_position = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		probe_y_0_15 = map_y_position;
		probe_tile_number_8_15 = tile_number;
	}
	else
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		update_rider_map_animations(x_position, map_y_position, tile_number, object, &collision_tile, &y_distance, &updated_x_position, &ignored, &ignored_2);
		if (OBJECT(object)->step != 0u)
		{
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = updated_x_position;
			y_position = (uint16_t)tile_number;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 5u)
			{
				OBJECT(object)->y -= 8u;
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = updated_x_position;
				y_position = map_y_position;
				probe_tile_number_8_15 = tile_number;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry == 0u)
				{
					probe_y_0_15 = map_y_position;
					probe_tile_number_8_15 = tile_number;
					reset_object_script_state(object);
				}
				else
				{
					OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					if ((uint8_t)probe_tile_kind_0_15 != 5u)
					{
						probe_y_0_15 = map_y_position;
						probe_tile_number_8_15 = tile_number;
						reset_object_script_state(object);
					}
					else
					{
						check_group_in_window(object, &updated_x_position, &ignored, &carry);
						if (carry)
						{
							if (OBJECT(object)->wait == 0u)
							{
								OBJECT(object)->action = 0x2Bu;
								OBJECT(object)->step = 0u;
								OBJECT(object)->x_acceleration = 0;
								OBJECT(object)->x_speed = 0;
								OBJECT(object)->y_acceleration = 0;
								OBJECT(object)->y_speed = 0;
							}
							else
							{
								wait = OBJECT(object)->wait;
								OBJECT(object)->wait = wait - 1u;
								if (wait == 1u)
								{
									OBJECT(object)->action = 0x2Bu;
									OBJECT(object)->step = 0u;
									OBJECT(object)->x_acceleration = 0;
									OBJECT(object)->x_speed = 0;
									OBJECT(object)->y_acceleration = 0;
									OBJECT(object)->y_speed = 0;
								}
							}
						}
						probe_y_0_15 = map_y_position;
						probe_tile_number_8_15 = tile_number;
					}
				}
			}
		}
		else
		{
			updated_x_position = (updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = updated_x_position;
			y_position = map_y_position;
			probe_tile_number_8_15 = tile_number;
			check_sprite_collision(tile_number, object, 0u, &collision_tile, &y_distance, &updated_x_position, &y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u)
			{
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				reset_object_script_state(object);
			}
			else
			{
				OBJECT(object)->step++;
				OBJECT(object)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(object)->animation = 0x11u;
				OBJECT(object)->animation_flags = 0u;
				collision_tile = (collision_tile & ~0xFFu) | OBJECT(object)->angle;
				y_distance = (y_distance & ~0xFFFFu) | 0x100u;
				ground_distance_0_7 = y_distance;
				object_2 = object;
				probe_y_0_15 = map_y_position;
				probe_tile_number_8_15 = tile_number;
				updated_x_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
			}
		}
	}
	*p_tile_number = (*p_tile_number & 0xFFFF0000u) | (tile_number & 0xFFFFu);
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_updated_x_position = updated_x_position;
}

/* Checks for a sprite collision at the object's position and applies a positional offset from the
   colliding target when a hit is detected. */
void check_collision_apply_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint8_t sr_system, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_target_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t target_x_position = 0, y_position_2 = 0;

	target_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = target_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, p_y_distance, &target_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	if (carry)
	{
		collision_tile = (collision_tile & ~0xFFu) | (probe_tile_kind_0_15 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
	}
	*p_collision_tile = collision_tile;
	*p_target_x_position = (*p_target_x_position & 0xFFFF0000u) | (target_x_position & 0xFFFFu);
}

/* For types 11 or 12, adds a 16-bit signed offset from the source object's fields to the target object's
   position as a fixed-point value. */
void apply_offset_to_position(uint8_t type, uint32_t object, uint32_t source)
{
	uint32_t adjusted_x_fixed = 0, adjusted_y_fixed = 0;

	if ((uint8_t)type != 0xBu && (uint8_t)type != 0xCu)
		return;
	adjusted_x_fixed = OBJECT(object)->x_fixed + ((uint32_t)(int16_t)mem_read16(source + 0x40u) << 8);
	OBJECT(object)->x_fraction = adjusted_x_fixed;
	OBJECT(object)->x = adjusted_x_fixed >> 16;
	adjusted_y_fixed = OBJECT(object)->y_fixed + ((uint32_t)(int16_t)mem_read16(source + 0x42u) << 8);
	OBJECT(object)->y_fraction = adjusted_y_fixed;
	OBJECT(object)->y = adjusted_y_fixed >> 16;
}

/* If the object's flag bit is set, transitions it to state 32, clears its timer and speed fields, sets
   activation flags, and returns true. */
uint32_t enter_state_20(uint32_t object, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((OBJECT(object)->flags & 8u) == 0u)
		return left_caller;
	OBJECT(object)->action = 0x20u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->flags |= 0x40u;
	OBJECT(object + 0x80u)->flags |= 0x40u;
	OBJECT(object + 0x100u)->flags |= 0x40u;
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Clears a sprite flag and restores the visible bit when the sprite's attribute byte says so. */
void refresh_sprite_visibility(uint32_t object)
{
	OBJECT(object)->flags &= 0xDFu;
	if ((OBJECT(object)->contact_mask & 0x40u) != 0u)
		OBJECT(object)->flags |= 0x20u;
}

/* Checks for a map collision at the rider's position and updates the animation and visibility flags of
   the object's sprite group members. */
void update_rider_map_animations(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t collision_x_offset = 0, sprite_flags = 0;

	collision_x_offset = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x_offset;
	sprite_flags = y_position;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &collision_x_offset, &sprite_flags, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_offset & 0xFFFFu);
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Checks for a map collision and updates the animation and visibility flags of the object's sprite group
   members based on the collision result. */
void update_map_collision_animations(uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_group_count, uint32_t *p_sprite_flags, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint32_t sprite_group_count = *p_sprite_group_count;
	uint32_t sprite_flags = *p_sprite_flags;
	uint16_t d6 = 0;
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	check_map_collision(tile_number, object, p_collision_tile, &y_distance, &sprite_group_count, &sprite_flags, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | OBJECT(object_2)->colour;
			sprite_flags = sprite_flags & ~0x60u;
			if ((probe_tile_kind_0_15 & 0x100u) == 0u)
				sprite_flags = sprite_flags | 0x20u;
			else
				sprite_flags = sprite_flags | 0x40u;
			OBJECT(object_2)->colour = sprite_flags;
		}
		OBJECT(object_2)->contact_mask &= 0xCFu;
		sprite_flags = (sprite_flags & ~0xFFu) | 1u;
		y_distance = 0u;
		if ((OBJECT(object)->flags & 0x20u) == 0u)
		{
			sprite_flags = (sprite_flags & ~0xFFu) | 0x20u;
			y_distance = 0x10u;
			if ((probe_tile_kind_0_15 & 0x800u) != 0u)
			{
				sprite_flags = (sprite_flags & ~0xFFu) | 8u;
				y_distance = 0x20u;
			}
		}
		OBJECT(object_2)->draw_order = sprite_flags;
		OBJECT(object_2)->contact_mask |= y_distance;
		group_count_cursor = d6 - 1u;
		d6 = group_count_cursor;
		object_2 += 0x80u;
	} while (group_count_cursor != 0xFFFFu);
	ground_distance_0_7 = y_distance;
	fetch_x_offset_0_7 = d6;
	*p_y_distance = y_distance;
	*p_sprite_group_count = (*p_sprite_group_count & 0xFFFF0000u) | d6;
	*p_sprite_flags = (*p_sprite_flags & 0xFFFF0000u) | (sprite_flags & 0xFFFFu);
}

/* Checks for a map collision at the rider's position and updates the facing direction bits of the
   object's sprite group members. */
void update_rider_map_direction(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t sprite_flags = 0;
	uint32_t facing_direction = 0;

	facing_direction = (uint16_t)x_position;
	fetch_x_offset_0_7 = facing_direction;
	sprite_flags = (uint16_t)y_position;
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_tile, p_y_distance, &facing_direction, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (facing_direction & 0xFFFFu);
}

/* Checks for a map collision and updates the facing direction bits of the object's sprite group members
   based on the collision result. */
void update_map_collision_direction(uint32_t tile_number, uint32_t sprite_flags, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_sprite_group_count, uint32_t *p_target_slot)
{
	uint32_t sprite_group_count = *p_sprite_group_count;
	uint8_t colour = 0;
	uint16_t d6 = 0;
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	check_map_collision(tile_number, object, p_collision_tile, p_y_distance, &sprite_group_count, &sprite_flags, p_target_slot);
	probe_tile_kind_0_15 = (probe_tile_kind_0_15 & ~0xFF00u) | (*p_collision_tile & 0xFF00u);
	d6 = (uint16_t)((int8_t)OBJECT(object)->parts - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
		{
			colour = OBJECT(object_2)->colour & 0x9Fu;
			if ((probe_tile_kind_0_15 & 0x100u) == 0u)
				colour |= 0x20u;
			else
				colour |= 0x40u;
			OBJECT(object_2)->colour = colour;
		}
		object_2 += 0x80u;
		group_count_cursor = d6 - 1u;
		d6 = group_count_cursor;
	} while (group_count_cursor != 0xFFFFu);
	fetch_x_offset_0_7 = d6;
	*p_sprite_group_count = (*p_sprite_group_count & 0xFFFF0000u) | d6;
}

/* Counts frames down from the object's frame number and flips a sprite flag when the object's attribute
   byte has the animation bit set. */
uint32_t update_sprite_frame_counter(uint32_t count, uint32_t object)
{
	uint32_t object_2 = 0;
	uint16_t group_count_cursor = 0;

	count = (count & ~0xFFu) | OBJECT(object)->parts;
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	object_2 = object;
	do
	{
		if ((OBJECT(object_2)->flags & 4u) != 0u)
			OBJECT(object_2)->colour = (OBJECT(object_2)->colour & 0x9Fu) | 0x20u;
		object_2 += 0x80u;
		group_count_cursor = count - 1u;
		count = (count & ~0xFFFFu) | group_count_cursor;
	} while (group_count_cursor != 0xFFFFu);
	fetch_x_offset_0_7 = count;
	return count;
}

/* Reads the object's state byte and dispatches to the matching rider handler for movement, knockback,
   collision or ground snapping. */
void rider_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(object)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		handle_rider_movement(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		handle_rider_knockback(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_sprite_movement_collision(x_position, tile_number, object, extend, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_ground_and_snap_object(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 16:
		rider_flip_and_timer((uint8_t)x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Checks the rider's map and sprite collisions each frame and changes the rider's movement state,
   playing a sound and bouncing it off obstacles when it hits something. */
void handle_rider_movement(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_offset = *p_y_offset;
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0, hit_state = 0, sound_byte = 0;
	uint16_t status = 0, y = 0;
	uint32_t ignored = 0, ignored_2 = 0, secondary_y_position = 0, y_position_2 = 0;

	status = OBJECT(object)->status;
	if (status == 0x15u || status == 0x16u)
	{
		OBJECT(object)->action = 0x28u;
		OBJECT(object)->step = 0u;
	}
	else if (stage_number == 4u || (OBJECT(object)->flags & 0x20u) == 0u)
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
		y_offset = (uint16_t)x_position;
		fetch_x_offset_0_7 = y_offset;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_offset, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		y_offset = (y_offset & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, extend, 8);
		hit_state = OBJECT(object)->hit & 0xFu;
		if (hit_state == 3u)
		{
			OBJECT(object)->action = 0x22u;
			OBJECT(object)->step = 0u;
			fetch_x_offset_0_7 = y_offset;
		}
		else if ((uint8_t)y_offset == 0u || hit_state != 4u)
		{
			if (hit_state == 5u)
			{
				OBJECT(object)->action = 0x24u;
				OBJECT(object)->step = 0u;
				fetch_x_offset_0_7 = y_offset;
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
				y_offset = (uint16_t)x_position;
				fetch_x_offset_0_7 = y_offset;
				secondary_y_position = y_position;
				check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &y_offset, &secondary_y_position, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry)
				{
					secondary_y_position = generate_random_seed(secondary_y_position);
					if ((uint8_t)secondary_y_position >= 0x60u)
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
				sound_byte = 0x67u;
				queue_or_play_sound(sound_byte, 0u);
				OBJECT(object)->animation = 0x20u;
				OBJECT(object)->animation_flags = 0u;
			}
		}
		else
		{
			OBJECT(object)->action = 0x23u;
			OBJECT(object)->step = 0u;
			fetch_x_offset_0_7 = y_offset;
		}
	}
	else
	{
		OBJECT(object)->action = 0x2Au;
		OBJECT(object)->step = 0u;
	}
	*p_collision_tile = collision_tile;
	*p_y_offset = (*p_y_offset & 0xFFFF0000u) | (y_offset & 0xFFFFu);
}

/* Checks the rider's map collision and, when the knockback flag is set, launches the rider upward or
   forward at a fixed angle and speed. */
void handle_rider_knockback(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_speed, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_result_speed, p_target_slot);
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
			*p_result_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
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
			*p_result_speed = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves the object's movement by checking map and sprite collisions, updating direction and speed,
   and stopping movement when blocked. */
void resolve_sprite_movement_collision(uint16_t direction, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_direction, uint32_t *p_speed, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t speed = *p_speed;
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
		*p_speed = speed;
		update_map_collision_direction(tile_number, sprite_flags, object, p_collision_direction, p_speed, p_frame_counter, p_target_slot);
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
	update_map_collision_direction(tile_number, sprite_flags, object, p_collision_direction, &speed, p_frame_counter, p_target_slot);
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
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, object, 0u, p_collision_direction, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_direction;
	if (carry == 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
	{
		if ((uint8_t)probe_tile_kind_0_15 == 4u)
		{
			OBJECT(object)->animation = 0x21u;
			OBJECT(object)->animation_flags = 0u;
		}
		OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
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
		check_sprite_collision(tile_number, object, 0u, p_collision_direction, &speed, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_direction == 3u || (uint8_t)*p_collision_direction == 6u))
		{
			*p_collision_direction = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_direction;
			speed = (int16_t)stack;
			ground_distance_0_7 = speed;
			*p_speed = speed;
			return;
		}
		*p_collision_direction = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_direction;
		speed = (int16_t)stack;
		ground_distance_0_7 = speed;
		if ((uint8_t)probe_tile_kind_0_15 == 4u)
		{
			OBJECT(object)->animation = 0x21u;
			OBJECT(object)->animation_flags = 0u;
		}
		OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		OBJECT(object)->step++;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_collision_direction &= ~0xFFu;
		speed = (speed & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = speed;
		object_2 = object;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
		*p_speed = speed;
		return;
	}
	if (OBJECT(object)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
	{
		*p_speed = speed;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 4u)
	{
		OBJECT(object)->animation = 0x21u;
		OBJECT(object)->animation_flags = 0u;
	}
	OBJECT(object)->y += (speed & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
	OBJECT(object)->animation_flags &= ~4u;
	OBJECT(object + 0x80u)->animation_flags &= ~4u;
	OBJECT(object)->step++;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->y_acceleration = -0x40;
	*p_collision_direction &= ~0xFFu;
	speed = (speed & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = speed;
	object_2 = object;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_direction, (uint16_t)speed, object_2);
	*p_speed = speed;
}

/* Checks for a map collision below the object and snaps it onto the ground, resetting its vertical
   state, when it is falling or close enough to the surface. */
void check_ground_and_snap_object(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_count, uint32_t *p_target_slot)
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

/* Updates the rider's map collision animation flags and then checks for a sprite collision to flip the
   rider's facing direction and decrement its timer. */
void rider_flip_and_timer(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t ignored = 0, sprite_flags = 0, sprite_group_count = 0;

	sprite_group_count = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = sprite_group_count;
	sprite_flags = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, p_collision_tile, p_y_distance, &sprite_group_count, &sprite_flags, &ignored);
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	probe_y_0_15 = palettes_00fff0_ADDRESS;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Checks for a sprite collision at the object's position, updates the facing-direction bit from the
   collision result, and decrements the object's timer at offset 0x74, resetting it when it reaches zero. */
void update_object_flip_and_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t tile_flags = *p_tile_flags;
	uint8_t facing_bit_index = 0;
	uint16_t y_position = 0;
	uint16_t action_time = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &tile_flags, p_target_slot);
	tile_flags = LINKED(tile_flags, OBJECT(object)->action_time);
	facing_bit_index = (uint8_t)(uint16_t)tile_flags;
	tile_flags = LINKED(tile_flags, (uint16_t)tile_flags >> 4);
	tile_flags = LINKED(tile_flags, (uint16_t)(tile_flags << 1));
	tile_flags = LINKED(tile_flags, bit_masks_0489b2[(uint16_t)tile_flags / 2u]);
	if ((tile_flags & shl32(1u, (int)(facing_bit_index & 0xFu))) != 0u)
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
	fetch_x_offset_0_7 = tile_flags;
	*p_tile_flags = (*p_tile_flags & 0xFFFF0000u) | (tile_flags & 0xFFFFu);
}

/* Reads the object's state byte and dispatches to the matching rider handler for direction, facing,
   shooting, flag or flip-timer updates. */
void rider_direction_state_dispatch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_direction_collision(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_facing_clamp(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		rider_shoot_and_collide(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		rider_check_flag_collide(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 4:
		rider_update_flip_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction from a map check, then checks for a sprite collision and applies
   a positional offset and wave command when one is found. */
void update_rider_direction_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_copy = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(object)->flags &= ~8u;
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_copy = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &updated_x_position, &y_position_copy, p_target_slot, &carry, &extend);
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
		push_wave_command(y_position_copy, object);
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y_acceleration = -0x40;
		push_wave_command(y_position_copy, object);
	}
	*p_collision_tile = collision_tile;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's facing direction from a map check, clamps a negative offset at 0x7C, and checks
   for a sprite collision when moving backward. */
void update_rider_facing_clamp(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations, sets its state, plays a sound command, then checks for a sprite
   collision and applies a positional offset. */
void rider_shoot_and_collide(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t collision_x_position = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Updates the rider's animations, resets a timer when a flag bit is set at offset 0x16, then checks for
   a sprite collision and applies an offset. */
void rider_check_flag_collide(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_x_position = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
	check_collision_apply_offset(x_position, y_position, tile_number, object, 0u, p_collision_tile, p_y_distance, &collision_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Updates the rider's animations and then updates the facing-direction flip bit and decrements the
   object's timer at offset 0x74. */
void rider_update_flip_timer(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_flip_and_timer(x_position, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the mount object's sub-state to update rider facing, enter dismount, or mount the rider. */
void dispatch_rider_mount_state(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int8_t)OBJECT(object)->step)
	{
	case 0:
		rider_direction_collision_update(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 1:
		rider_facing_clamp_update(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 2:
		rider_enter_dismount_state(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 3:
		set_mount_state_mounting_rider(object);
		return;
	case 4:
		update_object_direction_and_timer(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Updates the rider's facing direction from a map check, then checks for a sprite collision and applies
   an offset. */
void rider_direction_collision_update(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_direction_collision(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, &collision_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Updates the rider's facing direction from a map check, clamps a negative offset, and checks for a
   sprite collision when moving backward. */
void rider_facing_clamp_update(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_facing_clamp(x_position, y_position, tile_number, object, p_tile_line, p_y_distance, &collision_x_position, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Updates the rider's animations, sets the sprite mode to 0x23, resets movement flags, and marks the
   object's state fields for a dismount transition. */
void rider_enter_dismount_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	OBJECT(object)->animation = 0x23u;
	OBJECT(object)->animation_flags = 0u;
	OBJECT(object)->step++;
	OBJECT(object)->draw_order = 2u;
	OBJECT(object + 0x80u)->draw_order = 2u;
	OBJECT(object + 0x100u)->draw_order = 2u;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* When the mount is mounting, advances the rider's animation frame and sets the rider's facing to a
   fixed value. */
void set_mount_state_mounting_rider(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
}

/* Sets the tile flags to the upper half of the global position register and updates the object's facing
   direction and timer. */
void update_object_direction_and_timer(uint8_t direction, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	*p_tile_flags = fetch_x_offset_16_31 & ~0xFFFFu;
	update_object_flip_and_timer(direction, tile_number, object, p_collision_tile, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the rider object's spawn-phase sub-state to spawn the horse, resolve landing, or check
   ground. */
void dispatch_rider_spawn_phase(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_speed, uint32_t *p_animation_frame, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;

	step = (uint16_t)(int8_t)OBJECT(object)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		spawn_horse_rider(x_position, y_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 4:
		update_rider_direction_and_dismount(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		resolve_enemy_platform_landing(x_position, tile_number, object, extend, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 12:
		check_ground_and_update_flags(x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	case 16:
		rider_collision_state_update((uint8_t)x_position, tile_number, object, p_collision_tile, p_speed, p_animation_frame, p_target_slot);
		return;
	}
}

/* Resets the horse's state and facing, checks for a sprite collision, plays a sound, enqueues a wave
   command, and optionally sets a rider animation state on the horse. */
void spawn_horse_rider(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t tile_result = *p_tile_result;
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0;
	uint16_t y = 0;
	uint32_t collision_x_position = 0, collision_y_position = 0, d7 = 0;

	OBJECT(horse)->step++;
	OBJECT(horse)->flags &= ~8u;
	OBJECT(horse)->mirrored = 0u;
	OBJECT(horse)->x_acceleration = 0;
	OBJECT(horse)->x_speed = 0;
	OBJECT(horse)->y_acceleration = 0;
	OBJECT(horse)->y_speed = 0;
	angle = 0x40u;
	if ((OBJECT(horse)->hit & 0x80u) == 0u)
		angle = (uint8_t)(0u - angle);
	OBJECT(horse)->angle = angle;
	OBJECT(horse + 0x80u)->angle = angle;
	OBJECT(horse + 0x100u)->angle = angle;
	OBJECT(horse)->sub_step = 0u;
	collision_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = collision_x_position;
	collision_y_position = y_position;
	check_sprite_collision(tile_number, horse, 0u, &tile_result, p_y_distance, &collision_x_position, &collision_y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = tile_result;
	if (carry)
	{
		collision_y_position = generate_random_seed(collision_y_position);
		if ((uint8_t)collision_y_position >= 0x60u)
		{
			tile_result = (tile_result & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
			tile_result = (tile_result & ~0xFFFFu) | ((uint16_t)tile_result >> 8);
			probe_tile_kind_0_15 = tile_result;
			OBJECT(horse)->sub_step = tile_result;
			y = OBJECT(horse)->y;
			carry = y < 0x18u;
			extend = carry;
			OBJECT(horse)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x18u), 4u, extend, 16);
		}
	}
	d7 = 6u;
	queue_or_play_sound((uint8_t)d7, 0u);
	OBJECT(horse)->animation = 0x24u;
	OBJECT(horse)->animation_flags = 0u;
	push_wave_command(d7, horse);
	*p_tile_result = tile_result;
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (collision_x_position & 0xFFFFu);
}

/* Updates the rider's facing direction from the map, and when the dismount flag is set, clears the rider
   state and launches the object as a projectile. */
void update_rider_direction_and_dismount(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object_2 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, &collision_tile, &y_distance, p_tile_flags, p_target_slot);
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
		*p_tile_flags = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object_2);
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Resolves an enemy's landing on a platform or map tile, resetting its fall state and bouncing it upward
   when it hits a solid surface. */
void resolve_enemy_platform_landing(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint32_t collision_distance = *p_collision_distance;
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
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		sprite_flags = 0xFFF0u;
		*p_collision_distance = collision_distance;
		update_map_collision_direction(tile_number, sprite_flags, enemy, p_collision_tile, p_collision_distance, p_frame_counter, p_target_slot);
		return;
	}
	if (OBJECT(enemy)->sub_step != 0u && OBJECT(enemy)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, extend, 16))
	{
		*p_frame_counter = update_sprite_frame_counter(*p_frame_counter, enemy);
		*p_collision_distance = collision_distance;
		return;
	}
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	sprite_flags = 0xFFF0u;
	update_map_collision_direction(tile_number, sprite_flags, enemy, p_collision_tile, &collision_distance, p_frame_counter, &ignored);
	*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
	fetch_x_offset_0_7 = *p_frame_counter;
	y_position = palettes_00fff0_ADDRESS;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &collision_distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 0xBu || (uint8_t)probe_tile_kind_0_15 == 0xCu)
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
		*p_collision_tile &= ~0xFFu;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = collision_distance;
		object = enemy;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 >= 8u || (uint8_t)probe_tile_kind_0_15 == 5u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u || (uint8_t)probe_tile_kind_0_15 == 6u)
	{
		OBJECT(enemy)->x_speed = 0;
		saved_probe_tile_kind_0 = probe_tile_kind_0_15;
		stack = (collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_frame_counter = (*p_frame_counter & ~0xFFFFu) | (uint16_t)direction;
		fetch_x_offset_0_7 = *p_frame_counter;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, &collision_distance, p_frame_counter, &y_position, p_target_slot, &carry, &extend);
		if (carry && ((uint8_t)*p_collision_tile == 3u || (uint8_t)*p_collision_tile == 6u))
		{
			*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
			probe_tile_kind_0_15 = *p_collision_tile;
			collision_distance = (int16_t)stack;
			ground_distance_0_7 = collision_distance;
			*p_collision_distance = collision_distance;
			return;
		}
		*p_collision_tile = (int16_t)saved_probe_tile_kind_0;
		probe_tile_kind_0_15 = *p_collision_tile;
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
		*p_collision_tile &= ~0xFFu;
		collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
		ground_distance_0_7 = collision_distance;
		object = enemy;
		*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
		*p_collision_distance = collision_distance;
		return;
	}
	if (OBJECT(enemy)->sub_step != 0u && (probe_tile_kind_0_15 & 0x400u) != 0u)
	{
		*p_collision_distance = collision_distance;
		return;
	}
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
	*p_collision_tile &= ~0xFFu;
	collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
	ground_distance_0_7 = collision_distance;
	object = enemy;
	*p_frame_counter = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)collision_distance, object);
	*p_collision_distance = collision_distance;
}

/* Checks for ground below the object and snaps it onto the surface, updating the lower half of the tile
   flags with the result. */
void check_ground_and_update_flags(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	uint32_t ground_result_flags = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_ground_and_snap_object(x_position, tile_number, object, p_collision_tile, p_y_distance, &ground_result_flags, p_target_slot);
	*p_tile_flags = (*p_tile_flags & 0xFFFF0000u) | (ground_result_flags & 0xFFFFu);
}

/* Updates the rider's map collision animation flags and then checks for a sprite collision to flip
   facing and decrement the timer. */
void rider_collision_state_update(uint8_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_tile_flags, uint32_t *p_target_slot)
{
	rider_flip_and_timer(x_position, tile_number, object, p_tile_line, p_y_distance, p_tile_flags, p_target_slot);
}

/* Dispatches the horse's mounted movement state to dismount, jump physics, landing check, or vertical
   speed clear. */
uint32_t horse_mounted_movement_handler(uint32_t speed_data, uint32_t horse)
{
	switch ((uint32_t)(int8_t)OBJECT(horse)->step)
	{
	case 0:
		return enemy_dismount_player(speed_data, horse);
	case 1:
		return handle_enemy_jump_physics(speed_data, horse);
	case 2:
		horse_landing_check(horse);
		return speed_data;
	case 3:
		horse_clear_vertical_speed(horse);
		return speed_data;
	}
	unreachable();
}

/* Reads the enemy's position and direction from its linked sprite, resets the facing to right, sets the
   dismount animation, and plays the dismount sound. */
uint32_t enemy_dismount_player(uint32_t speed_data, uint32_t enemy)
{
	uint8_t sound_byte = 0;
	uint32_t source_data = 0;

	nearby_player = OBJECT(enemy)->link;
	source_data = nearby_player;
	speed_data = set_enemy_position_and_direction(speed_data, enemy, source_data);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->flags &= ~8u;
	OBJECT(enemy)->mirrored = 0u;
	OBJECT(enemy)->angle = 0xC0u;
	OBJECT(enemy + 0x80u)->angle = 0xC0u;
	OBJECT(enemy + 0x100u)->angle = 0xC0u;
	OBJECT(enemy)->animation = 0x28u;
	OBJECT(enemy)->animation_flags = 0u;
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	return speed_data;
}

/* Sets the enemy's position and direction, and if the jump flag is set, reverses its facing, adjusts its
   velocity for a jump arc, and clears the jump flag. */
uint32_t handle_enemy_jump_physics(uint32_t coordinates, uint32_t enemy)
{
	uint8_t angle = 0;
	uint32_t source_data = 0;

	nearby_player = OBJECT(enemy)->link;
	source_data = nearby_player;
	coordinates = set_enemy_position_and_direction(coordinates, enemy, source_data);
	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->x -= 0x10u;
		OBJECT(enemy)->target &= 0xFF00FFFFu;
		OBJECT(enemy + 0x80u)->target &= 0xFF00FFFFu;
		OBJECT(enemy + 0x100u)->target &= 0xFF00FFFFu;
		OBJECT(enemy)->draw_order = 0x10u;
		OBJECT(enemy + 0x80u)->draw_order = 0x10u;
		OBJECT(enemy + 0x100u)->draw_order = 0x10u;
		angle = (uint8_t)(uint16_t)(0u - OBJECT(enemy)->angle);
		OBJECT(enemy)->angle = angle;
		OBJECT(enemy + 0x80u)->angle = angle;
		OBJECT(enemy + 0x100u)->angle = angle;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
		OBJECT(enemy)->x_speed = 0x300;
		OBJECT(enemy)->y_speed = 0x200;
		OBJECT(enemy)->y_acceleration = -0x40;
	}
	return coordinates;
}

/* Clamps the horse's vertical position and, when it has landed, stops the jump and advances the
   animation state. */
void horse_landing_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)OBJECT(horse)->y <= 0x40)
	{
		OBJECT(horse)->y = 0x40u;
		OBJECT(horse)->x_acceleration = -0x20;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
	}
}

/* Clears the horse's vertical speed and position when the vertical speed goes negative. */
void horse_clear_vertical_speed(uint32_t horse)
{
	if (OBJECT(horse)->x_speed < 0)
	{
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
	}
}

/* Updates the horse each frame: if its rider is in state one it forces a dismount, otherwise it sets the
   rider's position, checks for a dismount trigger, and dispatches the horse's walk or wave action. */
void update_mounted_horse(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t y_position = *p_y_position;
	uint32_t left_caller = 0, link = 0;

	link = OBJECT(horse)->link;
	if (mem_read8(link + 0x2Au) == 1u)
	{
		OBJECT(horse)->combat &= 0x3Fu;
		OBJECT(horse)->action = 0x28u;
		OBJECT(horse)->step = 0u;
		OBJECT(horse)->sub_step = 0u;
		nearby_player = link;
	}
	else
	{
		*p_new_y_position = set_enemy_position_and_direction(*p_new_y_position, horse, link);
		left_caller = 0u;
		left_caller = enter_state_20(horse, left_caller);
		if (left_caller != 0u)
			nearby_player = link;
		else
		{
			switch ((uint32_t)(int8_t)OBJECT(horse)->step)
			{
			case 0:
				nearby_player = link;
				horse_enter_walk_state(horse);
				break;
			case 1:
				nearby_player = link;
				dispatch_horse_wave_action(horse, p_x_position, &y_position, p_speed_flag, p_y_distance, p_new_y_position, p_target_slot);
				break;
			}
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Resets the horse's movement timers and speeds and sets the animation state to walk. */
void horse_enter_walk_state(uint32_t horse)
{
	OBJECT(horse)->step++;
	OBJECT(horse)->wait = 0u;
	OBJECT(horse)->sub_step = 0u;
	OBJECT(horse)->colour = 0x20u;
	OBJECT(horse + 0x80u)->colour = 0x20u;
	OBJECT(horse + 0x100u)->colour = 0x20u;
	OBJECT(horse)->animation = 0x29u;
	OBJECT(horse)->animation_flags = 0u;
}

/* Dispatches a horse action by its state byte: checks window animation or timer, spawns wave riders, or
   clears the jump timer. */
void dispatch_horse_wave_action(uint32_t horse, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t speed_y = *p_speed_y;

	switch ((uint32_t)(int8_t)OBJECT(horse)->sub_step)
	{
	case 0:
		speed_y = check_group_window_set_animation(speed_y, horse);
		break;
	case 1:
		speed_y = check_group_window_decrement_timer(speed_y, horse);
		break;
	case 2:
		horse_spawn_wave_rider(horse, p_x_position, &y_position, p_speed_flag, p_speed_x, &speed_y, p_wave_data);
		break;
	case 3:
		horse_clear_jump_timer(horse);
		break;
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
	*p_speed_y = speed_y;
}

/* Tests whether the group is inside a window region and, if so, sets its animation frame from a table
   and advances a timer. */
uint32_t check_group_window_set_animation(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		OBJECT(group_object)->action_time_byte = TABLE8(data_01597c, (uint32_t)(int16_t)((uint32_t)(int8_t)difficulty_rank << 1));
		OBJECT(group_object)->sub_step++;
	}
	return x_position;
}

/* Tests whether the group is inside a window region and, if so, decrements a counter; when it reaches 1
   the group's active flag is cleared and a timer advances. */
uint32_t check_group_window_decrement_timer(uint32_t x_position, uint32_t group_object)
{
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t action_time_byte = 0;

	check_group_in_window(group_object, &x_position, &ignored, &inside_window);
	if (inside_window)
	{
		action_time_byte = OBJECT(group_object)->action_time_byte;
		OBJECT(group_object)->action_time_byte = action_time_byte - 1u;
		if (action_time_byte == 1u)
		{
			OBJECT(group_object)->animation_flags &= ~4u;
			OBJECT(group_object + 0x80u)->animation_flags &= ~4u;
			OBJECT(group_object)->sub_step++;
		}
	}
	return x_position;
}

/* Spawns a wave of riders on the horse by initialising a batch from the rider script table and advancing
   the spawn index. */
void horse_spawn_wave_rider(uint32_t horse, uint32_t *p_spawn_flags, uint32_t *p_y_position, uint32_t *p_speed_x, uint32_t *p_speed_y, uint32_t *p_speed_z, uint32_t *p_wave_data)
{
	uint32_t y_position = *p_y_position;
	uint32_t extend = 0;
	uint16_t wait = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, table_address = 0;

	if ((OBJECT(horse)->animation_flags & 4u) == 0u)
		return;
	OBJECT(horse)->animation_flags &= ~4u;
	OBJECT(horse + 0x80u)->animation_flags &= ~4u;
	wait = (uint16_t)(int8_t)OBJECT(horse)->wait;
	table_address = TABLE32(child_script_table_048f72, (uint32_t)(int16_t)(((wait & ~0xFFu) | TABLE8(data_048f6a, (uint32_t)(int16_t)wait)) << 2));
	initialise_wave_batch(horse, table_address, &ignored, &y_position, p_speed_x, p_speed_y, p_speed_z, &ignored_2, &ignored_3, p_wave_data, &extend);
	*p_spawn_flags = probe_x_0_7 & 0xFFu;
	OBJECT(horse)->wait++;
	OBJECT(horse)->wait &= 7u;
	OBJECT(horse)->sub_step++;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Clears the horse's jump timer while the horse is in the jumping or rearing animation state. */
void horse_clear_jump_timer(uint32_t horse)
{
	if ((OBJECT(horse)->animation_flags & 4u) != 0u)
		OBJECT(horse)->sub_step = 0u;
}

/* Dispatches the horse's mounted action state to reset facing, launch projectile, rear up, rear down, or
   do nothing. */
void horse_mounted_action_handler(uint32_t horse, uint32_t *p_speed_data, uint32_t *p_direction)
{
	uint32_t speed_data = *p_speed_data;

	switch ((uint32_t)(int8_t)OBJECT(horse)->step)
	{
	case 0:
		reset_object_and_face_direction(horse);
		break;
	case 1:
		launch_enemy_projectile(horse, &speed_data, p_direction);
		break;
	case 2:
		horse_rear_up_check(horse);
		break;
	case 3:
		horse_rear_down_check(horse);
		break;
	case 4:
		skip_mounted_action_step();
		break;
	}
	*p_speed_data = (*p_speed_data & 0xFFFF0000u) | (speed_data & 0xFFFFu);
}

/* Resets an object's timers and speed fields, sets its facing direction from a flag byte, and plays a
   sound. */
void reset_object_and_face_direction(uint32_t object)
{
	uint8_t angle = 0, sound_byte = 0;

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
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
	OBJECT(object)->animation = 0x20u;
	OBJECT(object)->animation_flags = 0u;
}

/* Launches a projectile from the enemy in the direction it faces when its active flag is set, clearing
   the flag and resetting animation states. */
void launch_enemy_projectile(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction_byte = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	OBJECT(enemy)->draw_order = 2u;
	OBJECT(enemy + 0x80u)->draw_order = 2u;
	OBJECT(enemy + 0x100u)->draw_order = 2u;
	direction_byte = 0xF0u;
	if ((int8_t)OBJECT(enemy)->angle < 0)
		direction_byte = (uint8_t)(0u - direction_byte);
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x300u;
	ground_distance_0_7 = 0x300u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction_byte, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the horse's vertical position and, when it has stopped rising, starts the rearing animation
   with upward speed. */
void horse_rear_up_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(horse)->y - 0x10u) <= 0x68)
	{
		OBJECT(horse)->y = 0x78u;
		OBJECT(horse)->flags &= 0xDFu;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_speed = 0x180;
		OBJECT(horse)->y_acceleration = -0x40;
	}
}

/* Clamps the horse's vertical position and, when it has stopped rising, stops the rearing and returns
   the horse to standing. */
void horse_rear_down_check(uint32_t horse)
{
	if (OBJECT(horse)->y_speed < -0x700)
	{
		OBJECT(horse)->y_speed = -0x700;
		OBJECT(horse)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(horse)->y_speed >> 8u) < 0 && (int16_t)(OBJECT(horse)->y - 0x10u) <= 0x68)
	{
		OBJECT(horse)->y = 0x78u;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
		OBJECT(horse)->animation_flags &= ~4u;
		OBJECT(horse + 0x80u)->animation_flags &= ~4u;
		OBJECT(horse)->step++;
	}
}

/* An empty function that does nothing. */
void skip_mounted_action_step(void)
{
}

/* Sets the map lookup base from a table, then dispatches the rider's collision check by the state at
   offset 0x2A and copies the rider's hitbox offsets when it has a hitbox pointer. */
void route_rider_collision_state(uint32_t rider, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t y_position = *p_y_position;
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t hitbox_y_offset = 0, probe_x_speed = 0;
	uint32_t linked_object_base = 0, linked_object_pointer = 0;
	uint32_t link = 0;

	x_position = (x_position & ~0xFFFFu) | box_04912e;
	probe_x_8_15 = x_position;
	probe_y_0_15 = rom_049130;
	probe_x_speed = rom_049132;
	second_probe_x_0_15 = probe_x_speed;
	y_position = (y_position & ~0xFFFFu) | rom_049134;
	probe_tile_number_8_15 = y_position;
	if ((int8_t)OBJECT(rider)->angle < 0)
		second_probe_x_0_15 = (uint16_t)(0u - probe_x_speed);
	switch (OBJECT(rider)->action)
	{
	case 0:
	case 10:
	case 11:
	case 12:
	case 13:
	case 17:
	case 18:
	case 20:
	case 21:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		rider_collision_route((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 1:
		check_rider_mount_landing((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 2:
		check_rider_ground_and_collisions((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 3:
		rider_jump_fall_collision((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 4:
		horse_jump_collision_check((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 5:
		shot_environment_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 6:
		check_heavy_explosion_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 7:
		check_enemy_directional_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 8:
		dispatch_enemy_collision_phase((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 9:
		dispatch_ground_collision_phase((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 14:
		rider_state14_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 15:
		rider_state15_collision_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 16:
		dispatch_rider_combat_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 19:
		dispatch_rider_motion_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 22:
		check_light_explosion_hit((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 23:
		dispatch_enemy_drift_state((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 24:
	case 26:
		rider_collision_dispatch_state_0(rider, &x_position, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 25:
		rider_check_shot_collision_state_10((uint16_t)x_position, rider, &y_position, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 32:
	case 33:
		dispatch_rider_map_fall((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 34:
		dispatch_rider_step_update((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 35:
		dispatch_rider_position_update((uint8_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 36:
	case 37:
		dispatch_rider_spawn_map_check((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	case 38:
		rider_check_ground_collision((uint16_t)x_position, y_position, rider, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
		break;
	}
	link = OBJECT(rider)->link;
	linked_object_pointer = link;
	if (link != 0u)
	{
		linked_object_base = linked_object_pointer;
		updated_y_position = (updated_y_position & ~0xFFFFu) | OBJECT(rider)->x;
		fetch_x_offset_0_7 = updated_y_position;
		hitbox_y_offset = (uint16_t)(OBJECT(rider)->y - 0x20u);
		OBJECT(linked_object_base)->x = updated_y_position;
		OBJECT(linked_object_base)->y = hitbox_y_offset;
	}
	*p_x_position = x_position;
	*p_y_position = y_position;
	*p_updated_y_position = updated_y_position;
}

/* Checks for sprite and map collisions around a rider, updates its animation and speed, and transitions
   it to the appropriate walking, landing, or idle state based on the collision result. */
void rider_collision_route(uint16_t x_position, uint32_t y_position, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_landing_y, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t landing_y = *p_landing_y;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, probe_y_position = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, y_position, rider, &collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		if (OBJECT(rider)->step != 0u)
		{
			landing_y = (uint16_t)second_probe_x_0_15;
			fetch_x_offset_0_7 = landing_y;
			y_position_3 = (uint16_t)((y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u)
			{
				OBJECT(rider)->action = 6u;
				OBJECT(rider)->step = 0u;
				OBJECT(rider)->x_acceleration = 0;
				OBJECT(rider)->x_speed = 0;
				OBJECT(rider)->y_acceleration = 0;
				OBJECT(rider)->y_speed = 0;
			}
			else if ((uint8_t)probe_tile_kind_0_15 != 3u)
			{
				landing_y = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				fetch_x_offset_0_7 = landing_y;
				y_position_3 = (uint16_t)probe_y_0_15;
				check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &y_position_3, p_target_slot, &carry, &extend);
				probe_tile_kind_0_15 = collision_tile;
				if (carry == 0u)
				{
					OBJECT(rider)->action = 7u;
					OBJECT(rider)->step = 0u;
					OBJECT(rider)->x_acceleration = 0;
					OBJECT(rider)->x_speed = 0;
					OBJECT(rider)->y_acceleration = 0;
					OBJECT(rider)->y_speed = 0;
				}
				else
				{
					switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
					{
					case 3:
						x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
						y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
						speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
						y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
						check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, &collision_tile, p_y_distance, &landing_y, p_target_slot);
						break;
					case 1:
						face_right_walk_state(rider);
						break;
					case 2:
						face_left_walk_state(rider);
						break;
					case 4:
						enemy_set_walk_state(rider);
						break;
					case 5:
						enemy_state_noop_a();
						break;
					case 6:
						enemy_state_noop_b();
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
						enemy_set_idle_state(rider);
						break;
					case 8:
						enemy_set_special_state(rider);
						break;
					}
				}
			}
			else
			{
				OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
				y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
				speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				y_position = (y_position & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position_2, speed_x, y_position, rider, &collision_tile, p_y_distance, &landing_y, p_target_slot);
			}
		}
		else
		{
			landing_y = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = landing_y;
			probe_y_position = (uint16_t)probe_y_0_15;
			check_sprite_collision(y_position, rider, 0u, &collision_tile, p_y_distance, &landing_y, &probe_y_position, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry == 0u)
			{
				OBJECT(rider)->action = 7u;
				OBJECT(rider)->step = 0u;
				OBJECT(rider)->x_acceleration = 0;
				OBJECT(rider)->x_speed = 0;
				OBJECT(rider)->y_acceleration = 0;
				OBJECT(rider)->y_speed = 0;
			}
			else
			{
				OBJECT(rider)->step++;
				OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(rider)->animation = 0u;
				OBJECT(rider)->animation_flags = 0u;
				probe_y_position = generate_random_seed(probe_y_position);
				OBJECT(rider)->wait = ((uint8_t)probe_y_position >> 4) + 1u;
			}
		}
	}
	*p_collision_tile = collision_tile;
	*p_landing_y = (*p_landing_y & 0xFFFF0000u) | (landing_y & 0xFFFFu);
}

/* Checks for a valid landing tile beneath the horse; if none is found it resets the horse to state five,
   otherwise it re-checks and flips the horse's direction when the landing is still blocked. */
void check_horse_landing(uint16_t x_position, uint16_t y_position, uint16_t speed_x, uint32_t tile_number, uint32_t horse, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t new_y_position = 0, y_position_2 = 0;

	new_y_position = speed_x;
	fetch_x_offset_0_7 = new_y_position;
	y_position_2 = (uint16_t)(tile_number + 0x48u);
	probe_tile_number_8_15 = tile_number;
	check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 != 3u)
	{
		OBJECT(horse)->action = 5u;
		OBJECT(horse)->step = 0u;
		OBJECT(horse)->x_acceleration = 0;
		OBJECT(horse)->x_speed = 0;
		OBJECT(horse)->y_acceleration = 0;
		OBJECT(horse)->y_speed = 0;
	}
	else
	{
		new_y_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		probe_tile_number_8_15 = tile_number;
		check_sprite_collision(tile_number, horse, 0u, p_tile_result, p_y_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_result;
		if (carry == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
		}
		else
			flip_object_direction(horse);
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Negates the object's facing direction and velocity, sets its state to 1, and clears its timers. */
void flip_object_direction(uint32_t object)
{
	OBJECT(object)->angle = 0u - OBJECT(object)->angle;
	OBJECT(object + 0x80u)->angle = 0u - OBJECT(object + 0x80u)->angle;
	OBJECT(object + 0x100u)->angle = 0u - OBJECT(object + 0x100u)->angle;
	OBJECT(object)->action = 1u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Unused: Resets the object to state 5 or jumps to an alternate state based on the flag bits, clearing
   its speed and timer fields. */
void unreached_0492fa(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		unreached_04931a(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		unreached_04932e(object);
		return;
	}
	mem_write8(object + 0x2Au, 5u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 8 and clears its timers and speed fields. */
void unreached_04931a(uint32_t object)
{
	mem_write8(object + 0x2Au, 8u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to 9 and clears its timers and speed fields. */
void unreached_04932e(uint32_t object)
{
	mem_write8(object + 0x2Au, 9u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Flips the object's facing direction and velocity, setting its state to 1 and clearing its timers. */
void flip_object_direction_wrapper(uint32_t object)
{
	flip_object_direction(object);
}

/* Sets the object to walk right (state 4) or walk left (state 3) depending on the sign of its facing
   direction, and clears its timers. */
void face_right_walk_state(uint32_t object)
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

/* Sets the object to walk left (state 3) or walk right (state 4) depending on the sign of its facing
   direction, and clears its timers. */
void face_left_walk_state(uint32_t object)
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

/* Sets the enemy to state 2 and clears its speed and direction fields. */
void enemy_set_walk_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 2u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_a(void)
{
}

/* Empty handler that does nothing for this enemy state. */
void enemy_state_noop_b(void)
{
}

/* Sets the enemy to state 1 and clears its speed and direction fields. */
void enemy_set_idle_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 1u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Sets the enemy to state 38 and clears its speed and direction fields. */
void enemy_set_special_state(uint32_t enemy)
{
	OBJECT(enemy)->action = 0x26u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Checks for a valid platform landing beneath the rider and sets its state accordingly, resetting
   velocity fields when no landing surface is found. */
void check_rider_mount_landing(uint16_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_tile_result, uint32_t *p_y_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	tile_number = (uint16_t)((tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(tile_number, y_position, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_tile_result;
		if (carry == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		*p_tile_result = (*p_tile_result & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_new_y_position = set_sprite_direction_vector((uint8_t)*p_tile_result, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_2 = (uint16_t)((*p_collision_tile & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		tile_number = (uint16_t)((tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		*p_collision_tile = (*p_collision_tile & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(tile_number, y_position, speed_x, *p_collision_tile, rider, p_tile_result, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((tile_number & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_collision_tile, rider, 0u, p_tile_result, p_y_distance, p_new_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_result;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(rider);
		return;
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 4:
		enemy_set_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
		return;
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		enemy_set_idle_state(rider);
		return;
	case 0:
		aim_at_sprite_from_window_wrapper((uint8_t)tile_number, rider, p_collision_tile, p_y_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_wrapper(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Unused: Decides between aiming at a sprite, jumping, or falling based on a random roll and state
   flags. */
void unreached_04947a(uint8_t aim_angle, uint32_t found_flags, uint16_t state_flags, uint32_t random_seed, uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	random_seed = (random_seed & ~0xFFu) | mem_read8(object + 0x51u);
	random_seed = random_seed & ~0xE0u;
	if ((uint8_t)random_seed < 0x1Eu)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	random_seed = generate_random_seed(random_seed);
	if ((uint8_t)random_seed >= 0x40u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)random_seed >= 0x20u)
	{
		if ((state_flags & 0x200u) != 0u)
		{
			unreached_04931a(object);
			return;
		}
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((state_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window(aim_angle, object, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_04932e(object);
}

/* Checks whether the enemy is in a window, transitions to state 0x18 if not, then searches for the
   closest sprite to aim at. */
void aim_at_sprite_from_window(uint16_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;
	uint32_t inside_window = 0;
	uint32_t ignored = 0;
	uint8_t wait = 0;

	check_group_in_window(enemy, &target_y, &ignored, &inside_window);
	if (inside_window == 0u || OBJECT(enemy)->link == 0u)
	{
		aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	}
	else if (OBJECT(enemy)->wait == 0u)
	{
		OBJECT(enemy)->action = 0x18u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	}
	else
	{
		wait = OBJECT(enemy)->wait;
		OBJECT(enemy)->wait = wait - 1u;
		if (wait == 1u)
		{
			OBJECT(enemy)->action = 0x18u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			aim_angle = (uint16_t)((aim_angle & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			check_sprite_type_for_aim(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
		}
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Checks a rider's ground contact and sprite collisions, setting the rider's state to idle, walk, aim or
   flip facing based on what was found. */
void check_rider_ground_and_collisions(uint16_t direction, uint32_t rider, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_collision_y, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	direction = (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(direction, y_position, *p_tile_number, rider, p_collision_tile, p_collision_distance, p_collision_y, &ignored, &ignored_2);
	if (OBJECT(rider)->step == 0u)
	{
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_collision_y;
		y_position_2 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->animation = 2u;
		OBJECT(rider)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | OBJECT(rider)->angle;
		object = rider;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_collision_y = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, object);
		return;
	}
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_collision_y;
	y_position_2 = (uint16_t)((*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
		fetch_x_offset_0_7 = *p_collision_y;
		y_position_2 = (uint16_t)(((*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u)) + 0x48u);
		check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 == 3u)
		{
			*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			fetch_x_offset_0_7 = *p_collision_y;
			y_position_2 = (uint16_t)probe_y_0_15;
			check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = *p_collision_tile;
			if (carry)
			{
				enemy_flip_facing_walk(rider);
				return;
			}
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->action = 0x16u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	*p_collision_y = (*p_collision_y & ~0xFFFFu) | (uint16_t)((direction & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_collision_y;
	y_position_2 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, rider, 0u, p_collision_tile, p_collision_distance, p_collision_y, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	OBJECT(rider)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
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
		enemy_set_idle_state(rider);
		return;
	case 8:
		enemy_set_special_state(rider);
		return;
	case 3:
		enemy_flip_facing_walk_wrapper(rider);
		return;
	case 4:
		horse_aim_at_sprite((uint8_t)direction, rider, p_tile_number, p_collision_distance, p_collision_y, p_target_slot);
		return;
	}
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk(uint32_t enemy)
{
	OBJECT(enemy)->angle = 0u - OBJECT(enemy)->angle;
	OBJECT(enemy + 0x80u)->angle = 0u - OBJECT(enemy + 0x80u)->angle;
	OBJECT(enemy + 0x100u)->angle = 0u - OBJECT(enemy + 0x100u)->angle;
	OBJECT(enemy)->action = 2u;
	OBJECT(enemy)->step = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
}

/* Unused: Resets the object to state 0x16 or jumps to an alternate state based on the flag bits,
   clearing its speed and timer fields. */
void unreached_0495f2(uint16_t flags, uint32_t object)
{
	if ((flags & 0x200u) != 0u)
	{
		unreached_049612(object);
		return;
	}
	if ((flags & 0x400u) != 0u)
	{
		unreached_049626(object);
		return;
	}
	mem_write8(object + 0x2Au, 0x16u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's type byte to 0x17 and clears its animation and movement fields. */
void unreached_049612(uint32_t object)
{
	mem_write8(object + 0x2Au, 0x17u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Sets the object's type byte to 9 and clears its animation and movement fields. */
void unreached_049626(uint32_t object)
{
	mem_write8(object + 0x2Au, 9u);
	mem_write8(object + 0x73u, 0u);
	mem_write16(object + 0x7Au, 0u);
	mem_write16(object + 0x78u, 0u);
	mem_write16(object + 0x7Eu, 0u);
	mem_write16(object + 0x7Cu, 0u);
}

/* Reverses the enemy's facing direction and sets it to state 2, clearing speed and direction fields. */
void enemy_flip_facing_walk_wrapper(uint32_t enemy)
{
	enemy_flip_facing_walk(enemy);
}

/* Aims the horse at a target sprite from its window position and merges the distance and target Y into
   the output pointers. */
void horse_aim_at_sprite(uint8_t aim_angle, uint32_t horse, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window_merge(aim_angle, horse, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Unused: Picks a spawn type for the enemy from the seed and spawn flags, aiming at a sprite or setting
   the enemy's type byte. */
void unreached_04963e(uint8_t aim_angle, uint32_t found_flags, uint16_t spawn_flags, uint32_t seed, uint32_t enemy)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	seed = (seed & ~0xFFu) | mem_read8(enemy + 0x51u);
	seed = seed & ~0xE0u;
	if ((uint8_t)seed < 0x1Eu)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	seed = generate_random_seed(seed);
	if ((uint8_t)seed >= 0x40u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)seed >= 0x20u)
	{
		if ((spawn_flags & 0x200u) != 0u)
		{
			unreached_049612(enemy);
			return;
		}
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((spawn_flags & 0x400u) == 0u)
	{
		aim_at_sprite_from_window_merge(aim_angle, enemy, &found_flags, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_049626(enemy);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_merge(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Handles the horse's jump arc, checks map and sprite collisions each frame, resets the horse to state 7
   when no ground is found, or switches to a landing or idle/aim state based on the collision tile. */
void rider_jump_fall_collision(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_result, uint32_t *p_y_distance, uint32_t *p_y_offset, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_probe_y = 0, speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, &ignored_2, &ignored);
	if (OBJECT(horse)->step == 0u)
	{
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_offset;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_result;
		if (carry == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->step++;
		OBJECT(horse)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(horse)->animation = 3u;
		OBJECT(horse)->animation_flags = 0u;
		*p_collision_result = (*p_collision_result & ~0xFFu) | 0x20u;
		if ((int8_t)OBJECT(horse)->angle < 0)
			*p_collision_result = (*p_collision_result & ~0xFFu) | (uint8_t)(0u - *p_collision_result);
		object = horse;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_y_distance;
		*p_y_offset = set_sprite_direction_vector((uint8_t)*p_collision_result, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_offset;
	y_position_3 = (uint16_t)((*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_result == 3u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_result, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
	*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_offset;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_result;
	if (carry == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		*p_y_offset = (*p_y_offset & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_offset;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_result, p_y_distance, p_y_offset, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_result;
		if (carry == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->y -= 8u;
	}
	OBJECT(horse)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(horse);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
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
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_if_facing_right((uint8_t)y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	case 2:
		aim_or_reset_if_facing_left((uint8_t)y_position, horse, p_tile_number, p_y_distance, p_y_offset, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces right, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_right(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)OBJECT(enemy)->angle >= 0)
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		OBJECT(enemy)->action = 4u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_call(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state and
   timers. */
void aim_or_reset_if_facing_left(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)OBJECT(enemy)->angle < 0)
		aim_at_sprite_from_window_call(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		OBJECT(enemy)->action = 4u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Moves the horse through its jump arc, checks sprite and map collisions at each step, calls
   check_horse_landing when it lands, and falls through to the enemy state handler. */
void horse_jump_collision_check(uint16_t y_position, uint32_t horse, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t adjusted_probe_y = 0, speed_x = 0, y_position_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(horse, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(y_position, y_position_2, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, &ignored_2, &ignored);
	if (OBJECT(horse)->step == 0u)
	{
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->step++;
		OBJECT(horse)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(horse)->animation = 4u;
		OBJECT(horse)->animation_flags = 0u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)OBJECT(horse)->angle < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		object = horse;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | OBJECT(object)->speed;
		ground_distance_0_7 = *p_collision_distance;
		*p_new_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, object);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_3 = (uint16_t)((*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
	*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_new_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		adjusted_probe_y = (uint16_t)(probe_y_0_15 - 8u);
		probe_y_0_15 = adjusted_probe_y;
		*p_new_y_position = (*p_new_y_position & ~0xFFFFu) | (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_new_y_position;
		y_position_3 = adjusted_probe_y;
		check_sprite_collision(*p_tile_number, horse, 0u, p_collision_tile, p_collision_distance, p_new_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			OBJECT(horse)->action = 7u;
			OBJECT(horse)->step = 0u;
			OBJECT(horse)->x_acceleration = 0;
			OBJECT(horse)->x_speed = 0;
			OBJECT(horse)->y_acceleration = 0;
			OBJECT(horse)->y_speed = 0;
			return;
		}
		OBJECT(horse)->y -= 8u;
	}
	OBJECT(horse)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		y_position = (uint16_t)((y_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position_2 = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		*p_tile_number = (*p_tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(y_position, y_position_2, speed_x, *p_tile_number, horse, p_collision_tile, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 4:
		enemy_set_walk_state(horse);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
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
		enemy_set_idle_state(horse);
		return;
	case 8:
		enemy_set_special_state(horse);
		return;
	case 1:
		aim_or_reset_state_three((uint8_t)y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	case 2:
		reset_state_three_or_aim((uint8_t)y_position, horse, p_tile_number, p_collision_distance, p_new_y_position, p_target_slot);
		return;
	}
}

/* Aims at a sprite from a window when the enemy faces left, otherwise resets the enemy's state to 3 and
   clears its timers. */
void aim_or_reset_state_three(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)OBJECT(enemy)->angle < 0)
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	else
	{
		OBJECT(enemy)->action = 3u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Resets the enemy's state to 3 and clears its timers when facing left, otherwise aims at a sprite from
   a window. */
void reset_state_three_or_aim(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	if ((int8_t)OBJECT(enemy)->angle < 0)
	{
		OBJECT(enemy)->action = 3u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
		aim_at_sprite_from_window_invoke(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Calls aim_at_sprite_from_window and merges the returned distance and target_y into the caller's output
   pointers. */
void aim_at_sprite_from_window_invoke(uint8_t aim_angle, uint32_t enemy, uint32_t *p_found_flags, uint32_t *p_distance, uint32_t *p_target_y, uint32_t *p_sprite_slot)
{
	uint32_t distance = *p_distance;
	uint32_t target_y = *p_target_y;

	aim_at_sprite_from_window(aim_angle, enemy, p_found_flags, &distance, &target_y, p_sprite_slot);
	*p_distance = (*p_distance & 0xFFFF0000u) | (distance & 0xFFFFu);
	*p_target_y = (*p_target_y & 0xFFFF0000u) | (target_y & 0xFFFFu);
}

/* Checks map and sprite collisions for a rider and, on a hit, increments the rider's hit counter and
   sets a leftward speed. */
void rider_check_rider_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = 0x38u;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u || (uint8_t)probe_tile_kind_0_15 == 3u)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = 0x18u;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 != 3u)
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->y_acceleration = -0x40;
		}
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Counts down the sprite frame and increments the frame byte while the object's direction is negative,
   clearing the animation bit. */
uint32_t update_facing_sprite_frame(uint32_t count, uint32_t object)
{
	count = update_sprite_frame_counter(count, object);
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) < 0)
	{
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
	}
	return count;
}

/* Checks for a collision at a fixed offset to the side of an enemy and resets its motion and clears a
   flag byte when one is found. */
void check_enemy_side_hit(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_x_speed, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_speed = 0, y_position = 0;

	x_speed = (uint16_t)x_position;
	fetch_x_offset_0_7 = x_speed;
	y_position = 0x18u;
	check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &x_speed, &y_position, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_hit_tile;
	if (carry)
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_speed = (*p_x_speed & 0xFFFF0000u) | (x_speed & 0xFFFFu);
}

/* Launches the enemy upward at speed 0x4C0 when the launch flag is set, resetting its position and
   velocity. */
void launch_enemy_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	direction = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x4C0u;
	ground_distance_0_7 = 0x4C0u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Checks sprite collision for a rider; on a hit it stops the rider's motion and increments the hit
   counter, or updates the frame counter when moving right. */
void rider_check_rider_contact(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(rider)->y_speed < -0x700)
	{
		OBJECT(rider)->y_speed = -0x700;
		OBJECT(rider)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(rider)->y_speed >> 8u) >= 0)
		updated_x_position = update_sprite_frame_counter(updated_x_position, rider);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		OBJECT(rider)->draw_order = 8u;
		OBJECT(rider + 0x80u)->draw_order = 8u;
		OBJECT(rider + 0x100u)->draw_order = 8u;
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			OBJECT(rider)->step++;
			OBJECT(rider)->animation_flags &= ~4u;
			OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks sprite collision for a rider and, on a hit with the rider's state flag set, resets motion or
   changes the rider's state based on the collision tile type. */
void rider_check_rider_state(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
	}
	else if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 3:
			flip_object_direction_wrapper(rider);
			break;
		case 1:
			face_right_walk_state(rider);
			break;
		case 2:
			face_left_walk_state(rider);
			break;
		case 4:
			enemy_set_walk_state(rider);
			break;
		case 5:
			enemy_state_noop_a();
			break;
		case 6:
			enemy_state_noop_b();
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
			enemy_set_idle_state(rider);
			break;
		case 8:
			enemy_set_special_state(rider);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the enemy's state flag then dispatches to the appropriate drift, collision, or animation
   handler based on its state byte. */
void dispatch_enemy_drift_state(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
	{
	case 6:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_rider_contact(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 7:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_rider_state(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_rider_dismount(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		drift_and_check_explosion(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		drift_and_check_rider(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		*p_updated_position = drift_and_animate_facing(*p_updated_position, enemy);
		return;
	case 4:
		enemy_drift_side_check(x_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 5:
		enemy_drift_and_launch(enemy, p_collision_distance, p_updated_position);
		return;
	}
}

/* Checks sprite collision for a rider and, on a hit, increments the hit counter, resets motion, and sets
   the rider's animation fields for a dismount or state change. */
void rider_check_rider_dismount(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->animation = 0x17u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x10u;
		OBJECT(rider + 0x80u)->draw_order = 0x10u;
		OBJECT(rider + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Applies the enemy's drift movement and then checks for an explosion collision. */
void drift_and_check_explosion(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	update_enemy_drift(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	check_enemy_explosion_collision(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
}

/* Applies the enemy's drift movement and then checks for a rider collision, preserving the upper half of
   the position result. */
void drift_and_check_rider(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t collision_result_tile = 0;

	update_enemy_drift(rider);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	rider_check_rider_collision(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &collision_result_tile, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (collision_result_tile & 0xFFFFu);
}

/* Applies the enemy's drift movement and counts down its facing sprite animation frame. */
uint32_t drift_and_animate_facing(uint32_t count, uint32_t enemy)
{
	update_enemy_drift(enemy);
	return update_facing_sprite_frame(count, enemy);
}

/* Applies the enemy's drift and then checks for a side collision, storing the hit tile, distance and
   slot. */
void enemy_drift_side_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t side_hit_result_tile = 0;

	update_enemy_drift(enemy);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	check_enemy_side_hit(x_position, tile_number, enemy, p_hit_tile, p_hit_distance, &side_hit_result_tile, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (side_hit_result_tile & 0xFFFFu);
}

/* Updates the enemy's drift and tries to launch it upward, passing back the updated speed and direction. */
void enemy_drift_and_launch(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;

	update_enemy_drift(enemy);
	launch_enemy_upward(enemy, &speed, p_direction);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Tries enter_state_20 on the rider, then dispatches a ground-collision check based on the rider's phase
   byte. */
void dispatch_ground_collision_phase(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t step = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	step = (uint16_t)(int8_t)OBJECT(rider)->step;
	carry = (step >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)step << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_ground_hit(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_ground_hit_bounce(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_ground_hit_slide(x_position, y_position, tile_number, rider, extend, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_check_ground_hit_transform(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Checks the map and sprites for a surface under the rider; on a hit the object enters the hit state,
   otherwise it resets to state seven. */
void rider_check_ground_hit(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		OBJECT(object)->step++;
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(object)->animation = 9u;
		OBJECT(object)->animation_flags = 0u;
		OBJECT(object)->draw_order = 0x10u;
		OBJECT(object + 0x80u)->draw_order = 0x10u;
		OBJECT(object + 0x100u)->draw_order = 0x10u;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for a surface under the rider and bounces the object upward with a new direction vector when a
   bounce flag is set. */
void rider_check_ground_hit_bounce(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t y = 0;
	uint32_t ignored = 0, object_2 = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored);
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)x_position;
	fetch_x_offset_0_7 = *p_updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		if ((OBJECT(object)->animation_flags & 4u) == 0u)
		{
			return;
		}
		OBJECT(object)->step++;
		OBJECT(object)->animation_flags &= ~4u;
		OBJECT(object + 0x80u)->animation_flags &= ~4u;
		y = OBJECT(object)->y;
		carry = y < 0x10u;
		extend = carry;
		OBJECT(object)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x10u), 4u, extend, 16);
		*p_collision_tile &= ~0xFFu;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->y_acceleration = -0x40;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | 0x480u;
		ground_distance_0_7 = *p_y_distance;
		object_2 = object;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object_2);
		return;
	}
	OBJECT(object)->action = 7u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->x_acceleration = 0;
	OBJECT(object)->x_speed = 0;
	OBJECT(object)->y_acceleration = 0;
	OBJECT(object)->y_speed = 0;
}

/* Checks for ground under the rider while sliding, clamping the fall speed and advancing the frame
   counter or triggering a hit. */
void rider_check_ground_hit_slide(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	if (OBJECT(object)->y_speed < -0x700)
	{
		OBJECT(object)->y_speed = -0x700;
		OBJECT(object)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(object)->y_speed >> 8u) >= 0)
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	else if (OBJECT(object)->action_time_byte <= (uint8_t)m68k_shift(M68K_ROR, OBJECT(object)->y, 4u, extend, 16))
		updated_x_position = update_sprite_frame_counter(updated_x_position, object);
	else
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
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
			OBJECT(object)->draw_order = 0x20u;
			OBJECT(object + 0x80u)->draw_order = 0x20u;
			OBJECT(object + 0x100u)->draw_order = 0x20u;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks for ground under the rider and on a hit changes the object's type or state based on the
   collision direction. */
void rider_check_ground_hit_transform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(object)->action = 7u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->x_acceleration = 0;
		OBJECT(object)->x_speed = 0;
		OBJECT(object)->y_acceleration = 0;
		OBJECT(object)->y_speed = 0;
	}
	else
	{
		OBJECT(object)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(object);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(object);
			break;
		case 4:
			set_enemy_type_fifteen(object);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates map animations for the rider, then checks collision for state 14 or resolves the upper hitbox
   for state 15 depending on the enemy's collision phase. */
void rider_state14_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			enemy_check_collision_state_14(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			enemy_upper_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 14. */
void enemy_check_collision_state_14(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	x_position_out = (uint16_t)x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0xEu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the enemy's upper hitbox, resetting it to state seven on a miss or
   moving it and picking a new state on a hit. */
void enemy_upper_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) != 0u)
	{
		new_y_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_hit_tile;
		if (carry == 0u)
		{
			OBJECT(enemy)->action = 7u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
		else
		{
			OBJECT(enemy)->y += (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 3:
				speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
				break;
			case 1:
				face_right_walk_state(enemy);
				break;
			case 2:
				face_left_walk_state(enemy);
				break;
			case 4:
				enemy_set_walk_state(enemy);
				break;
			case 5:
				enemy_state_noop_a();
				break;
			case 6:
				enemy_state_noop_b();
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
				enemy_set_idle_state(enemy);
				break;
			case 8:
				enemy_set_special_state(enemy);
				break;
			}
		}
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Updates map animations for the rider, then checks collision for state 15 or resolves the lower hitbox
   depending on the enemy's collision phase. */
void rider_state15_collision_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t updated_y_position = *p_updated_y_position;
	uint16_t y_position = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			enemy_check_collision_state_15(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			enemy_lower_collision_resolve(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &updated_y_position, p_target_slot);
			break;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 15. */
void enemy_check_collision_state_15(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->x_speed = 0;
	OBJECT(enemy)->y_acceleration = 0;
	OBJECT(enemy)->y_speed = 0;
	x_position_out = (uint16_t)x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0xFu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks for a sprite collision at the enemy's lower hitbox, resetting it to state seven on a miss or
   moving it and picking a new state on a hit. */
void enemy_lower_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_hit_tile, uint32_t *p_hit_distance, uint32_t *p_new_y_position, uint32_t *p_target_slot)
{
	uint32_t new_y_position = *p_new_y_position;
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0;
	uint32_t y_position_2 = 0;

	if ((OBJECT(enemy + 0x100u)->animation_flags & 4u) != 0u)
	{
		new_y_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = new_y_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_hit_tile, p_hit_distance, &new_y_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_hit_tile;
		if (carry == 0u)
		{
			OBJECT(enemy)->action = 7u;
			OBJECT(enemy)->step = 0u;
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
		}
		else
		{
			OBJECT(enemy)->y += (*p_hit_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
			{
			case 3:
				speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
				check_horse_landing(x_position, y_position, speed_x, tile_number, enemy, p_hit_tile, p_hit_distance, &new_y_position, p_target_slot);
				break;
			case 1:
				face_right_walk_state(enemy);
				break;
			case 2:
				face_left_walk_state(enemy);
				break;
			case 4:
				enemy_set_walk_state(enemy);
				break;
			case 5:
				enemy_state_noop_a();
				break;
			case 6:
				enemy_state_noop_b();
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
				enemy_set_idle_state(enemy);
				break;
			case 8:
				enemy_set_special_state(enemy);
				break;
			}
		}
	}
	*p_new_y_position = (*p_new_y_position & 0xFFFF0000u) | (new_y_position & 0xFFFFu);
}

/* Checks the rider's state flag then dispatches to the action handler for randomize, launch, landing, or
   full collision based on the state byte. */
void dispatch_rider_combat_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t action_step_offset = 0, y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	action_step_offset = (uint16_t)((uint32_t)(int8_t)OBJECT(rider)->step << 2);
	switch ((uint32_t)(int16_t)action_step_offset)
	{
	case 0:
		randomize_direction_and_check((uint8_t)x_position, tile_number, action_step_offset, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		rider_launch_upward_check(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Generates a random seed, writes a random direction byte to the rider, and resets its facing direction
   with a collision check. */
void randomize_direction_and_check(uint8_t x_position, uint32_t tile_number, uint32_t seed_value, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t collision_result_tile = 0;

	seed_value = generate_random_seed(seed_value);
	OBJECT(rider)->action_time_byte = (uint16_t)((seed_value & 0x70u) + 0xC0u) >> 4;
	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &collision_result_tile, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (collision_result_tile & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions, advances the collision phase, and resets
   speed and animation fields to their initial values. */
void rider_update_direction_reset(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_result_tile = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_result_tile, p_target_slot);
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation = 0x10u;
	OBJECT(enemy)->animation_flags = 0u;
	OBJECT(enemy)->draw_order = 4u;
	OBJECT(enemy + 0x80u)->draw_order = 4u;
	OBJECT(enemy + 0x100u)->draw_order = 4u;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (collision_result_tile & 0xFFFFu);
}

/* Updates the rider's facing direction from map collisions, then launches the enemy upward at high speed
   when the launch condition is met. */
void rider_launch_upward_check(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_y_position, p_target_slot);
	if (OBJECT(enemy)->action_time_byte == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_y_position);
	else if ((uint8_t)(OBJECT(enemy)->x >> 4) == OBJECT(enemy)->action_time_byte)
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_y_position);
}

/* Resets the enemy's facing flags, clears animation bits, and launches it upward at a faster speed. */
void enemy_launch_fast_upward(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint32_t speed = *p_speed;
	uint8_t angle = 0;

	OBJECT(enemy)->action_time_byte = 0u;
	angle = 0xC0u;
	if (OBJECT(enemy)->x < 0x100u)
		angle = 0x40u;
	OBJECT(enemy)->angle = angle;
	OBJECT(enemy + 0x80u)->angle = angle;
	OBJECT(enemy + 0x100u)->angle = angle;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	launch_faster_upward_projectile(enemy, &speed, p_direction);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Launches the enemy upward at speed 0x640 and clears the launch and facing flags when the launch flag
   is set. */
void launch_faster_upward_projectile(uint32_t enemy, uint32_t *p_speed, uint32_t *p_direction)
{
	uint16_t speed = (uint16_t)*p_speed;
	uint8_t direction = 0;
	uint32_t object = 0;

	if ((OBJECT(enemy)->animation_flags & 4u) == 0u)
		return;
	OBJECT(enemy)->step++;
	OBJECT(enemy)->animation_flags &= ~4u;
	OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	direction = 0u;
	OBJECT(enemy)->x_acceleration = 0;
	OBJECT(enemy)->y_acceleration = -0x40;
	speed = 0x640u;
	ground_distance_0_7 = 0x640u;
	object = enemy;
	*p_direction = set_sprite_direction_vector(direction, speed, object);
	*p_speed = (*p_speed & 0xFFFF0000u) | speed;
}

/* Clamps the vertical velocity, updates facing direction, and checks for a ground collision when
   falling, resetting the enemy's state and animation on landing. */
void rider_landing_collision_resolve(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_result_tile = 0, y_position_2 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &collision_result_tile, p_target_slot);
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) < 0 && OBJECT(enemy)->y <= 0xD0u)
	{
		collision_result_tile = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_result_tile;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &collision_result_tile, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(enemy)->x_acceleration = 0;
			OBJECT(enemy)->x_speed = 0;
			OBJECT(enemy)->y_acceleration = 0;
			OBJECT(enemy)->y_speed = 0;
			OBJECT(enemy)->step++;
			OBJECT(enemy)->draw_order = 8u;
			OBJECT(enemy + 0x80u)->draw_order = 8u;
			OBJECT(enemy + 0x100u)->draw_order = 8u;
		}
	}
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (collision_result_tile & 0xFFFFu);
}

/* Checks the rider's map and sprite collision, and on a hit dispatches to the type or state handler
   based on the collision tile value. */
void check_rider_full_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t ignored = 0, ignored_2 = 0, updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, &ignored, &ignored_2);
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(enemy)->action = 7u;
		OBJECT(enemy)->step = 0u;
		OBJECT(enemy)->x_acceleration = 0;
		OBJECT(enemy)->x_speed = 0;
		OBJECT(enemy)->y_acceleration = 0;
		OBJECT(enemy)->y_speed = 0;
	}
	else
	{
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
		{
		case 8:
			enemy_set_special_state(enemy);
			break;
		case 0:
		case 1:
		case 2:
		case 3:
		case 5:
		case 6:
		case 7:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
			set_enemy_type_ten(enemy);
			break;
		case 4:
			set_enemy_type_fifteen(enemy);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks the rider's state flag then dispatches to the motion handler for direction reset, upward
   launch, landing, or full collision based on the state byte. */
void dispatch_rider_motion_state(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		rider_landing_collision_resolve(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		check_rider_full_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 0:
		check_direction_and_reset((uint8_t)x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		launch_rider_upward_projectile(x_position, tile_number, rider, p_collision_tile, p_collision_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Resets the rider's facing direction from map collisions and preserves the upper half of the position
   result. */
void check_direction_and_reset(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	uint32_t collision_result_tile = 0;

	rider_update_direction_reset(x_position, tile_number, rider, p_collision_tile, p_collision_distance, &collision_result_tile, p_target_slot);
	*p_updated_position = (*p_updated_position & 0xFFFF0000u) | (collision_result_tile & 0xFFFFu);
}

/* Checks the rider's map collision and launches it upward, choosing the launch speed based on a flag in
   the enemy object. */
void launch_rider_upward_projectile(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	if (OBJECT(enemy)->action_time_byte == 0u)
		launch_faster_upward_projectile(enemy, p_collision_distance, p_updated_x_position);
	else
		enemy_launch_fast_upward(enemy, p_collision_distance, p_updated_x_position);
}

/* Checks the rider's map collision and dispatches to a shot collision check or state update based on the
   enemy's collision sub-state. */
void rider_check_shot_collision_state_10(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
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
		update_rider_map_direction(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)OBJECT(enemy)->step)
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
			enemy_check_collision_state_10(x_position, y_position, *p_tile_number, enemy, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
			enemy_check_shot_collision(x_position, enemy, p_tile_number, p_collision_tile, p_collision_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			set_object_state(enemy);
			break;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks sprite collision and on a hit advances the counter, moves the enemy by the collision distance,
   and sets state 10. */
void enemy_check_collision_state_10(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t x_position_out = 0, y_position_2 = 0;

	x_position_out = (uint16_t)x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_collision_distance, &x_position_out, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->step++;
		OBJECT(enemy)->y += (*p_collision_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(enemy)->animation = 0xAu;
		OBJECT(enemy)->animation_flags = 0u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
}

/* Checks a sprite collision for the enemy and, when hit, adjusts its speed and flags a nearby enemy of
   type nine. */
void enemy_check_shot_collision(uint16_t x_position, uint32_t enemy, uint32_t *p_tile_number, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_x_position_out, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t target_y = 0;
	uint32_t object = 0, x_position_out = 0, y_position = 0;

	x_position_out = (uint16_t)x_position;
	fetch_x_offset_0_7 = x_position_out;
	y_position = (uint16_t)probe_y_0_15;
	check_sprite_collision(*p_tile_number, enemy, 0u, p_tile_line, p_y_distance, &x_position_out, &y_position, &object, &carry, &extend);
	probe_tile_kind_0_15 = *p_tile_line;
	if (carry == 0u)
		set_enemy_flip_direction(enemy);
	else
	{
		OBJECT(enemy)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position_out = (uint16_t)x_position;
		fetch_x_offset_0_7 = x_position_out;
		target_y = (uint16_t)probe_y_0_15;
		x_position_out = (x_position_out & ~0xFFu) | (fetch_x_offset_0_7 & 0xFFu);
		find_closest_sprite_to_point((uint16_t)x_position_out, target_y, enemy, p_tile_number, p_y_distance, &object, &carry);
		if (carry && (uint8_t)*p_tile_number == 9u)
		{
			OBJECT(object)->state = 2u;
			OBJECT(object)->combat &= 0xEFu;
			OBJECT(object)->flags &= 0x7Fu;
			OBJECT(object + 0x80u)->flags &= 0x7Fu;
			OBJECT(enemy)->link = object;
		}
		OBJECT(enemy)->step++;
		OBJECT(enemy)->animation_flags &= ~4u;
		OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
	}
	*p_x_position_out = (*p_x_position_out & 0xFFFF0000u) | (x_position_out & 0xFFFFu);
	*p_target_slot = object;
}

/* Sets the object's state byte based on whether its timer has expired and a flag is set. */
void set_object_state(uint32_t object)
{
	if ((OBJECT(object)->animation_flags & 4u) == 0u)
		return;
	if (OBJECT(object)->link == 0u)
	{
		OBJECT(object)->action = 1u;
		OBJECT(object)->step = 0u;
		OBJECT(object)->sub_step = 0u;
		return;
	}
	OBJECT(object)->action = 0x18u;
	OBJECT(object)->step = 0u;
	OBJECT(object)->sub_step = 0u;
}

/* Checks the rider's ground collision beneath it and the map, landing on a valid tile or falling, and
   sets the rider's state accordingly. */
void rider_check_ground_collision(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t speed_x = 0, y_position = 0;
	uint32_t ignored = 0, left_caller = 0, object = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, &ignored);
	if (OBJECT(rider)->step == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		fetch_x_offset_0_7 = *p_y_position;
		y_position_3 = (uint16_t)probe_y_0_15;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry == 0u)
		{
			OBJECT(rider)->action = 7u;
			OBJECT(rider)->step = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			return;
		}
		OBJECT(rider)->step++;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->animation = 1u;
		OBJECT(rider)->animation_flags = 0u;
		OBJECT(rider)->draw_order = 0x20u;
		OBJECT(rider + 0x80u)->draw_order = 0x20u;
		OBJECT(rider + 0x100u)->draw_order = 0x20u;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x40u;
		OBJECT(rider)->angle = *p_collision_tile;
		OBJECT(rider + 0x80u)->angle = *p_collision_tile;
		OBJECT(rider + 0x100u)->angle = *p_collision_tile;
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | mem_read16(*p_target_slot + 0x76u);
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | (uint16_t)(*p_y_distance - OBJECT(rider)->speed);
		ground_distance_0_7 = *p_y_distance;
		object = rider;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)second_probe_x_0_15;
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u));
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 6u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	if ((uint8_t)probe_tile_kind_0_15 == 3u)
	{
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		speed_x = (uint16_t)(second_probe_x_0_15 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (probe_tile_number_8_15 & 0xFF00u);
		check_horse_landing(x_position, y_position, speed_x, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	fetch_x_offset_0_7 = *p_y_position;
	y_position_3 = (uint16_t)probe_y_0_15;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry == 0u)
	{
		OBJECT(rider)->action = 7u;
		OBJECT(rider)->step = 0u;
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		return;
	}
	OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
	switch ((uint32_t)(int8_t)probe_tile_kind_0_15)
	{
	case 3:
		flip_object_direction_wrapper(rider);
		return;
	case 1:
		face_right_walk_state(rider);
		return;
	case 2:
		face_left_walk_state(rider);
		return;
	case 4:
		enemy_set_walk_state(rider);
		return;
	case 5:
		enemy_state_noop_a();
		return;
	case 6:
		enemy_state_noop_b();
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
		enemy_set_idle_state(rider);
		return;
	case 8:
		dummy_stub();
		return;
	}
}

/* Empty function placeholder with no operations. */
void dummy_stub(void)
{
}

/* Dispatches a rider's map and fall collision check by the state at offset 0x73, calling the matching
   rider handler. */
void dispatch_rider_map_fall(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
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
		handle_rider_fall_collision(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_map_movement(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_map_collision_and_fall(x_position, tile_number, rider, extend, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 12:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		check_map_collision_landing(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 16:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		*p_y_position = fetch_x_offset_16_31 & ~0xFFFFu;
		check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Checks map and sprite collisions for a rider and handles the landing or falling state, including a
   horse dismount, a sound, and a possible drop item. */
void handle_rider_fall_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t carry = 0, extend = 0;
	uint8_t angle = 0, hit_state = 0, sound_byte = 0;
	uint16_t y = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, link_or_position_x = 0, linked_object_slot = 0, updated_y_position = 0, y_position_2 = 0;
	uint32_t link = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, p_y_distance, &ignored, &ignored_2);
	link = OBJECT(rider)->link;
	link_or_position_x = link;
	if (link != 0u)
	{
		linked_object_slot = link_or_position_x;
		if (OBJECT(linked_object_slot)->state < 8u)
		{
			OBJECT(linked_object_slot)->state = 3u;
			OBJECT(linked_object_slot)->y_acceleration = -0x40;
		}
		OBJECT(rider)->link &= 0xFFFF0000u;
		OBJECT(rider)->link &= 0xFFFFu;
	}
	updated_y_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_y_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_y_position, &y_position_2, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = collision_tile;
	updated_y_position = (updated_y_position & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)fetch_x_offset_0_7, 1u, extend, 8);
	hit_state = OBJECT(rider)->hit & 0xFu;
	if (hit_state == 3u)
	{
		OBJECT(rider)->action = 0x22u;
		OBJECT(rider)->step = 0u;
		fetch_x_offset_0_7 = updated_y_position;
	}
	else if ((uint8_t)updated_y_position == 0u || hit_state != 4u)
	{
		if (hit_state == 5u)
		{
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, linked_object_slot);
			OBJECT(rider)->action = 0x24u;
			OBJECT(rider)->step = 0u;
			fetch_x_offset_0_7 = updated_y_position;
		}
		else
		{
			OBJECT(rider)->step++;
			OBJECT(rider)->flags &= ~8u;
			OBJECT(rider)->mirrored = 0u;
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			angle = 0x40u;
			if ((OBJECT(rider)->hit & 0x80u) == 0u)
				angle = (uint8_t)(0u - angle);
			OBJECT(rider)->angle = angle;
			OBJECT(rider + 0x80u)->angle = angle;
			OBJECT(rider + 0x100u)->angle = angle;
			OBJECT(rider)->sub_step = 0u;
			updated_y_position = (uint16_t)x_position;
			fetch_x_offset_0_7 = updated_y_position;
			d7 = y_position;
			check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &updated_y_position, &d7, p_target_slot, &carry, &extend);
			probe_tile_kind_0_15 = collision_tile;
			if (carry)
			{
				d7 = generate_random_seed(d7);
				if ((uint8_t)d7 >= 0x60u)
				{
					collision_tile = (collision_tile & ~0xFFFFu) | (probe_tile_kind_0_15 & 0x400u);
					collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
					probe_tile_kind_0_15 = collision_tile;
					OBJECT(rider)->sub_step = collision_tile;
					y = OBJECT(rider)->y;
					carry = y < 0x18u;
					extend = carry;
					OBJECT(rider)->action_time_byte = m68k_shift(M68K_ROR, (uint16_t)(y - 0x18u), 4u, extend, 16);
				}
			}
			sound_byte = 8u;
			queue_or_play_sound(sound_byte, linked_object_slot);
			OBJECT(rider)->animation = 0x20u;
			OBJECT(rider)->animation_flags = 0u;
		}
	}
	else
	{
		OBJECT(rider)->action = 0x23u;
		OBJECT(rider)->step = 0u;
		fetch_x_offset_0_7 = updated_y_position;
	}
	*p_collision_tile = collision_tile;
	*p_updated_y_position = (*p_updated_y_position & 0xFFFF0000u) | (updated_y_position & 0xFFFFu);
}

/* Checks map collision for a rider and handles the horse jump-off state by setting the rider's direction
   vector and clearing the jump flag. */
void update_rider_map_movement(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t object = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, rider, &collision_tile, &y_distance, p_y_position, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->animation_flags &= ~4u;
		OBJECT(rider + 0x80u)->animation_flags &= ~4u;
		if ((OBJECT(rider)->hit & 0xFu) == 5u)
		{
			OBJECT(rider)->sub_step = 0u;
			collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
			if ((int8_t)OBJECT(rider)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			ground_distance_0_7 = y_distance;
			object = rider;
			*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 0xF0u;
			if ((int8_t)OBJECT(rider)->angle < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->y_acceleration = -0x40;
			y_distance = (y_distance & ~0xFFFFu) | 0x300u;
			ground_distance_0_7 = y_distance;
			object = rider;
			*p_y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
}

/* Checks for a map collision beneath the enemy and handles falling off ledges, adjusting its state and
   position when the ground disappears. */
void check_map_collision_and_fall(uint16_t x_position, uint32_t tile_number, uint32_t enemy, uint32_t extend, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_new_x_position, uint32_t *p_target_slot)
{
	uint32_t collision_tile = *p_collision_tile;
	uint32_t y_distance = *p_y_distance;
	uint32_t carry = 0;
	uint16_t sprite_flags = 0;
	uint32_t collision_probe_x = 0, ignored = 0, new_x_position = 0, y_position = 0;
	uint16_t stack = 0, saved_probe_tile_kind_0 = 0;

	if (OBJECT(enemy)->y_speed < -0x700)
	{
		OBJECT(enemy)->y_speed = -0x700;
		OBJECT(enemy)->y_acceleration = 0;
	}
	if ((int8_t)(uint8_t)(OBJECT(enemy)->y_speed >> 8u) >= 0)
	{
		new_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = new_x_position;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &y_distance, &new_x_position, p_target_slot);
	}
	else if (OBJECT(enemy)->sub_step == 0u || (uint8_t)m68k_shift(M68K_ROR, OBJECT(enemy)->y, 4u, extend, 16) < OBJECT(enemy)->action_time_byte)
	{
		collision_probe_x = (uint16_t)x_position;
		fetch_x_offset_0_7 = collision_probe_x;
		sprite_flags = 0xFFE8u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &y_distance, &collision_probe_x, &ignored);
		new_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = new_x_position;
		y_position = 0xFFE8u;
		check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &new_x_position, &y_position, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = collision_tile;
		if (carry && (uint8_t)probe_tile_kind_0_15 < 8u)
		{
			if ((uint8_t)probe_tile_kind_0_15 == 3u)
			{
				OBJECT(enemy)->x_speed = 0;
				saved_probe_tile_kind_0 = probe_tile_kind_0_15;
				stack = (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				new_x_position = (uint16_t)x_position;
				fetch_x_offset_0_7 = new_x_position;
				y_position = 0xFFE0u;
				check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &y_distance, &new_x_position, &y_position, p_target_slot, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = collision_tile;
					y_distance = (int16_t)stack;
					ground_distance_0_7 = y_distance;
					if ((uint8_t)probe_tile_kind_0_15 == 4u)
					{
						OBJECT(enemy)->animation = 0x21u;
						OBJECT(enemy)->animation_flags = 0u;
					}
					OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
					OBJECT(enemy)->x_acceleration = 0;
					OBJECT(enemy)->x_speed = 0;
					OBJECT(enemy)->y_acceleration = 0;
					OBJECT(enemy)->y_speed = 0;
					OBJECT(enemy)->animation_flags &= ~4u;
					OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
					OBJECT(enemy)->step++;
				}
				else
				{
					collision_tile = (int16_t)saved_probe_tile_kind_0;
					probe_tile_kind_0_15 = collision_tile;
					y_distance = (int16_t)stack;
					ground_distance_0_7 = y_distance;
				}
			}
			else if (OBJECT(enemy)->sub_step == 0u || (probe_tile_kind_0_15 & 0x400u) == 0u)
			{
				if ((uint8_t)probe_tile_kind_0_15 == 4u)
				{
					OBJECT(enemy)->animation = 0x21u;
					OBJECT(enemy)->animation_flags = 0u;
				}
				OBJECT(enemy)->y += (y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
				OBJECT(enemy)->x_acceleration = 0;
				OBJECT(enemy)->x_speed = 0;
				OBJECT(enemy)->y_acceleration = 0;
				OBJECT(enemy)->y_speed = 0;
				OBJECT(enemy)->animation_flags &= ~4u;
				OBJECT(enemy + 0x80u)->animation_flags &= ~4u;
				OBJECT(enemy)->step++;
			}
		}
	}
	else
		new_x_position = update_sprite_frame_counter(new_x_position, enemy);
	*p_collision_tile = collision_tile;
	*p_y_distance = y_distance;
	*p_new_x_position = (*p_new_x_position & 0xFFFF0000u) | (new_x_position & 0xFFFFu);
}

/* Updates the map collision animation flags and, when the object is on a surface, advances its surface
   timer. */
void check_map_collision_landing(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t sprite_flags = 0, tile_line = 0;

	tile_line = (uint16_t)tile_number;
	fetch_x_offset_0_7 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	if ((OBJECT(self_object)->animation_flags & 4u) != 0u)
	{
		OBJECT(self_object)->step++;
		OBJECT(self_object)->action_time = 0x3Fu;
	}
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Updates map collision flags, toggles a bit on the object's state bytes from the collision data, and
   decrements the object's surface timer, resetting its position when it reaches zero. */
void check_map_collision_on_surface(uint16_t tile_number, uint32_t target_object, uint32_t self_object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_tile_line, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint8_t surface_flags_mask = 0;
	uint32_t sprite_flags = 0;
	uint16_t action_time = 0;

	tile_line |= (uint16_t)tile_number;
	fetch_x_offset_0_7 = tile_line;
	sprite_flags = 0xFFE8u;
	update_map_collision_animations(target_object, self_object, p_collision_tile, p_y_distance, &tile_line, &sprite_flags, p_target_slot);
	tile_line = LINKED(tile_line, OBJECT(self_object)->action_time);
	surface_flags_mask = (uint8_t)(uint16_t)tile_line;
	tile_line = LINKED(tile_line, (uint16_t)tile_line >> 4);
	tile_line = LINKED(tile_line, (uint16_t)(tile_line << 1));
	tile_line = LINKED(tile_line, data_04ac88[(uint16_t)tile_line / 2u]);
	if ((tile_line & shl32(1u, (int)(surface_flags_mask & 0xFu))) != 0u)
	{
		OBJECT(self_object)->flags |= 0x80u;
		OBJECT(self_object + 0x80u)->flags |= 0x80u;
	}
	else
	{
		OBJECT(self_object)->flags &= 0x7Fu;
		OBJECT(self_object + 0x80u)->flags &= 0x7Fu;
	}
	action_time = OBJECT(self_object)->action_time;
	OBJECT(self_object)->action_time = action_time - 1u;
	if (action_time == 0u)
	{
		OBJECT(self_object)->flags = 0u;
		OBJECT(self_object)->contact_mask = 0u;
		OBJECT(self_object)->rest_y = 0u;
		OBJECT(self_object)->sprite_control = 0u;
		OBJECT(self_object)->draw_order = 0u;
		OBJECT(self_object)->frame_extra = 0u;
	}
	fetch_x_offset_0_7 = tile_line;
	*p_tile_line = (*p_tile_line & 0xFFFF0000u) | (tile_line & 0xFFFFu);
}

/* Dispatches a rider's per-frame step update by the state at offset 0x73, calling the matching rider
   step handler. */
void dispatch_rider_step_update(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;

	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
		y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
		update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 2:
		update_rider_dismount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 3:
		update_rider_idle_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_surface_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	}
}

/* Updates the rider's facing and checks for a sprite collision, resetting vertical speed and advancing
   the step counter on a hit or nudging the rider upward on a miss. */
void update_rider_running_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t collision_probe_y = 0, ignored = 0, ignored_2 = 0, updated_x_position = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &ignored, &ignored_2);
	OBJECT(rider)->flags &= ~8u;
	updated_x_position = (uint16_t)x_position;
	fetch_x_offset_0_7 = updated_x_position;
	collision_probe_y = y_position;
	check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &collision_probe_y, p_target_slot, &carry, &extend);
	probe_tile_kind_0_15 = *p_collision_tile;
	if (carry)
	{
		OBJECT(rider)->step += 2u;
		OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
		OBJECT(rider)->x_acceleration = 0;
		OBJECT(rider)->x_speed = 0;
		OBJECT(rider)->y_acceleration = 0;
		OBJECT(rider)->y_speed = 0;
		push_wave_command(collision_probe_y, rider);
	}
	else
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->y_acceleration = -0x40;
		push_wave_command(collision_probe_y, rider);
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Clamps the rider's vertical speed when falling too fast, then checks for a sprite collision to land
   and advance the step counter. */
void update_rider_falling_step(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t updated_x_position = 0, y_position_2 = 0;

	update_rider_map_direction(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if (OBJECT(rider)->y_speed < -0x700)
	{
		OBJECT(rider)->y_speed = -0x700;
		OBJECT(rider)->y_acceleration = 0;
	}
	if (OBJECT(rider)->y_speed < 0)
	{
		updated_x_position = (uint16_t)x_position;
		fetch_x_offset_0_7 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, rider, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		probe_tile_kind_0_15 = *p_collision_tile;
		if (carry)
		{
			OBJECT(rider)->y += (*p_y_distance & ~0xFFu) | (ground_distance_0_7 & 0xFFu);
			OBJECT(rider)->x_acceleration = 0;
			OBJECT(rider)->x_speed = 0;
			OBJECT(rider)->y_acceleration = 0;
			OBJECT(rider)->y_speed = 0;
			OBJECT(rider)->step++;
		}
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations, resets the sprite and animation state, advances the step counter, and
   plays a sound. */
void update_rider_dismount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint8_t sound_byte = 0;
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	OBJECT(rider)->animation = 0x22u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	sound_byte = 0x20u;
	queue_or_play_sound(sound_byte, 0u);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Updates the rider's animations and, when a flag bit is set, advances the step counter and sets the
   animation frame to a fixed value. */
void update_rider_idle_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	if ((OBJECT(rider)->animation_flags & 4u) != 0u)
	{
		OBJECT(rider)->step++;
		OBJECT(rider)->action_time = 0x3Fu;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Merges the saved x position and delegates to a surface map collision check that updates the rider's
   surface state and timers. */
void update_rider_surface_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	*p_updated_x_position = fetch_x_offset_16_31 & ~0xFFFFu;
	check_map_collision_on_surface(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
}

/* Dispatches to the appropriate position or animation update for the rider based on its step state byte. */
void dispatch_rider_position_update(uint8_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_position, uint32_t *p_target_slot)
{
	switch ((uint32_t)(int8_t)OBJECT(rider)->step)
	{
	case 0:
		update_rider_running_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 1:
		update_rider_falling_position(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 2:
		update_rider_mount_step(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 3:
		check_rider_map_animations(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	case 4:
		check_rider_surface_collision(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_position, p_target_slot);
		return;
	}
}

/* Runs the rider's running step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_running_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_probe_x = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_running_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &collision_probe_x, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_probe_x & 0xFFFFu);
}

/* Runs the rider's falling step update and merges the resulting low word into the caller's updated
   position. */
void update_rider_falling_position(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t collision_probe_x = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_falling_step(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &collision_probe_x, p_target_slot);
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (collision_probe_x & 0xFFFFu);
}

/* Updates the rider's animations, sets the sprite animation state, and advances the step counter. */
void update_rider_mount_step(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	OBJECT(rider)->animation = 0x23u;
	OBJECT(rider)->animation_flags = 0u;
	OBJECT(rider)->step++;
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}

/* Checks map collision for the rider's animation and, when the object is riding a cart, increments its
   timer and resets its surface timer. */
void check_rider_map_animations(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint16_t y_position = 0;
	uint32_t ignored = 0, updated_x_position = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (probe_x_8_15 & 0xFF00u));
	y_position = (uint16_t)(probe_y_0_15 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, &ignored, p_target_slot);
	if ((OBJECT(object)->animation_flags & 4u) != 0u)
	{
		OBJECT(object)->step++;
		OBJECT(object)->action_time = 0x3Fu;
	}
	*p_updated_x_position = (*p_updated_x_position & 0xFFFF0000u) | (updated_x_position & 0xFFFFu);
}
