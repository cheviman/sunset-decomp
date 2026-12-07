/**
 *    Name:        game_10.c
 *    Description: the game's functions, part 10 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_01FB54(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, left_caller = 0;

	d1 = 0xFF90u;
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
		d7_2 = 1u;
		if (io_read16(a0 + 0x50u) < 0x100u)
			d7_2 = 0u;
		io_write8(a0 + 0x2Bu, d7_2);
		io_write8(a0 + 0x2Au, 6u);
		r41 = d1;
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0x1Cu);
	io_write8(a0 + 0x16u, 0u);
	*p_d4 = (*p_d4 & ~0xFFu) | 0x80u;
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

void func_01FBC0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01FBE8(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01FC1E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FBE8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CCD6(a0);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
		func_01EB88(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FC1E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01FC2C(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FC2C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01EB88(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01EB88(a0);
			break;
		case 3:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_01EBA0(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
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
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FC92(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01FCBA(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01FCEA(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FCBA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CCD6(a0);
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
		io_write8(a0 + 0x13u, 0xDu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FCEA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d1 = 0;
	uint32_t d6_2 = 0;

	if ((io_read8(a0 + 0x116u) & 4u) == 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01FC2C(d0, d1, d3, a0, p_d4, p_d5, &d6_2, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_01FCF6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 3:
		func_01FB06(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_01FD20(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01FD58(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01FD80(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01FD20(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xEu);
	io_write8(a0 + 0x16u, 0u);
	d7 = 1u;
	if (io_read16(a0 + 0x50u) < 0x100u)
		d7 = 0u;
	io_write8(a0 + 0x2Bu, d7);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FD58(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;
	uint32_t ignored = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, &d5, &ignored, p_a5);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	*p_d4 &= ~0xFFu;
	d5 = (d5 & ~0xFFFFu) | 0x640u;
	r45 = d5 & 0xFFFFu;
	*p_d6 = func_020172((uint8_t)*p_d4, (uint16_t)d5, a0);
	*p_d5 = d5;
}

void func_01FD80(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 6u, 0x20u);
			io_write8(a0 + 0x86u, 0x20u);
			io_write8(a0 + 0x106u, 0x20u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_01fdd2(uint8_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((mem_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_01FB06(d0, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
}

void func_01FDDE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01FE06(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01FE3E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FE06(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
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
		io_write8(a0 + 0xC0u, r44);
		io_write8(a0 + 0x75u, 0u);
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x12u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FE3E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 0:
		func_01FE60(a0);
		break;
	case 1:
		func_01FEB6(a0);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FE60(uint32_t a0)
{
	uint8_t d4 = 0;
	uint16_t d0 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	d0 = 0x18u;
	r40 = 0x18u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		r40 = d0;
	}
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	d4 = io_read8(a0 + 0xC0u);
	r44 = d4;
	if (d4 == 1u)
	{
		d0 = 0x18u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
		r40 = d0 & 0xFF00u;
		return;
	}
	if (d4 != 2u)
		return;
	d0 = 0xFFE8u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
	r40 = d0 & 0xFF00u;
}

void func_01FEB6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(a0 + 0x2Au) == 0xBu)
	{
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 0u);
	func_01CCD2(a0);
}

void func_01FED8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01FF00(a0);
			break;
		case 1:
			func_01FF14(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01FF00(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
}

void func_01FF14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 2:
		func_01FEB6(a0);
		break;
	case 0:
		*p_d6 = func_01FF34(*p_d6, a0);
		break;
	case 1:
		func_01FF4C(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_01FF34(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		return d6;
	io_write8(a0 + 0x13u, 0x1Au);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	return d6;
}

void func_01FF4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_02059C(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x42u, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01FF74(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			func_01FF9C((uint8_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01FFAC((uint8_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FF9C(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_01EC4C(d0, d3, a0, p_d4, p_d5, &d6, &ignored, &carry);
	if (carry == 0u)
		io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
	func_02001A(a0);
	*p_a5 = func_01FFB0(a0);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FFAC(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0, ignored = 0;

	func_01FE3E(d0, d3, a0, p_d4, p_d5, &d6, &ignored);
	*p_a5 = func_01FFB0(a0);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01FFB0(uint32_t a0)
{
	uint32_t a5 = 0;
	uint32_t t1 = 0, t2 = 0;

	a5 = io_read32(a0 + 0xC0u);
	t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
	io_write16(a0 + 0x56u, t2);
	io_write16(a0 + 0x54u, t2 >> 16);
	return a5;
}

void func_01FFCE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01FFF6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_02002A((uint8_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01FFF6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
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
		io_write8(a0 + 0xC0u, r44);
		io_write8(a0 + 0x75u, 0u);
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_02001A(a0);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02001A(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0x11u);
	io_write8(a0 + 0x16u, 0u);
}

void func_02002A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_01FE3E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02003A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_020062(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_020118(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_020184(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_0202A6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_02034A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_020062(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7_3 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	r46 = (r46 & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r46, 1u, extend, 8);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	if ((io_read8(a0 + 0x6Fu) & 0xFu) == 3u)
	{
		io_write8(a0 + 0x2Au, 0x22u);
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
		d7_2 = 0x3Fu;
		func_00B18C(d7_2, 0u);
		io_write8(a0 + 0x13u, 0x13u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_020100(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 0x23u);
	mem_write8(a0 + 0x73u, 0u);
}

void unreached_02010c(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 0x24u);
	mem_write8(a0 + 0x73u, 0u);
}

void func_020118(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;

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
			func_0145BA(0u, a0);
			io_write8(a0 + 0x75u, 0u);
			d4 = (d4 & ~0xFFu) | 0xE0u;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x640u;
			r45 = d5 & 0xFFFFu;
			*p_d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
		else
		{
			d4 = (d4 & ~0xFFu) | 0xF0u;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x300u;
			r45 = d5 & 0xFFFFu;
			*p_d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
}

uint32_t func_020172(uint8_t d4, uint16_t d5, uint32_t a0)
{
	uint32_t a4 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	return func_014904(d4, d5, a4);
}

void func_020184(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t a4 = 0, d7 = 0;
	uint16_t stack = 0, saved_r44 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		func_020294(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	if (io_read8(a0 + 0x75u) != 0u && io_read8(a0 + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16))
	{
		*p_d6 = func_04719A(*p_d6, a0);
		return;
	}
	func_020294(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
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

void func_020294(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0xFFF0u;
	func_04715C(d3, d7, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0202A6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t stack = 0;

	func_020294(d0, d3, a0, p_d4, &d5, &d6, p_a5);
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

void func_02034A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_020294(d0, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	*p_d6 = r46 & ~0xFFFFu;
	func_02034E(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
}

void func_02034E(uint16_t d0, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint16_t t1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, sr_system, p_d4, p_d5, &d6, p_a5);
	d6 = LINKED(d6, io_read16(a0 + 0x74u));
	d7 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, data_0203a2[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7 & 0xFu))) != 0u)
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

void func_0203AA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0203D2(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_020416(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_020444(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_02046A(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_020488(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0203D2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	func_047226(d3, a0, sr_system, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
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

void func_020416(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_047226(d3, a0, sr_system, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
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

void func_020444(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_02046A(uint16_t d0, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	func_047064(d0, d1, d3, a0, sr_system, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_020488(uint16_t d0, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	*p_d6 = r46 & ~0xFFFFu;
	func_02034E(d0, d3, a0, sr_system, p_d4, p_d5, p_d6, p_a5);
}

void unreached_020494(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	switch ((uint32_t)(int8_t)mem_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0203D2(d0, d1, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_020416(d0, d1, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
		return;
	case 3:
		func_02046A(d0, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
		return;
	case 4:
		func_020488(d0, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
		return;
	case 2:
		func_0204BC(d0, d3, d4, d5, a0);
		return;
	}
}

void func_0204BC(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, &d4, &d5, &ignored, &ignored_2, &ignored_3);
	mem_write8(a0 + 0x13u, 0x16u);
	mem_write8(a0 + 0x16u, 0u);
	mem_write8(a0 + 0x73u, mem_read8(a0 + 0x73u) + 1u);
	mem_write8(a0 + 6u, 2u);
	mem_write8(a0 + 0x86u, 2u);
	mem_write8(a0 + 0x106u, 2u);
}

void func_0204E4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_020184(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_0202A6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_02034A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_02050C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_020578(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_02050C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	io_write8(a0 + 0x2Bu, 0u);
	func_01CCD6(a0);
	func_0145BA(0u, a0);
	d7 = 0u;
	if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
		d7 ^= 1u;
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

void func_020578(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, &d4, &d5, p_d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		func_0145BA(0u, a0);
		io_write8(a0 + 0x75u, 0u);
		d4 = (d4 & ~0xFFu) | 0xE0u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
		d5 = (d5 & ~0xFFFFu) | 0x640u;
		r45 = d5 & 0xFFFFu;
		*p_d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
	}
	*p_d4 = d4;
	*p_d5 = d5;
}

void func_02059C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a6 = child_script_0205b6_ADDRESS;
	if (io_read8(a0 + 0x2Bu) != 0u)
		a6 = 0x205BEu;
	func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
	*p_d0 = r40 & 0xFFu;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0205C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	a6 = box_0205d8_ADDRESS;
	*p_a5 = code_table_0205e0_ADDRESS;
	func_01CB14(a0, a6, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0205F4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_02068C(a0);
	else
	{
		switch ((uint32_t)(int8_t)r44)
		{
		case 3:
			func_02065A(a0);
			break;
		case 1:
			func_020666(a0);
			break;
		case 2:
			func_020684(a0);
			break;
		case 5:
			func_02068C(a0);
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
			func_020698(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02065A(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_020666(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_020684(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 2u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_02068C(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_020698(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	func_01CCD2(a0);
}

void func_0206A4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_02068C(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_02068C(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_02065A(a0);
		return;
	case 1:
		func_020666(a0);
		return;
	case 2:
		func_020684(a0);
		return;
	case 5:
		*p_d5 = (*p_d5 & ~0xFFu) | (r45 & 0xFFu);
		func_020732((uint16_t)*p_d5, a0);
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
		func_020736();
		return;
	}
}

void func_020732(uint16_t d5, uint32_t a0)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d5);
	func_020736();
}

void func_020736(void)
{
}

void func_020738(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_02068C(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d4 = (*p_d4 & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_02068C(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_02065A(a0);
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
		func_020698(a0);
		return;
	case 5:
		*p_d5 = (*p_d5 & ~0xFFu) | (r45 & 0xFFu);
		func_020732((uint16_t)*p_d5, a0);
		return;
	case 1:
		func_0207CC(a0);
		return;
	case 2:
		func_0207D6(a0);
		return;
	}
}

void func_0207CC(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		return;
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_0207D6(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
}

void func_0207E0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_02068C(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d4 = (*p_d4 & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_02068C(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		func_02065A(a0);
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
		func_020698(a0);
		return;
	case 5:
		*p_d5 = (*p_d5 & ~0xFFu) | (r45 & 0xFFu);
		func_020732((uint16_t)*p_d5, a0);
		return;
	case 1:
		func_020874(a0);
		return;
	case 2:
		func_02087E(a0);
		return;
	}
}

void func_020874(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		return;
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_02087E(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 2u);
		func_01CCD2(a0);
		return;
	}
}

void func_020888(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D86E(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 0:
		func_0208AE(a0);
		break;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0208C0(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0208AE(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_01CCD6(a0);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_0208C0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_02068C(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			d5 = (d5 & ~0xFFu) | (r45 & 0xFFu);
			func_020732((uint16_t)d5, a0);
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
			func_020924(a0);
			break;
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_020924(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0u);
	func_01CCD2(a0);
}

uint32_t func_020930(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02093a, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02094C_ADDRESS:
		return func_02094C(a0);
	case func_02097C_ADDRESS:
		func_02097C();
		return d4;
	}
	unreachable();
}

uint32_t func_02094C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x2B3C8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	a6 = part_records_020964_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_02097C(void)
{
}

uint32_t func_02097E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020988, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02097C_ADDRESS:
		func_02097C();
		return d4;
	case func_02099A_ADDRESS:
		return func_02099A(a0);
	}
	unreachable();
}

uint32_t func_02099A(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 9u);
	io_write8(a0 + 0xECu, 9u);
	io_write8(a0 + 0x16Cu, 9u);
	return func_02094C(a0);
}

uint32_t func_0209AE(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0209b8, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02097C_ADDRESS:
		func_02097C();
		return d4;
	case func_0209CA_ADDRESS:
		return func_0209CA(a0);
	}
	unreachable();
}

uint32_t func_0209CA(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0xAu);
	io_write8(a0 + 0xECu, 0xAu);
	io_write8(a0 + 0x16Cu, 0xAu);
	return func_02094C(a0);
}

uint32_t func_0209E0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0209ea, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02097C_ADDRESS:
		func_02097C();
		return d4;
	case func_0209FC_ADDRESS:
		return func_0209FC(a0);
	}
	unreachable();
}

uint32_t func_0209FC(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 6u);
	io_write8(a0 + 0xECu, 6u);
	io_write8(a0 + 0x16Cu, 6u);
	return func_02094C(a0);
}

void func_020A12(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020a1c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_020A2E_ADDRESS:
		func_020A2E(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_020AA2_ADDRESS:
		func_020AA2();
		break;
	case func_020AA4_ADDRESS:
		func_020AA4();
		break;
	case func_020ABC_ADDRESS:
		func_020ABC();
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_020A2E(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write32(a0 + 0x4Cu, 0x2DDDEu);
	a6 = type_10_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	a6 = child_script_020a98_ADDRESS;
	func_013D4C(a0, a6, &ignored_2, &d3, p_d4, p_d5, p_d6, &ignored_3, &ignored_4, p_a5, &extend);
	if ((r40 & 0xFFu) != 1u)
	{
		io_write16(a0, 0u);
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0 + 6u, 0u);
		io_write16(a0 + 0x22u, 0u);
	}
	else
	{
		io_write32(a0 + 0x40u, r50);
		d7 = io_read8(a0 + 0x26u);
		io_write8(r50 + 0x26u, d7);
		io_write8(r50 + 0xA6u, d7);
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_020AA2(void)
{
}

void func_020AA4(void)
{
}

void unreached_020aa6(uint32_t a0)
{
	mem_write16(a0, 0u);
	mem_write16(a0 + 2u, 0u);
	mem_write16(a0 + 0x60u, 0u);
	mem_write16(a0 + 6u, 0u);
	mem_write16(a0 + 0x22u, 0u);
}

void func_020ABC(void)
{
}

void func_020ABE(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_020AF2(a0);
		break;
	case 4:
		func_020B30(a0, 0u, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 8:
		func_020CD2(a0);
		break;
	case 12:
		func_020D00(a0);
		break;
	case 16:
		func_020D1C();
		break;
	case 20:
		func_020D1E(a0);
		break;
	case 24:
	case 28:
	case 32:
		func_020D28(a0, &d3, &d6);
		break;
	case 36:
		func_020D7A(a0);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_020AF2(uint32_t a0)
{
	uint32_t a6 = 0;

	io_write8(a0 + 0x31u, 4u);
	a6 = part_records_020b20_ADDRESS;
	return func_020AFE(a0, a6);
}

uint32_t func_020AFE(uint32_t a0, uint32_t a6)
{
	uint32_t d4 = 0, ignored = 0;

	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x2F568u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write16(a0 + 0x34u, 0xA0u);
	return d4;
}

void func_020B30(uint32_t a0, uint8_t sr_system, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d1_2 = 0, d6_3 = 0, d7_3 = 0;
	uint32_t d0 = 0, d1 = 0, d2 = 0, d6 = 0, d6_2 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t stack = 0, saved_r44 = 0;

	func_020CB8(a0, &d0, &d1, &d2, &d3);
	r41 = d1 & 0xFFFFu;
	r42 = d2 & 0xFFFFu;
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if (io_read8(a0 + 0x13u) == 1u || ((int16_t)io_read16(a0 + 0x7Cu) < 0 && (int16_t)io_read16(a0 + 0x7Cu) <= -0x500))
	{
		d1_2 = (uint16_t)r41;
		func_047158((uint16_t)d0, d1_2, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	}
	else
		func_04719A(d6, a0);
	d6_2 = (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | d6_2;
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, sr_system, p_d4, p_d5, &d6_2, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry && (uint8_t)r44 == 3u)
		io_write16(a0 + 0x78u, 0u);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
	{
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
		return;
	}
	d6_2 = (uint16_t)d0;
	r46 &= ~0xFFFFu;
	d7 = (uint16_t)r41;
	func_047226(d3, a0, sr_system, p_d4, p_d5, &d6_2, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
		return;
	}
	if ((uint8_t)r44 != 0xBu)
	{
		if ((uint8_t)r44 >= 8u)
		{
			*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
			*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
			return;
		}
		if ((uint8_t)r44 == 3u)
		{
			saved_r44 = r44;
			stack = (*p_d5 & ~0xFFu) | (r45 & 0xFFu);
			d6_2 = (uint16_t)d0;
			r46 &= ~0xFFFFu;
			d7 = (uint16_t)(r41 - 8u);
			func_047226(d3, a0, sr_system, p_d4, p_d5, &d6_2, &d7, p_a5, &carry, &extend);
			if (carry && (uint8_t)*p_d4 == 3u)
			{
				*p_d4 = (int16_t)saved_r44;
				r44 = *p_d4;
				*p_d5 = (int16_t)stack;
				r45 = *p_d5;
				*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
				*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
				return;
			}
			*p_d4 = (int16_t)saved_r44;
			r44 = *p_d4;
			*p_d5 = (int16_t)stack;
			r45 = *p_d5;
		}
	}
	if ((uint8_t)r44 == 4u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x31u, 5u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
		return;
	}
	if ((r44 & 0x400u) != 0u && io_read8(a0 + 0x13u) != 1u && (int16_t)io_read16(a0 + 0x7Cu) > -0x500)
	{
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	if (io_read8(a0 + 0x13u) != 1u)
	{
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		d7_2 = 0x1Au;
		func_00B18C(d7_2, 0u);
	}
	d6_3 = (uint16_t)((int16_t)io_read16(a0 + 0x78u) >> 2);
	r46 = (r46 & ~0xFFFFu) | d6_3;
	io_write16(a0 + 0x78u, d6_3);
	d7_3 = (uint16_t)(0u - io_read16(a0 + 0x7Cu));
	if (d7_3 >= 0x80u)
	{
		io_write16(a0 + 0x7Cu, (int16_t)d7_3 >> 1);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | d6_3;
		return;
	}
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d6_2 = (uint16_t)d0;
	r46 &= ~0xFFFFu;
	d7 = (uint16_t)r41;
	func_047258(d3, a0, p_d4, p_d5, &d6_2, &d7, p_a5);
	r44 = (r44 & ~0xFF00u) | (*p_d4 & 0xFF00u);
	d7_2 = 0x40u;
	if ((r44 & 0x800u) != 0u)
		d7_2 = 0x10u;
	io_write8(a0 + 6u, d7_2);
	io_write8(a0 + 0x86u, d7_2);
	io_write8(a0 + 0x99u, (io_read8(a0 + 0x99u) & 0x9Fu) | 0x20u);
	if (io_read16(a0 + 0x34u) > 0x50u)
	{
		*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
		return;
	}
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_020CB8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0;

	d0 = 0u;
	d1 = 0xFFFCu;
	d2 = 8u;
	d3 = 0xFFFCu;
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		d2 = (uint16_t)(0u - d2);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
}

void func_020CD2(uint32_t a0)
{
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x13u) != 3u && io_read16(a0 + 0x34u) <= 0x50u)
	{
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
	}
	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, 8u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xEFu);
	}
}

void func_020D00(uint32_t a0)
{
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, 1u);
}

void func_020D1C(void)
{
}

void func_020D1E(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) == 0u)
		return;
	io_write16(a0, 0u);
	io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x60u, 0u);
	io_write16(a0 + 6u, 0u);
	io_write16(a0 + 0x22u, 0u);
}

void func_020D28(uint32_t a0, uint32_t *p_d3, uint32_t *p_count)
{
	uint8_t d7 = 0;
	uint32_t count = 0, d1 = 0, d2 = 0, d3 = 0, ignored = 0;

	func_020CB8(a0, &ignored, &d1, &d2, &d3);
	r41 = d1 & 0xFFFFu;
	r42 = d2 & 0xFFFFu;
	r43 = d3 & 0xFF00u;
	count = func_04719A(count, a0);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
	io_write32(a0 + 0x4Cu, 0x309CCu);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	unk_105801 = 0x20u;
	d7 = 3u;
	func_00B18C(d7, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_020D7A(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0, 0u);
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0 + 6u, 0u);
		io_write16(a0 + 0x22u, 0u);
	}
}

void unreached_020d98(uint32_t d3, uint32_t d4, uint32_t d5, uint16_t d7, uint32_t a0, uint8_t sr_system)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		r45 = d5 & 0xFFu;
		func_020B30(a0, sr_system, &d3, &d4, &d5, &ignored_2, &ignored_3);
		return;
	case 12:
		func_020D00(a0);
		return;
	case 16:
		func_020D1C();
		return;
	case 20:
		func_020D1E(a0);
		return;
	case 24:
	case 28:
	case 32:
		func_020D28(a0, &ignored, &ignored_2);
		return;
	case 0:
		func_020DCC(a0);
		return;
	case 8:
		func_020DFA(a0);
		return;
	case 36:
		func_020E1C(d3, d4, d5, a0, sr_system);
		return;
	}
}

void func_020DCC(uint32_t a0)
{
	uint32_t a6 = 0;

	mem_write8(a0 + 0x31u, 2u);
	mem_write8(a0 + 0x13u, 1u);
	a6 = part_records_020dea_ADDRESS;
	func_020AFE(a0, a6);
	mem_write16(a0 + 0x34u, 0xA0u);
}

void func_020DFA(uint32_t a0)
{
	uint16_t t1 = 0;

	if ((int16_t)mem_read16(a0 + 0x50u) < 0x160)
	{
		mem_write8(a0 + 2u, mem_read8(a0 + 2u) & ~2u);
		t1 = mem_read16(a0 + 0x34u);
		mem_write16(a0 + 0x34u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(a0 + 0x31u, 8u);
			mem_write8(a0 + 0x60u, mem_read8(a0 + 0x60u) & 0xEFu);
		}
	}
}

void func_020E1C(uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d6_2 = 0;
	uint32_t a5 = 0, d0 = 0, d1 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((mem_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_020CB8(a0, &d0, &d1, &ignored, &d3);
	d6 = (uint16_t)d0;
	r46 = 0u;
	d7 = (uint16_t)d1;
	func_047226(d3, a0, sr_system, &d4, &d5, &d6, &d7, &a5, &carry, &extend);
	if (carry == 0u || (uint8_t)d4 != 0xBu)
	{
		mem_write16(a0, 0u);
		mem_write16(a0 + 2u, 0u);
		mem_write16(a0 + 0x60u, 0u);
		mem_write16(a0 + 6u, 0u);
		mem_write16(a0 + 0x22u, 0u);
		return;
	}
	t1 = mem_read16(a0 + 0x50u);
	t2 = io_read16(a5 + 0x50u) + 0x80u;
	d6_2 = (uint16_t)(t2 - t1);
	if (t2 < t1)
		d6_2 = (uint16_t)(0u - d6_2);
	if (d6_2 > 0x20u || io_read8(a5 + 0x31u) != 1u)
	{
		mem_write16(a0, 0u);
		mem_write16(a0 + 2u, 0u);
		mem_write16(a0 + 0x60u, 0u);
		mem_write16(a0 + 6u, 0u);
		mem_write16(a0 + 0x22u, 0u);
		return;
	}
	io_write8(a5 + 0x31u, io_read8(a5 + 0x31u) + 1u);
	mem_write16(a0, 0u);
	mem_write16(a0 + 2u, 0u);
	mem_write16(a0 + 0x60u, 0u);
	mem_write16(a0 + 6u, 0u);
	mem_write16(a0 + 0x22u, 0u);
}

uint32_t func_020E76(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_020e80, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_020E92_ADDRESS:
		return func_020E92(a0);
	case func_020F0A_ADDRESS:
		func_020F0A(a0);
		return d4;
	case func_020F16_ADDRESS:
		func_020F16(a0);
		return d4;
	case func_020F3C_ADDRESS:
		func_020F3C();
		return d4;
	}
	unreachable();
}

uint32_t func_020E92(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x2F98Eu);
	a6 = simon_greedwell_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_020EDA(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x6Du, 0x80u);
	unk_104305 = 0u;
	d7 = 0xFDu;
	func_00B18C(d7, 0u);
}

void func_020EF0(uint8_t d7, uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x6Du) != 0u)
	{
		t1 = io_read8(a0 + 0x6Du);
		io_write8(a0 + 0x6Du, t1 - 1u);
		if (t1 == 1u)
		{
			unk_104305 = d7;
			func_00B18C(d7, 0u);
			return;
		}
	}
}

void func_020F0A(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = 0x83u;
	func_020EF0(d7, a0);
}

void func_020F16(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
}

void func_020F3C(void)
{
}

void func_020F3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_020F62(a0, p_d3, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_0210A6(a0, p_d0, p_d3, p_d4, p_d5, p_d6);
		return;
	case 2:
		func_02125C(a0, p_d0, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_02136C(a0, p_d0, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_020F62(uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_020F8A(a0);
		break;
	case 1:
		func_020F9E(a0, &d3, &d5, &d6, p_a5);
		break;
	case 2:
		func_020FBE(a0, &d3, &d6, p_a5);
		break;
	case 3:
		d5 = func_020FCC(d5, a0);
		break;
	case 4:
		d5 = func_021008(d5, a0);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_020F8A(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) <= 0x10Au)
	{
		io_write8(a0 + 0x72u, 0x10u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_020F9E(uint32_t a0, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t count = *p_count;
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a6 = 0, d6_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Cu, 0u - io_read16(a0 + 0x76u));
	a6 = fade_00e542_ADDRESS;
	func_00CCA0(a6, &count, &d5, &d6_2, p_a5);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_020FBE(uint32_t a0, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t count = *p_count;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;

	func_00CD40(&count, &d6, p_a5, &carry);
	if (carry)
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_020FCC(uint32_t d5, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t d5_2 = 0;

	if (io_read16(a0 + 0x54u) > 0xC0u)
		return d5;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x72u, 0x6Cu);
	d5_2 = func_009724();
	d7 = 0x26u;
	func_00B18C(d7, 0u);
	return d5_2;
}

uint32_t func_021008(uint32_t d5, uint32_t a0)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return d5;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	unk_105CA1 = 0u;
	unk_105CA2 = 0u;
	io_write8(a0 + 0x26u, 0x80u);
	io_write8(a0 + 0xA6u, 0x80u);
	io_write8(a0 + 0x126u, 0x80u);
	d7 = unk_1041A1;
	if (unk_10430B != 0u)
		d7 = 4u;
	io_write8(a0 + 0x75u, data_0210a0[d7]);
	io_write32(a0 + 0x48u, 0x15774u);
	io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 0x20u);
	io_write8(a0 + 0x106u, 0x20u);
	unk_104318 = 0u;
	d5 = func_009728();
	return d5;
}

void func_0210A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0210D6(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 4:
		func_02110A(a0, &d5, &d6);
		break;
	case 8:
		func_02116A(a0);
		break;
	case 12:
		func_0211C2(a0);
		break;
	case 16:
		func_0211D2(a0);
		break;
	case 20:
		func_0211F6(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 24:
		func_02120E(a0, &d5, &d6);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0210D6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;

	if (io_read8(a0 + 0x75u) == 0u || (unk_105CA1 != 0u && unk_105CA2 != 0u))
	{
		func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
		if (io_read8(a4 + 0x12u) != 0u)
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	else
	{
		io_write8(a0 + 0x2Au, 2u);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}
