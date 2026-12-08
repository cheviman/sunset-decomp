/**
 *    Name:        game_24.c
 *    Description: the game's functions, part 24 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

/* Steps an enemy's action state machine on the ground, trying cart-riding first and otherwise advancing
   the action timer or setting the facing direction and speed. */
void step_enemy_action_ground(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(enemy + 0x73u) != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, &direction, &speed, p_y_speed);
		io_write8(enemy + 0x73u, 1u);
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 1u);
		io_write8(enemy + 0x16u, 0u);
		direction = (direction & ~0xFFu) | io_read8(enemy + 0x26u);
		a4 = enemy;
		speed = io_read16(a4 + 0x76u);
		r79 = speed;
		*p_y_speed = set_sprite_direction_vector((uint8_t)direction, (uint16_t)speed, a4);
	}
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_left_caller = left_caller;
}

/* Unused: Transitions the enemy to state 0x18 and resets its motion when it is inside the window bounds,
   with a countdown timer variant. */
void unreached_04b0d0(uint32_t enemy)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_window_bounds(enemy, &ignored, &carry);
	if (carry == 0u)
		return;
	if (mem_read8(enemy + 0x72u) != 0u)
	{
		t1 = mem_read8(enemy + 0x72u);
		mem_write8(enemy + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(enemy + 0x2Au, 0x18u);
			mem_write8(enemy + 0x73u, 0u);
			mem_write16(enemy + 0x7Au, 0u);
			mem_write16(enemy + 0x78u, 0u);
			mem_write16(enemy + 0x7Eu, 0u);
			mem_write16(enemy + 0x7Cu, 0u);
		}
		return;
	}
	mem_write8(enemy + 0x2Au, 0x18u);
	mem_write8(enemy + 0x73u, 0u);
	mem_write16(enemy + 0x7Au, 0u);
	mem_write16(enemy + 0x78u, 0u);
	mem_write16(enemy + 0x7Eu, 0u);
	mem_write16(enemy + 0x7Cu, 0u);
}

/* Steps the enemy's ground action state machine, trying cart-riding first and otherwise advancing the
   action timer or setting facing direction and speed. */
void step_enemy_ground_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;

	step_enemy_action_ground(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed, p_left_caller);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Steps an enemy's action state machine in the air, trying cart-riding first and resetting the enemy to
   a ground state once it has fallen far enough. */
void step_enemy_action_airborne(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t direction = *p_direction;
	uint32_t speed = *p_speed;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(enemy + 0x73u) != 0u)
	{
		enemy_step_action_with_speed(enemy, p_x_position, p_y_position, &direction, &speed, p_y_speed);
		io_write8(enemy + 0x73u, 1u);
		if (io_read16(enemy + 0x50u) >= 0x160u)
		{
			io_write16(enemy + 0x76u, 0x300u);
			io_write8(enemy + 0x2Au, 1u);
			io_write8(enemy + 0x73u, 0u);
		}
	}
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x13u, 3u);
		io_write8(enemy + 0x16u, 0u);
		direction = (direction & ~0xFFu) | io_read8(enemy + 0x26u);
		a4 = enemy;
		speed = io_read16(a4 + 0x76u);
		r79 = speed;
		*p_y_speed = set_sprite_direction_vector((uint8_t)direction, (uint16_t)speed, a4);
	}
	*p_direction = direction;
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
	*p_left_caller = left_caller;
}

/* Steps the airborne enemy's action state machine, saving the low word of the speed across the call. */
void step_airborne_enemy_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_direction, uint32_t *p_speed, uint32_t *p_y_speed, uint32_t *p_left_caller)
{
	uint32_t speed = *p_speed;

	step_enemy_action_airborne(enemy, p_x_position, p_y_position, p_direction, &speed, p_y_speed, p_left_caller);
	*p_speed = (*p_speed & 0xFFFF0000u) | (speed & 0xFFFFu);
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_state_step(void)
{
}

/* Empty function placeholder with no operations. */
void skip_enemy_action_tail(void)
{
}

/* An empty function that does nothing when called. */
void skip_enemy_action_handler(void)
{
}

/* Copies the direction-related flags from the object's byte at 0x26 into three other offset fields. */
void set_object_direction_flags(uint32_t object)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)((io_read8(object + 0x26u) & 0x80u) + 0x40u);
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
}

/* Steps the enemy's action state machine by its state byte and updates its speed and position through
   the matching handler. */
void enemy_step_action_with_speed(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		speed_y = check_cart_position_limit(speed_y, enemy);
		break;
	case 4:
		tick_entity_action_state(d7, enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y);
		break;
	case 8:
		enemy_step_down_check_bounds(enemy, &speed_x, &speed_y);
		break;
	case 12:
		update_object_action_timer(enemy);
		break;
	case 16:
		handle_object_action_state(enemy);
		break;
	case 20:
		force_object_action_complete(enemy);
		break;
	case 24:
		reset_object_action_state(enemy);
		break;
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Checks the cart's position against the window bounds and returns the x position, resetting its speed
   and advancing its frame when it reaches the limit. */
uint32_t check_cart_position_limit(uint32_t x_position, uint32_t cart)
{
	uint32_t carry = 0;

	check_window_bounds(cart, &x_position, &carry);
	if (carry)
	{
		io_write32(cart + 0x48u, 0x15790u);
		io_write8(cart + 0x36u, 0u);
		io_write8(cart + 0x74u, TABLE8(data_01599c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(cart + 0x72u, 0u);
		io_write8(cart + 0x75u, io_read8(cart + 0x75u) + 1u);
	}
	return x_position;
}

/* Counts down the entity's action delay and, when it expires, decrements the sprite frame timer and
   recomputes sprite speeds, resetting the action state or advancing the frame counter. */
void tick_entity_action_state(uint32_t sprite_slot, uint32_t entity, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_speed_x, uint32_t *p_speed_y)
{
	uint32_t speed_x = *p_speed_x;
	uint32_t speed_y = *p_speed_y;
	uint32_t sprite = 0;
	uint8_t t1 = 0;

	if (io_read8(entity + 0x72u) == 0u)
	{
		io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
		compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
		if (io_read8(sprite + 0x12u) == 0u)
			reset_object_action_state(entity);
		else
			io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(entity + 0x72u);
		io_write8(entity + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(entity + 0x74u, io_read8(entity + 0x74u) - 1u);
			compute_entity_sprite_speeds(entity, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y, &sprite_slot, &sprite);
			if (io_read8(sprite + 0x12u) == 0u)
				reset_object_action_state(entity);
			else
				io_write8(entity + 0x75u, io_read8(entity + 0x75u) + 1u);
		}
	}
	*p_speed_x = (*p_speed_x & 0xFFFF0000u) | (speed_x & 0xFFFFu);
	*p_speed_y = (*p_speed_y & 0xFFFF0000u) | (speed_y & 0xFFFFu);
}

/* Computes the enemy's facing angle, decrements its step counter, and checks window bounds to reset or
   advance. */
void enemy_step_down_check_bounds(uint32_t enemy, uint32_t *p_angle, uint32_t *p_direction)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = enemy;
	lookup_sprite_table(a4, &ignored, &a6, &zero);
	compute_sprite_facing_from_offset(enemy, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(enemy + 0x28u);
	io_write8(enemy + 0x1A6u, d7);
	io_write8(enemy + 0x226u, d7);
	io_write8(enemy + 0x13u, 0xCu);
	io_write8(enemy + 0x16u, 0u);
	t1 = io_read8(enemy + 0x74u);
	io_write8(enemy + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) - 1u);
	else
	{
		check_window_bounds(enemy, &d6, &carry);
		if (carry == 0u)
			reset_object_action_state(enemy);
		else
			io_write8(enemy + 0x75u, io_read8(enemy + 0x75u) + 1u);
	}
	*p_angle = (*p_angle & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_direction = (*p_direction & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Increments the object's timer at offset 0x75 and sets a flag bit when the action bit at 0x216 is
   active. */
void update_object_action_timer(uint32_t object)
{
	if ((io_read8(object + 0x216u) & 4u) != 0u)
	{
		io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
		io_write8(object + 0x39u, io_read8(object + 0x39u) | 0x10u);
	}
}

/* Steps the object's action state, clearing movement flags and advancing the timer, or setting a jump
   frame and animation when the action bit is set. */
void handle_object_action_state(uint32_t object)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(object + 0x75u, 6u);
		return;
	}
	t2 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(object + 0x216u, io_read8(object + 0x216u) & ~4u);
	t3 = io_read8(object + 0x39u);
	io_write8(object + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(object + 0x75u, 1u);
		io_write8(object + 0x72u, 0x10u);
		io_write8(object + 0x74u, TABLE8(data_01599c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(object + 0x75u, io_read8(object + 0x75u) + 1u);
}

/* Forces the object's action timer to its final value when the action bit is set. */
void force_object_action_complete(uint32_t object)
{
	if ((io_read8(object + 0x216u) & 4u) != 0u)
		io_write8(object + 0x75u, 6u);
}

/* Resets the object's action state by clearing the action offset, incrementing a counter, and zeroing
   the timer. */
void reset_object_action_state(uint32_t object)
{
	io_write8(object + 0x72u, 0u);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
}

/* Steps a cart-riding enemy's action state by its state byte, starting the ride if it has not begun, or
   finding the nearest cart. */
void step_cart_riding_action(uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag, uint32_t *p_nearest_offset, uint32_t *p_cart_count, uint32_t *p_left_caller)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = start_cart_riding(enemy, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			set_cart_riding_direction(enemy);
			break;
		case 4:
			set_enemy_state_3(enemy);
			break;
		case 8:
			reset_enemy_action_state(d7, enemy);
			break;
		case 12:
			check_enemy_reached_position(enemy);
			break;
		case 16:
			step_enemy_action_no_speed((uint16_t)*p_nearest_offset, (uint16_t)*p_cart_count, enemy, p_x_position, p_y_position, p_speed_flag);
			break;
		case 20:
			set_enemy_state_11(enemy);
			break;
		case 24:
			enemy_state_handler_stub();
			break;
		}
		find_nearest_cart(enemy, p_nearest_offset, p_cart_count);
	}
	*p_left_caller = left_caller;
}

/* Advances the cart's frame counter, sets riding directions on all riders, and updates the sprite
   direction vector from the cart's facing and speed. */
void set_cart_riding_direction(uint32_t cart)
{
	uint8_t direction = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
	set_riding_directions(cart);
	io_write8(cart + 0x13u, 0xAu);
	io_write8(cart + 0x16u, 0u);
	direction = io_read8(cart + 0x26u);
	a4 = cart;
	d5 = io_read16(a4 + 0x76u);
	r79 = d5;
	set_sprite_direction_vector(direction, d5, a4);
}

/* Sets the enemy's state byte to 3, clears the field at offset 0x16, and advances the enemy's step
   counter. */
void set_enemy_state_3(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 3u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
}

/* Resets the enemy's action type and flags, increments its action counter, and generates a new random
   aim delay. */
void reset_enemy_action_state(uint32_t random_seed, uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	random_seed = generate_random_seed(random_seed);
	io_write16(enemy + 0x74u, (random_seed & 0x20u) + 0x60u);
}

/* Checks if the enemy has reached its target position; if so, resets the timer and advances the step
   counter, or transitions to state 13 when a threshold at offset 0x54 is met. */
void check_enemy_reached_position(uint32_t enemy)
{
	if ((int16_t)io_read16(enemy + 0x74u) <= (int16_t)io_read16(enemy + 0x50u))
	{
		io_write16(enemy + 0x7Cu, 0x180u);
		if ((int16_t)io_read16(enemy + 0x54u) >= 0x36)
		{
			io_write16(enemy + 0x7Cu, 0u);
			io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
			io_write8(enemy + 0x75u, 0u);
			io_write8(enemy + 0x13u, 0xDu);
			io_write8(enemy + 0x16u, 0u);
		}
	}
}

/* Steps the enemy's action state machine by its state byte, passing the speed and position pointers
   through without modifying them. */
void step_enemy_action_no_speed(uint16_t speed_x, uint16_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	enemy_step_action_no_speed(speed_x, speed_y, enemy, p_x_position, p_y_position, p_speed_flag);
}

/* Steps the enemy's action state machine by its state byte without updating the speed or position
   outputs. */
void enemy_step_action_no_speed(uint32_t speed_x, uint32_t speed_y, uint32_t enemy, uint32_t *p_x_position, uint32_t *p_y_position, uint32_t *p_speed_flag)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(enemy + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		tick_entity_action_state(d7, enemy, p_x_position, p_y_position, p_speed_flag, &speed_x, &speed_y);
		return;
	case 8:
		enemy_step_down_check_bounds(enemy, &ignored, &ignored_2);
		return;
	case 12:
		update_object_action_timer(enemy);
		return;
	case 16:
		handle_object_action_state(enemy);
		return;
	case 20:
		force_object_action_complete(enemy);
		return;
	case 24:
		reset_object_action_state(enemy);
		return;
	case 0:
		check_cart_position_limit_alt(enemy);
		return;
	}
}

/* Checks the cart's position against the window bounds and resets its speed and advances its frame when
   it reaches the limit, using a different data table. */
void check_cart_position_limit_alt(uint32_t cart)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_window_bounds(cart, &ignored, &carry);
	if (carry)
	{
		io_write32(cart + 0x48u, 0x157ACu);
		io_write8(cart + 0x36u, 0u);
		io_write8(cart + 0x74u, TABLE8(data_0159bc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(cart + 0x72u, 0u);
		io_write8(cart + 0x75u, io_read8(cart + 0x75u) + 1u);
	}
}

/* Sets the enemy's state byte to 11, clears the field at offset 0x16, advances the step counter, and
   sets two motion-related values at offsets 0x7C and 0x7A. */
void set_enemy_state_11(uint32_t enemy)
{
	io_write8(enemy + 0x13u, 0xBu);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Cu, 0xFF40u);
	io_write16(enemy + 0x7Au, 0xFFF5u);
}

/* Empty handler function for an enemy state that performs no actions. */
void enemy_state_handler_stub(void)
{
}

/* Plays a hit sound, spawns an explosion, or resets the enemy's timer depending on its hit response
   counter. */
void enemy_hit_response(uint32_t enemy)
{
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		enemy_play_hit_sound(enemy);
		return;
	case 1:
		enemy_spawn_explosion_child(enemy);
		return;
	case 2:
		reset_enemy_if_timer_low(enemy);
		return;
	}
}

/* Increments the enemy's hit counter, clears a movement flag, and plays a hit sound. */
void enemy_play_hit_sound(uint32_t enemy)
{
	uint8_t sound_byte = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	sound_byte = 6u;
	queue_or_play_sound(sound_byte, 0u);
}

/* Unused: Sets the enemy's type byte to 0x24 and resets the step counter at offset 0x73 to zero. */
void unreached_04b432(uint32_t enemy)
{
	mem_write8(enemy + 0x2Au, 0x24u);
	mem_write8(enemy + 0x73u, 0u);
}

/* Resets the enemy's state, plays an explosion sound, and spawns a linked explosion object at the
   enemy's position. */
void enemy_spawn_explosion_child(uint32_t enemy)
{
	uint8_t d7_2 = 0, sound_byte = 0;
	uint16_t d7 = 0;
	uint32_t a1 = 0;

	io_write8(enemy + 0x21u, 3u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	io_write16(enemy + 0x7Au, 0xFFE0u);
	io_write8(enemy + 0x13u, 0x20u);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x5Cu, 0u);
	io_write16(enemy + 0xDCu, 0u);
	io_write16(enemy + 0x15Cu, 0u);
	io_write8(enemy + 0x6Cu, io_read8(enemy + 0xECu));
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	sound_byte = 0x13u;
	queue_or_play_sound(sound_byte, 0u);
	a1 = enemy + 0x180u;
	io_write8(a1 + 0x20u, 0xFu);
	io_write8(a1 + 0x21u, 3u);
	io_write32(a1 + 0x4Cu, io_read32(enemy + 0x4Cu));
	io_write8(a1 + 0x2Au, 0x22u);
	io_write16(a1 + 0x5Cu, 0u);
	io_write16(a1 + 0xDCu, 0u);
	io_write16(a1 + 0x15Cu, 0u);
	io_write16(a1 + 0x22u, io_read16(enemy + 0x22u));
	io_write8(a1 + 0x71u, io_read8(enemy + 0x71u));
	io_write16(a1 + 0x76u, io_read16(enemy + 0x76u));
	io_write16(a1 + 0x50u, io_read16(enemy + 0x50u));
	d7 = (uint16_t)(io_read16(enemy + 0x54u) + 0x18u);
	io_write16(a1 + 0x54u, d7);
	io_write16(a1 + 0x74u, d7 - 0x38u);
	io_write8(a1 + 0x16Cu, io_read8(enemy + 0x1ECu));
	d7_2 = io_read8(enemy + 0x16Cu);
	io_write8(enemy + 0x16Cu, 0u);
	io_write8(a1 + 0x6Cu, d7_2);
	io_write8(a1 + 0xECu, d7_2);
	r49 = a1;
}

/* Resets the enemy's timer fields at offsets 0x78 and 0x7A to zero and clears a flag bit when the timer
   value drops below 32. */
void reset_enemy_if_timer_low(uint32_t enemy)
{
	if (io_read16(enemy + 0x78u) < 0x20u)
	{
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) & 0x7Fu);
	}
}

/* Dispatches the cart's arrival state machine by its current step, calling the appropriate handler for
   each phase of the arrival sequence. */
void dispatch_cart_arrival_state(uint32_t cart)
{
	switch ((uint32_t)(int8_t)io_read8(cart + 0x73u))
	{
	case 0:
		start_cart_arrival(cart);
		return;
	case 1:
		update_cart_arrival(cart);
		return;
	case 2:
		handle_enemy_arrival_state(cart);
		return;
	case 3:
		cart_arrival_check();
		return;
	}
}

/* Sets the cart's state to arrival, copies its target position, and advances its animation frame. */
void start_cart_arrival(uint32_t cart)
{
	io_write8(cart + 0x13u, 0x22u);
	io_write8(cart + 0x16u, 0u);
	io_write16(cart + 0x78u, io_read16(cart + 0x76u));
	io_write16(cart + 0x7Cu, 0x300u);
	io_write16(cart + 0x7Eu, 0xFFC0u);
	io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
}

/* Moves the cart toward its target and stops it, clearing movement flags and advancing the animation,
   when it arrives or overshoots. */
void update_cart_arrival(uint32_t cart)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(cart + 0x7Cu) < -0x700)
	{
		io_write16(cart + 0x7Cu, 0xF900u);
		io_write16(cart + 0x7Eu, 0u);
	}
	t1 = io_read16(cart + 0x74u);
	t2 = io_read16(cart + 0x54u) - 0x20u;
	d7 = (uint16_t)(t2 - t1);
	if ((int16_t)t2 <= (int16_t)t1)
	{
		io_write16(cart + 0x54u, io_read16(cart + 0x54u) + (0u - d7));
		io_write16(cart + 0x7Au, 0xFFF0u);
		io_write16(cart + 0x7Eu, 0u);
		io_write16(cart + 0x7Cu, 0u);
		io_write8(cart + 0x16u, io_read8(cart + 0x16u) & ~4u);
		io_write8(cart + 0x96u, io_read8(cart + 0x96u) & ~4u);
		io_write8(cart + 0x116u, io_read8(cart + 0x116u) & ~4u);
		io_write8(cart + 0xECu, io_read8(cart + 0x16Cu));
		io_write8(cart + 0x73u, io_read8(cart + 0x73u) + 1u);
	}
}

/* Checks if the enemy's position counter has reached the threshold and processes arrival logic or resets
   the enemy's action state. */
void handle_enemy_arrival_state(uint32_t enemy)
{
	if (io_read16(enemy + 0x78u) >= 0x10u)
	{
		cart_arrival_check();
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write8(enemy + 0x13u, 0x26u);
	io_write8(enemy + 0x16u, 0u);
	io_write8(enemy + 0x16Cu, io_read8(enemy + 0x6Cu));
	io_write8(enemy + 0x6Cu, io_read8(enemy + 0xECu));
}

/* Checks the cart's arrival status and processes its state logic. */
void cart_arrival_check(void)
{
}

/* Unused: Checks a map collision for the object, sets or clears the flip bit on its sprite flags based
   on a lookup table, and decrements the object's timer, zeroing its position when it reaches zero. */
void unreached_04b5b8(uint16_t linked_index, uint32_t tile_number, uint32_t collision_tile, uint32_t y_distance, uint32_t sprite_flags, uint32_t object)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, sprite_flags_2 = 0;
	uint16_t t1 = 0;

	sprite_flags = LINKED(sprite_flags, (uint16_t)linked_index);
	r82 = sprite_flags;
	sprite_flags_2 = palettes_00fff0_ADDRESS;
	update_map_collision_animations(tile_number, object, &collision_tile, &y_distance, &sprite_flags, &sprite_flags_2, &ignored);
	sprite_flags = LINKED(sprite_flags, mem_read16(object + 0x74u));
	d7 = (uint8_t)(uint16_t)sprite_flags;
	sprite_flags = LINKED(sprite_flags, (uint16_t)sprite_flags >> 4);
	sprite_flags = LINKED(sprite_flags, (uint16_t)(sprite_flags << 1));
	sprite_flags = LINKED(sprite_flags, data_04b612[(uint16_t)sprite_flags / 2u]);
	if ((sprite_flags & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		mem_write8(object + 2u, mem_read8(object + 2u) | 0x80u);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) | 0x80u);
	}
	else
	{
		mem_write8(object + 2u, mem_read8(object + 2u) & 0x7Fu);
		mem_write8(object + 0x82u, mem_read8(object + 0x82u) & 0x7Fu);
	}
	t1 = mem_read16(object + 0x74u);
	mem_write16(object + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		mem_write16(object + 2u, 0u);
		mem_write16(object + 0x60u, 0u);
		mem_write16(object, 0u);
		mem_write16(object + 6u, 0u);
	}
}

/* Dispatches a rider's spawn, direction, ground landing, and cart-riding states by the state at offset
   0x73. */
void dispatch_rider_spawn_direction(uint16_t x_position, uint32_t tile_number, uint32_t rider, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot, uint32_t *p_left_caller)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0, seed = 0;

	d7 = (uint16_t)(int8_t)io_read8(rider + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		seed = (uint16_t)(r67 & 0xFFFFu);
		enemy_start_facing_direction(x_position, seed, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 4:
		update_rider_direction(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_y_position, p_target_slot);
		return;
	case 8:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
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
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d7_2 = 0, y_position = 0;

	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	io_write8(enemy + 2u, io_read8(enemy + 2u) & ~8u);
	io_write8(enemy + 0x2Bu, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x78u, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	io_write16(enemy + 0x7Cu, 0u);
	d7 = 0x40u;
	if ((io_read8(enemy + 0x6Fu) & 0x80u) == 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(enemy + 0x26u, d7);
	io_write8(enemy + 0xA6u, d7);
	io_write8(enemy + 0x126u, d7);
	io_write8(enemy + 0x75u, 0u);
	y_position = (uint16_t)angle;
	r82 = y_position;
	d7_2 = seed;
	check_sprite_collision(map_tile, enemy, 0u, &collision_tile, p_y_distance, &y_position, &d7_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry)
	{
		d7_2 = generate_random_seed(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			collision_tile = (collision_tile & ~0xFFFFu) | (r76 & 0x400u);
			collision_tile = (collision_tile & ~0xFFFFu) | ((uint16_t)collision_tile >> 8);
			r76 = collision_tile;
			io_write8(enemy + 0x75u, collision_tile);
			d7_3 = io_read16(enemy + 0x54u);
			carry = d7_3 < 0x18u;
			extend = carry;
			io_write8(enemy + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(enemy + 0x13u, 0x24u);
	io_write8(enemy + 0x16u, 0u);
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

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, &collision_tile, &y_distance, p_updated_x_position, p_target_slot);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		io_write8(enemy + 0x75u, 0u);
		collision_tile = (collision_tile & ~0xFFu) | 0xE0u;
		if ((int8_t)io_read8(enemy + 0x26u) < 0)
			collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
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
	uint16_t stack = 0, saved_r76 = 0;

	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(enemy + 0x7Cu) >= 0)
	{
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = frame_counter;
		sprite_flags = 0xFFF0u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &collision_distance, &frame_counter, p_target_slot);
	}
	else if (io_read8(enemy + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(enemy + 0x54u), 4u, extend, 16) < io_read8(enemy + 0x74u))
	{
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = frame_counter;
		sprite_flags = 0xFFF0u;
		update_map_collision_direction(tile_number, sprite_flags, enemy, &collision_tile, &collision_distance, &frame_counter, &ignored);
		frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
		r82 = frame_counter;
		y_position = palettes_00fff0_ADDRESS;
		check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &frame_counter, &y_position, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry && (uint8_t)r76 < 8u)
		{
			if ((uint8_t)r76 == 3u)
			{
				io_write16(enemy + 0x78u, 0u);
				saved_r76 = r76;
				stack = (collision_distance & ~0xFFu) | (r79 & 0xFFu);
				frame_counter = (frame_counter & ~0xFFFFu) | (uint16_t)direction;
				r82 = frame_counter;
				y_position = 0xFFE8u;
				check_sprite_collision(tile_number, enemy, 0u, &collision_tile, &collision_distance, &frame_counter, &y_position, p_target_slot, &carry, &extend);
				if (carry == 0u || (uint8_t)collision_tile != 3u)
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					collision_distance = (int16_t)stack;
					r79 = collision_distance;
					if ((uint8_t)r76 != 4u)
						io_write8(enemy + 0x13u, 0x25u);
					else
						io_write8(enemy + 0x13u, 0x21u);
					io_write8(enemy + 0x16u, 0u);
					io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
					io_write16(enemy + 0x7Au, 0u);
					io_write16(enemy + 0x78u, 0u);
					io_write16(enemy + 0x7Eu, 0u);
					io_write16(enemy + 0x7Cu, 0u);
					io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					io_write16(enemy + 0x7Au, 0u);
					io_write16(enemy + 0x7Eu, 0xFFC0u);
					collision_tile &= ~0xFFu;
					collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
					r79 = collision_distance;
					object = enemy;
					frame_counter = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)collision_distance, object);
				}
				else
				{
					collision_tile = (int16_t)saved_r76;
					r76 = collision_tile;
					collision_distance = (int16_t)stack;
					r79 = collision_distance;
				}
			}
			else if (io_read8(enemy + 0x75u) == 0u || (r76 & 0x400u) == 0u)
			{
				if ((uint8_t)r76 != 4u)
					io_write8(enemy + 0x13u, 0x25u);
				else
					io_write8(enemy + 0x13u, 0x21u);
				io_write8(enemy + 0x16u, 0u);
				io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
				io_write16(enemy + 0x7Au, 0u);
				io_write16(enemy + 0x78u, 0u);
				io_write16(enemy + 0x7Eu, 0u);
				io_write16(enemy + 0x7Cu, 0u);
				io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
				io_write16(enemy + 0x7Au, 0u);
				io_write16(enemy + 0x7Eu, 0xFFC0u);
				collision_tile &= ~0xFFu;
				collision_distance = (collision_distance & ~0xFFFFu) | 0x240u;
				r79 = collision_distance;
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

	if ((io_read8(object + 2u) & 8u) == 0u)
		return left_caller;
	io_write8(object + 0x2Au, 0x20u);
	io_write8(object + 0x73u, 0u);
	io_write8(object + 0x75u, 0u);
	left_caller_2 = 1u;
	return left_caller_2;
}

/* Finds the nearest cart to the object from a table of positions and sets the object's direction to face
   it. */
void find_nearest_cart(uint32_t object, uint32_t *p_nearest_offset, uint32_t *p_count)
{
	uint8_t d7 = 0;
	uint16_t count = 0, d4 = 0;
	uint32_t nearest_offset = 0;
	uint16_t t1 = 0;

	d4 = io_read16(object + 0x54u);
	nearest_offset = 0u;
	count = 5u;
	do
	{
		if ((int16_t)TABLE16(data_04b834, 0x2u + (uint32_t)(int16_t)nearest_offset) <= (int16_t)d4)
			break;
		nearest_offset = (uint16_t)(nearest_offset + 4u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = (uint8_t)TABLE16(data_04b834, (uint32_t)(int16_t)nearest_offset);
	io_write8(object + 6u, d7);
	io_write8(object + 0x86u, d7);
	io_write8(object + 0x106u, d7);
	io_write8(object + 0x186u, d7);
	io_write8(object + 0x206u, d7);
	io_write8(object + 0x286u, d7);
	r76 = d4;
	r79 = nearest_offset;
	r82 = count;
	*p_nearest_offset = nearest_offset;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

/* Sets the direction and animation flags on all riders on the cart based on the cart's facing and speed. */
void set_riding_directions(uint32_t object)
{
	uint8_t d7 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)((int8_t)io_read8(object + 0x21u) - 1u);
	a6 = object;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			d7 = io_read8(a6 + 0x19u) & 0x9Fu;
			if (unk_104300 != 6u || (int16_t)io_read16(object + 0x54u) < 0x90)
				d7 |= 0x20u;
			else
				d7 |= 0x40u;
			io_write8(a6 + 0x19u, d7);
		}
		a6 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

/* Combines the position and tile values into the working registers, negates the horizontal speed when
   the rider faces left, then dispatches the rider's state to the matching collision handler. */
void dispatch_rider_state_collision(uint32_t rider, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint16_t d2 = 0;

	x_position = (x_position & ~0xFFFFu) | data_04b8c0;
	r65 = x_position;
	r67 = rom_04B8C2;
	d2 = rom_04B8C4;
	r70 = d2;
	tile_number = (tile_number & ~0xFFFFu) | rom_04B8C6;
	r74 = tile_number;
	if ((int8_t)io_read8(rider + 0x26u) < 0)
		r70 = (uint16_t)(0u - d2);
	switch (io_read8(rider + 0x2Au))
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
	uint32_t d7 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position_2, tile_number, rider, &collision_tile, p_y_distance, &y_position, &d7, p_target_slot);
		if (io_read8(rider + 0x73u) != 0u)
		{
			y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = y_position;
			y_position_3 = 0x25u;
			check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry == 0u || (uint8_t)r76 != 5u)
			{
				y_position = (uint16_t)r70;
				r82 = y_position;
				y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
				check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry == 0u)
					enemy_set_state_six(rider);
				else if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
				{
					io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
					x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					speed = (uint16_t)(r67 & 0xFFFFu);
					initial_angle = (uint16_t)(r70 & 0xFFFFu);
					tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
					enemy_check_collision_react(x_position, speed, initial_angle, tile_number, rider, &collision_tile, p_y_distance, &y_position, p_target_slot);
				}
				else
				{
					y_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
					r82 = y_position;
					y_position_3 = (uint16_t)r67;
					check_sprite_collision(tile_number, rider, 0u, &collision_tile, p_y_distance, &y_position, &y_position_3, p_target_slot, &carry, &extend);
					r76 = collision_tile;
					if (carry == 0u)
						enemy_set_state_seven(rider);
					else
					{
						switch ((uint32_t)(int8_t)r76)
						{
						case 5:
							enemy_set_state_seven(rider);
							break;
						case 3:
							x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
							speed = (uint16_t)(r67 & 0xFFFFu);
							initial_angle = (uint16_t)(r70 & 0xFFFFu);
							tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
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
				io_write16(rider + 0x54u, io_read16(rider + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
				start_walk_left_state(rider);
			}
		}
		else
		{
			io_write8(rider + 0x73u, io_read8(rider + 0x73u) + 1u);
			io_write8(rider + 0x13u, 0u);
			io_write8(rider + 0x16u, 0u);
			d7 = generate_random_seed(d7);
			io_write8(rider + 0x72u, ((uint8_t)d7 >> 4) + 1u);
		}
	}
	*p_collision_tile = collision_tile;
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 7 and clears its sub-state and speed fields. */
void enemy_set_state_seven(uint32_t object)
{
	io_write8(object + 0x2Au, 7u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 6 and clears its sub-state and speed fields. */
void enemy_set_state_six(uint32_t object)
{
	io_write8(object + 0x2Au, 6u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks for a collision with an obstacle, and if one is found checks again to turn the enemy around or
   reset it. */
void enemy_check_collision_react(uint16_t angle, uint16_t speed, uint16_t initial_angle, uint32_t map_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t y_position = 0, y_position_2 = 0;

	y_position = initial_angle;
	r82 = y_position;
	y_position_2 = (uint16_t)(map_tile + 0x48u);
	r74 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
	{
		io_write8(enemy + 0x2Au, 5u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
	}
	else
	{
		y_position = (uint16_t)angle;
		r82 = y_position;
		y_position_2 = speed;
		r74 = map_tile;
		check_sprite_collision(map_tile, enemy, 0u, p_collision_tile, p_y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			d7 = (uint8_t)(0u - io_read8(enemy + 0x26u));
			io_write8(enemy + 0x26u, d7);
			io_write8(enemy + 0xA6u, d7);
			io_write8(enemy + 0x126u, d7);
			io_write8(enemy + 0x2Au, 1u);
			io_write8(enemy + 0x73u, 0u);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x78u, 0u);
			io_write16(enemy + 0x7Eu, 0u);
			io_write16(enemy + 0x7Cu, 0u);
		}
	}
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (y_position & 0xFFFFu);
}

/* Sets the object's state to 5 and clears its sub-state and speed fields. */
void enemy_set_state_five(uint32_t object)
{
	io_write8(object + 0x2Au, 5u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 4 or 3 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 4u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 3u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 3 or 4 depending on whether its direction byte is negative, and clears its
   sub-state and speed fields. */
void enemy_set_state_by_direction_reversed(uint32_t object)
{
	if ((int8_t)io_read8(object + 0x26u) < 0)
	{
		io_write8(object + 0x2Au, 3u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	io_write8(object + 0x2Au, 4u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to 2 and clears its sub-state and speed fields. */
void enemy_set_state_two(uint32_t object)
{
	io_write8(object + 0x2Au, 2u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to walking left and clears its animation timers. */
void start_walk_left_state(uint32_t object)
{
	io_write8(object + 0x2Au, 0x11u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to walking right and clears its animation timers. */
void start_walk_right_state(uint32_t object)
{
	io_write8(object + 0x2Au, 1u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state to idle and clears its animation timers. */
void start_idle_state(uint32_t object)
{
	io_write8(object + 0x2Au, 0x26u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Copies position data from the source object into the new object and sets its state to walking left. */
void start_clone_from_source(uint32_t object, uint32_t source_object)
{
	io_write32(object + 0xC0u, source_object);
	io_write16(object + 0x52u, io_read16(source_object + 0x52u));
	io_write16(object + 0x56u, io_read16(source_object + 0x56u));
	io_write8(object + 0x2Au, 0xBu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Updates the rider's map animations, then checks for a map or sprite collision and sets the rider's
   state and position accordingly. */
void rider_check_map_sprite_collision(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t initial_angle = 0, speed = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 1u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(object + 0x26u);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_six(object);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		initial_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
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
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry == 0u || unk_105856 != 0u)
	{
		if (unk_10432B == 0u || unk_104318 != 0u)
			return x_position;
		d7 = 0x40u;
		if (io_read16(object + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(object + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(object + 0x26u))
					return x_position;
				io_write8(object + 0x26u, d7);
				io_write8(object + 0xA6u, d7);
				io_write8(object + 0x126u, d7);
				io_write8(object + 0x2Au, 1u);
				io_write8(object + 0x73u, 0u);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				return x_position;
			}
			return x_position;
		}
		if (d7 == io_read8(object + 0x26u))
			return x_position;
		io_write8(object + 0x26u, d7);
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x126u, d7);
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return x_position;
	}
	if (io_read8(object + 0x72u) == 0u)
	{
		io_write8(object + 0x2Au, 0x18u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return x_position;
	}
	t1 = io_read8(object + 0x72u);
	io_write8(object + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		if (unk_10432B == 0u || unk_104318 != 0u)
			return x_position;
		d7 = 0x40u;
		if (io_read16(object + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(object + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(object + 0x26u))
					return x_position;
				io_write8(object + 0x26u, d7);
				io_write8(object + 0xA6u, d7);
				io_write8(object + 0x126u, d7);
				io_write8(object + 0x2Au, 1u);
				io_write8(object + 0x73u, 0u);
				io_write16(object + 0x7Au, 0u);
				io_write16(object + 0x78u, 0u);
				io_write16(object + 0x7Eu, 0u);
				io_write16(object + 0x7Cu, 0u);
				return x_position;
			}
			return x_position;
		}
		if (d7 == io_read8(object + 0x26u))
			return x_position;
		io_write8(object + 0x26u, d7);
		io_write8(object + 0xA6u, d7);
		io_write8(object + 0x126u, d7);
		io_write8(object + 0x2Au, 1u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return x_position;
	}
	io_write8(object + 0x2Au, 0x18u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	return x_position;
}

/* Resolves the rider's map collision by checking sprite and map hits at several probe points and sets
   the object's state, direction and position accordingly. */
void resolve_rider_wall_contact(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_y_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, p_y_position, &ignored, &ignored_2);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 2u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | io_read8(object + 0x26u);
		a4 = object;
		*p_y_distance = (*p_y_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_y_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		io_write8(object + 0x2Au, 6u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
		r82 = *p_y_position;
		y_position_3 = (uint16_t)(((tile_number & ~0xFF00u) | (r74 & 0xFF00u)) + 0x48u);
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u))
		{
			*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			r82 = *p_y_position;
			y_position_3 = (uint16_t)r67;
			check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
			r76 = *p_collision_tile;
			if (carry == 0u)
			{
				enemy_set_state_seven(object);
				return;
			}
			d7 = (uint8_t)(0u - io_read8(object + 0x26u));
			io_write8(object + 0x26u, d7);
			io_write8(object + 0xA6u, d7);
			io_write8(object + 0x126u, d7);
			io_write8(object + 0x2Au, 2u);
			io_write8(object + 0x73u, 0u);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			return;
		}
		io_write8(object + 0x2Au, 0x16u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | (r76 & 0xFFu);
	apply_offset_to_position((uint8_t)*p_collision_tile, object, *p_target_slot);
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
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
	io_write8(object + 0x2Au, 0x16u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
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
	uint16_t d1 = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_3 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	angle = (uint16_t)((angle & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(angle, y_position, tile_number, object, p_collision_tile, p_distance, p_y_position, &ignored_2, &ignored);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 3u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_distance = (*p_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_distance;
		*p_y_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_distance, a4);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_y_position;
	y_position_3 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		angle = (uint16_t)((angle & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		initial_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_collision_react(angle, speed, initial_angle, tile_number, object, p_collision_tile, p_distance, p_y_position, p_target_slot);
		return;
	}
	*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_y_position;
	y_position_3 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_y_position = (*p_y_position & ~0xFFFFu) | (uint16_t)((angle & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_y_position;
		y_position_3 = d1;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_distance, p_y_position, &y_position_3, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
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
	if ((int8_t)io_read8(group_object + 0x26u) >= 0)
		return handle_group_window_position(x_position, group_object);
	io_write8(group_object + 0x2Au, 4u);
	io_write8(group_object + 0x73u, 0u);
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x78u, 0u);
	io_write16(group_object + 0x7Eu, 0u);
	io_write16(group_object + 0x7Cu, 0u);
	return x_position;
}

/* When the group faces right, resets its state and timers; otherwise delegates to the window position
   handler. */
uint32_t handle_right_window_group(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)io_read8(group_object + 0x26u) < 0)
		return handle_group_window_position(x_position, group_object);
	io_write8(group_object + 0x2Au, 4u);
	io_write8(group_object + 0x73u, 0u);
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x78u, 0u);
	io_write16(group_object + 0x7Eu, 0u);
	io_write16(group_object + 0x7Cu, 0u);
	return x_position;
}

/* Handles the rider's ramp state by checking map and sprite collisions, adjusting position and speed,
   and transitioning to walking, idle, jumping, or a window group based on the collision type. */
void rider_handle_ramp_state(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_updated_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, initial_angle = 0, speed = 0, y_position = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0, y_position_2 = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, &ignored_2, &ignored);
	if (io_read8(object + 0x73u) == 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = (uint16_t)r67;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 4u);
		io_write8(object + 0x16u, 0u);
		*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			*p_collision_tile = (*p_collision_tile & ~0xFFu) | (uint8_t)(0u - *p_collision_tile);
		a4 = object;
		*p_collision_distance = (*p_collision_distance & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r79 = *p_collision_distance;
		*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_collision_distance, a4);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)r70;
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)((tile_number & ~0xFF00u) | (r74 & 0xFF00u));
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_collision_tile == 3u)
	{
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		initial_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_collision_react(x_position, speed, initial_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	}
	*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	r82 = *p_updated_x_position;
	y_position_2 = (uint16_t)r67;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r67 - 8u);
		r67 = d1;
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position_2 = d1;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_collision_distance, p_updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		io_write16(object + 0x54u, io_read16(object + 0x54u) - 8u);
	}
	io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
	switch ((uint32_t)(int8_t)r76)
	{
	case 5:
		enemy_set_state_seven(object);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		initial_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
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
	if ((int8_t)io_read8(group_object + 0x26u) < 0)
		return handle_group_window_position(x_position, group_object);
	io_write8(group_object + 0x2Au, 3u);
	io_write8(group_object + 0x73u, 0u);
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x78u, 0u);
	io_write16(group_object + 0x7Eu, 0u);
	io_write16(group_object + 0x7Cu, 0u);
	return x_position;
}

/* When the group faces left, sets state 3 and resets timers; otherwise delegates to the window position
   handler. */
uint32_t handle_left_window_group_slow(uint32_t x_position, uint32_t group_object)
{
	if ((int8_t)io_read8(group_object + 0x26u) >= 0)
		return handle_group_window_position(x_position, group_object);
	io_write8(group_object + 0x2Au, 3u);
	io_write8(group_object + 0x73u, 0u);
	io_write16(group_object + 0x7Au, 0u);
	io_write16(group_object + 0x78u, 0u);
	io_write16(group_object + 0x7Eu, 0u);
	io_write16(group_object + 0x7Cu, 0u);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		speed = (uint16_t)(r67 & 0xFFFFu);
		secondary_angle = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_collision_jump(x_position, speed, secondary_angle, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		target_y = (uint16_t)(r67 & 0xFFFFu);
		fallback_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_jump_landing(x_position, target_y, fallback_x, tile_number, object, p_collision_tile, p_collision_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		target_y = (uint16_t)(r67 & 0xFFFFu);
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
	uint32_t d6 = 0, object = 0, y_position_2 = 0;

	y_position = (y_position & ~0xFFFFu) | (uint16_t)angle;
	r82 = y_position;
	y_position_2 = speed;
	r74 = map_tile;
	check_sprite_collision(map_tile, enemy, 0u, &collision_tile, &y_distance, &y_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(enemy + 0x13u, 5u);
		io_write8(enemy + 0x16u, 0u);
		d6 = secondary_angle;
		r82 = d6;
		y_position_2 = (uint16_t)(map_tile + 0x28u);
		check_sprite_collision(map_tile, enemy, 0u, &collision_tile, &y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		if (carry)
		{
			collision_tile = (collision_tile & ~0xFFu) | 8u;
			if ((int8_t)io_read8(enemy + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
			object = enemy;
			y_position = set_sprite_direction_vector((uint8_t)collision_tile, (uint16_t)y_distance, object);
		}
		else
		{
			collision_tile = (collision_tile & ~0xFFu) | 8u;
			if ((int8_t)io_read8(enemy + 0x26u) < 0)
				collision_tile = (collision_tile & ~0xFFu) | (uint8_t)(0u - collision_tile);
			io_write16(enemy + 0x7Au, 0u);
			io_write16(enemy + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x540u;
			r79 = y_distance;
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
	if (carry && io_read8(enemy + 0x72u) != 0u)
		io_write8(enemy + 0x72u, io_read8(enemy + 0x72u) - 1u);
	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		adjusted_x = (uint16_t)target_x;
		r82 = adjusted_x;
		y_position = 0x25u;
		r74 = target_tile;
		check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
		r76 = collision_tile;
		if (carry == 0u || (uint8_t)r76 != 5u)
		{
			adjusted_x = fallback_x;
			r82 = adjusted_x;
			y_position = (uint16_t)target_tile;
			r74 = target_tile;
			check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
			r76 = collision_tile;
			if (carry && ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u))
				io_write16(enemy + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
			{
				adjusted_x = (uint16_t)target_x;
				r82 = adjusted_x;
				y_position = target_y;
				r74 = target_tile;
				check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
				r76 = collision_tile;
				if (carry && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
					{
						stack = (collision_distance & ~0xFFu) | (r79 & 0xFFu);
						adjusted_x = (uint16_t)target_x;
						r82 = adjusted_x;
						y_position = (uint16_t)(target_y - 8u);
						r74 = target_tile;
						check_sprite_collision(target_tile, enemy, 0u, &collision_tile, &collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
						r76 = collision_tile;
						if (carry == 0u || ((uint8_t)r76 != 6u && (uint8_t)r76 != 3u))
						{
							collision_distance = (collision_distance & ~0xFFFFu) | stack;
							r79 = collision_distance;
							io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
							io_write16(enemy + 0x7Au, 0u);
							io_write16(enemy + 0x78u, 0u);
							io_write16(enemy + 0x7Eu, 0u);
							io_write16(enemy + 0x7Cu, 0u);
							io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
							io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
						}
						else
						{
							collision_distance = (collision_distance & ~0xFFFFu) | stack;
							r79 = collision_distance;
						}
					}
					else
					{
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
						io_write16(enemy + 0x7Au, 0u);
						io_write16(enemy + 0x78u, 0u);
						io_write16(enemy + 0x7Eu, 0u);
						io_write16(enemy + 0x7Cu, 0u);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						io_write8(enemy + 0x102u, io_read8(enemy + 0x102u) | 0x40u);
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((collision_distance & ~0xFFu) | (r79 & 0xFFu)));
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
	io_write16(object + 0x54u, 0x10u);
	io_write8(object + 2u, io_read8(object + 2u) | 0x20u);
	io_write8(object + 0x60u, io_read8(object + 0x60u) & 0x3Fu);
	io_write8(object + 0x61u, io_read8(object + 0x61u) & ~0xFu);
	io_write8(object + 0x6Fu, (io_read8(object + 0x26u) & ~0xFu) | 1u);
	io_write8(object + 0x2Au, 0x20u);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Checks the tile the enemy lands on and sets its next state accordingly, such as idle, walking left, or
   a special state. */
void enemy_resolve_landing(uint16_t target_x, uint16_t target_y, uint32_t target_tile, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_adjusted_x, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t adjusted_x = 0, y_position = 0;

	adjusted_x = (uint16_t)target_x;
	r82 = adjusted_x;
	y_position = target_y;
	check_sprite_collision(target_tile, enemy, 0u, p_collision_tile, p_collision_distance, &adjusted_x, &y_position, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_collision_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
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
	io_write8(object + 0x2Au, 0xEu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
}

/* Sets the object's state byte to nineteen and clears its sub-state, velocity and position fields. */
void set_state_nineteen(uint32_t object)
{
	io_write8(object + 0x2Au, 0xFu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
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
	r82 = x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, &y_distance, &x_target, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0x16u);
		io_write8(object + 0x16u, 0u);
		tile_line = (tile_line & ~0xFFu) | 8u;
		if ((int8_t)io_read8(object + 0x26u) < 0)
			tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x7Eu, 0xFFC0u);
		y_distance = (y_distance & ~0xFFFFu) | 0x640u;
		r79 = y_distance;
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
	direction = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	target_y = (uint16_t)(r67 & 0xFFFFu);
	fallback_x = (uint16_t)(r70 & 0xFFFFu);
	tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
	enemy_check_jump_landing(direction, target_y, fallback_x, tile_number, enemy, p_collision_tile, p_collision_distance, &frame_counter, p_target_slot);
	*p_frame_counter = (*p_frame_counter & 0xFFFF0000u) | (frame_counter & 0xFFFFu);
}

/* Moves the object's position by a drift velocity, choosing a different drift when a facing flag is set,
   unless a movement lock is active. */
void move_object_with_drift(uint32_t object)
{
	if ((io_read8(object + 0x102u) & 0x40u) != 0u)
		return;
	if ((io_read8(object + 3u) & 0x20u) == 0u)
	{
		io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104112);
		io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104110));
		return;
	}
	io_write16(object + 0x108u, io_read16(object + 0x108u) + unk_104116);
	io_write16(object + 0x10Cu, io_read16(object + 0x10Cu) + (0u - unk_104114));
}

/* Resolves the enemy's landing state based on the tile it lands on, setting it to idle, walking, or a
   special state. */
void enemy_set_landing_state(uint16_t direction, uint32_t tile_number, uint32_t enemy, uint32_t *p_collision_tile, uint32_t *p_collision_distance, uint32_t *p_frame_counter, uint32_t *p_target_slot)
{
	uint16_t target_y = 0;
	uint32_t d6 = 0;

	direction = (uint16_t)((direction & ~0xFF00u) | (r65 & 0xFF00u));
	target_y = (uint16_t)(r67 & 0xFFFFu);
	enemy_resolve_landing(direction, target_y, tile_number, enemy, p_collision_tile, p_collision_distance, &d6, p_target_slot);
	*p_frame_counter = (*p_frame_counter & 0xFFFF0000u) | (d6 & 0xFFFFu);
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
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
	switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
	{
	case 0:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_sprite_hit_knockback(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		alternate_x = (uint16_t)(r70 & 0xFFFFu);
		tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
		enemy_check_window_and_collide(x_position, y_position, alternate_x, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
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
	r82 = x_target;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, &y_distance, &x_target, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 6u);
		io_write8(object + 0x16u, 0u);
		if (unk_104300 != 5u || unk_105856 == 0u)
		{
			tile_line = (tile_line & ~0xFFu) | 0xCu;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x380u;
			r79 = y_distance;
			object_2 = object;
			x_target = set_sprite_direction_vector((uint8_t)tile_line, (uint16_t)y_distance, object_2);
		}
		else
		{
			tile_line = (tile_line & ~0xFFu) | 0x10u;
			if ((int8_t)io_read8(object + 0x26u) < 0)
				tile_line = (tile_line & ~0xFFu) | (uint8_t)(0u - tile_line);
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x7Eu, 0xFFC0u);
			y_distance = (y_distance & ~0xFFFFu) | 0x640u;
			r79 = y_distance;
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
	if (carry && io_read8(enemy + 0x72u) != 0u)
		io_write8(enemy + 0x72u, io_read8(enemy + 0x72u) - 1u);
	if ((int16_t)io_read16(enemy + 0x7Cu) < -0x700)
	{
		io_write16(enemy + 0x7Cu, 0xF900u);
		io_write16(enemy + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(enemy + 0x7Cu) < 0)
	{
		io_write8(enemy + 0x16u, io_read8(enemy + 0x16u) & ~4u);
		io_write8(enemy + 0x96u, io_read8(enemy + 0x96u) & ~4u);
		collision_y = (uint16_t)x_position;
		r82 = collision_y;
		y_position_2 = 0x25u;
		r74 = tile_number;
		check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
		r76 = tile_line;
		if (carry == 0u || (uint8_t)r76 != 5u)
		{
			collision_y = alternate_x;
			r82 = collision_y;
			y_position_2 = (uint16_t)tile_number;
			r74 = tile_number;
			check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
			r76 = tile_line;
			if (carry && ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u))
				io_write16(enemy + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(enemy + 0x54u) >= 0x10)
			{
				collision_y = (uint16_t)x_position;
				r82 = collision_y;
				y_position_2 = y_position;
				r74 = tile_number;
				check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
				r76 = tile_line;
				if (carry && (uint8_t)r76 != 5u)
				{
					if ((uint8_t)r76 == 6u || (uint8_t)r76 == 3u)
					{
						stack = (y_distance & ~0xFFu) | (r79 & 0xFFu);
						collision_y = (uint16_t)x_position;
						r82 = collision_y;
						y_position_2 = (uint16_t)(y_position - 8u);
						r74 = tile_number;
						check_sprite_collision(tile_number, enemy, 0u, &tile_line, &y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
						r76 = tile_line;
						if (carry == 0u || (uint8_t)r76 != 3u)
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
							io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
							io_write16(enemy + 0x7Au, 0u);
							io_write16(enemy + 0x78u, 0u);
							io_write16(enemy + 0x7Eu, 0u);
							io_write16(enemy + 0x7Cu, 0u);
							io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
						}
						else
						{
							y_distance = (y_distance & ~0xFFFFu) | stack;
							r79 = y_distance;
						}
					}
					else
					{
						io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
						io_write16(enemy + 0x7Au, 0u);
						io_write16(enemy + 0x78u, 0u);
						io_write16(enemy + 0x7Eu, 0u);
						io_write16(enemy + 0x7Cu, 0u);
						io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
					}
				}
			}
			else
				start_special_state(enemy);
		}
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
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
	r82 = collision_y;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, enemy, 0u, p_tile_line, p_y_distance, &collision_y, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_tile_line;
	if (carry == 0u)
		enemy_set_state_seven(enemy);
	else
	{
		io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_direction(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(enemy + 0x73u))
		{
		case 0:
			set_state_forty_three(enemy);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_walk_left_platform(x_position, y_position, tile_number, enemy, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
			break;
		case 2:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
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
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 7u);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Cu, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
}

/* Checks for a platform under the object walking left, resetting its timer or falling through if none is
   found. */
void check_walk_left_platform(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_result_x_position, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint32_t result_x_position = 0, y_position_2 = 0;

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = 0x25u;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u || (uint8_t)r76 != 5u)
	{
		result_x_position = (uint16_t)x_position;
		r82 = result_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry && (uint8_t)r76 != 5u)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		}
	}
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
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
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		switch ((uint32_t)(int8_t)r76)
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
	uint16_t d1 = 0;
	uint32_t d7 = 0, left_caller = 0, object = 0, y_position = 0;

	d1 = 0x20u;
	left_caller = 0u;
	left_caller = enter_state_20(enemy, left_caller);
	if (left_caller != 0u)
	{
		r67 = d1;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	update_rider_map_animations(x_position, d1, tile_number, enemy, p_collision_tile, p_y_distance, p_updated_x_position, &d7, p_target_slot);
	if (io_read8(enemy + 0x73u) != 0u)
	{
		*p_updated_x_position = (*p_updated_x_position & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_updated_x_position;
		y_position = d1;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, p_updated_x_position, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			r67 = d1;
			*p_updated_x_position = handle_group_window_timeout(*p_updated_x_position, enemy);
			return;
		}
		io_write8(enemy + 0x2Au, 0x10u);
		io_write8(enemy + 0x73u, 0u);
		io_write16(enemy + 0x7Au, 0u);
		io_write16(enemy + 0x78u, 0u);
		io_write16(enemy + 0x7Eu, 0u);
		io_write16(enemy + 0x7Cu, 0u);
		r67 = d1;
		return;
	}
	io_write8(enemy + 0x73u, io_read8(enemy + 0x73u) + 1u);
	d7 = generate_random_seed(d7);
	io_write8(enemy + 0x72u, ((uint8_t)d7 >> 4) + 0x18u);
	io_write8(enemy + 0x13u, 0xCu);
	io_write8(enemy + 0x16u, 0u);
	io_write16(enemy + 0x7Au, 0u);
	io_write16(enemy + 0x7Eu, 0u);
	*p_collision_tile &= ~0xFFu;
	io_write8(enemy + 0x26u, *p_collision_tile);
	io_write8(enemy + 0x27u, *p_collision_tile);
	*p_y_distance = 0x140u;
	r79 = *p_y_distance;
	object = enemy;
	r67 = d1;
	*p_updated_x_position = set_sprite_direction_vector((uint8_t)*p_collision_tile, (uint16_t)*p_y_distance, object);
}

/* Decrements a timer while the group object remains in a window and transitions its state when the timer
   expires. */
uint32_t handle_group_window_timeout(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry == 0u)
		return x_position;
	if (io_read8(object + 0x72u) != 0u)
	{
		t1 = io_read8(object + 0x72u);
		io_write8(object + 0x72u, t1 - 1u);
		if (t1 != 1u)
			return x_position;
	}
	io_write8(object + 0x2Au, 0x1Bu);
	io_write8(object + 0x73u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	return x_position;
}

/* Checks the state transition, updates map animations, checks for a sprite collision to land on, or
   launches the rider upward with a randomised animation and speed. */
void rider_jump_up(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d1 = 0;
	uint32_t d7 = 0, left_caller = 0, object_2 = 0, y_position = 0;

	d1 = 0xFF90u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
	{
		r67 = d1;
		return;
	}
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	update_rider_map_animations(x_position, d1, tile_number, object, p_collision_tile, p_y_distance, p_x_result, &d7, p_target_slot);
	if (io_read8(object + 0x73u) != 0u)
	{
		*p_x_result = (*p_x_result & ~0xFFFFu) | (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		r82 = *p_x_result;
		y_position = d1;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, p_x_result, &y_position, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
		{
			r67 = d1;
			*p_x_result = handle_group_window_timeout(*p_x_result, object);
			return;
		}
		d7_2 = 0xC0u;
		if (io_read16(object + 0x50u) < 0x100u)
			d7_2 = 0x40u;
		io_write8(object + 0x26u, d7_2);
		io_write8(object + 0xA6u, d7_2);
		io_write8(object + 0x126u, d7_2);
		io_write8(object + 0x2Au, 6u);
		io_write8(object + 0x73u, 0u);
		io_write16(object + 0x7Au, 0u);
		io_write16(object + 0x78u, 0u);
		io_write16(object + 0x7Eu, 0u);
		io_write16(object + 0x7Cu, 0u);
		r67 = d1;
		return;
	}
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	d7 = generate_random_seed(d7);
	io_write8(object + 0x72u, ((uint8_t)d7 >> 4) + 0x18u);
	io_write8(object + 0x13u, 0xDu);
	io_write8(object + 0x16u, 0u);
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0u);
	*p_collision_tile = (*p_collision_tile & ~0xFFu) | 0x80u;
	io_write8(object + 0x26u, *p_collision_tile);
	io_write8(object + 0x27u, *p_collision_tile);
	*p_y_distance = 0x140u;
	r79 = *p_y_distance;
	object_2 = object;
	r67 = d1;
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_climb_up_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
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

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		collision_tile = (collision_tile & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)collision_tile, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xEu);
		io_write8(object + 0x16u, 0u);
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
	uint32_t d6 = 0, y_position_2 = 0;

	check_collision_apply_offset(x_position, y_position, tile_number, enemy, 0u, p_collision_tile, p_y_distance, &d6, p_target_slot);
	if ((io_read8(enemy + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &d6, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
				enemy_check_collision_react(x_position, y_position, initial_angle, tile_number, enemy, p_collision_tile, p_y_distance, &d6, p_target_slot);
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
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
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
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_climb_down_tile(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &x_result, p_target_slot);
			break;
		case 1:
			x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
			y_position = (uint16_t)(r67 & 0xFFFFu);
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

	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x78u, 0u);
	io_write16(object + 0x7Eu, 0u);
	io_write16(object + 0x7Cu, 0u);
	result_x_position = (uint16_t)x_position;
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		enemy_set_state_seven(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		io_write8(object + 0x13u, 0xFu);
		io_write8(object + 0x16u, 0u);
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

	if ((io_read8(enemy + 0x116u) & 4u) != 0u)
	{
		x_result = (uint16_t)x_position;
		r82 = x_result;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, enemy, 0u, p_collision_tile, p_y_distance, &x_result, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(enemy);
		else
		{
			io_write16(enemy + 0x54u, io_read16(enemy + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
			{
			case 5:
				enemy_set_state_seven(enemy);
				break;
			case 3:
				initial_angle = (uint16_t)(r70 & 0xFFFFu);
				tile_number = (tile_number & ~0xFF00u) | (r74 & 0xFF00u);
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
	switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
	{
	case 0:
		rider_land_on_map(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 1:
		rider_substate_projectile_launch(x_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 2:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_sprite_in_substate(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	case 3:
		x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
		y_position = (uint16_t)(r67 & 0xFFFFu);
		check_rider_sprite_collision_grab(x_position, y_position, tile_number, rider, p_collision_tile, p_y_distance, p_updated_x_position, p_target_slot);
		return;
	}
}

/* Updates the map direction, advances the sub-state timer, and sets the rider's animation facing
   direction after landing on a surface. */
void rider_land_on_map(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint8_t d7 = 0;
	uint16_t y_position = 0;
	uint32_t d6 = 0;

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x13u, 0x10u);
	io_write8(object + 0x16u, 0u);
	d7 = 0xC0u;
	if (io_read16(object + 0x50u) < 0x100u)
		d7 = 0x40u;
	io_write8(object + 0x26u, d7);
	io_write8(object + 0xA6u, d7);
	io_write8(object + 0x126u, d7);
	io_write8(object + 6u, 0x40u);
	io_write8(object + 0x86u, 0x40u);
	io_write8(object + 0x106u, 0x40u);
	*p_x_result = (*p_x_result & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* If the projectile flag is set, updates map direction, clears the flag, resets velocities, and sets the
   sprite direction vector to launch a projectile. */
void rider_substate_projectile_launch(uint16_t x_position, uint32_t tile_number, uint32_t object, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_x_result, uint32_t *p_target_slot)
{
	uint32_t y_distance = *p_y_distance;
	uint16_t y_position = 0;
	uint32_t ignored = 0, object_2 = 0;

	if ((io_read8(object + 0x16u) & 4u) == 0u)
		return;
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, &y_distance, &ignored, p_target_slot);
	io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
	io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
	*p_collision_tile &= ~0xFFu;
	io_write16(object + 0x7Au, 0u);
	io_write16(object + 0x7Eu, 0xFFC0u);
	y_distance = (y_distance & ~0xFFFFu) | 0x640u;
	r79 = y_distance;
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

	if ((int16_t)io_read16(object + 0x7Cu) < -0x700)
	{
		io_write16(object + 0x7Cu, 0xF900u);
		io_write16(object + 0x7Eu, 0u);
	}
	update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &updated_x_position, p_target_slot);
	if ((int8_t)io_read8(object + 0x7Cu) < 0)
	{
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry)
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			io_write16(object + 0x7Au, 0u);
			io_write16(object + 0x78u, 0u);
			io_write16(object + 0x7Eu, 0u);
			io_write16(object + 0x7Cu, 0u);
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x16u, io_read8(object + 0x16u) & ~4u);
			io_write8(object + 0x96u, io_read8(object + 0x96u) & ~4u);
			io_write8(object + 6u, 0x20u);
			io_write8(object + 0x86u, 0x20u);
			io_write8(object + 0x106u, 0x20u);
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

	if ((io_read8(object + 0x16u) & 4u) != 0u)
	{
		update_rider_map_direction(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2);
		updated_x_position = (uint16_t)x_position;
		r82 = updated_x_position;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &updated_x_position, &y_position_2, p_target_slot, &carry, &extend);
		r76 = *p_collision_tile;
		if (carry == 0u)
			enemy_set_state_seven(object);
		else
		{
			io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
			switch ((uint32_t)(int8_t)r76)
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
	uint16_t d1 = 0, speed = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0, object_2 = 0, y_position_2 = 0;
	uint8_t t1 = 0;

	d1 = 0x25u;
	tile_number = (tile_number & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller != 0u)
		return;
	update_rider_map_animations(x_position, d1, tile_number, object, &collision_tile, &y_distance, &ignored_2, &ignored_3, &ignored);
	if (mem_read8(object + 0x73u) == 0u)
	{
		d6 = (uint16_t)x_position;
		r82 = d6;
		y_position_2 = d1;
		check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
		if (carry == 0u)
		{
			enemy_set_state_seven(object);
			return;
		}
		mem_write8(object + 0x73u, mem_read8(object + 0x73u) + 1u);
		mem_write16(object + 0x54u, mem_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
		mem_write8(object + 0x13u, 0x11u);
		mem_write8(object + 0x16u, 0u);
		direction = mem_read8(object + 0x26u);
		speed = 0x100u;
		r79 = 0x100u;
		object_2 = object;
		set_sprite_direction_vector(direction, speed, object_2);
		return;
	}
	d6 = (uint16_t)y_position;
	r82 = d6;
	y_position_2 = (uint16_t)tile_number;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry == 0u || (uint8_t)collision_tile != 5u)
	{
		mem_write16(object + 0x54u, mem_read16(object + 0x54u) - 8u);
		enemy_set_state_seven(object);
		return;
	}
	d6 = (uint16_t)x_position;
	r82 = d6;
	y_position_2 = d1;
	check_sprite_collision(tile_number, object, sr_system, &collision_tile, &y_distance, &d6, &y_position_2, &ignored, &carry, &extend);
	if (carry == 0u)
	{
		enemy_set_state_seven(object);
		return;
	}
	mem_write16(object + 0x54u, mem_read16(object + 0x54u) + ((y_distance & ~0xFFu) | (r79 & 0xFFu)));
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
		t1 = mem_read8(object + 0x72u);
		mem_write8(object + 0x72u, t1 - 1u);
		if (t1 == 1u)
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
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, object, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		switch ((uint32_t)(int8_t)io_read8(object + 0x73u))
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position_2 = (uint16_t)(r67 & 0xFFFFu);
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
	r82 = result_x_position;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, p_collision_tile, p_y_distance, &result_x_position, &y_position_2, p_target_slot, &carry, &extend);
	r76 = *p_collision_tile;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x74u, 1u);
		io_write8(object + 0x75u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, io_read8(object + 0x26u));
		io_write8(object + 0x13u, 0xAu);
		io_write8(object + 0x16u, 0u);
	}
	*p_result_x_position = (*p_result_x_position & 0xFFFF0000u) | (result_x_position & 0xFFFFu);
}

/* Decrements a frame timer for the group object in a window and advances its animation frame when the
   timer reaches one. */
uint32_t update_group_window_frame(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry)
	{
		t1 = io_read8(object + 0x74u);
		io_write8(object + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
			io_write8(object + 0x13u, 0x18u);
			io_write8(object + 0x16u, 0u);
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
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		init_explosion_object(object);
		break;
	case 4:
		tick_entity_delayed_sprite(d7, object, p_x_position, p_tile_number, p_tile_line, &angle, &direction);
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
	io_write8(object + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(object + 0x13u, 0xAu);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, 1u);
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
		switch ((uint32_t)(int8_t)io_read8(rider + 0x73u))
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
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	refresh_sprite_visibility(object);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	update_rider_map_animations(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, &ignored, &ignored_2);
	io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
	io_write8(object + 0x75u, 0u);
	if (io_read8(object + 0x20u) == 0x31u)
		io_write8(object + 0x1A6u, io_read8(object + 0x26u));
	io_write8(object + 0x13u, 0x18u);
	io_write8(object + 0x16u, 0u);
	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &d6, p_target_slot);
	*p_y_position = (*p_y_position & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

/* Checks whether the object is in a window (type 11) or finds a sprite collision; if so, sets the
   object's facing flags and timer, and applies the window's position offset. */
void check_window_offset(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t direction = *p_direction;
	uint32_t carry = 0, extend = 0;
	uint32_t target_slot = 0, y_position_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	if (io_read8(object + 0x2Au) == 0xBu)
	{
		target_slot = io_read32(object + 0xC0u);
		t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
		io_write16(object + 0x52u, t1);
		io_write16(object + 0x50u, t1 >> 16);
		t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
		io_write16(object + 0x56u, t2);
		io_write16(object + 0x54u, t2 >> 16);
	}
	else
	{
		direction = (uint16_t)x_position;
		r82 = direction;
		y_position_2 = y_position;
		check_sprite_collision(tile_number, object, 0u, p_tile_line, p_y_distance, &direction, &y_position_2, &target_slot, &carry, &extend);
		r76 = *p_tile_line;
		if (carry)
		{
			if ((uint8_t)r76 == 0xBu)
			{
				io_write8(object + 3u, io_read8(object + 3u) & 0xCFu);
				io_write8(object + 3u, io_read8(object + 3u) | 0x20u);
				io_write8(object + 6u, 8u);
				io_write8(object + 0x86u, 8u);
				io_write8(object + 0x106u, 8u);
				t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
				io_write16(object + 0x52u, t1);
				io_write16(object + 0x50u, t1 >> 16);
				t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
				io_write16(object + 0x56u, t2);
				io_write16(object + 0x54u, t2 >> 16);
			}
			else if ((uint8_t)r76 == 0xCu)
			{
				io_write8(object + 3u, io_read8(object + 3u) & 0xCFu);
				io_write8(object + 3u, io_read8(object + 3u) | 0x10u);
				io_write8(object + 6u, 0x20u);
				io_write8(object + 0x86u, 0x20u);
				io_write8(object + 0x106u, 0x20u);
				if (io_read8(object + 0x20u) != 0x31u)
				{
					t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
					io_write16(object + 0x52u, t1);
					io_write16(object + 0x50u, t1 >> 16);
					t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
					io_write16(object + 0x56u, t2);
					io_write16(object + 0x54u, t2 >> 16);
				}
				else
				{
					io_write8(object + 0x186u, 0x20u);
					t1 = io_read32(object + 0x50u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x40u) << 8);
					io_write16(object + 0x52u, t1);
					io_write16(object + 0x50u, t1 >> 16);
					t2 = io_read32(object + 0x54u) + ((uint32_t)(int16_t)mem_read16(target_slot + 0x42u) << 8);
					io_write16(object + 0x56u, t2);
					io_write16(object + 0x54u, t2 >> 16);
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
	uint16_t d7 = 0, y_position = 0;

	x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_window_offset((uint16_t)x_position, y_position, *p_y_position, group_object, p_tile_number, p_collision_tile, &x_result, p_target_slot);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(group_object + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		x_result = trigger_group_window_explosion(x_result, group_object);
		break;
	case 4:
		tick_entity_delayed_sprite(d7, group_object, &x_position, p_y_position, p_tile_number, p_collision_tile, &x_result);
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

	x_position = (uint16_t)((x_position & ~0xFF00u) | (r65 & 0xFF00u));
	y_position = (uint16_t)(r67 & 0xFFFFu);
	check_window_offset(x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
	io_write8(object + 0x13u, 0x18u);
	io_write8(object + 0x16u, 0u);
	io_write8(object + 0x73u, 1u);
	io_write8(object + 0x75u, 0u);
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Spawns an explosion object at the group object's position if it is currently inside a window region. */
uint32_t trigger_group_window_explosion(uint32_t x_position, uint32_t object)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	check_group_in_window(object, &x_position, &ignored, &carry);
	if (carry)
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
	uint16_t d7 = 0, y_position_2 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(rider, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position_2 = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position_2, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, &ignored, p_target_slot);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(rider + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			advance_rider_window_entry((uint16_t)x_position, *p_tile_number, rider, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 4:
			update_window_group_state(rider, &x_position, p_tile_number, p_collision_tile, p_y_distance, &y_position, p_target_slot);
			break;
		case 8:
			spawn_enemy_with_direction(d7, rider);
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
	if ((int8_t)io_read8(enemy + 0x26u) < 0)
		random_seed = (random_seed & ~0xFFu) | (uint8_t)(0u - random_seed);
	io_write8(enemy + 0x26u, random_seed);
	io_write8(enemy + 0xA6u, random_seed);
	io_write8(enemy + 0x126u, random_seed);
	if (io_read8(enemy + 0x20u) == 0x31u)
		io_write8(enemy + 0x1A6u, random_seed);
	random_seed = generate_random_seed(random_seed);
	io_write8(enemy + 0x72u, ((uint8_t)random_seed >> 2) + 0x40u);
	io_write8(enemy + 0x2Au, 1u);
	io_write8(enemy + 0x73u, 0u);
	io_write16(enemy + 0x74u, 0u);
}

/* Checks the rider's map collision and animation, then dispatches a bounce, entity-state switch, or
   sprite collision reaction based on the object's sub-state. */
void update_rider_collision(uint32_t object, uint32_t *p_x_position, uint32_t *p_tile_number, uint32_t *p_collision_tile, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t x_position = *p_x_position;
	uint32_t tile_number = *p_tile_number;
	uint32_t direction = *p_direction;
	uint16_t d7 = 0, y_position = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = enter_state_20(object, left_caller);
	if (left_caller == 0u)
	{
		x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
		y_position = (uint16_t)(r67 & 0xFFFFu);
		update_rider_map_animations((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &ignored, &ignored_2, &ignored_3);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(object + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_bounce_collision((uint16_t)x_position, y_position, tile_number, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 4:
			collide_and_switch_entity_state(object, &x_position, &tile_number, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		case 8:
			x_position = (x_position & ~0xFF00u) | (r65 & 0xFF00u);
			y_position = (uint16_t)(r67 & 0xFFFFu);
			check_sprite_collision_react((uint16_t)x_position, y_position, tile_number, d7, object, p_collision_tile, p_y_distance, &direction, p_target_slot);
			break;
		}
	}
	*p_x_position = x_position;
	*p_tile_number = tile_number;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}

/* Checks for a sprite collision; if none is found, flips the object's direction, otherwise applies the
   surface offset, advances the bounce counter, and resets the state. */
void check_bounce_collision(uint16_t x_position, uint16_t y_position, uint32_t tile_number, uint32_t object, uint32_t *p_tile_line, uint32_t *p_y_distance, uint32_t *p_direction, uint32_t *p_target_slot)
{
	uint32_t tile_line = *p_tile_line;
	uint32_t carry = 0, extend = 0;
	uint32_t direction = 0, y_position_2 = 0;

	direction = (uint16_t)x_position;
	r82 = direction;
	y_position_2 = y_position;
	check_sprite_collision(tile_number, object, 0u, &tile_line, p_y_distance, &direction, &y_position_2, p_target_slot, &carry, &extend);
	r76 = tile_line;
	if (carry == 0u)
		set_state_seven_flip_direction(object);
	else
	{
		tile_line = (tile_line & ~0xFFu) | (r76 & 0xFFu);
		apply_offset_to_position((uint8_t)tile_line, object, *p_target_slot);
		io_write8(object + 0x73u, io_read8(object + 0x73u) + 1u);
		io_write8(object + 0x75u, 0u);
		io_write16(object + 0x54u, io_read16(object + 0x54u) + ((*p_y_distance & ~0xFFu) | (r79 & 0xFFu)));
		if (io_read8(object + 0x20u) == 0x31u)
			io_write8(object + 0x1A6u, io_read8(object + 0x26u));
		io_write8(object + 0x13u, 0x18u);
		io_write8(object + 0x16u, 0u);
	}
	*p_tile_line = tile_line;
	*p_direction = (*p_direction & 0xFFFF0000u) | (direction & 0xFFFFu);
}
