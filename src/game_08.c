/**
 *    Name:        game_08.c
 *    Description: the game's functions, part 08 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_01C73E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01C744(a0);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C744(uint32_t a0)
{
	uint8_t d7 = 0;

	func_01C950(a0);
	d7 = 0x40u;
	if ((io_read8(a0 + 0x6Fu) & 0x80u) != 0u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x13u, 0x14u);
}

void func_01C766(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	func_01C76C(a0, p_d5, p_d6);
}

void func_01C76C(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0;
	uint16_t d5_2 = 0;
	uint32_t a4 = 0;

	if ((io_read8(a0 + 0x96u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	d4 = 0x10u;
	if (io_read8(a0 + 0x26u) != 0u)
		d4 = (uint8_t)(0u - d4);
	d5_2 = 0x140u;
	r45 = 0x140u;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_01C79C(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
	{
		if (io_read16(a0 + 0x7Cu) == 0u)
		{
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		}
		func_01C656(d0, d3, a0, &d4, &d5, &d6, p_a5);
	}
	else
	{
		func_01C656(d0, d3, a0, &d4, &d5, &d6, &ignored);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7 = palettes_00fff0_ADDRESS;
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 == 3u)
			{
				io_write16(a0 + 0x78u, 0u);
				saved_r44 = r44;
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
				d7 = 0xFFE8u;
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				if (carry == 0u || (uint8_t)d4 != 3u)
				{
					d4 = (int16_t)saved_r44;
					d5 = (int16_t)stack;
					r45 = d5;
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
					io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x7Eu, 0xFFC0u);
					d4 &= ~0xFFu;
					d5 = (d5 & ~0xFFFFu) | 0x240u;
					r45 = d5 & 0xFFFFu;
					a4 = a0;
					d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
				}
				else
				{
					d4 = (int16_t)saved_r44;
					r44 = d4;
					d5 = (int16_t)stack;
					r45 = d5;
				}
			}
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_01CCD6(a0);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x7Eu, 0xFFC0u);
				d4 &= ~0xFFu;
				d5 = (d5 & ~0xFFFFu) | 0x240u;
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

void func_01C81E(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t stack = 0;

	func_01C656(d0, d3, a0, p_d4, &d5, &d6, p_a5);
	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = palettes_00fff0_ADDRESS;
		func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 != 3u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_01CCD6(a0);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x74u, 0x3Fu);
			}
			else
			{
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = 0xFFE8u;
				func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = *p_d4 & 0xFFFFu;
				if (carry == 0u || (uint8_t)r44 != 3u)
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
					io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x74u, 0x3Fu);
				}
				else
				{
					d5 = (d5 & ~0xFFFFu) | stack;
					r45 = d5 & 0xFFFFu;
				}
			}
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C888(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	func_01C656(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	d6 = LINKED(d6, io_read16(a0 + 0x74u));
	d7 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, bit_masks_01e57a[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7 & 0xFu))) != 0u)
	{
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x80u);
	}
	else
	{
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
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

void func_01C8C8(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C8E4(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 1:
		func_01C920(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C8E4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01C950(a0);
	io_write8(a0 + 0x13u, 0x10u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C8F4(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C910(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 1:
		func_01C920(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C910(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	func_01C950(a0);
	io_write8(a0 + 0x13u, 0x1Cu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C920(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0, 0u);
		io_write16(a0 + 6u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C934(uint32_t a0)
{
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	if (io_read8(a0 + 0x40u) == 0u)
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	else
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
}

void func_01C950(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	io_write8(a0 + 0x2Bu, 0u);
	func_01CCD6(a0);
	io_write8(a0 + 0x16u, 0u);
}

void func_01C96A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C59C(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 1:
		func_01C992(a0);
		break;
	case 2:
		func_01C9B4(a0);
		break;
	case 3:
		func_01C9F6(a0);
		break;
	case 4:
		func_01CA26();
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01C992(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_01C934(a0);
		io_write8(a0 + 6u, 2u);
		io_write8(a0 + 0x86u, 2u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
}

void func_01C9B4(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t d0 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		return;
	d7 = (uint16_t)(io_read16(a0 + 0x54u) - 0x10u);
	d0 = func_01CA28(0u);
	r40 = 0u;
	if ((int16_t)d7 <= (int16_t)d0)
	{
		d0 = (uint16_t)(d0 + 0x10u);
		r40 = d0;
		io_write16(a0 + 0x54u, d0);
		io_write8(a0 + 2u, io_read8(a0 + 2u) ^ 0x20u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		func_01C934(a0);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write16(a0 + 0x7Cu, 0x180u);
	}
}

void func_01C9F6(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t d0 = 0;

	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		return;
	d7 = (uint16_t)(io_read16(a0 + 0x54u) - 0x10u);
	d0 = func_01CA28(0u);
	r40 = 0u;
	if ((int16_t)d0 < (int16_t)d7)
	{
		func_01CA26();
		return;
	}
	d0 = (uint16_t)(d0 + 0x10u);
	io_write16(a0 + 0x54u, d0);
	func_01CCD6(a0);
	func_01C934(a0);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	r40 = 0u;
	func_01CA26();
}

void func_01CA26(void)
{
}

uint32_t func_01CA28(uint32_t d0)
{
	d0 = (d0 & ~0xFFFFu) | 0x68u;
	if (unk_104300 != 1u)
		d0 = (d0 & ~0xFFFFu) | 8u;
	return d0;
}

void func_01CA3C(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_01C744(a0);
		return;
	case 1:
		func_01C76C(a0, p_d5, p_d6);
		return;
	case 4:
		*p_d6 = r46 & ~0xFFFFu;
		func_01C888(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01CA64(a0, p_d5, p_d6);
		return;
	case 3:
		func_01CAAA(a0);
		return;
	}
}

void func_01CA64(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0;
	uint16_t d5_2 = 0;
	uint32_t a4 = 0;

	func_01CAE4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
	{
		if (io_read16(a0 + 0x7Cu) != 0u)
			return;
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		return;
	}
	if ((int16_t)(io_read16(a0 + 0x54u) - 0x10u) > 0x88)
		return;
	io_write16(a0 + 0x54u, 0x98u);
	func_01CCD6(a0);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d4 = 0u;
	d5_2 = 0x240u;
	r45 = 0x240u;
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_01CAAA(uint32_t a0)
{
	func_01CAE4(a0);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0 && (int16_t)(io_read16(a0 + 0x54u) - 0x10u) <= 0x88)
	{
		io_write16(a0 + 0x54u, 0x98u);
		func_01CCD6(a0);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
}

void func_01CAE4(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
}

void func_01CAF8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	if (io_read16(a0 + 0xF4u) != 0u)
		io_write16(a0 + 0xF4u, io_read16(a0 + 0xF4u) - 1u);
	a6 = box_01cb34_ADDRESS;
	*p_a5 = code_table_01cb3c_ADDRESS;
	func_01E9DC(a0, a6, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01CB14(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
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

void func_01CBD8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
				if ((uint8_t)r44 != 3u)
				{
					d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = LINKED(r44, d4 & 0xFFFFu);
					if (carry == 0u)
						func_01CCC4(a0);
					else
					{
						d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
						func_047070((uint8_t)d4, a0, *p_a5);
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
						carry = func_01E934();
						if (carry)
						{
							switch ((uint32_t)(int8_t)r44)
							{
							case 5:
								func_01CCC4(a0);
								break;
							case 3:
								d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
								d1 = (uint16_t)(r41 & 0xFFFFu);
								d2 = (uint16_t)(r42 & 0xFFFFu);
								d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
								func_01CCE0(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
								break;
							case 1:
								func_01CD42(a0);
								break;
							case 2:
								func_01CD5A(a0);
								break;
							case 4:
								func_01CD62(a0);
								break;
							case 6:
								func_01CD6C();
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
								func_01CD6E(a0);
								break;
							case 8:
								func_01CD78(a0);
								break;
							}
						}
						else
						{
							func_01E814(a0, &d6, &carry);
							if (carry)
							{
								if ((io_read8(r49 + 0x23u) & 1u) != 0u)
								{
									io_write8(a0 + 0x2Au, 0xAu);
									func_01CCD2(a0);
								}
								else
								{
									io_write8(a0 + 0x2Au, 0x18u);
									func_01CCD2(a0);
								}
							}
							else
							{
								switch ((uint32_t)(int8_t)r44)
								{
								case 5:
									func_01CCC4(a0);
									break;
								case 3:
									d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
									d1 = (uint16_t)(r41 & 0xFFFFu);
									d2 = (uint16_t)(r42 & 0xFFFFu);
									d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
									func_01CCE0(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
									break;
								case 1:
									func_01CD42(a0);
									break;
								case 2:
									func_01CD5A(a0);
									break;
								case 4:
									func_01CD62(a0);
									break;
								case 6:
									func_01CD6C();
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
									func_01CD6E(a0);
									break;
								case 8:
									func_01CD78(a0);
									break;
								}
							}
						}
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_01CCE0(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
				}
			}
			else
			{
				io_write8(a0 + 0x2Au, 6u);
				func_01CCD2(a0);
			}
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

void func_01CCC4(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 7u);
	func_01CCD2(a0);
}

void func_01CCD2(uint32_t a0)
{
	io_write8(a0 + 0x73u, 0u);
	func_01CCD6(a0);
}

void func_01CCD6(uint32_t a0)
{
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_01CCE0(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)(d3 + 0x48u);
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 != 3u)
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
			func_01CCC4(a0);
		else if ((r44 & 0x200u) != 0u)
		{
			io_write8(a0 + 0x2Au, 8u);
			func_01CCD2(a0);
		}
		else if ((r44 & 0x400u) != 0u)
		{
			io_write8(a0 + 0x2Au, 9u);
			func_01CCD2(a0);
		}
		else
		{
			io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
			func_01CD6E(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01CD40(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) != 0u)
	{
		io_write8(a0 + 0x2Au, 8u);
		func_01CCD2(a0);
		return;
	}
	if ((d4 & 0x400u) != 0u)
	{
		io_write8(a0 + 0x2Au, 9u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 5u);
	func_01CCD2(a0);
}

void func_01CD42(uint32_t a0)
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

void func_01CD5A(uint32_t a0)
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

void func_01CD62(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
}

void func_01CD6C(void)
{
}

void func_01CD6E(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	func_01CCD2(a0);
}

void func_01CD78(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x26u);
	func_01CCD2(a0);
}

void func_01CD82(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
			if (carry == 0u && (uint8_t)r44 != 1u && (uint8_t)r44 != 2u)
			{
				io_write8(a0 + 0x2Au, 6u);
				func_01CCD2(a0);
				return;
			}
			if ((uint8_t)r44 == 3u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
				d1 = (uint16_t)(r41 & 0xFFFFu);
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_01CCE0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
				return;
			}
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry == 0u)
			{
				func_01CCC4(a0);
				return;
			}
			*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
			func_047070((uint8_t)*p_d4, a0, *p_a5);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			carry = func_01E934();
			if (carry == 0u)
			{
				func_01E814(a0, p_d6, &carry);
				if (carry)
				{
					if ((io_read8(r49 + 0x23u) & 1u) != 0u)
					{
						io_write8(a0 + 0x2Au, 0xAu);
						func_01CCD2(a0);
						return;
					}
					io_write8(a0 + 0x2Au, 0x18u);
					func_01CCD2(a0);
					return;
				}
			}
			d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
			switch ((uint32_t)(int16_t)d7_2)
			{
			case 20:
				func_01CCC4(a0);
				return;
			case 12:
				*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
				func_01CD40((uint16_t)*p_d4, a0);
				break;
			case 4:
				func_01CD42(a0);
				break;
			case 8:
				func_01CD5A(a0);
				break;
			case 16:
				func_01CD62(a0);
				break;
			case 24:
				func_01CD6C();
				break;
			case 28:
			case 32:
			case 36:
			case 40:
			case 52:
			case 56:
			case 60:
				func_01CD6E(a0);
				break;
			case 0:
			case 44:
			case 48:
				*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
				func_01CEB8((uint16_t)*p_d4, d7_2, a0, p_d0, p_d6);
				break;
			}
		}
		else
		{
			if ((unk_104302 & 0x80u) != 0u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0xF4u) != 0u)
			{
				if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u)
				{
					io_write8(a0 + 0x2Bu, 1u);
					*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
					r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
					if (carry == 0u || (uint8_t)r44 == 5u)
						func_01CCC4(a0);
					else
					{
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
						if (io_read8(a0 + 0x13u) == 3u)
							func_01D080(a0, p_d5, p_d6);
						else
							func_01CE08(a0, p_d5, p_d6);
					}
					return;
				}
				if (io_read16(a0 + 0x50u) < 0x70u)
					io_write8(a0 + 0x72u, 1u);
				else if (io_read16(a0 + 0x50u) >= 0x190u)
				{
					if (io_read16(a0 + 0x50u) < 0x1C0u)
					{
						io_write8(a0 + 0x72u, 1u);
						*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
						r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
						d7 = (uint16_t)r41;
						func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
						r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
						if (carry == 0u || (uint8_t)r44 == 5u)
							func_01CCC4(a0);
						else
						{
							io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
							if (io_read8(a0 + 0x13u) == 3u)
								func_01D080(a0, p_d5, p_d6);
							else
								func_01CE08(a0, p_d5, p_d6);
						}
						return;
					}
					io_write8(a0 + 0x2Bu, 0u);
				}
			}
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
			if (carry == 0u || (uint8_t)r44 == 5u)
			{
				func_01CCC4(a0);
				return;
			}
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			if (io_read8(a0 + 0x13u) == 3u)
				func_01D080(a0, p_d5, p_d6);
			else
				func_01CE08(a0, p_d5, p_d6);
		}
	}
}

void func_01CE08(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	d4 = io_read8(a0 + 0x26u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	r45 = d5;
	*p_d6 = func_014904(d4, d5, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_01CEB8(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	carry = (uint8_t)d7 < 0x1Eu;
	if ((uint8_t)d7 < 0x1Eu)
		func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
	else
	{
		d7 = func_014526(d7);
		carry = (uint8_t)d7 < 0x40u;
		if ((uint8_t)d7 >= 0x40u)
			func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
		else
		{
			carry = (uint8_t)d7 < 0x20u;
			if ((uint8_t)d7 >= 0x20u)
			{
				if ((d4 & 0x200u) != 0u)
				{
					io_write8(a0 + 0x2Au, 8u);
					func_01CCD2(a0);
				}
				else
					func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
			}
			else if ((d4 & 0x400u) == 0u)
				func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
			else if (unk_104300 != 2u)
			{
				io_write8(a0 + 0x2Au, 9u);
				func_01CCD2(a0);
			}
			else
			{
				carry = 0u;
				if (unk_10432B == 0u)
				{
					io_write8(a0 + 0x2Au, 9u);
					func_01CCD2(a0);
				}
				else if ((d4 & 0x200u) != 0u)
				{
					io_write8(a0 + 0x2Au, 8u);
					func_01CCD2(a0);
				}
				else
					func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
			}
		}
	}
}

void func_01CEFC(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6)
{
	uint8_t d7_2 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	func_01E888(a0, p_d6, &d7, &carry);
	if (carry == 0u)
	{
		*p_d0 = func_01CFA2(a0);
		return;
	}
	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_d0 = func_01CFA2(a0);
			return;
		}
	}
	func_01E920(d7, a0);
	*p_d6 = (*p_d6 & ~0xFFu) | io_read8(r49 + 3u);
	*p_d6 = (*p_d6 & ~0xFFu) | ((uint8_t)*p_d6 >> 4);
	*p_d6 = *p_d6 & ~0xFCu;
	d7_2 = (io_read8(a0 + 3u) >> 4) & 3u;
	if ((uint8_t)*p_d6 == d7_2)
	{
		a1 = r49;
		r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	if (d7_2 <= (uint8_t)*p_d6)
	{
		if ((d4 & 0x200u) != 0u)
		{
			io_write8(a0 + 0x2Au, 8u);
			r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
			func_01CCD2(a0);
			return;
		}
		a1 = r49;
		r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	if ((d4 & 0x400u) == 0u)
	{
		a1 = r49;
		r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 9u);
	r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
	func_01CCD2(a0);
}

void func_01CF42(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint16_t d6 = (uint16_t)*p_d6;

	if (io_read8(a0 + 0xF3u) != 0u)
		io_write8(a0 + 0x73u, 0u);
	else
	{
		d0 = 0u;
		r40 = 0u;
		if ((unk_104302 & 0x80u) != 0u)
		{
			d0 = (uint8_t)(d0 + 1u);
			io_write8(a0 + 0x2Bu, d0);
			io_write8(a0 + 0x73u, 0u);
		}
		else if (io_read16(a0 + 0xF4u) == 0u)
			d0 = func_01CF66(a0);
		else
		{
			d6 = io_read16(a1 + 0x50u);
			r46 = d6;
			if (io_read16(a0 + 0x50u) <= d6)
			{
				io_write8(a0 + 0x2Bu, d0);
				io_write8(a0 + 0x73u, 0u);
			}
			else
			{
				d0 = (uint8_t)(d0 + 1u);
				io_write8(a0 + 0x2Bu, d0);
				io_write8(a0 + 0x73u, 0u);
			}
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

uint32_t func_01CF66(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r40 = 0u;
	io_write8(a0 + 0xF3u, 1u);
	if ((unk_104302 & 0x80u) != 0u || (int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u || (io_read16(a0 + 0x50u) < 0x1C0u && io_read16(a0 + 0x50u) < 0x100u))
		d0 = (uint8_t)(d0 + 1u);
	io_write8(a0 + 0x2Bu, d0);
	io_write8(a0 + 0x73u, 0u);
	return d0;
}

uint32_t func_01CFA2(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = 0u;
	r40 = 0u;
	if ((unk_104302 & 0x80u) != 0u)
	{
		io_write8(a0 + 0x2Bu, 1u);
		io_write8(a0 + 0x73u, 0u);
		return d0;
	}
	if (io_read16(a0 + 0xF4u) == 0u)
		return func_01CF66(a0);
	if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u)
	{
		io_write8(a0 + 0x2Bu, 1u);
		io_write8(a0 + 0x73u, 0u);
		return d0;
	}
	if (io_read16(a0 + 0x50u) < 0x70u || io_read16(a0 + 0x50u) >= 0x1C0u)
	{
		io_write8(a0 + 0x2Bu, 0u);
		io_write8(a0 + 0x73u, 0u);
		return d0;
	}
	if (io_read16(a0 + 0x50u) >= 0x190u)
	{
		io_write8(a0 + 0x2Bu, 1u);
		io_write8(a0 + 0x73u, 0u);
		return d0;
	}
	return d0;
}

void func_01CFF2(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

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
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u)
			{
				io_write8(a0 + 0x2Bu, 1u);
				*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
				d7 = (uint16_t)r41;
				func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
				r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
				if (carry == 0u || (uint8_t)r44 == 5u)
				{
					func_01CCC4(a0);
					return;
				}
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				if (io_read8(a0 + 0x13u) == 4u)
				{
					func_01D080(a0, p_d5, p_d6);
					return;
				}
				io_write8(a0 + 0x13u, 4u);
				io_write8(a0 + 0x16u, 0u);
				func_01D080(a0, p_d5, p_d6);
				return;
			}
			if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) < 0x1C0u)
				{
					io_write8(a0 + 0x72u, 1u);
					*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
					r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
					if (carry == 0u || (uint8_t)r44 == 5u)
					{
						func_01CCC4(a0);
						return;
					}
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					if (io_read8(a0 + 0x13u) == 4u)
					{
						func_01D080(a0, p_d5, p_d6);
						return;
					}
					io_write8(a0 + 0x13u, 4u);
					io_write8(a0 + 0x16u, 0u);
					func_01D080(a0, p_d5, p_d6);
					return;
				}
				io_write8(a0 + 0x2Bu, 0u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01CCC4(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) == 4u)
		{
			func_01D080(a0, p_d5, p_d6);
			return;
		}
		io_write8(a0 + 0x13u, 4u);
		io_write8(a0 + 0x16u, 0u);
		func_01D080(a0, p_d5, p_d6);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 6u);
		func_01CCD2(a0);
		return;
	}
	carry = func_01E934();
	if (carry == 0u)
	{
		func_01E814(a0, p_d6, &carry);
		if (carry)
		{
			if ((io_read8(r49 + 0x23u) & 1u) != 0u)
			{
				io_write8(a0 + 0x2Au, 0xAu);
				func_01CCD2(a0);
				return;
			}
			io_write8(a0 + 0x2Au, 0x18u);
			func_01CCD2(a0);
			return;
		}
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)(((d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x48u);
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 != 3u)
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
			func_01CCC4(a0);
			return;
		}
		if ((r44 & 0x200u) != 0u)
		{
			io_write8(a0 + 0x2Au, 0x17u);
			func_01CCD2(a0);
			return;
		}
		if ((r44 & 0x400u) != 0u)
		{
			io_write8(a0 + 0x2Au, 9u);
			func_01CCD2(a0);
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
		func_01CCC4(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01CCC4(a0);
		return;
	case 4:
		func_01CD42(a0);
		return;
	case 8:
		func_01CD5A(a0);
		return;
	case 24:
		func_01CD6C();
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
		func_01CD6E(a0);
		return;
	case 32:
		func_01CD78(a0);
		return;
	case 12:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_01D1A0((uint16_t)*p_d4, a0);
		return;
	case 16:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_01D1A2((uint16_t)*p_d4, d7_2, a0, p_d0, p_d6);
		return;
	}
}

void func_01D080(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = io_read8(a0 + 0x26u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	r45 = d5;
	*p_d6 = func_014904(d4, d5, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_01D1A0(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) != 0u)
	{
		io_write8(a0 + 0x2Au, 0x17u);
		func_01CCD2(a0);
		return;
	}
	if ((d4 & 0x400u) != 0u)
	{
		io_write8(a0 + 0x2Au, 9u);
		func_01CCD2(a0);
		return;
	}
	io_write8(a0 + 0x2Au, 0x16u);
	func_01CCD2(a0);
}

void func_01D1A2(uint16_t d4, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	carry = (uint8_t)d7 < 0x1Eu;
	if ((uint8_t)d7 >= 0x1Eu)
	{
		d7 = func_014526(d7);
		carry = (uint8_t)d7 < 0x40u;
		if ((uint8_t)d7 < 0x40u)
		{
			carry = (uint8_t)d7 < 0x20u;
			if ((uint8_t)d7 >= 0x20u)
			{
				if ((d4 & 0x200u) != 0u)
				{
					io_write8(a0 + 0x2Au, 0x17u);
					func_01CCD2(a0);
					return;
				}
			}
			else if ((d4 & 0x400u) != 0u)
			{
				io_write8(a0 + 0x2Au, 9u);
				func_01CCD2(a0);
				return;
			}
		}
	}
	func_01E888(a0, p_d6, &d7, &carry);
	if (carry == 0u)
	{
		*p_d0 = func_01CFA2(a0);
		return;
	}
	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_d0 = func_01CFA2(a0);
			return;
		}
	}
	func_01E920(d7, a0);
	*p_d6 = (*p_d6 & ~0xFFu) | io_read8(r49 + 3u);
	*p_d6 = (*p_d6 & ~0xFFu) | ((uint8_t)*p_d6 >> 4);
	*p_d6 = *p_d6 & ~0xFCu;
	r46 = (r46 & ~0xFFu) | (*p_d6 & 0xFFu);
	d7_2 = (io_read8(a0 + 3u) >> 4) & 3u;
	if ((uint8_t)*p_d6 == d7_2)
	{
		a1 = r49;
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	if (d7_2 <= (uint8_t)*p_d6)
	{
		if ((d4 & 0x200u) != 0u)
		{
			io_write8(a0 + 0x2Au, 0x17u);
			func_01CCD2(a0);
			return;
		}
		a1 = r49;
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	if ((d4 & 0x400u) == 0u)
	{
		a1 = r49;
		func_01CF42(a0, a1, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 9u);
	func_01CCD2(a0);
}

void func_01D21C(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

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
			if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u)
			{
				io_write8(a0 + 0x2Bu, 1u);
				*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
				d7 = (uint16_t)r41;
				func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
				r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
				if (carry == 0u || (uint8_t)r44 == 5u)
				{
					func_01CCC4(a0);
					return;
				}
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				if (io_read8(a0 + 0x13u) == 3u)
				{
					func_01D2AA(a0, p_d5, p_d6);
					return;
				}
				func_01D2A0(a0, p_d5, p_d6);
				return;
			}
			if (io_read16(a0 + 0x50u) < 0x70u)
				io_write8(a0 + 0x72u, 1u);
			else if (io_read16(a0 + 0x50u) >= 0x190u)
			{
				if (io_read16(a0 + 0x50u) < 0x1C0u)
				{
					io_write8(a0 + 0x72u, 1u);
					*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
					r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
					if (carry == 0u || (uint8_t)r44 == 5u)
					{
						func_01CCC4(a0);
						return;
					}
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					if (io_read8(a0 + 0x13u) == 3u)
					{
						func_01D2AA(a0, p_d5, p_d6);
						return;
					}
					func_01D2A0(a0, p_d5, p_d6);
					return;
				}
				io_write8(a0 + 0x2Bu, 0u);
			}
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u || (uint8_t)r44 == 5u)
		{
			func_01CCC4(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x13u) == 3u)
		{
			func_01D2AA(a0, p_d5, p_d6);
			return;
		}
		func_01D2A0(a0, p_d5, p_d6);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry)
	{
		carry = func_01E934();
		if (carry == 0u)
		{
			func_01E814(a0, p_d6, &carry);
			if (carry)
			{
				if ((io_read8(r49 + 0x23u) & 1u) != 0u)
				{
					io_write8(a0 + 0x2Au, 0xAu);
					func_01CCD2(a0);
					return;
				}
				io_write8(a0 + 0x2Au, 0x18u);
				func_01CCD2(a0);
				return;
			}
		}
		if ((uint8_t)r44 == 3u)
		{
			*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_01CCE0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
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
		func_01CCC4(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_01CCC4(a0);
		return;
	case 12:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_01CD40((uint16_t)*p_d4, a0);
		return;
	case 16:
		func_01CD62(a0);
		return;
	case 24:
		func_01CD6C();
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
		func_01CD6E(a0);
		return;
	case 32:
		func_01CD78(a0);
		return;
	case 4:
		func_01D34A(d7_2, a0, p_d0, p_d6);
		return;
	case 8:
		func_01D35E(d7_2, a0, p_d0, p_d6);
		return;
	}
}

void func_01D2A0(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = 0;

	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	func_01D2AA(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_01D2AA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = 0x20u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	r45 = d5;
	*p_d6 = func_014904(d4, d5, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_01D34A(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) == 0u)
	{
		func_01D35A(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01D35A(uint16_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6)
{
	uint16_t d4 = 0;

	d4 = (uint16_t)(r44 & 0xFF00u);
	func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
}

void func_01D35E(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		func_01D35A(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

void func_01D366(uint32_t d3, uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)*p_d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
			if (carry)
			{
				carry = func_01E934();
				if (carry == 0u)
				{
					func_01E814(a0, p_d6, &carry);
					if (carry)
					{
						if ((io_read8(r49 + 0x23u) & 1u) != 0u)
						{
							io_write8(a0 + 0x2Au, 0xAu);
							func_01CCD2(a0);
						}
						else
						{
							io_write8(a0 + 0x2Au, 0x18u);
							func_01CCD2(a0);
						}
						return;
					}
				}
				if ((uint8_t)r44 == 3u)
				{
					*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_01CCE0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
					return;
				}
			}
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
			if (carry == 0u)
				func_01CCC4(a0);
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
				switch ((uint32_t)(int16_t)d7_2)
				{
				case 20:
					func_01CCC4(a0);
					return;
				case 12:
					*p_d0 = (*p_d0 & ~0xFF00u) | (r40 & 0xFF00u);
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_01CCE0((uint16_t)*p_d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
					return;
				case 16:
					func_01CD62(a0);
					break;
				case 24:
					func_01CD6C();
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
					func_01CD6E(a0);
					break;
				case 32:
					func_01CD78(a0);
					break;
				case 4:
					func_01D494(d7_2, a0, p_d0, p_d6);
					break;
				case 8:
					func_01D4A4(d7_2, a0, p_d0, p_d6);
					break;
				}
			}
		}
		else
		{
			if ((unk_104302 & 0x80u) != 0u)
				io_write8(a0 + 0x2Bu, 1u);
			else if (io_read16(a0 + 0xF4u) != 0u)
			{
				if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0x58u)
				{
					io_write8(a0 + 0x2Bu, 1u);
					*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
					r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
					if (carry == 0u || (uint8_t)r44 == 5u)
						func_01CCC4(a0);
					else
					{
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
						if (io_read8(a0 + 0x13u) == 3u)
							func_01D3F4(a0, p_d5, p_d6);
						else
							func_01D3EA(a0, p_d5, p_d6);
					}
					return;
				}
				if (io_read16(a0 + 0x50u) < 0x70u)
					io_write8(a0 + 0x72u, 1u);
				else if (io_read16(a0 + 0x50u) >= 0x190u)
				{
					if (io_read16(a0 + 0x50u) < 0x1C0u)
					{
						io_write8(a0 + 0x72u, 1u);
						*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
						r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
						d7 = (uint16_t)r41;
						func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
						r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
						if (carry == 0u || (uint8_t)r44 == 5u)
							func_01CCC4(a0);
						else
						{
							io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
							if (io_read8(a0 + 0x13u) == 3u)
								func_01D3F4(a0, p_d5, p_d6);
							else
								func_01D3EA(a0, p_d5, p_d6);
						}
						return;
					}
					io_write8(a0 + 0x2Bu, 0u);
				}
			}
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
			if (carry == 0u || (uint8_t)r44 == 5u)
			{
				func_01CCC4(a0);
				return;
			}
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			if (io_read8(a0 + 0x13u) == 3u)
				func_01D3F4(a0, p_d5, p_d6);
			else
				func_01D3EA(a0, p_d5, p_d6);
		}
	}
}

void func_01D3EA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = 0;

	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	func_01D3F4(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_01D3F4(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	d4 = 0x60u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	r45 = d5;
	*p_d6 = func_014904(d4, d5, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_01D494(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		func_01D4AA(d7, a0, carry, p_d0, p_d6);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

void func_01D4A4(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint32_t carry = 0;

	carry = 0u;
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		io_write8(a0 + 0x2Au, 3u);
		func_01CCD2(a0);
		return;
	}
	func_01D4AA(d7, a0, carry, p_d0, p_d6);
}

void func_01D4AA(uint16_t d7, uint32_t a0, uint32_t carry, uint32_t *p_d0, uint32_t *p_d6)
{
	uint16_t d4 = 0;

	d4 = (uint16_t)(r44 & 0xFF00u);
	func_01CEFC(d4, d7, a0, carry, p_d0, p_d6);
}

void func_01D4AE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01D4DE(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01D540(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01D546(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D5BC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01D4DE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 7u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01F342(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void unreached_01d508(uint16_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d4_2 = 0;
	uint16_t d5_2 = 0;
	uint32_t a4 = 0, d6 = 0, d7 = 0, ignored = 0;

	mem_write8(a0 + 0x16u, 0u);
	d6 = (uint16_t)d2;
	r46 = d6;
	d7 = (uint16_t)(d3 + 0x28u);
	func_047226(d3, a0, sr_system, &d4, &d5, &d6, &d7, &ignored, &carry, &extend);
	if (carry)
	{
		d4_2 = 8u;
		if ((int8_t)mem_read8(a0 + 0x26u) < 0)
			d4_2 = (uint8_t)(0u - d4_2);
		d5_2 = 0x640u;
		r45 = 0x640u;
	}
	else
	{
		d4_2 = 8u;
		if ((int8_t)mem_read8(a0 + 0x26u) < 0)
			d4_2 = (uint8_t)(0u - d4_2);
		d5_2 = 0x540u;
		r45 = 0x540u;
	}
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	func_014904(d4_2, d5_2, a4);
}

void func_01D540(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = 0;
	uint16_t d1 = 0;

	func_01E780(a0, &d6, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D54A(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D546(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = 0;
	uint16_t d1 = 0;

	func_01E7AC(a0, &d6, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D54A(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D54A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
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
		func_01E768(d2, d3, a0, p_d4, &d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = d1;
			func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 != 5u)
			{
				if ((uint8_t)r44 != 3u)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					func_01CCD6(a0);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
				}
				else
				{
					stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
					d6 = (uint16_t)d0;
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)(d1 - 8u);
					func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = *p_d4 & 0xFFFFu;
					if (carry == 0u || (uint8_t)r44 != 3u)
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
			}
		}
		else
			func_01D56C(a0);
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D56C(uint32_t a0)
{
	func_01F3A8(a0);
}

void func_01D5BC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 8:
			func_01CD78(a0);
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
			func_01D620(a0);
			break;
		case 4:
			func_01D62A(a0);
			break;
		case 5:
			d5 = (d5 & ~0xFFu) | (r45 & 0xFFu);
			func_01D634((uint16_t)d5, a0);
			break;
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D620(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xEu);
	func_01CCD2(a0);
}

void func_01D62A(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xFu);
	func_01CCD2(a0);
}

void func_01D634(uint16_t d5, uint32_t a0)
{
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d5);
}

void func_01D63A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D5BC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D66A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01D698((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01D6E0((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01D66A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 0xFu);
	io_write8(a0 + 0x16u, 0u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01F342(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01D698(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;

	func_01D6A0(a0);
	func_01D540(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D6A0(uint32_t a0)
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

void func_01D6E0(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;

	func_01D6A0(a0);
	func_01D546(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D6E8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D5BC(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D718(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01D794((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01D79A((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01D718(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	io_write8(a0 + 0x13u, 8u);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_01D73C(d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01D73C(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	io_write8(a0 + 0x16u, 0u);
	if (unk_104300 != 4u || unk_106032 < 0x520u || (unk_106032 < 0x680u && unk_106032 >= 0x5C0u))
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
		d6 = d2;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = (uint16_t)(d3 - 0x20u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry == 0u)
		{
			d4 = (d4 & ~0xFFu) | 0x20u;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x4C0u;
			r45 = d5 & 0xFFFFu;
			d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
		else
		{
			d4 = (d4 & ~0xFFu) | 0xCu;
			if (io_read8(a0 + 0x2Bu) != 0u)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			d5 = (d5 & ~0xFFFFu) | 0x380u;
			r45 = d5 & 0xFFFFu;
			d6 = func_020172((uint8_t)d4, (uint16_t)d5, a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_01D794(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = 0;

	func_01E780(a0, &d6, &extend);
	func_01D79E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D79A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t extend = 0;

	func_01E7AC(a0, &d6, &extend);
	func_01D79E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D79E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d2 = 0;

	func_01CAE4(a0);
	if (io_read16(a0 + 0x7Cu) == 0u)
	{
		if (io_read16(a0 + 0x7Eu) == 0u)
			io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_01E768(d2, d3, a0, p_d4, p_d5, &d6, p_a5);
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_01D7C4(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
		}
		else
			func_01D56C(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D7C4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t stack = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry && (uint8_t)r44 != 5u)
	{
		if ((uint8_t)r44 != 3u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_01CCD6(a0);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
		else
		{
			stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)(d1 - 8u);
			func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry == 0u || (uint8_t)r44 != 3u)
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
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D816(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01D5BC(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 0:
			d6 = func_01D842(d6, a0);
			break;
		case 1:
			func_01D86A(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01D842(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0, extend = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_01E7C6(a0, &d6, &carry, &extend);
	if (carry == 0u)
		io_write8(a0 + 0x13u, 9u);
	else
		io_write8(a0 + 0x13u, 0x1Bu);
	io_write8(a0 + 0x16u, 0u);
	func_01CCD6(a0);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	return d6;
}

void func_01D86A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t extend = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_01E7AC(a0, &ignored, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D86E(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01D86E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_01D894(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01D8CE(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01D910(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01D96E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_01D9A8(*p_d6, a0);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_01D9C6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_01D9EE(a0, p_d5, p_d6);
		return;
	case 6:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01DA14(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01DA6A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01D8CE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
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

void func_01D910(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_01D96E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

uint32_t func_01D9A8(uint32_t count, uint32_t a0)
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

void func_01D9C6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_01D9EE(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
	d5_2 = 0x4C0u;
	r45 = 0x4C0u;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_01DA14(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_01DA6A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
	else if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01CCC4(a0);
			break;
		case 3:
			d4 = (d4 & ~0xFF00u) | (r44 & 0xFF00u);
			func_01CD40((uint16_t)d4, a0);
			break;
		case 1:
			func_01CD42(a0);
			break;
		case 2:
			func_01CD5A(a0);
			break;
		case 4:
			func_01CD62(a0);
			break;
		case 6:
			func_01CD6C();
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
			func_01CD6E(a0);
			break;
		case 8:
			func_01CD78(a0);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DADE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01DA14(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01DA6A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01DB18(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_01DB5A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_01DB66(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		*p_d6 = func_01DB72(*p_d6, a0);
		return;
	case 4:
		func_01DB7E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_01DB8A(a0, p_d5, p_d6);
		return;
	}
}

void func_01DB18(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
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

void func_01DB5A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	func_01D6A0(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D910(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_01DB66(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_01D6A0(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01D96E(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_01DB72(uint32_t count, uint32_t a0)
{
	func_01D6A0(a0);
	return func_01D9A8(count, a0);
}

void func_01DB7E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	func_01D6A0(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_01D9C6(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DB8A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	func_01D6A0(a0);
	func_01D9EE(a0, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_01DB96(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01DBC4(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_01DC06(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		func_01DC5A(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_01DC60(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_01DCC0(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01DBC4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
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

void func_01DC06(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	if (carry == 0u || (uint8_t)r44 == 5u)
	{
		func_01CCC4(a0);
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
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_01DC5A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_01E780(a0, &ignored, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01DC64(d0, d1, d3, a0, extend, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DC60(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_01E7AC(a0, &ignored, &extend);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01DC64(d0, d1, d3, a0, extend, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DC64(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_01DCC0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01D5BC(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DCCA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01DCF2(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01DD2C(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DCF2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DD2C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01DD3A(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DD3A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_01CCC4(a0);
			break;
		case 3:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_01CCE0(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01CD42(a0);
			break;
		case 2:
			func_01CD5A(a0);
			break;
		case 4:
			func_01CD62(a0);
			break;
		case 6:
			func_01CD6C();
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
			func_01CD6E(a0);
			break;
		case 8:
			func_01CD78(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DDA0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_01DDC8(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_01DDFC(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DDC8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_01CCC4(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 0xDu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_01DDFC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d1 = 0;
	uint32_t d6_2 = 0;

	if ((io_read8(a0 + 0x116u) & 4u) == 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_01DD3A(d0, d1, d3, a0, p_d4, p_d5, &d6_2, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_01DE08(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 16:
		func_01DCC0(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_01DE36(d0, d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_01DE72(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		func_01DECC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_01DED2(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_01DE36(uint16_t d0, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d7 = func_014526(d7);
	io_write8(a0 + 0x74u, (uint16_t)((d7 & 0xF0u) + 0x80u) >> 4);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xEu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x106u, 4u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}
