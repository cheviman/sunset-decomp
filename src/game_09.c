/**
 *    Name:        game_09.c
 *    Description: the game's functions, part 09 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_01DE72(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (io_read8(a0 + 0x74u) == 0u)
	{
		if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		*p_d4 &= ~0xFFu;
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x640u;
		r45 = *p_d5 & 0xFFFFu;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	if ((uint8_t)(io_read16(a0 + 0x50u) >> 4) != io_read8(a0 + 0x74u))
	{
		return;
	}
	io_write8(a0 + 0x74u, 0u);
	d7 = 1u;
	if (io_read16(a0 + 0x50u) < 0x100u)
		d7 = 0u;
	io_write8(a0 + 0x2Bu, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	*p_d4 &= ~0xFFu;
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x640u;
	r45 = *p_d5 & 0xFFFFu;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_01DECC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_01E780(a0, &ignored, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01DED6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DED2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_01E7AC(a0, &ignored, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01DED6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DED6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CAE4(a0);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 != 5u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 6u, 8u);
			io_write8(a0 + 0x86u, 8u);
			io_write8(a0 + 0x106u, 8u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DF1A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01DF42(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01DF7C(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DF42(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x12u);
		io_write8(a0 + 0x16u, 0u);
		d7_2 = 0x40u;
		func_00B18C(d7_2, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DF7C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x2Au, 0u);
		func_01CCD2(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DF92(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			func_01DFBA(a0);
			break;
		case 1:
			func_01DFCE(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01DFBA(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
}

void func_01DFCE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 2:
		func_01DF7C((uint16_t)*p_d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 0:
		func_01DFEE(a0);
		break;
	case 1:
		func_01E026(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01DFEE(uint32_t a0)
{
	uint32_t carry = 0;

	carry = func_01E002(a0);
	if (carry == 0u)
		return;
	io_write8(a0 + 0x13u, 0x1Au);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

uint32_t func_01E002(uint32_t a0)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)(io_read16(a0 + 0x54u) - 0x10u);
	if (d0 < 0xD0u)
	{
		t1 = io_read16(a0 + 0x50u);
		d0 = (uint16_t)(t1 - 0x60u);
		if (t1 >= 0x60u)
		{
			carry = d0 < 0x148u;
			r40 = d0 & 0xFF00u;
			return carry;
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	r40 = d0 & 0xFF00u;
	return carry;
}

void func_01E026(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_01E956(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x42u, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01E04E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01E076(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01E0AC(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E076(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x11u);
		io_write8(a0 + 0x16u, 0u);
		d7_2 = 0x40u;
		func_00B18C(d7_2, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E0AC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01DF7C(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E0D8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01CCC4(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		io_write8(a0 + 0x106u, 0x20u);
		io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
		*p_d4 = (*p_d4 & ~0xFFu) | 0x40u;
		io_write8(a0 + 0x26u, *p_d4);
		io_write8(a0 + 0xA6u, *p_d4);
		io_write8(a0 + 0x126u, *p_d4);
		*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(*p_a5 + 0x76u);
		*p_d5 = (*p_d5 & ~0xFFFFu) | (uint16_t)(*p_d5 - io_read16(a0 + 0x76u));
		r45 = *p_d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 6u);
		func_01CCD2(a0);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01CCE0(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_01CCC4(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_01CCC4(a0);
		return;
	case 3:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_01CD40((uint16_t)*p_d4, a0);
		return;
	case 1:
		func_01CD42(a0);
		return;
	case 2:
		func_01CD5A(a0);
		return;
	case 4:
		func_01CD62(a0);
		return;
	case 6:
		func_01CD6C();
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
		func_01CD6E(a0);
		return;
	case 8:
		func_01E1CC();
		return;
	}
}

void func_01E1CC(void)
{
}

void func_01E1CE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7 = 0;

	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E1F6(d1, a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 4:
		func_01E2EA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		func_01E350((uint16_t)d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		break;
	case 12:
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		func_01E470((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 16:
		func_01E512((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01E1F6(uint16_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7_3 = 0;
	uint32_t d7 = 0, ignored = 0;

	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	func_047158((uint16_t)d0, d1, d3, a0, &d4, p_d5, &d6, &ignored);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	r46 = (r46 & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r46, 1u, extend, 8);
	if (io_read8(a0 + 0x42u) != 0u)
	{
		func_01E956(a0, &d0, &d3, &d4, p_d5, &d6, p_a5);
		io_write8(a0 + 0x42u, 0u);
	}
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	d7_2 = io_read8(a0 + 0x6Fu) & 0xFu;
	if (d7_2 == 3u)
	{
		d7_2 = 0x3Fu;
		func_00B18C(d7_2, 0u);
		io_write8(a0 + 0x2Au, 0x22u);
		io_write8(a0 + 0x73u, 0u);
	}
	else if ((uint8_t)r46 == 0u || d7_2 != 4u)
	{
		if (d7_2 == 5u)
		{
			d7_2 = 0x3Fu;
			func_00B18C(d7_2, 0u);
			io_write8(a0 + 0x2Au, 0x24u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
			func_01CCD6(a0);
			d7_2 = 0u;
			if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
				d7_2++;
			io_write8(a0 + 0x2Bu, d7_2);
			io_write8(a0 + 0x75u, 0u);
			d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
			d7 = d1;
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry)
			{
				d7 = func_014526(d7);
				if ((uint8_t)d7 >= 0x60u)
				{
					d4 = (d4 & ~0xFFFFu) | (r44 & 0x400u);
					d4 = (d4 & ~0xFFFFu) | ((uint16_t)d4 >> 8);
					r44 = d4 & 0xFFFFu;
					io_write8(a0 + 0x75u, d4);
					d7_3 = io_read16(a0 + 0x54u);
					carry = d7_3 < 0x18u;
					extend = carry;
					io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
				}
			}
			d7_2 = 0x3Fu;
			func_00B18C(d7_2, 0u);
			io_write8(a0 + 0x13u, 0x13u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	else
	{
		d7_2 = 0x3Fu;
		func_00B18C(d7_2, 0u);
		io_write8(a0 + 0x2Au, 0x23u);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = d4;
	*p_d6 = d6;
}

void func_01E2EA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t a4 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	if ((io_read8(a0 + 0x6Fu) & 0xFu) == 5u)
	{
		func_01E32A(a0, p_d5, p_d6);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | 0xF0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x300u;
	r45 = *p_d5 & 0xFFFFu;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_01E32A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(a0 + 0x75u, 0u);
	d4 = 0xE0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	d5 = 0x640u;
	r45 = 0x640u;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904(d4, d5, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_01E350(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t a4 = 0, d7 = 0;
	uint16_t stack = 0, saved_r44 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		func_01E45E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	if (io_read8(a0 + 0x75u) != 0u && io_read8(a0 + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16))
	{
		*p_d6 = func_04719A(*p_d6, a0);
		return;
	}
	func_01E45E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (unk_104300 == 4u && (int16_t)io_read16(a0 + 0x54u) < 0x10)
	{
		io_write16(a0 + 0x54u, 0x10u);
		func_01CCD6(a0);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x240u;
		r45 = *p_d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)r44 != 0xBu && (uint8_t)r44 != 0xCu)
	{
		if ((uint8_t)r44 >= 8u || (uint8_t)r44 == 5u)
		{
			return;
		}
		if ((uint8_t)r44 == 3u || (uint8_t)r44 == 6u)
		{
			io_write16(a0 + 0x78u, 0u);
			saved_r44 = r44;
			stack = (*p_d5 & ~0xFFu) | (r45 & 0xFFu);
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = 0xFFE8u;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			if (carry && ((uint8_t)*p_d4 == 3u || (uint8_t)*p_d4 == 6u))
			{
				*p_d4 = (int16_t)saved_r44;
				r44 = *p_d4;
				*p_d5 = (int16_t)stack;
				r45 = *p_d5;
				return;
			}
			*p_d4 = (int16_t)saved_r44;
			r44 = *p_d4;
			*p_d5 = (int16_t)stack;
			r45 = *p_d5;
		}
		else if (io_read8(a0 + 0x75u) != 0u && (r44 & 0x400u) != 0u)
		{
			return;
		}
	}
	if ((uint8_t)r44 != 4u)
	{
		if (io_read8(a0 + 0x2Au) != 0x20u)
		{
			io_write8(a0 + 0x13u, 0x18u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(a0 + 0x13u, 0x14u);
		io_write8(a0 + 0x16u, 0u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	func_01CCD6(a0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d4 &= ~0xFFu;
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x240u;
	r45 = *p_d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_01E45E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0xFFF0u;
	func_04715C(d3, d7, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E470(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t stack = 0;

	func_01E45E(d0, d3, a0, p_d4, &d5, &d6, p_a5);
	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = palettes_00fff0_ADDRESS;
			func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry)
			{
				if ((uint8_t)r44 == 0xBu || (uint8_t)r44 == 0xCu)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x74u, 0x3Fu);
				}
				else if ((uint8_t)r44 < 8u && (uint8_t)r44 != 5u)
				{
					if ((uint8_t)r44 == 3u || (uint8_t)r44 == 6u)
					{
						stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
						d6 = (uint16_t)d0;
						r46 = (r46 & ~0xFFFFu) | d6;
						d7 = 0xFFE8u;
						func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
						r44 = *p_d4 & 0xFFFFu;
						if (carry == 0u || ((uint8_t)r44 != 3u && (uint8_t)r44 != 6u))
						{
							d5 = (d5 & ~0xFFFFu) | stack;
							r45 = d5 & 0xFFFFu;
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
							func_01CCD6(a0);
							io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
							io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
							io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							io_write16(a0 + 0x74u, 0x3Fu);
						}
						else
						{
							d5 = (d5 & ~0xFFFFu) | stack;
							r45 = d5 & 0xFFFFu;
						}
					}
					else
					{
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
						io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write16(a0 + 0x74u, 0x3Fu);
					}
				}
			}
		}
		else
		{
			io_write16(a0 + 0x54u, 0x10u);
			func_01CCD6(a0);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x74u, 0x3Fu);
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E512(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01E45E(d0, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	*p_d6 = r46 & ~0xFFFFu;
	func_01E516(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01E516(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	d6 = LINKED(d6, io_read16(a0 + 0x74u));
	d7 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, bit_masks_01e57a[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		if (io_read8(a0 + 0x21u) != 1u)
			io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		if (io_read8(a0 + 0x21u) != 1u)
			io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	}
	t1 = io_read16(a0 + 0x74u);
	io_write16(a0 + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0, 0u);
		io_write16(a0 + 6u, 0u);
	}
	r46 = d6 & 0xFFu;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E582(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E5AA(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E5EC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01E618(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_01E63E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_01E65C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01E5AA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	func_0145BA(0u, a0);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry)
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		if ((uint8_t)r44 != 0xBu)
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01CCD6(a0);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E5EC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E618(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	io_write8(a0 + 0x13u, 0x15u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0x20u;
	func_00B18C(d7, 0u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E63E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E65C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	*p_d6 = r46 & ~0xFFFFu;
	func_01E516(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01E668(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E5AA(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E5EC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_01E63E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_01E65C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01E690(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01E690(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	io_write8(a0 + 0x13u, 0x16u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E6B8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7 = 0;

	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01E350(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01E470(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_01E512(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01E6E0(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_01E744(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01E6E0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	func_0145BA(0u, a0);
	func_01CCD6(a0);
	d7 = 0u;
	if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
		d7++;
	io_write8(a0 + 0x2Bu, d7);
	io_write8(a0 + 0x75u, 0u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7_2 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7_2, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry)
	{
		d7_2 = func_014526(d7_2);
		if ((uint8_t)d7_2 >= 0x60u)
		{
			d4 = (d4 & ~0xFFFFu) | (r44 & 0x400u);
			d4 = (d4 & ~0xFFFFu) | ((uint16_t)d4 >> 8);
			r44 = d4 & 0xFFFFu;
			io_write8(a0 + 0x75u, d4);
			d7_3 = io_read16(a0 + 0x54u);
			carry = d7_3 < 0x18u;
			extend = carry;
			io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(a0 + 0x13u, 0x17u);
	io_write8(a0 + 0x16u, 0u);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E744(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		func_01E32A(a0, p_d5, p_d6);
	}
}

void func_01E768(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)d3;
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry && (uint8_t)r44 == 3u)
		io_write16(a0 + 0x78u, 0u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01E780(uint32_t a0, uint32_t *p_d6, uint32_t *p_extend)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_01E7C6(a0, &d6, &carry, &extend);
		if (carry == 0u)
		{
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		}
		else
		{
			io_write8(a0 + 0x13u, 0x1Bu);
			io_write8(a0 + 0x16u, 0u);
		}
		t1 = io_read8(a0 + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(a0 + 0x73u, t1 + 1u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_extend = extend;
}

void func_01E7AC(uint32_t a0, uint32_t *p_d6, uint32_t *p_extend)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;

	if (io_read8(a0 + 0x13u) != 0x1Bu)
	{
		func_01E7C6(a0, &d6, &carry, &extend);
		if (carry)
		{
			io_write8(a0 + 0x13u, 0x1Bu);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_extend = extend;
}

void func_01E7C6(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t a1 = 0;

	r49 = SPRITE_RAM + 0x1C80u;
	a1 = SPRITE_RAM + 0x1C80u;
	func_01E7EA(a0, a1, &d6, &carry, &extend);
	if (carry == 0u)
	{
		r49 = SPRITE_RAM + 0x1F80u;
		a1 = SPRITE_RAM + 0x1F80u;
		func_01E7EA(a0, a1, &d6, &carry, &extend);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x2280u;
			a1 = SPRITE_RAM + 0x2280u;
			func_01E7EA(a0, a1, &d6, &carry, &extend);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2580u;
				a1 = SPRITE_RAM + 0x2580u;
				func_01E7EA(a0, a1, &d6, &carry, &extend);
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
	*p_extend = extend;
}

void func_01E7EA(uint32_t a0, uint32_t a1, uint32_t *p_d6, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint16_t t1 = 0;

	extend = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu) >> 4;
	carry = 0u;
	if (io_read8(a1 + 2u) != 0u)
	{
		d6 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(a1 + 0x50u));
		carry = (uint16_t)(d6 + 0x18u) < d6;
		extend = carry;
		d6 += 0x18u;
		r46 = d6;
		carry = d6 < 0x30u;
		if (d6 < 0x30u)
		{
			d6 = io_read16(a0 + 0x54u);
			t1 = io_read16(a1 + 0x54u);
			carry = d6 < t1;
			extend = carry;
			d6 -= t1;
			r46 = d6;
			carry = d6 < 0x60u;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_carry = carry;
	*p_extend = extend;
}

void func_01E814(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;

	carry = 0u;
	if (io_read16(a0 + 0xF4u) != 0u)
	{
		r49 = SPRITE_RAM + 0x1C80u;
		a1 = SPRITE_RAM + 0x1C80u;
		func_01E83E(a0, a1, &d6, &carry);
		if (carry == 0u)
		{
			r49 = SPRITE_RAM + 0x1F80u;
			a1 = SPRITE_RAM + 0x1F80u;
			func_01E83E(a0, a1, &d6, &carry);
			if (carry == 0u)
			{
				r49 = SPRITE_RAM + 0x2280u;
				a1 = SPRITE_RAM + 0x2280u;
				func_01E83E(a0, a1, &d6, &carry);
				if (carry == 0u)
				{
					r49 = SPRITE_RAM + 0x2580u;
					a1 = SPRITE_RAM + 0x2580u;
					func_01E83E(a0, a1, &d6, &carry);
				}
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_01E83E(uint32_t a0, uint32_t a1, uint32_t *p_d6, uint32_t *p_carry)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	carry = 0u;
	if (io_read8(a1 + 2u) != 0u && (io_read8(a1 + 0x60u) & 0x80u) != 0u)
	{
		d6 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(a1 + 0x50u) + 0x24u);
		r46 = d6;
		carry = d6 < 0x48u;
		if (d6 < 0x48u)
		{
			d7 = (uint16_t)(io_read16(a0 + 0x54u) - io_read16(a1 + 0x54u) + 0x18u);
			carry = d7 < 0x30u;
			if (d7 < 0x30u)
			{
				d7_2 = 0u;
				if (d6 >= 0x24u)
					d7_2++;
				carry = 0u;
				io_write8(a0 + 0x2Bu, d7_2);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_carry = carry;
}

void func_01E888(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	if ((unk_104302 & 0x80u) != 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		carry = 0u;
		if (io_read16(a0 + 0xF4u) == 0u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
			func_01E898(p_d6, p_d7, &carry);
	}
	*p_carry = carry;
}

void func_01E898(uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a1 = 0, d6 = 0, d7_2 = 0;

	d6 = 0u;
	r46 = 0u;
	d7 = 1u;
	a1 = SPRITE_RAM + 0x1C80u;
	func_01E8FE(d7, a1);
	d7 = 2u;
	a1 = SPRITE_RAM + 0x1F80u;
	func_01E8FE(d7, a1);
	d7 = 4u;
	a1 = SPRITE_RAM + 0x2280u;
	func_01E8FE(d7, a1);
	d7_2 = 8u;
	r49 = SPRITE_RAM + 0x2580u;
	a1 = SPRITE_RAM + 0x2580u;
	func_01E8FE((uint8_t)d7_2, a1);
	d7_2 = func_014526(d7_2);
	d7_2 = LINKED(d7_2, (uint16_t)d7_2 >> 5);
	d7_2 = LINKED(d7_2, d7_2 & 3u);
	if ((r46 & 0xFFu & shl32(1u, (int)((uint8_t)d7_2))) != 0u)
	{
		carry = (uint16_t)d7_2 >> 14;
		d7_2 = LINKED(d7_2, (uint16_t)(d7_2 << 2));
		r49 = ram_addresses_01e910[(uint16_t)d7_2 / 4u];
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		d7_2 = 0u;
		carry = r46 & 1u;
		d6 = (uint8_t)r46 >> 1;
		r46 = (r46 & ~0xFFu) | d6;
		if (carry)
		{
			carry = (uint16_t)d7_2 >> 14;
			d7_2 = LINKED(d7_2, (uint16_t)(d7_2 << 2));
			r49 = ram_addresses_01e910[(uint16_t)d7_2 / 4u];
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			d7_2 = (uint8_t)(d7_2 + 1u);
			carry = d6 & 1u;
			d6 = d6 >> 1;
			r46 = (r46 & ~0xFFu) | d6;
			if (carry)
			{
				carry = (uint16_t)d7_2 >> 14;
				d7_2 = LINKED(d7_2, (uint16_t)(d7_2 << 2));
				r49 = ram_addresses_01e910[(uint16_t)d7_2 / 4u];
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				d7_2 = (uint8_t)(d7_2 + 1u);
				carry = d6 & 1u;
				d6 = d6 >> 1;
				r46 = (r46 & ~0xFFu) | d6;
				if (carry)
				{
					carry = (uint16_t)d7_2 >> 14;
					d7_2 = LINKED(d7_2, (uint16_t)(d7_2 << 2));
					r49 = ram_addresses_01e910[(uint16_t)d7_2 / 4u];
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
				else
				{
					d7_2 = (uint8_t)(d7_2 + 1u);
					carry = d6 & 1u;
					r46 = (r46 & ~0xFFu) | (d6 >> 1);
					if (carry)
					{
						carry = (uint16_t)d7_2 >> 14;
						d7_2 = LINKED(d7_2, (uint16_t)(d7_2 << 2));
						r49 = ram_addresses_01e910[(uint16_t)d7_2 / 4u];
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					}
				}
			}
		}
	}
	*p_d6 = d6;
	*p_d7 = d7_2;
	*p_carry = carry;
}

void func_01E8FE(uint8_t d7, uint32_t a1)
{
	if (io_read8(a1 + 2u) != 0u && (io_read8(a1 + 0x60u) & 0x80u) != 0u)
		r46 = (uint8_t)(r46 | d7);
}

uint32_t func_01E920(uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	d7 = d7 & ~0xCFu;
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x10u);
	io_write8(a0 + 0x72u, d7);
	return d7;
}

uint32_t func_01E934(void)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;

	if (unk_10430B != 0u || unk_104300 != 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	carry = unk_106032 < 0x600u;
	return carry;
}

void func_01E956(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a6 = 0x1E9AEu;
	if (io_read8(a0 + 0x42u) != 2u)
	{
		a6 = 0x1E9B6u;
		if (io_read8(a0 + 0x42u) != 3u)
		{
			a6 = 0x1E9BEu;
			if (unk_104300 != 2u)
			{
				a6 = 0x1E9A6u;
				if ((io_read8(a0 + 3u) & 0x20u) != 0u)
					a6 = child_script_01e99e_ADDRESS;
			}
		}
	}
	func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
	*p_d0 = r40 & 0xFFu;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01E9C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	if (io_read16(a0 + 0xF4u) != 0u)
		io_write16(a0 + 0xF4u, io_read16(a0 + 0xF4u) - 1u);
	a6 = box_01e9f2_ADDRESS;
	*p_a5 = code_table_01e9fa_ADDRESS;
	func_01E9DC(a0, a6, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01E9DC(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d2 = 0;
	uint32_t jump_target = 0;

	d0 = (d0 & ~0xFFFFu) | mem_read16(a6);
	r40 = (r40 & ~0xFFFFu) | (d0 & 0xFFFFu);
	a6 += 2u;
	r41 = (r41 & ~0xFFFFu) | mem_read16(a6);
	a6 += 2u;
	d2 = mem_read16(a6);
	r42 = (r42 & ~0xFFFFu) | d2;
	d3 = (d3 & ~0xFFFFu) | mem_read16(a6 + 2u);
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	if (io_read8(a0 + 0x2Bu) != 0u)
		r42 = (r42 & ~0xFFFFu) | (uint16_t)(0u - d2);
	jump_target = mem_read32(*p_a5 + (uint16_t)((uint32_t)io_read8(a0 + 0x2Au) << 2));
	switch (jump_target)
	{
	case func_01BDFC_ADDRESS:
		func_01BDFC((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01BF10_ADDRESS:
		func_01BF10((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01BFC8_ADDRESS:
		func_01BFC8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C084_ADDRESS:
		func_01C084((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C140_ADDRESS:
		func_01C140((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C210_ADDRESS:
		func_01C210((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C258_ADDRESS:
		func_01C258((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C28E_ADDRESS:
		func_01C28E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C35A_ADDRESS:
		func_01C35A(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C4FC_ADDRESS:
		func_01C4FC();
		break;
	case func_01C4FE_ADDRESS:
		func_01C4FE();
		break;
	case func_01C500_ADDRESS:
		func_01C500((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C574_ADDRESS:
		func_01C574((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C716_ADDRESS:
		func_01C716((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C8C8_ADDRESS:
		func_01C8C8((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C8F4_ADDRESS:
		func_01C8F4((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01C96A_ADDRESS:
		func_01C96A((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01CA3C_ADDRESS:
		func_01CA3C((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01CBD8_ADDRESS:
		func_01CBD8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01CD82_ADDRESS:
		func_01CD82(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01CFF2_ADDRESS:
		func_01CFF2(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D21C_ADDRESS:
		func_01D21C(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D366_ADDRESS:
		func_01D366(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D4AE_ADDRESS:
		func_01D4AE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D63A_ADDRESS:
		func_01D63A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D6E8_ADDRESS:
		func_01D6E8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D816_ADDRESS:
		func_01D816((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01D894_ADDRESS:
		func_01D894((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DADE_ADDRESS:
		func_01DADE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DB96_ADDRESS:
		func_01DB96((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DCCA_ADDRESS:
		func_01DCCA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DDA0_ADDRESS:
		func_01DDA0((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DE08_ADDRESS:
		func_01DE08((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DF1A_ADDRESS:
		func_01DF1A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01DF92_ADDRESS:
		func_01DF92(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E04E_ADDRESS:
		func_01E04E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E0D8_ADDRESS:
		func_01E0D8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E1CE_ADDRESS:
		func_01E1CE(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E582_ADDRESS:
		func_01E582((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E668_ADDRESS:
		func_01E668((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01E6B8_ADDRESS:
		func_01E6B8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01EA96_ADDRESS:
		func_01EA96((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01ECEE_ADDRESS:
		func_01ECEE(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01EE92_ADDRESS:
		func_01EE92(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F070_ADDRESS:
		func_01F070(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F1B2_ADDRESS:
		func_01F1B2(d3, a0, &d0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F2F2_ADDRESS:
		func_01F2F2((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F4BE_ADDRESS:
		func_01F4BE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F55E_ADDRESS:
		func_01F55E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F66E_ADDRESS:
		func_01F66E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F6DE_ADDRESS:
		func_01F6DE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F930_ADDRESS:
		func_01F930((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01F9E8_ADDRESS:
		func_01F9E8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FB10_ADDRESS:
		func_01FB10((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FB54_ADDRESS:
		func_01FB54((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FBC0_ADDRESS:
		func_01FBC0((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FC92_ADDRESS:
		func_01FC92((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FCF6_ADDRESS:
		func_01FCF6((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FDDE_ADDRESS:
		func_01FDDE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FED8_ADDRESS:
		func_01FED8(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FF74_ADDRESS:
		func_01FF74((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_01FFCE_ADDRESS:
		func_01FFCE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_02003A_ADDRESS:
		func_02003A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0203AA_ADDRESS:
		func_0203AA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0204E4_ADDRESS:
		func_0204E4((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0205F4_ADDRESS:
		func_0205F4((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0206A4_ADDRESS:
		func_0206A4((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_020738_ADDRESS:
		func_020738((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_0207E0_ADDRESS:
		func_0207E0((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_020888_ADDRESS:
		func_020888((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01EA96(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, &d4, p_d5, &d6, &d7, p_a5);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			d6 = (uint16_t)r42;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = LINKED(r44, d4 & 0xFFFFu);
			if (carry || (uint8_t)r44 == 1u || (uint8_t)r44 == 2u)
			{
				if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_01EBA0(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
				}
				else
				{
					d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = LINKED(r44, d4 & 0xFFFFu);
					if (carry == 0u)
						func_01EB88(a0);
					else
					{
						d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
						func_047070((uint8_t)d4, a0, *p_a5);
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01E814(a0, &d6, &carry);
						if (carry)
							func_01EB6E((uint8_t)d0, d3, a0, &d4, p_d5, &d6, p_a5);
						else
						{
							switch ((uint32_t)(int8_t)r44)
							{
							case 5:
								func_01EB88(a0);
								break;
							case 3:
								d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
								d1 = (uint16_t)(r41 & 0xFFFFu);
								d2 = (uint16_t)(r42 & 0xFFFFu);
								d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
								func_01EBA0(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
								break;
							case 1:
								func_01EBE4(a0);
								break;
							case 2:
								func_01EC02(a0);
								break;
							case 4:
								func_01EC0A(a0);
								break;
							case 6:
								func_01EC16();
								break;
							case 0:
							case 7:
							case 9:
							case 11:
							case 12:
							case 13:
							case 14:
							case 15:
								func_01EC18(a0);
								break;
							case 8:
								func_01EC24(a0);
								break;
							case 10:
								func_01EC30(a0, *p_a5);
								break;
							}
						}
					}
				}
			}
			else
				func_01EB94(a0);
		}
		else
		{
			d7 = func_01E920(d7, a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x13u, 2u);
			io_write8(a0 + 0x16u, 0u);
			d7 = func_014526(d7);
			io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 8u);
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01EB6E(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;

	func_01EC4C(d0, d3, a0, p_d4, p_d5, &d6, p_a5, &carry);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
		io_write8(a0 + 0x2Au, 5u);
		func_01CCD2(a0);
	}
	else
	{
		io_write8(a0 + 0x2Au, 0x18u);
		func_01CCD2(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01EB88(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 7u);
	func_01CCD2(a0);
}

void func_01EB94(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 6u);
	func_01CCD2(a0);
}

void func_01EBA0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)(d3 + 0x48u);
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
	{
		io_write8(a0 + 0x2Au, 5u);
		func_01CCD2(a0);
	}
	else
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 == 5u)
			func_01EB88(a0);
		else
		{
			io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
			func_01EC18(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01EBE2(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 5u);
	func_01CCD2(a0);
}

void func_01EBE4(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 4u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_01EC02(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01EC0A(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_01EC16(void)
{
}

void func_01EC18(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	func_01CCD2(a0);
}

void func_01EC24(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x26u);
	func_01CCD2(a0);
}

void func_01EC30(uint32_t a0, uint32_t a5)
{
	io_write32(a0 + 0xC0u, a5);
	io_write16(a0 + 0x52u, io_read16(a5 + 0x52u));
	io_write16(a0 + 0x56u, io_read16(a5 + 0x56u));
	io_write8(a0 + 0x2Au, 0xBu);
	func_01CCD2(a0);
}

void func_01EC4C(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0_2 = 0, d1 = 0;
	uint32_t d7 = 0;

	if ((uint8_t)r44 == 1u)
	{
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d7 = (uint16_t)r41;
		d0_2 = 0x18u;
		r40 = 0x18u;
		d1 = 0x18u;
		r41 = 0x18u;
		if (io_read8(a0 + 0x2Bu) != 0u)
		{
			d0_2 = (uint16_t)(0u - d0_2);
			r40 = d0_2;
			d1 = (uint16_t)(0u - d1);
			r41 = d1;
		}
		d6 = (uint16_t)(d6 + d0_2);
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = (uint16_t)(d7 + d1);
		func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry)
		{
			carry = (uint8_t)r44 == 0u;
			if ((uint8_t)r44 == 1u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
	}
	else if ((uint8_t)r44 == 2u)
	{
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d7 = (uint16_t)r41;
		d0_2 = 0x18u;
		r40 = 0x18u;
		d1 = 0xFFE8u;
		r41 = 0xFFE8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
		{
			d0_2 = (uint16_t)(0u - d0_2);
			r40 = d0_2;
			d1 = (uint16_t)(0u - d1);
			r41 = d1;
		}
		d6 = (uint16_t)(d6 + d0_2);
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = (uint16_t)(d7 + d1);
		func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry)
		{
			carry = (uint8_t)r44 < 2u;
			if ((uint8_t)r44 != 2u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if ((uint8_t)r44 == 4u || (uint8_t)r44 != 6u)
	{
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d7 = (uint16_t)r41;
		d0_2 = 0x18u;
		r40 = 0x18u;
		if (io_read8(a0 + 0x2Bu) != 0u)
		{
			d0_2 = (uint16_t)(0u - d0_2);
			r40 = d0_2;
		}
		d6 = (uint16_t)(d6 + d0_2);
		r46 = (r46 & ~0xFFFFu) | d6;
		func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry)
		{
			carry = (uint8_t)r44 < 0u;
			if ((uint8_t)r44 == 0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = (uint8_t)r44 < 8u;
				if ((uint8_t)r44 >= 8u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					carry = (uint8_t)r44 < 4u;
					if ((uint8_t)r44 != 4u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					else
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				}
			}
		}
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_01ECEE(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(a0 + 0x2Bu, 1u);
		else if (io_read16(a0 + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x61u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) >= 0x1C0u)
					io_write8(a0 + 0x2Bu, 0u);
				else
					io_write8(a0 + 0x72u, 1u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01EB88(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) != 3u)
		{
			io_write8(a0 + 0x13u, 3u);
			io_write8(a0 + 0x16u, 0u);
		}
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		if (io_read8(a0 + 0x2Bu) != 0u)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u && (uint8_t)r44 != 1u && (uint8_t)r44 != 2u)
	{
		func_01EB94(a0);
		return;
	}
	if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01EBA0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_01EB88(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	func_01E814(a0, p_d6, &carry);
	if (carry)
	{
		func_01EB6E((uint8_t)*p_d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	d7_2 = (uint16_t)(int8_t)r44;
	carry = (d7_2 >> 14) & 1u;
	d7_2 = (uint16_t)((uint32_t)d7_2 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01EB94(a0);
		return;
	case 12:
		func_01EBE2(a0);
		return;
	case 4:
		func_01EBE4(a0);
		return;
	case 8:
		func_01EC02(a0);
		return;
	case 16:
		func_01EC0A(a0);
		return;
	case 24:
		func_01EC16();
		return;
	case 28:
	case 32:
	case 36:
	case 52:
	case 56:
	case 60:
		func_01EC18(a0);
		return;
	case 40:
		func_01EC30(a0, *p_a5);
		return;
	case 0:
	case 44:
	case 48:
		func_01EE24(d7_2, a0, carry, p_d0, p_d6);
		return;
	}
}

void func_01EE24(uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	func_01E888(a0, p_d6, &d7, &carry);
	if (carry == 0u)
	{
		return;
	}
	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			return;
		}
	}
	func_01E920(d7, a0);
	*p_d6 = (*p_d6 & ~0xFFu) | io_read8(r49 + 3u);
	*p_d6 = (*p_d6 & ~0xFFu) | ((uint8_t)*p_d6 >> 4);
	r46 = (r46 & ~0xFFu) | (*p_d6 & 3u);
	a1 = r49;
	func_01EE54(a0, a1, p_d0, p_d6);
}

void func_01EE54(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint16_t d6 = (uint16_t)*p_d6;

	if (io_read8(a0 + 0xF3u) == 0u)
	{
		d0 = 0u;
		r40 = 0u;
		if ((unk_104302 & 0x80u) != 0u)
			d0 = (uint8_t)(d0 + 1u);
		else if (io_read16(a0 + 0xF4u) == 0u)
		{
			io_write8(a0 + 0xF3u, 1u);
			if (io_read16(a0 + 0x50u) < 0x120u)
				d0 = (uint8_t)(d0 + 1u);
		}
		else
		{
			d6 = io_read16(a1 + 0x50u);
			r46 = d6;
			if (d6 < io_read16(a0 + 0x50u))
				d0 = (uint8_t)(d0 + 1u);
		}
		io_write8(a0 + 0x2Bu, d0);
	}
	io_write8(a0 + 0x73u, 0u);
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_01EE92(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(a0 + 0x2Bu, 1u);
		else if (io_read16(a0 + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x61u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) >= 0x1C0u)
					io_write8(a0 + 0x2Bu, 0u);
				else
					io_write8(a0 + 0x72u, 1u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01EB88(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) != 4u)
		{
			io_write8(a0 + 0x13u, 4u);
			io_write8(a0 + 0x16u, 0u);
		}
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		if (io_read8(a0 + 0x2Bu) != 0u)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u && (uint8_t)r44 != 1u && (uint8_t)r44 != 2u)
	{
		io_write8(a0 + 0x2Au, 6u);
		func_01CCD2(a0);
		return;
	}
	if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)(((d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x48u);
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
		{
			io_write8(a0 + 0x2Au, 0x16u);
			func_01CCD2(a0);
			return;
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01EB88(a0);
			return;
		}
		io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
		io_write8(a0 + 0x2Au, 2u);
		func_01CCD2(a0);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_01EB88(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	func_01E814(a0, p_d6, &carry);
	if (carry)
	{
		func_01EB6E((uint8_t)*p_d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	d7_2 = (uint16_t)(int8_t)r44;
	carry = (d7_2 >> 14) & 1u;
	d7_2 = (uint16_t)((uint32_t)d7_2 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01EB88(a0);
		return;
	case 4:
		func_01EBE4(a0);
		return;
	case 8:
		func_01EC02(a0);
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		func_01EC18(a0);
		return;
	case 32:
		func_01EC24(a0);
		return;
	case 40:
		func_01EC30(a0, *p_a5);
		return;
	case 12:
	case 24:
		func_01F032(a0);
		return;
	case 16:
		func_01F034(d7_2, a0, carry, p_d0, p_d6);
		return;
	}
}

void func_01F032(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x16u);
	func_01CCD2(a0);
}

void func_01F034(uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	func_01E888(a0, &d6, &d7, &carry);
	if (carry)
	{
		if (io_read8(a0 + 0x72u) == 0u)
		{
			func_01E920(d7, a0);
			d6 = (d6 & ~0xFFu) | io_read8(r49 + 3u);
			d6 = (d6 & ~0xFFu) | ((uint8_t)d6 >> 4);
			d6 = d6 & ~0xFCu;
			if ((uint8_t)d6 == ((io_read8(a0 + 3u) >> 4) & 3u))
			{
				a1 = r49;
				r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
				*p_d6 = d6;
				func_01EE54(a0, a1, p_d0, p_d6);
				return;
			}
			a1 = r49;
			r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
			*p_d6 = d6;
			func_01EE54(a0, a1, p_d0, p_d6);
			return;
		}
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			func_01E920(d7, a0);
			d6 = (d6 & ~0xFFu) | io_read8(r49 + 3u);
			d6 = (d6 & ~0xFFu) | ((uint8_t)d6 >> 4);
			d6 = d6 & ~0xFCu;
			if ((uint8_t)d6 == ((io_read8(a0 + 3u) >> 4) & 3u))
			{
				a1 = r49;
				r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
				*p_d6 = d6;
				func_01EE54(a0, a1, p_d0, p_d6);
				return;
			}
			a1 = r49;
			r46 = (r46 & ~0xFFu) | (d6 & 0xFFu);
			*p_d6 = d6;
			func_01EE54(a0, a1, p_d0, p_d6);
			return;
		}
	}
	*p_d6 = d6;
}

void func_01F070(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(a0 + 0x2Bu, 1u);
		else if (io_read16(a0 + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x61u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) >= 0x1C0u)
					io_write8(a0 + 0x2Bu, 0u);
				else
					io_write8(a0 + 0x72u, 1u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01EB88(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) != 3u)
		{
			io_write8(a0 + 0x13u, 3u);
			io_write8(a0 + 0x16u, 0u);
		}
		*p_d4 = (*p_d4 & ~0xFFu) | 0x20u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry)
	{
		func_01E814(a0, p_d6, &carry);
		if (carry)
		{
			func_01EB6E((uint8_t)*p_d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
			return;
		}
		if ((uint8_t)r44 == 3u)
		{
			*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_01EBA0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
			return;
		}
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_01EB88(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01EB88(a0);
		return;
	case 12:
		func_01EBE2(a0);
		return;
	case 16:
		func_01EC0A(a0);
		return;
	case 24:
		func_01EC16();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		func_01EC18(a0);
		return;
	case 32:
		func_01EC24(a0);
		return;
	case 40:
		func_01EC30(a0, *p_a5);
		return;
	case 4:
		func_01F194(d7_2, a0, p_d0, p_d6);
		return;
	case 8:
		func_01F1AA(d7_2, a0, p_d0, p_d6);
		return;
	}
}

void func_01F194(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) == 0u)
	{
		func_01EE24(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01F1AA(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		func_01EE24(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01F1B2(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		if ((unk_104302 & 0x80u) != 0u)
			io_write8(a0 + 0x2Bu, 1u);
		else if (io_read16(a0 + 0xF4u) != 0u)
		{
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x61u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) >= 0x1C0u)
					io_write8(a0 + 0x2Bu, 0u);
				else
					io_write8(a0 + 0x72u, 1u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01EB88(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) != 3u)
		{
			io_write8(a0 + 0x13u, 3u);
			io_write8(a0 + 0x16u, 0u);
		}
		*p_d4 = (*p_d4 & ~0xFFu) | 0x60u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01EBA0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_01EB88(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	func_01E814(a0, p_d6, &carry);
	if (carry)
	{
		func_01EB6E((uint8_t)*p_d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01EB88(a0);
		return;
	case 12:
		*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01EBA0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_01EC0A(a0);
		return;
	case 24:
		func_01EC16();
		return;
	case 0:
	case 28:
	case 36:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		func_01EC18(a0);
		return;
	case 32:
		func_01EC24(a0);
		return;
	case 40:
		func_01EC30(a0, *p_a5);
		return;
	case 4:
		func_01F2D6(d7_2, a0, p_d0, p_d6);
		return;
	case 8:
		func_01F2E8(d7_2, a0, p_d0, p_d6);
		return;
	}
}

void func_01F2D6(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		func_01EE24(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_01F2E8(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
	func_01EE24(d7, a0, carry, p_d0, p_d6);
}

void func_01F2F2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F31E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F37A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F43C(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01F31E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		func_01EB88(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 7u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01F342(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01F342(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	io_write8(a0 + 0x16u, 0u);
	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)(d3 + 0x28u);
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		d4 = (d4 & ~0xFFu) | 8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
	}
	else
	{
		d4 = (d4 & ~0xFFu) | 8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		d5 = (d5 & ~0xFFFFu) | 0x540u;
		r45 = d5 & 0xFFFFu;
		d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_01F37A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;
	uint16_t stack = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, &d4, &d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = d1;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)d0;
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = d4 & 0xFFFFu;
					if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
					}
					else
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
				}
			}
		}
		else
			func_01F3A8(a0);
	}
	else if (io_read16(a0 + 0x7Cu) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, &d4, &d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = d1;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)d0;
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = d4 & 0xFFFFu;
					if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
					}
					else
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
				}
			}
		}
		else
			func_01F3A8(a0);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F3A8(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write16(a0 + 0x54u, 0x10u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x20u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	io_write8(a0 + 0x61u, io_read8(a0 + 0x61u) & ~0xFu);
	d7 = io_read8(a0 + 0x26u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x6Fu, (d7 & ~0xFu) | 1u);
	io_write8(a0 + 0x2Au, 0x20u);
	func_01CCD2(a0);
}

void func_01F43C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, sr_system, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_01EB88(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01EB88(a0);
			break;
		case 8:
			func_01EC24(a0);
			break;
		case 10:
			func_01EC30(a0, *p_a5);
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
			func_01F4A0(a0);
			break;
		case 4:
			func_01F4AC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F4A0(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xEu);
	func_01CCD2(a0);
}

void func_01F4AC(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xFu);
	func_01CCD2(a0);
}

void unreached_01f4b8(uint16_t d5, uint32_t a0)
{
	mem_write16(a0 + 0x54u, mem_read16(a0 + 0x54u) - d5);
}

void func_01F4BE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F43C(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F4EA(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01F516(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01F4EA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xFu);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | 8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_01F516(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;

	func_01F51E(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01F37A(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F51E(uint32_t a0)
{
	if ((io_read8(a0 + 0x102u) & 0x40u) != 0u)
		return;
	if ((io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		io_write16(a0 + 0x108u, io_read16(a0 + 0x108u) + unk_104112);
		io_write16(a0 + 0x10Cu, io_read16(a0 + 0x10Cu) + (0u - unk_104110));
		return;
	}
	io_write16(a0 + 0x108u, io_read16(a0 + 0x108u) + unk_104116);
	io_write16(a0 + 0x10Cu, io_read16(a0 + 0x10Cu) + (0u - unk_104114));
}

void func_01F55E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F43C(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F58A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F5EC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01F58A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 8u);
		io_write8(a0 + 0x16u, 0u);
		if (unk_104300 != 5u || unk_105856 == 0u)
		{
			d4 = (d4 & ~0xFFu) | 0xCu;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x380u;
			r45 = d5 & 0xFFFFu;
			d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
		else
		{
			d4 = (d4 & ~0xFFu) | 0x10u;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x640u;
			r45 = d5 & 0xFFFFu;
			d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_01F5EC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;
	uint16_t stack = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, &d4, &d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = d1;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)d0;
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = d4 & 0xFFFFu;
					if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					}
					else
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				}
			}
		}
		else
			func_01F3A8(a0);
	}
	else if (io_read16(a0 + 0x7Cu) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, &d4, &d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = d1;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)d0;
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = d4 & 0xFFFFu;
					if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						func_01CCD6(a0);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					}
					else
					{
						d5 = (d5 & ~0xFFFFu) | stack;
						r45 = d5 & 0xFFFFu;
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				}
			}
		}
		else
			func_01F3A8(a0);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F66E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 2:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01F43C(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
			break;
		case 0:
			func_01F69A(a0);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01F6B6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F69A(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 9u);
	io_write8(a0 + 0x16u, 0u);
	func_01CCD6(a0);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_01F6B6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CAE4(a0);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry && (uint8_t)r44 != 5u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01CCD6(a0);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F6DE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F718(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F75A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01F7BC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_01F7F6(*p_d6, a0);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01F814(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_01F83E(a0, p_d5, p_d6);
		return;
	case 6:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F864(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F8BC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01F718(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F75A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
		io_write8(a0 + 0x2Au, 7u);
		func_01CCD2(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	*p_d4 &= ~0xFFu;
	func_01CCD6(a0);
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
	r45 = *p_d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_01F7BC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0x38u;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 3u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = 0x18u;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 != 3u)
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
		}
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01F7F6(uint32_t count, uint32_t a0)
{
	count = func_04719A(count, a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	}
	return count;
}

void func_01F814(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0x18u;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_01CCD6(a0);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F83E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0;
	uint16_t d5_2 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	d4 = 0u;
	d5_2 = 0x4C0u;
	r45 = 0x4C0u;
	*p_d6 = func_020172(d4, d5_2, a0);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_01F864(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		d6 = func_04719A(d6, a0);
	else
	{
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
		io_write8(a0 + 6u, 8u);
		io_write8(a0 + 0x86u, 8u);
		io_write8(a0 + 0x106u, 8u);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 != 5u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F8BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_01EB88(a0);
	else if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01EB88(a0);
			break;
		case 3:
			func_01EBE2(a0);
			break;
		case 1:
			func_01EBE4(a0);
			break;
		case 2:
			func_01EC02(a0);
			break;
		case 4:
			func_01EC0A(a0);
			break;
		case 6:
			func_01EC16();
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
			func_01EC18(a0);
			break;
		case 8:
			func_01EC24(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F930(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 6:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F864(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F8BC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01F96A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01F9AC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01F9B8(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_01F9C4(*p_d6, a0);
		return;
	case 4:
		func_01F9D0(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_01F9DC(a0, p_d5, p_d6);
		return;
	}
}

void func_01F96A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x10u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F9AC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	func_01F51E(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01F75A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01F9B8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_01F51E(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01F7BC(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01F9C4(uint32_t count, uint32_t a0)
{
	func_01F51E(a0);
	return func_01F7F6(count, a0);
}

void func_01F9D0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_01F51E(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01F814(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01F9DC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	func_01F51E(a0);
	func_01F83E(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_01F9E8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01FA12(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01FA54(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01FAA8(d0, d1, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_01FB06(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01FA12(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xBu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FA54(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0, ignored = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		func_01EB88(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
	{
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	d7_2 = io_read16(a0 + 0x54u);
	carry = d7_2 < 0x10u;
	extend = carry;
	io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_2 - 0x10u), 4u, extend, 16));
	*p_d4 &= ~0xFFu;
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
	r45 = *p_d5 & 0xFFFFu;
	*p_d6 = func_020172((uint8_t)*p_d4, (uint16_t)*p_d5, a0);
}

void func_01FAA8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	else if (io_read8(a0 + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16))
		d6 = func_04719A(d6, a0);
	else
	{
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 != 5u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 6u, 0x20u);
			io_write8(a0 + 0x86u, 0x20u);
			io_write8(a0 + 0x106u, 0x20u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FB06(uint16_t d0, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01F43C(d0, d1, d3, a0, sr_system, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FB10(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, left_caller = 0;

	d1 = 0x20u;
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		r41 = d1;
		return;
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, p_a5);
	if (io_read8(a0 + 0x73u) != 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
		{
			r41 = d1;
			return;
		}
		io_write8(a0 + 0x2Au, 0x10u);
		r41 = d1;
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0x1Bu);
	io_write8(a0 + 0x16u, 0u);
	*p_d4 &= ~0xFFu;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write8(a0 + 0x2Bu, 0u);
	io_write8(a0 + 0x27u, *p_d4);
	*p_d5 = 0x140u;
	r45 = *p_d5;
	a4 = a0;
	r41 = d1;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}
