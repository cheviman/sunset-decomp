/**
 *    Name:        game_23.c
 *    Description: the game's functions, part 23 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void unreached_049626(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 9u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void func_04963A(uint32_t a0)
{
	func_0495D2(a0);
}

void func_04963C(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_04966C(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_04963e(uint8_t d0, uint32_t d3, uint16_t d4, uint32_t d7, uint32_t a0)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = (d7 & ~0xFFu) | mem_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	if ((uint8_t)d7 < 0x1Eu)
	{
		func_04966C(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	d7 = func_014526(d7);
	if ((uint8_t)d7 >= 0x40u)
	{
		func_04966C(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)d7 >= 0x20u)
	{
		if ((d4 & 0x200u) != 0u)
		{
			unreached_049612(a0);
			return;
		}
		func_04966C(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((d4 & 0x400u) == 0u)
	{
		func_04966C(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_049626(a0);
}

void func_04966C(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_0494AC(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049670(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, *p_d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((*p_d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		*p_d3 = (*p_d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0492B8(d0, d1, d2, *p_d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = (r41 & ~0xFFFFu) | d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_049342(a0);
		return;
	case 4:
		func_04937A(a0);
		return;
	case 5:
		func_04938E();
		return;
	case 6:
		func_049390();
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
		func_049392(a0);
		return;
	case 8:
		func_0493A6(a0);
		return;
	case 1:
		func_049744((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_049762((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	}
}

void func_049744(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		func_04975E(d0, a0, p_d3, &d5, &d6, p_a5);
	else
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04975E(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_0494AC(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049762(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		func_04975E(d0, a0, p_d3, &d5, &d6, p_a5);
	else
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04976A(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		return;
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, *p_d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 4u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((*p_d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		*p_d3 = (*p_d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0492B8(d0, d1, d2, *p_d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = (r41 & ~0xFFFFu) | d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		*p_d3 = (*p_d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0492B8(d0, d1, d2, *p_d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04937A(a0);
		return;
	case 5:
		func_04938E();
		return;
	case 6:
		func_049390();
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
		func_049392(a0);
		return;
	case 8:
		func_0493A6(a0);
		return;
	case 1:
		func_04983E((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_049858((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04983E(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		func_04985E(d0, a0, p_d3, &d5, &d6, p_a5);
	else
	{
		io_write8(a0 + 0x2Au, 3u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049858(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 3u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
		func_04985E(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04985E(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_0494AC(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049862(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0, d2 = 0;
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
		func_04988E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0498D0(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049946(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04988E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | 8u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_0498D0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d6_2 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d6_2 = d2;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = (uint16_t)d3;
		func_047226(d3, a0, 0u, &d4, &d5, &d6_2, &d7, &ignored, &carry, &extend);
		if (carry && (uint8_t)d4 == 3u)
			io_write16(a0 + 0x78u, 0u);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry)
		{
			if ((uint8_t)r44 != 3u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
			}
			else
			{
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)(d1 - 8u);
				r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = d4 & 0xFFFFu;
				if (carry == 0u || (uint8_t)r44 != 3u)
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
				}
				else
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
				}
			}
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049946(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0499AA(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xEu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0499BE(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xFu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0499D2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_0499FE(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_049A40(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_049A8A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0499FE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x16u);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | 8u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_049A40(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d2 = 0;

	func_049A4A(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_0498D0(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049A4A(uint32_t a0)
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

void func_049A8A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_049946(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049A90(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0, d2 = 0;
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
		func_049ABC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_049AFE(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049B6E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_049ABC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 6u);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | 0xCu;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		d5 = (d5 & ~0xFFFFu) | 0x480u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_049AFE(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d6_2 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d6_2 = d2;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = (uint16_t)d3;
		func_047226(d3, a0, 0u, &d4, &d5, &d6_2, &d7, &ignored, &carry, &extend);
		if (carry && (uint8_t)d4 == 3u)
			io_write16(a0 + 0x78u, 0u);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry)
		{
			if ((uint8_t)r44 != 3u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			}
			else
			{
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)(d1 - 8u);
				r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = d4 & 0xFFFFu;
				if (carry == 0u || (uint8_t)r44 != 3u)
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				}
				else
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
				}
			}
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049B6E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049BD2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_049BFE(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_049C28(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_049C5E(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049BFE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049C28(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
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
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049C5E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049CC2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_049CFC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049D36(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_049D9C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_049DD6(*p_d6, a0);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_049DF4(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_049E20(a0, p_d5, p_d6);
		return;
	case 6:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049E48(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049EA8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_049CFC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 8u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049D36(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		{
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		*p_d4 &= ~0xFFu;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
		r45 = *p_d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_049D9C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

uint32_t func_049DD6(uint32_t count, uint32_t a0)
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

void func_049DF4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049E20(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0;
	uint16_t d5_2 = 0;
	uint32_t a4 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d4 = 0u;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d5_2 = 0x4C0u;
	r45 = 0x4C0u;
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_049E48(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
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
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049EA8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 3:
			func_049342(a0);
			break;
		case 1:
			func_049344(a0);
			break;
		case 2:
			func_049372(a0);
			break;
		case 4:
			func_04937A(a0);
			break;
		case 5:
			func_04938E();
			break;
		case 6:
			func_049390();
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
			func_049392(a0);
			break;
		case 8:
			func_0493A6(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049F1C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_049E48(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049EA8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_049F56(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_049F90(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_049F9C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_049FA8(*p_d6, a0);
		return;
	case 4:
		func_049FB4(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_049FC0(a0, p_d5, p_d6);
		return;
	}
}

void func_049F56(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x17u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049F90(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	func_049A4A(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_049D36(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_049F9C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_049A4A(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_049D9C(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_049FA8(uint32_t count, uint32_t a0)
{
	func_049A4A(a0);
	return func_049DD6(count, a0);
}

void func_049FB4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_049A4A(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_049DF4(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_049FC0(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	func_049A4A(a0);
	func_049E20(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_049FCC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_049FF6(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A030(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A08A(d0, d1, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A0F0(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_049FF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 9u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A030(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry)
	{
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
		r45 = *p_d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04A08A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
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
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 6u, 0x20u);
			io_write8(a0 + 0x86u, 0x20u);
			io_write8(a0 + 0x106u, 0x20u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A0F0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A15A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A182(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A1AC(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A182(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xEu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A1AC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_0492B8(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
				break;
			case 1:
				func_049344(a0);
				break;
			case 2:
				func_049372(a0);
				break;
			case 4:
				func_04937A(a0);
				break;
			case 5:
				func_04938E();
				break;
			case 6:
				func_049390();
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
				func_049392(a0);
				break;
			case 8:
				func_0493A6(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A21A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A242(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A26C(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A242(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xFu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A26C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d7 = 0;

	if ((io_read8(a0 + 0x116u) & 4u) != 0u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_0492B8(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
				break;
			case 1:
				func_049344(a0);
				break;
			case 2:
				func_049372(a0);
				break;
			case 4:
				func_04937A(a0);
				break;
			case 5:
				func_04938E();
				break;
			case 6:
				func_049390();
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
				func_049392(a0);
				break;
			case 8:
				func_0493A6(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A2DA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0, d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_04A304((uint8_t)d0, d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04A340(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A3B8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A40E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04A304(uint8_t d0, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d7 = func_014526(d7);
	io_write8(a0 + 0x74u, (uint16_t)((d7 & 0x70u) + 0xC0u) >> 4);
	func_04A318(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A318(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0x10u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x106u, 4u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A340(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (io_read8(a0 + 0x74u) == 0u)
		func_04A384(a0, p_d5, p_d6);
	else if ((uint8_t)(io_read16(a0 + 0x50u) >> 4) == io_read8(a0 + 0x74u))
		func_04A358(a0, p_d5, p_d6);
}

void func_04A358(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint8_t d7 = 0;

	io_write8(a0 + 0x74u, 0u);
	d7 = 0xC0u;
	if (io_read16(a0 + 0x50u) < 0x100u)
		d7 = 0x40u;
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	func_04A384(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_04A384(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0;
	uint16_t d5_2 = 0;
	uint32_t a4 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	d4 = 0u;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d5_2 = 0x640u;
	r45 = 0x640u;
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_04A3B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0 && io_read16(a0 + 0x54u) <= 0xD0u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 6u, 8u);
			io_write8(a0 + 0x86u, 8u);
			io_write8(a0 + 0x106u, 8u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A40E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_0493A6(a0);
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
			func_0499AA(a0);
			break;
		case 4:
			func_0499BE(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A478(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A3B8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A40E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_04A4A2((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_04A4A6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04A4A2(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_04A318(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A4A6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (io_read8(a0 + 0x74u) == 0u)
		func_04A384(a0, p_d5, p_d6);
	else
		func_04A358(a0, p_d5, p_d6);
}

void func_04A4B8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_047158((uint16_t)d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A4E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
			break;
		case 1:
			func_04A50A(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
			break;
		case 2:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A51E((uint16_t)d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
}

void func_04A4E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04A57C(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A50A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d7 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_04A57C(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 0:
		func_04A5D8(a0);
		return;
	case 4:
		func_04A5E4(d7_2, a0, p_d0, p_d3, p_d4, p_d5, p_d6);
		return;
	case 8:
		func_04A602(a0, p_d5, p_d6);
		return;
	case 12:
		func_04A63A(a0, p_d5, p_d6);
		return;
	case 16:
		func_04A6BE(a0);
		return;
	case 20:
		func_04A6D6(a0);
		return;
	case 24:
		func_04A6EE(a0);
		return;
	case 28:
		*p_d6 = func_04A70C(*p_d6, a0);
		return;
	case 32:
		func_04A742(a0);
		return;
	}
}

void func_04A51E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
		func_04A57C(a0);
	else
	{
		switch ((uint32_t)(int8_t)r44)
		{
		case 3:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_0492B8(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_049344(a0);
			break;
		case 2:
			func_049372(a0);
			break;
		case 4:
			func_04937A(a0);
			break;
		case 5:
			func_04938E();
			break;
		case 6:
			func_049390();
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
			func_049392(a0);
			break;
		case 8:
			func_0493A6(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A57C(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_04A5D8(uint32_t a0)
{
	io_write8(a0 + 0x74u, 2u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04A5E4(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
		if (io_read8(a4 + 0x12u) == 0u)
			io_write8(a0 + 0x75u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A602(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		func_04A74A(a0);
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x13u, 0x18u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A63A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0, d7_2 = 0;
	uint32_t a2 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		t1 = io_read32(a0 + 0x40u);
		d7 = t1;
		if (t1 == 0u)
			func_04A74A(a0);
		else
		{
			a2 = d7;
			r50 = a2;
			if (mem_read8(a2 + 0x31u) >= 5u)
				func_04A74A(a0);
			else
			{
				mem_write8(a2 + 0x31u, 3u);
				d7_2 = io_read8(a0 + 0x26u);
				mem_write8(a2 + 0x26u, d7_2);
				mem_write8(a2 + 0xA6u, d7_2);
				d4 = 0x24u;
				r45 = 0x3C0u;
				if ((int8_t)d7_2 < 0)
					d4 = (uint8_t)(0u - d4);
				d5 = (uint16_t)(0x300u | (r45 & 0xFFu));
				func_014912(d4, d5, p_d6, &d7, &ignored);
				r46 = *p_d6 & ~0xFF00u;
				mem_write16(a2 + 0x78u, (*p_d6 & ~0xFFu) | (r46 & 0xFFu));
				mem_write16(a2 + 0x7Cu, d7);
				mem_write16(a2 + 0x7Eu, 0xFFC0u);
				mem_write16(a2 + 0x50u, io_read16(a0 + 0x50u));
				mem_write16(a2 + 0x54u, io_read16(a0 + 0x54u) + 0x20u);
				mem_write8(a2 + 0x61u, mem_read8(a2 + 0x61u) & ~0xFu);
				io_write16(a0 + 0x42u, 0u);
				io_write16(a0 + 0x40u, 0u);
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
			}
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_04A6BE(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 0x14u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
}

void func_04A6D6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 0x15u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
}

void func_04A6EE(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x74u, 0x80u);
	}
}

uint32_t func_04A70C(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x74u) != 0u)
	{
		func_04A76C(a0, &d6, &carry);
		if (carry == 0u)
		{
			t1 = io_read8(a0 + 0x74u);
			io_write8(a0 + 0x74u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x74u, 0u);
				if ((io_read8(a0 + 0x16u) & 4u) != 0u)
				{
					io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
					io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
					io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
				}
			}
			return d6;
		}
	}
	io_write8(a0 + 0x74u, 0u);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	}
	return d6;
}

void func_04A742(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_04A74A(a0);
}

void func_04A74A(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_04A76C(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint16_t d4 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = SPRITE_RAM + 0x900u;
	d4 = io_read16(a0 + 0x50u);
	for (;;)
	{
		if ((io_read8(a6 + 0x60u) & 0x10u) != 0u)
		{
			t1 = io_read16(a6 + 0x50u);
			t2 = d4;
			d6 = (uint16_t)(t2 - t1);
			r46 = d6;
			if (t2 < t1)
			{
				d6 = (uint16_t)(0u - d6);
				r46 = d6;
			}
			if (d6 <= 0x60u)
			{
				d7 = 0x40u;
				if (io_read16(a6 + 0x50u) <= d4)
					d7 = (uint8_t)(0u - d7);
				io_write8(a0 + 0x26u, d7);
				io_write8(a0 + 0xA6u, d7);
				io_write8(a0 + 0x126u, d7);
				carry = 1u;
				r44 = d4;
				break;
			}
		}
		a6 += 0x80u;
		if (a6 >= SPRITE_RAM + 0xC00u)
		{
			carry = 0u;
			r44 = d4;
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_carry = carry;
}

void func_04A7BE(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = 0;
	uint16_t d7 = 0;

	if (io_read32(a0 + 0x40u) == 0u)
	{
		d6 = (uint16_t)d0;
		r46 = d6;
		d7 = (uint16_t)r41;
		d6 = (uint16_t)((d6 & ~0xFFu) | (r46 & 0xFFu));
		func_012660(d6, d7, a0, p_d3, &d5, p_a5, &carry);
		if (carry && (uint8_t)*p_d3 == 9u)
		{
			io_write8(a0 + 0x2Au, 0x19u);
			io_write8(a0 + 0x73u, 0u);
			io_write8(a0 + 0x75u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_04A7EE(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_047158(d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04A81A(d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			func_04A83C(d0, a0, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			func_04A88E(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A81A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04A57C(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04A83C(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t a5 = 0, d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, &d6, &d7, &a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04A57C(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d6 = (uint16_t)d0;
		r46 = d6;
		d7_2 = (uint16_t)r41;
		d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
		func_012660((uint16_t)d6, d7_2, a0, p_d3, p_d5, &a5, &carry);
		if (carry && (uint8_t)*p_d3 == 9u)
		{
			io_write8(a5 + 0x31u, 2u);
			io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xEFu);
			io_write8(a5 + 2u, io_read8(a5 + 2u) & 0x7Fu);
			io_write8(a5 + 0x82u, io_read8(a5 + 0x82u) & 0x7Fu);
			io_write32(a0 + 0x40u, a5);
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_04A88E(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	if (io_read32(a0 + 0x40u) == 0u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x75u, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 0x18u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x75u, 0u);
}

void func_04A8BC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		io_write8(a0 + 0x106u, 0x20u);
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
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0492B8(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_049342(a0);
		return;
	case 1:
		func_049344(a0);
		return;
	case 2:
		func_049372(a0);
		return;
	case 4:
		func_04937A(a0);
		return;
	case 5:
		func_04938E();
		return;
	case 6:
		func_049390();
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
		func_049392(a0);
		return;
	case 8:
		func_04A9A2();
		return;
	}
}

void func_04A9A2(void)
{
}

void func_04A9A4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7 = 0;

	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04A9CC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04AACA(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04AB40(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04AC0E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		*p_d6 = r46 & ~0xFFFFu;
		func_04AC2E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04A9CC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7_3 = 0;
	uint32_t a6 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	t1 = io_read32(a0 + 0x40u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = d7;
		if (mem_read8(a6 + 0x31u) < 8u)
		{
			mem_write8(a6 + 0x31u, 3u);
			mem_write16(a6 + 0x7Eu, 0xFFC0u);
		}
		io_write16(a0 + 0x42u, 0u);
		io_write16(a0 + 0x40u, 0u);
	}
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	d6 = (d6 & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r46, 1u, extend, 8);
	d7_2 = io_read8(a0 + 0x6Fu) & 0xFu;
	if (d7_2 == 3u)
	{
		io_write8(a0 + 0x2Au, 0x22u);
		io_write8(a0 + 0x73u, 0u);
		r46 = d6 & 0xFFu;
	}
	else if ((uint8_t)d6 == 0u || d7_2 != 4u)
	{
		if (d7_2 == 5u)
		{
			d7_2 = 8u;
			func_00B18C(d7_2, a6);
			io_write8(a0 + 0x2Au, 0x24u);
			io_write8(a0 + 0x73u, 0u);
			r46 = d6 & 0xFFu;
		}
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
			io_write8(a0 + 0x2Bu, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			d7_2 = 0x40u;
			if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
				d7_2 = (uint8_t)(0u - d7_2);
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			io_write8(a0 + 0x75u, 0u);
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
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
			d7_2 = 8u;
			func_00B18C(d7_2, a6);
			io_write8(a0 + 0x13u, 0x20u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(a0 + 0x2Au, 0x23u);
		io_write8(a0 + 0x73u, 0u);
		r46 = d6 & 0xFFu;
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AACA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;
	uint32_t a4 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, &d4, &d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		if ((io_read8(a0 + 0x6Fu) & 0xFu) == 5u)
		{
			io_write8(a0 + 0x75u, 0u);
			d4 = (d4 & ~0xFFu) | 0xE0u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x640u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
		else
		{
			d4 = (d4 & ~0xFFu) | 0xF0u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x300u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
}

void func_04AB40(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, d6_2 = 0, d7_2 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = 0xFFE8u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6, p_a5);
	}
	else if (io_read8(a0 + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16) < io_read8(a0 + 0x74u))
	{
		d6_2 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = 0xFFE8u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6_2, &ignored);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7_2 = 0xFFE8u;
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 == 3u)
			{
				io_write16(a0 + 0x78u, 0u);
				saved_r44 = r44;
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7_2 = 0xFFE0u;
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
				if (carry == 0u || (uint8_t)d4 != 3u)
				{
					d4 = (int16_t)saved_r44;
					r44 = d4;
					d5 = (int16_t)stack;
					r45 = d5;
					if ((uint8_t)r44 == 4u)
					{
						io_write8(a0 + 0x13u, 0x21u);
						io_write8(a0 + 0x16u, 0u);
					}
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				}
				else
				{
					d4 = (int16_t)saved_r44;
					r44 = d4;
					d5 = (int16_t)stack;
					r45 = d5;
				}
			}
			else if (io_read8(a0 + 0x75u) == 0u || (r44 & 0x400u) == 0u)
			{
				if ((uint8_t)r44 == 4u)
				{
					io_write8(a0 + 0x13u, 0x21u);
					io_write8(a0 + 0x16u, 0u);
				}
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			}
		}
	}
	else
		d6 = func_04719A(d6, a0);
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AC0E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0xFFE8u;
	func_0470E8(d3, a0, p_d4, p_d5, &d6, &d7, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AC2E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d7_2 = 0;
	uint32_t d7 = 0;
	uint16_t t1 = 0;

	d6 |= (uint16_t)d0;
	r46 = d6 & 0xFFFFu;
	d7 = 0xFFE8u;
	func_0470E8(d3, a0, p_d4, p_d5, &d6, &d7, p_a5);
	d6 = LINKED(d6, io_read16(a0 + 0x74u));
	d7_2 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, data_04ac88[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7_2 & 0xFu))) != 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	}
	else
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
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

void func_04AC90(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04ACB8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04ACF6(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_04AD32(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_04AD52(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04AD6C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04ACB8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		func_0145BA(d7, a0);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		func_0145BA(d7, a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04ACF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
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
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AD32(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	io_write8(a0 + 0x13u, 0x22u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0x20u;
	func_00B18C(d7, 0u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AD52(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AD6C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	*p_d6 = r46 & ~0xFFFFu;
	func_04AC2E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_04AD72(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_04AD9A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_04ADA0(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_04ADA6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_04ADBC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04ADD6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04AD9A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04ACB8(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04ADA0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04ACF6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04ADA6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	io_write8(a0 + 0x13u, 0x23u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04ADBC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04ADD6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	*p_d6 = r46 & ~0xFFFFu;
	func_04AC2E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_04ADDC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7 = 0;

	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x73u);
	carry = (d7 >> 14) & 1u;
	extend = carry;
	switch ((uint32_t)(int16_t)((uint32_t)d7 << 2))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04AE04(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04AE78(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04AEBE(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_04AF86(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_04AF8C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04AE04(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	io_write8(a0 + 0x2Bu, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d7 = 0x40u;
	if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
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
			d7_2 = io_read16(a0 + 0x54u);
			carry = d7_2 < 0x18u;
			extend = carry;
			io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_2 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(a0 + 0x13u, 0x24u);
	io_write8(a0 + 0x16u, 0u);
	func_0145BA(d7_2, a0);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AE78(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;
	uint32_t a4 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, &d4, &d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x75u, 0u);
		d4 = (d4 & ~0xFFu) | 0xE0u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = d5;
}

void func_04AEBE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, d6_2 = 0, d7_2 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = 0xFFE8u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6, p_a5);
	}
	else if (io_read8(a0 + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16) < io_read8(a0 + 0x74u))
	{
		d6_2 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = 0xFFE8u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6_2, &ignored);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7_2 = 0xFFE8u;
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 == 3u)
			{
				io_write16(a0 + 0x78u, 0u);
				saved_r44 = r44;
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7_2 = 0xFFE0u;
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
				if (carry == 0u || (uint8_t)d4 != 3u)
				{
					d4 = (int16_t)saved_r44;
					r44 = d4;
					d5 = (int16_t)stack;
					r45 = d5;
					if ((uint8_t)r44 != 4u)
						io_write8(a0 + 0x13u, 0x25u);
					else
						io_write8(a0 + 0x13u, 0x21u);
					io_write8(a0 + 0x16u, 0u);
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				}
				else
				{
					d4 = (int16_t)saved_r44;
					r44 = d4;
					d5 = (int16_t)stack;
					r45 = d5;
				}
			}
			else if (io_read8(a0 + 0x75u) == 0u || (r44 & 0x400u) == 0u)
			{
				if ((uint8_t)r44 != 4u)
					io_write8(a0 + 0x13u, 0x25u);
				else
					io_write8(a0 + 0x13u, 0x21u);
				io_write8(a0 + 0x16u, 0u);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			}
		}
	}
	else
		d6 = func_04719A(d6, a0);
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AF86(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_04AC0E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04AF8C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	*p_d6 = r46 & ~0xFFFFu;
	func_04AC2E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_04AF92(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d2 = 0;
	uint32_t left_caller = 0;

	*p_d0 = (*p_d0 & ~0xFFFFu) | data_04afbe;
	r40 = (r40 & ~0xFFFFu) | (*p_d0 & 0xFFFFu);
	r41 = (r41 & ~0xFFFFu) | rom_04AFC0;
	d2 = rom_04AFC2;
	r42 = d2;
	*p_d3 = (*p_d3 & ~0xFFFFu) | rom_04AFC4;
	r43 = (r43 & ~0xFFFFu) | (*p_d3 & 0xFFFFu);
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		r42 = (uint16_t)(0u - d2);
	left_caller = 0u;
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
	case 11:
	case 13:
	case 16:
	case 17:
	case 18:
	case 19:
	case 20:
	case 21:
	case 24:
	case 25:
	case 26:
	case 27:
	case 28:
	case 29:
	case 30:
	case 31:
		func_04B05E();
		break;
	case 1:
		func_04B09C(a0, p_d0, p_d3, p_d4, p_d5, p_d6, &left_caller);
		break;
	case 2:
		func_04B0F8(a0, p_d0, p_d3, p_d4, p_d5, p_d6, &left_caller);
		break;
	case 3:
		func_04B0FE(a0, p_d0, p_d3, p_d4, p_d5, p_d6, &left_caller);
		break;
	case 4:
		func_04B14A(a0, p_d0, p_d3, p_d4, p_d5, p_d6, &left_caller);
		break;
	case 5:
		func_04B150();
		break;
	case 6:
		func_04B154();
		break;
	case 7:
		func_04B156();
		break;
	case 8:
	case 9:
	case 14:
	case 15:
	case 23:
		func_04B158(a0);
		break;
	case 10:
		func_04B060(a0, p_d5, p_d6, &left_caller);
		break;
	case 12:
		func_04B2B4(a0, p_d0, p_d3, p_d4, p_d5, p_d6, &left_caller);
		break;
	case 22:
		func_04B152();
		break;
	case 32:
	case 33:
		func_04B3F6(a0);
		break;
	case 34:
	case 35:
		func_04B4FA(a0);
		break;
	case 36:
	case 37:
		func_04B61A((uint16_t)*p_d0, *p_d3, a0, p_d4, p_d5, p_d6, p_a5, &left_caller);
		break;
	}
	if (left_caller != 0u)
	{
		return;
	}
}

void func_04B05E(void)
{
}

void func_04B060(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint32_t d5 = *p_d5;
	uint8_t d4 = 0, d7 = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_04B7DE(a0, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else
	{
		d7 = 1u;
		if (io_read16(a0 + 0x76u) >= 0x400u)
			d7 = 3u;
		io_write8(a0 + 0x2Au, d7);
		io_write8(a0 + 0x73u, 0u);
		func_04B7FA(a0, &ignored, &ignored_2);
		func_04B850(a0);
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
		d4 = io_read8(a0 + 0x26u);
		a4 = a0;
		d5 = io_read16(a4 + 0x76u);
		r45 = d5;
		*p_d6 = func_014904(d4, (uint16_t)d5, a4);
	}
	*p_d5 = d5;
	*p_left_caller = left_caller;
}
