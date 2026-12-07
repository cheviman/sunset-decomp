/**
 *    Name:        game_21.c
 *    Description: the game's functions, part 21 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0462EA(uint32_t a0)
{
	io_write16(a0 + 0x54u, 0x10u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x20u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	io_write8(a0 + 0x61u, io_read8(a0 + 0x61u) & ~0xFu);
	io_write8(a0 + 0x6Fu, (io_read8(a0 + 0x26u) & ~0xFu) | 1u);
	io_write8(a0 + 0x2Au, 0x20u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_046374(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 8:
			func_045C90(a0);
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
			func_0463D8(a0);
			break;
		case 4:
			func_0463EC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0463D8(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xEu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0463EC(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xFu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_046400(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04642C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_04646E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_0464B8(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04642C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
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

void func_04646E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d2 = 0;

	func_046478(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_046278(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046478(uint32_t a0)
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

void func_0464B8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_046374(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0464BE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_0464EA(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_046586(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046642(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0464EA(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d6_2 = 0, d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 6u);
		io_write8(a0 + 0x16u, 0u);
		if (unk_104300 != 4u || unk_106032 < 0x520u || (unk_106032 < 0x680u && unk_106032 >= 0x5C0u))
		{
			d4 = (d4 & ~0xFFu) | 0xCu;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x380u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
		else
		{
			d6_2 = d2;
			r46 = (r46 & ~0xFFFFu) | d6_2;
			d7 = (uint16_t)(d3 - 0x20u);
			func_047226(d3, a0, 0u, &d4, &d5, &d6_2, &d7, p_a5, &carry, &extend);
			if (carry == 0u)
			{
				d4 = (d4 & ~0xFFu) | 0x20u;
				if ((int8_t)io_read8(a0 + 0x26u) < 0)
					d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x7Eu, 0xFFC0u);
				d5 = (d5 & ~0xFFFFu) | 0x4C0u;
				r45 = d5 & 0xFFFFu;
				a4 = a0;
				d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
			}
			else
			{
				d4 = (d4 & ~0xFFu) | 0xCu;
				if ((int8_t)io_read8(a0 + 0x26u) < 0)
					d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x7Eu, 0xFFC0u);
				d5 = (d5 & ~0xFFFFu) | 0x380u;
				r45 = d5 & 0xFFFFu;
				a4 = a0;
				d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
			}
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_046586(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0;
	uint16_t stack = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry && io_read8(a0 + 0x72u) != 0u)
		io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 1u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = 0x25u;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 != 5u)
		{
			d6 = d2;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)d3;
			r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 == 3u)
				io_write16(a0 + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
			{
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = d1;
				r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = d4 & 0xFFFFu;
				if (carry && (uint8_t)r44 != 5u)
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
			else
				func_0462EA(a0);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_045C66(a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046642(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 8:
			func_045C90(a0);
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
			func_0463D8(a0);
			break;
		case 4:
			func_0463EC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0466A6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_0466D2(a0);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_0466F0(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_046744(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0466D2(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_0466F0(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0x25u;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 != 5u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 != 5u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		func_045C66(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046744(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 8:
			func_045C90(a0);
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
			func_0463D8(a0);
			break;
		case 4:
			func_0463EC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0467A8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_0467E2(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04681C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_046882(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_0468BC(*p_d6, a0);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_0468DA(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_04690E(a0, p_d5, p_d6);
		return;
	case 6:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046936(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046996(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0467E2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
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

void func_04681C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_046882(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

uint32_t func_0468BC(uint32_t count, uint32_t a0)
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

void func_0468DA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if ((uint8_t)r44 == 5u)
			func_045C66(a0);
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04690E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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

void func_046936(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_046996(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u)
		func_045B56(a0);
	else if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 3:
			d4 = (d4 & ~0xFF00u) | (r44 & 0xFF00u);
			func_045C1A((uint16_t)d4, a0);
			break;
		case 1:
			func_045C1C(a0);
			break;
		case 2:
			func_045C4A(a0);
			break;
		case 4:
			func_045C52(a0);
			break;
		case 6:
			func_045C7A();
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
			func_045C7C(a0);
			break;
		case 8:
			func_045C90(a0);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046A0A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_046936(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046996(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046A44(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_046A7E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_046A8A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_046A96(*p_d6, a0);
		return;
	case 4:
		func_046AA2(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_046AAE(a0, p_d5, p_d6);
		return;
	}
}

void func_046A44(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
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

void func_046A7E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	func_046478(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04681C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_046A8A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_046478(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_046882(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_046A96(uint32_t count, uint32_t a0)
{
	func_046478(a0);
	return func_0468BC(count, a0);
}

void func_046AA2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_046478(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_0468DA(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046AAE(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	func_046478(a0);
	func_04690E(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_046ABA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_046AE4(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046B1E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046B78(d0, d1, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046BE4(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_046AE4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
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

void func_046B1E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	if (carry == 0u)
	{
		func_045B56(a0);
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
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
	r45 = *p_d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_046B78(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		if (carry && (uint8_t)r44 != 5u)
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

void func_046BE4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 8:
			func_045C90(a0);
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
			func_0463D8(a0);
			break;
		case 4:
			func_0463EC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046C4E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_046C76(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_046CA6(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046C76(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xEu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046CA6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7 = 0;

	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
			func_045B56(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 5:
				func_045B56(a0);
				break;
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
				break;
			case 1:
				func_045C1C(a0);
				break;
			case 2:
				func_045C4A(a0);
				break;
			case 4:
				func_045C52(a0);
				break;
			case 6:
				func_045C7A();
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
				func_045C7C(a0);
				break;
			case 8:
				func_045C90(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046D1A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_046D42(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_046D6C(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046D42(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xFu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046D6C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_045B56(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 5:
				func_045B56(a0);
				break;
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
				break;
			case 1:
				func_045C1C(a0);
				break;
			case 2:
				func_045C4A(a0);
				break;
			case 4:
				func_045C52(a0);
				break;
			case 6:
				func_045C7A();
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
				func_045C7C(a0);
				break;
			case 8:
				func_045C90(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046DDA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_046E04((uint8_t)d0, d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_046E40(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046EB8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046F0E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_046E04(uint8_t d0, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d7 = func_014526(d7);
	io_write8(a0 + 0x74u, (uint16_t)((d7 & 0x70u) + 0xC0u) >> 4);
	func_046E18(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046E18(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_046E40(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (io_read8(a0 + 0x74u) == 0u)
		func_046E84(a0, p_d5, p_d6);
	else if ((uint8_t)(io_read16(a0 + 0x50u) >> 4) == io_read8(a0 + 0x74u))
		func_046E58(a0, p_d5, p_d6);
}

void func_046E58(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
	func_046E84(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_046E84(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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

void func_046EB8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_046F0E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_045B56(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_045B56(a0);
			break;
		case 8:
			func_045C90(a0);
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
			func_0463D8(a0);
			break;
		case 4:
			func_0463EC(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046F78(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_046EB8(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046F0E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_046FA2((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_046FAC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_046FA2(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	io_write8(a0 + 0x74u, 1u);
	func_046E18(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_046FAC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	if (io_read8(a0 + 0x74u) == 0u)
		func_046E84(a0, p_d5, p_d6);
	else
		func_046E58(a0, p_d5, p_d6);
}

void func_046FBE(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;
	uint8_t t1 = 0;

	d1 = 0x25u;
	d3 = (d3 & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		r41 = d1;
		r43 = 0u;
	}
	else
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_0470E4(d0, d1, d3, a0, &d4, &d5, &d6, &ignored, &ignored_2);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			d6 = (d6 & ~0xFFFFu) | (uint16_t)r42;
			r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
			d7 = (uint16_t)d3;
			r43 = 0u;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry == 0u || (uint8_t)r44 != 5u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
				r41 = d1;
				r43 = 0u;
				func_045B56(a0);
			}
			else
			{
				d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
				d7 = d1;
				r43 = 0u;
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = d4 & 0xFFFFu;
				if (carry == 0u)
				{
					r41 = d1;
					r43 = 0u;
					func_045B56(a0);
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					if ((uint8_t)r44 != 5u)
					{
						r41 = d1;
						r43 = 0u;
						func_045B56(a0);
					}
					else
					{
						func_0471C6(a0, &d6, &ignored, &carry);
						if (carry)
						{
							if (io_read8(a0 + 0x72u) == 0u)
							{
								io_write8(a0 + 0x2Au, 0x2Bu);
								io_write8(a0 + 0x73u, 0u);
								io_write16(a0 + 0x7Au, 0u);
								io_write16(a0 + 0x78u, 0u);
								io_write16(a0 + 0x7Eu, 0u);
								io_write16(a0 + 0x7Cu, 0u);
							}
							else
							{
								t1 = io_read8(a0 + 0x72u);
								io_write8(a0 + 0x72u, t1 - 1u);
								if (t1 == 1u)
								{
									io_write8(a0 + 0x2Au, 0x2Bu);
									io_write8(a0 + 0x73u, 0u);
									io_write16(a0 + 0x7Au, 0u);
									io_write16(a0 + 0x78u, 0u);
									io_write16(a0 + 0x7Eu, 0u);
									io_write16(a0 + 0x7Cu, 0u);
								}
							}
						}
						r41 = d1;
						r43 = 0u;
					}
				}
			}
		}
		else
		{
			d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
			d7 = d1;
			r43 = 0u;
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
			if (carry == 0u)
			{
				r41 = d1;
				r43 = 0u;
				func_045B56(a0);
			}
			else
			{
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				io_write8(a0 + 0x13u, 0x11u);
				io_write8(a0 + 0x16u, 0u);
				d4 = (d4 & ~0xFFu) | io_read8(a0 + 0x26u);
				d5 = (d5 & ~0xFFFFu) | 0x100u;
				r45 = d5 & 0xFFFFu;
				a4 = a0;
				r41 = d1;
				r43 = 0u;
				d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
			}
		}
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_047064(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, sr_system, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry)
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047070(uint8_t d4, uint32_t a0, uint32_t a5)
{
	uint32_t t1 = 0, t2 = 0;

	if ((uint8_t)d4 != 0xBu && (uint8_t)d4 != 0xCu)
		return;
	t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a5 + 0x40u) << 8);
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a5 + 0x42u) << 8);
	io_write16(a0 + 0x56u, t2);
	io_write16(a0 + 0x54u, t2 >> 16);
}

uint32_t func_047098(uint32_t a0, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((io_read8(a0 + 2u) & 8u) == 0u)
		return left_caller;
	io_write8(a0 + 0x2Au, 0x20u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x75u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x40u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x40u);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
	left_caller_2 = 1u;
	return left_caller_2;
}

void func_0470CE(uint32_t a0)
{
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
	if ((io_read8(a0 + 3u) & 0x40u) != 0u)
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x20u);
}

void func_0470E4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_0470E8(d3, a0, p_d4, p_d5, &d6, &d7, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_0470E8(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t count = *p_count;
	uint32_t d7 = *p_d7;
	uint16_t d6 = 0;
	uint32_t a6 = 0, d5_2 = 0;
	uint16_t t1 = 0;

	func_047258(d3, a0, p_d4, &d5, &count, &d7, p_a5);
	r44 = (r44 & ~0xFF00u) | (*p_d4 & 0xFF00u);
	d6 = (uint16_t)((int8_t)io_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			d7 = (d7 & ~0xFFu) | io_read8(a6 + 0x19u);
			d7 = d7 & ~0x60u;
			if ((r44 & 0x100u) == 0u)
				d7 = d7 | 0x20u;
			else
				d7 = d7 | 0x40u;
			io_write8(a6 + 0x19u, d7);
		}
		io_write8(a6 + 3u, io_read8(a6 + 3u) & 0xCFu);
		d7 = (d7 & ~0xFFu) | 1u;
		d5_2 = 0u;
		if ((io_read8(a0 + 2u) & 0x20u) == 0u)
		{
			d7 = (d7 & ~0xFFu) | 0x20u;
			d5_2 = 0x10u;
			if ((r44 & 0x800u) != 0u)
			{
				d7 = (d7 & ~0xFFu) | 8u;
				d5_2 = 0x20u;
			}
		}
		io_write8(a6 + 6u, d7);
		io_write8(a6 + 3u, io_read8(a6 + 3u) | d5_2);
		t1 = d6 - 1u;
		d6 = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
	r45 = d5_2;
	r46 = d6 & 0xFFu;
	*p_d5 = d5_2;
	*p_count = (*p_count & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_047158(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)d1;
	func_04715C(d3, d7, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04715C(uint32_t d3, uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count, uint32_t *p_a5)
{
	uint32_t count = *p_count;
	uint8_t d7_2 = 0;
	uint16_t d6 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	func_047258(d3, a0, p_d4, p_d5, &count, &d7, p_a5);
	r44 = (r44 & ~0xFF00u) | (*p_d4 & 0xFF00u);
	d6 = (uint16_t)((int8_t)io_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			d7_2 = io_read8(a6 + 0x19u) & 0x9Fu;
			if ((r44 & 0x100u) == 0u)
				d7_2 |= 0x20u;
			else
				d7_2 |= 0x40u;
			io_write8(a6 + 0x19u, d7_2);
		}
		a6 += 0x80u;
		t1 = d6 - 1u;
		d6 = t1;
	} while (t1 != 0xFFFFu);
	r46 = d6 & 0xFFu;
	*p_count = (*p_count & 0xFFFF0000u) | d6;
}

uint32_t func_04719A(uint32_t count, uint32_t a0)
{
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (count & ~0xFFu) | io_read8(a0 + 0x21u);
	count = (count & ~0xFFFFu) | (uint16_t)(int8_t)count;
	count = (count & ~0xFFFFu) | (uint16_t)(count - 1u);
	a6 = a0;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
			io_write8(a6 + 0x19u, (io_read8(a6 + 0x19u) & 0x9Fu) | 0x20u);
		a6 += 0x80u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	r46 = count & 0xFFu;
	return count;
}

void func_0471C6(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0;

	a6 = box_04720e_ADDRESS;
	func_0471DC(a0, a6, &d6, &d7, &carry);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_0471CE(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0, ignored = 0;

	a6 = box_047216_ADDRESS;
	func_0471DC(a0, a6, &d6, &ignored, &carry);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_0471D6(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0, ignored = 0;

	a6 = box_04721e_ADDRESS;
	func_0471DC(a0, a6, &d6, &ignored, &carry);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_0471DC(uint32_t a0, uint32_t a6, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;

	if (unk_104318 != 0u)
		carry = 0u;
	else
	{
		d6 = io_read16(a0 + 0x50u);
		r46 = d6;
		if (mem_read16(a6 + 2u) <= d6 || d6 < mem_read16(a6))
			carry = 0u;
		else
		{
			d7 = io_read16(a0 + 0x54u);
			if (mem_read16(a6 + 6u) <= d7 || (int16_t)d7 < (int16_t)mem_read16(a6 + 4u))
				carry = 0u;
			else
				carry = 1u;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_carry = carry;
}

void func_047226(uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint8_t d0 = 0;
	uint32_t ignored = 0;
	uint16_t stack = 0;
	uint32_t saved_r50 = 0, saved_r43 = 0, saved_r42 = 0, saved_r41 = 0;

	saved_r50 = r50;
	saved_r43 = r43;
	saved_r42 = r42;
	saved_r41 = r41;
	d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
	func_0125E8((uint16_t)d6, (uint16_t)d7, a0, &d3, &d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
	stack = sr_system | (uint8_t)((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry);
	if (carry == 0u)
	{
		d0 = 0u;
		if ((io_read8(a0 + 2u) & 0x20u) != 0u)
			d0++;
		func_05A02E(d0, a0, &ignored, &d3, p_d4, &d5, &d6, &d7, p_a5, &zero, &negative, &overflow, &carry, &extend);
		stack = sr_system | (uint8_t)((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry);
		d5 = (d5 & ~0xFFu) | (uint8_t)d7;
		d5 = (d5 & ~0xFFFFu) | (uint16_t)(int8_t)d5;
		r45 = d5 & 0xFFFFu;
	}
	*p_d4 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	extend = (stack >> 4) & 1u;
	carry = stack & 1u;
	r41 = saved_r41;
	r42 = saved_r42;
	r43 = saved_r43;
	r50 = saved_r50;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
	*p_extend = extend;
}

void func_047258(uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d0 = 0;
	uint32_t ignored = 0;
	uint32_t saved_r50 = 0, saved_r43 = 0, saved_r42 = 0, saved_r41 = 0;

	saved_r50 = r50;
	saved_r43 = r43;
	saved_r42 = r42;
	saved_r41 = r41;
	d0 = 0u;
	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
		d0++;
	func_05A02E(d0, a0, &ignored, &d3, p_d4, &d5, &d6, &d7, p_a5, &zero, &negative, &overflow, &carry, &extend);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	d5 = (d5 & ~0xFFu) | (uint8_t)d7;
	d5 = (d5 & ~0xFFFFu) | (uint16_t)(int8_t)d5;
	r45 = d5 & 0xFFFFu;
	*p_d4 = d3;
	r44 = *p_d4;
	r41 = saved_r41;
	r42 = saved_r42;
	r43 = saved_r43;
	r50 = saved_r50;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_04727E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_0472A6((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_0472CC(a0, &d0, p_d3, p_d4, p_d5, &d6);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0472A6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_047884(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0472CC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_047304(a0);
		break;
	case 4:
		func_04732C(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_04736E(a0, &d5, &d6);
		break;
	case 12:
		func_0473AC(a0);
		break;
	case 16:
		func_0473B2(a0);
		break;
	case 20:
		func_047400(a0);
		break;
	case 24:
		func_04741A(a0);
		break;
	case 28:
		func_047428(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 32:
		func_047440(a0, &d5, &d6);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047304(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x156CCu);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04732C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint8_t d7_2 = 0;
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
		else
		{
			d7_2 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			io_write8(a0 + 0x13u, 0x19u);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x74u, 0x10u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04736E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		a4 = a0;
		func_014696(a4, &ignored, &a6, &zero);
		func_01477E(a0, a4, a6, &d5, &d6, &ignored);
		func_0471C6(a0, &d6, &ignored, &carry);
		if (carry == 0u)
			io_write8(a0 + 0x75u, 0u);
		else
		{
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			d7 = io_read8(a0 + 0x28u);
			io_write8(a0 + 0x26u, d7);
			io_write8(a0 + 0xA6u, d7);
			io_write8(a0 + 0x126u, d7);
			io_write8(a0 + 0x13u, 0x19u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0473AC(uint32_t a0)
{
	func_047998(a0);
}

void func_0473B2(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 7u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01595c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_047400(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_04741A(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 0u);
}

void func_047428(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
		{
			io_write8(a0 + 0x75u, 6u);
			io_write8(a0 + 0x13u, 0xAu);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047440(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x13u, 0x19u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, 3u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047478(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			func_04749E((uint16_t)*p_d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_047532(a0, p_d0, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			func_047536((uint16_t)*p_d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04749E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_0470CE(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x13u, 0x18u);
	io_write8(a0 + 0x16u, 0u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0474C2(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0474C2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a5 = 0, d6 = 0, d7 = 0;
	uint32_t t1 = 0, t2 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, &a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry)
	{
		if ((uint8_t)r44 == 0xBu)
		{
			io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
			io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x20u);
			io_write8(a0 + 6u, 8u);
			io_write8(a0 + 0x86u, 8u);
			io_write8(a0 + 0x106u, 8u);
			t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a5 + 0x40u) << 8);
			io_write16(a0 + 0x52u, t1);
			io_write16(a0 + 0x50u, t1 >> 16);
			t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a5 + 0x42u) << 8);
			io_write16(a0 + 0x56u, t2);
			io_write16(a0 + 0x54u, t2 >> 16);
		}
		else if ((uint8_t)r44 == 0xCu)
		{
			io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
			io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
			io_write8(a0 + 6u, 0x20u);
			io_write8(a0 + 0x86u, 0x20u);
			io_write8(a0 + 0x106u, 0x20u);
			t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a5 + 0x40u) << 8);
			io_write16(a0 + 0x52u, t1);
			io_write16(a0 + 0x50u, t1 >> 16);
			t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a5 + 0x42u) << 8);
			io_write16(a0 + 0x56u, t2);
			io_write16(a0 + 0x54u, t2 >> 16);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_047532(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint16_t d1 = 0, d7 = 0;
	uint32_t d6 = 0;

	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0474C2((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d6 = func_047590(d6, a0);
		break;
	case 4:
		func_04760C(d7, a0, &d0, p_d3, p_d4, p_d5, &d6);
		break;
	case 8:
		func_047630(a0, p_d5, &d6);
		break;
	case 12:
		func_047672(a0);
		break;
	case 16:
		func_047678(a0);
		break;
	case 20:
		func_0476CC(a0);
		break;
	case 24:
		func_0476DC(a0);
		break;
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047536(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0474C2(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x73u, 1u);
	io_write8(a0 + 0x75u, 1u);
	io_write8(a0 + 0x72u, 0u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_047590(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		return d6;
	if (unk_10430B != 0u || unk_104300 != 0u || unk_106032 > 0x600u)
	{
		io_write32(a0 + 0x48u, 0x15694u);
		if ((io_read8(a0 + 2u) & 0x20u) != 0u)
			io_write32(a0 + 0x48u, 0x156B0u);
	}
	else
		io_write32(a0 + 0x48u, 0x156E8u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	return d6;
}

void func_04760C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x72u) == 0u)
	{
		io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) - 1u);
		func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
		if (io_read8(a4 + 0x12u) == 0u)
			func_0476DC(a0);
		else
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) - 1u);
			func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) == 0u)
				func_0476DC(a0);
			else
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047630(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x13u, 0x19u);
	io_write8(a0 + 0x16u, 0u);
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	else
	{
		func_0471C6(a0, &d6, &ignored, &carry);
		if (carry == 0u)
			func_0476DC(a0);
		else
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047672(uint32_t a0)
{
	func_047998(a0);
}

void func_047678(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 1u);
		io_write8(a0 + 0x72u, 0x10u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_0476CC(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 6u);
}

void func_0476DC(uint32_t a0)
{
	io_write8(a0 + 0x73u, 2u);
	io_write8(a0 + 0x75u, 0u);
}

void func_0476E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d7 = 0;
	uint32_t ignored = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			func_04749E((uint16_t)d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 4:
			func_047714(a0, &d0, p_d3, p_d4, p_d5, &d6);
			break;
		case 8:
			func_047716(d7, a0);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047714(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_04760C(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_047630(a0, &d5, &d6);
		break;
	case 12:
		func_047672(a0);
		break;
	case 16:
		func_047678(a0);
		break;
	case 20:
		func_0476CC(a0);
		break;
	case 24:
		func_0476DC(a0);
		break;
	case 0:
		d6 = func_04777E(d6, a0);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047716(uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFu) | 0x40u;
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		d7 = (d7 & ~0xFFu) | (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 2) + 0x40u);
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x74u, 0u);
}

uint32_t func_04777E(uint32_t d6, uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = 0x40u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	return func_047590(d6, a0);
}

void func_0477AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_0477DA((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_047806(a0, &d0, &d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_047820((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0477DA(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u)
		func_047884(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x18u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047806(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = d4 & 0xFFFFu;
	if (carry == 0u)
		func_047884(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d7_2 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7_2)
		{
		case 0:
			func_0478E0(a0);
			break;
		case 4:
			func_04793E(d7_2, a0, p_d0, p_d3, &d4, p_d5, &d6);
			break;
		case 8:
			func_047958(a0, p_d5, &d6);
			break;
		case 12:
			func_047998(a0);
			break;
		case 16:
			func_0479AC(a0);
			break;
		case 20:
			func_0479FA(a0);
			break;
		case 24:
			func_047A14(d7_2, a0);
			break;
		case 28:
			func_047A4E(d7_2, a0, p_d0, p_d3, &d4, p_d5, &d6);
			break;
		case 32:
			func_047A66(a0, p_d5, &d6);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047820(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, d4 & 0xFFFFu);
	if (carry == 0u)
		func_047884(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		switch ((uint32_t)(int8_t)r44)
		{
		case 3:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_045B7E(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_045C1C(a0);
			break;
		case 2:
			func_045C4A(a0);
			break;
		case 4:
			func_045C52(a0);
			break;
		case 5:
			func_045C66(a0);
			break;
		case 6:
			func_045C7A();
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
			func_045C7C(a0);
			break;
		case 8:
			func_045C90(a0);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047884(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_0478E0(uint32_t a0)
{
	if (unk_10430B != 0u || unk_104300 != 0u || unk_106032 > 0x600u)
	{
		io_write32(a0 + 0x48u, 0x15694u);
		if (io_read8(a0 + 0x20u) != 6u)
			io_write32(a0 + 0x48u, 0x156CCu);
	}
	else
		io_write32(a0 + 0x48u, 0x15704u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04793E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
			func_047A1C(d7, a0);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047958(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &d7);
	func_0471C6(a0, &d6, &d7, &carry);
	if (carry == 0u)
		func_047A1C(d7, a0);
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		d7_2 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7_2);
		io_write8(a0 + 0xA6u, d7_2);
		io_write8(a0 + 0x126u, d7_2);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047998(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
}

void func_0479AC(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0x1Au);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 7u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_0479FA(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0x1Au);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_047A14(uint16_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_047A1C(d7, a0);
}

void func_047A1C(uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x26u);
	d7 = d7 & ~0x7Fu;
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 2) + 0x20u);
}

void func_047A4E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
		{
			io_write8(a0 + 0x75u, 6u);
			io_write8(a0 + 0x13u, 0x1Au);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047A66(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0x1Au);
		io_write8(a0 + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x13u, 0x19u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, 3u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047A9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			func_047AC4(a0);
			break;
		case 1:
			func_047B38(a0, p_d0, p_d3, p_d4, &d5, &d6);
			break;
		case 2:
			func_047B3A(a0);
			break;
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047AC4(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
	io_write8(a0 + 0x19u, 0x40u);
	io_write8(a0 + 0x99u, 0x40u);
	io_write8(a0 + 0x119u, 0x20u);
	if (unk_104300 == 4u)
	{
		io_write8(a0 + 0x19u, 0x20u);
		io_write8(a0 + 0x99u, 0x20u);
	}
	func_0470CE(a0);
	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
	{
		io_write8(a0 + 6u, 1u);
		io_write8(a0 + 0x86u, 1u);
		io_write8(a0 + 0x106u, 1u);
		io_write8(a0 + 0x19u, 0x20u);
		io_write8(a0 + 0x99u, 0x20u);
		io_write8(a0 + 0x119u, 0x20u);
	}
	io_write8(a0 + 0x13u, 0x1Bu);
	io_write8(a0 + 0x16u, 0u);
}

void func_047B38(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d6 = func_047B8C(d6, a0);
		break;
	case 4:
		func_047C16(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_047C40(a0, &d5, &d6);
		break;
	case 12:
		func_047C80(a0);
		break;
	case 16:
		func_047C84(a0);
		break;
	case 20:
		func_047CD2(a0);
		break;
	case 24:
		func_047CEC(a0, &d5, &d6);
		break;
	case 28:
		func_047D10(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 32:
		func_047D28(a0, &d5, &d6);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047B3A(uint32_t a0)
{
	uint8_t t1 = 0;

	if (unk_104317 == 0u)
	{
		t1 = io_read8(a0 + 0x74u);
		io_write8(a0 + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x73u, 1u);
			io_write8(a0 + 0x75u, 0u);
		}
		return;
	}
	io_write8(a0 + 0x73u, 1u);
	io_write8(a0 + 0x75u, 0u);
}

uint32_t func_047B8C(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		return d6;
	func_047B96(a0);
	return d6;
}

void func_047B96(uint32_t a0)
{
	if (unk_10430B != 0u || unk_104300 != 0u)
	{
		io_write32(a0 + 0x48u, 0x1565Cu);
		if (io_read8(a0 + 0x20u) == 6u)
			io_write32(a0 + 0x48u, 0x15624u);
	}
	else
	{
		if (unk_106032 > 0x900u)
		{
			io_write32(a0 + 0x48u, 0x15624u);
			if ((io_read8(a0 + 2u) & 0x20u) != 0u)
				io_write32(a0 + 0x48u, 0x15640u);
			io_write8(a0 + 0x36u, 0u);
			io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			return;
		}
		io_write32(a0 + 0x48u, 0x15678u);
	}
	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
		io_write32(a0 + 0x48u, 0x15640u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}
