/**
 *    Name:        game_25.c
 *    Description: the game's functions, part 25 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_04CD6E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04CE22(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d7_2 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7_2)
		{
		case 0:
			func_04CE76(a0);
			break;
		case 4:
			func_04CEB2(d7_2, a0, p_d0, p_d3, &d4, p_d5, &d6);
			break;
		case 8:
			func_04CEDC(a0, p_d5, &d6);
			break;
		case 12:
			func_04CF32(a0);
			break;
		case 16:
			func_04CF46(a0);
			break;
		case 20:
			func_04CF92(a0);
			break;
		case 24:
			func_04CFA2(a0);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CD8A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint16_t d2 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x26u);
	d7 = d7 & ~0x7Fu;
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write8(a0 + 0x1A6u, d7);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 2) + 0x20u);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7_2 = d1;
	func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7_2, p_a5, &carry, &extend);
	r44 = LINKED(r44, d4 & 0xFFFFu);
	if (carry == 0u)
		func_04CE22(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		switch ((uint32_t)(int8_t)r44)
		{
		case 3:
			d2 = (uint16_t)(r42 & 0xFFFFu);
			d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
			func_04BA5A(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
			break;
		case 6:
			func_04BABC(a0);
			break;
		case 1:
			func_04BABE(a0);
			break;
		case 2:
			func_04BAEC(a0);
			break;
		case 4:
			func_04BAF4(a0);
			break;
		case 5:
			func_04BB08(a0);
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
			func_04BB1C(a0);
			break;
		case 8:
			func_04BB30(a0);
			break;
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CE22(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_04CE76(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x15800u);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write32(a0 + 0x48u, 0x15854u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04CEB2(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x72u) == 0u)
	{
		if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		{
			io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) - 1u);
			func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) != 0u)
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
	}
	else
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((io_read8(a0 + 0x16u) & 4u) != 0u)
			{
				io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) - 1u);
				func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) != 0u)
					io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			}
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CEDC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	if (d7 != io_read8(a0 + 0x26u))
	{
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		if (io_read8(a0 + 0x20u) == 0x31u)
			io_write8(a0 + 0x1A6u, d7);
		io_write8(a0 + 0x13u, 0x19u);
		io_write8(a0 + 0x16u, 0u);
	}
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	else
	{
		func_0471C6(a0, &d6, &ignored, &carry);
		if (carry == 0u)
			func_04CFA2(a0);
		else
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CF32(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
}

void func_04CF46(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		func_04CFA2(a0);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x13u, 0x1Au);
	io_write8(a0 + 0x16u, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 1u);
		io_write8(a0 + 0x72u, 0x10u);
		io_write8(a0 + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04CF92(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 6u);
}

void func_04CFA2(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
}

void func_04CFAC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04CFD8(a0);
			break;
		case 1:
			func_04D00E(a0, &d0, p_d3, p_d4, p_d5, &d6);
			break;
		case 2:
			func_04D010(a0);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CFD8(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x27u, io_read8(a0 + 0x26u));
	d7 = 0x70u;
	io_write8(a0 + 0x26u, 0x70u);
	io_write8(a0 + 0xA6u, 0x70u);
	io_write8(a0 + 0x126u, 0x70u);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x13u, 0x1Bu);
	io_write8(a0 + 0x16u, 0u);
}

void func_04D00E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_04CEB2(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 12:
		func_04CF32(a0);
		break;
	case 20:
		func_04CF92(a0);
		break;
	case 24:
		func_04CFA2(a0);
		break;
	case 0:
		func_04D070(a0);
		break;
	case 8:
		func_04D0AC(a0, &d5, &d6);
		break;
	case 16:
		func_04D102(a0);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D010(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 0x2Au, 0xCu);
	t1 = io_read8(a0 + 0x27u);
	d7 = t1;
	if (t1 != 0u)
		io_write8(a0 + 0x2Au, 0xDu);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write8(a0 + 0x1A6u, d7);
}

void func_04D070(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x1581Cu);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write32(a0 + 0x48u, 0x15870u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(data_015abc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04D0AC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	if (d7 != io_read8(a0 + 0x26u))
	{
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		if (io_read8(a0 + 0x20u) == 0x31u)
			io_write8(a0 + 0x1A6u, d7);
		io_write8(a0 + 0x13u, 0x1Cu);
		io_write8(a0 + 0x16u, 0u);
	}
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	else
	{
		func_0471C6(a0, &d6, &ignored, &carry);
		if (carry == 0u)
			func_04CFA2(a0);
		else
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D102(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		func_04CFA2(a0);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x13u, 0x1Du);
	io_write8(a0 + 0x16u, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 1u);
		io_write8(a0 + 0x72u, 0x10u);
		io_write8(a0 + 0x74u, TABLE8(data_015abc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04D150(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04D17C(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d6 = func_04D1A2(d6, a0);
			break;
		case 2:
			func_04D1A4(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D17C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04CE22(a0);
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

uint32_t func_04D1A2(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 12:
		func_04CF32(a0);
		return d6;
	case 20:
		func_04CF92(a0);
		return d6;
	case 24:
		func_04CFA2(a0);
		return d6;
	case 0:
		return func_04D1E4(d6, a0);
	case 4:
		func_04D238(d7, a0);
		return d6;
	case 8:
		func_04D29E(a0);
		return d6;
	case 16:
		func_04D2AA(a0);
		return d6;
	case 28:
		func_04D2F2(a0);
		return d6;
	}
	unreachable();
}

void func_04D1A4(uint32_t a0)
{
	io_write8(a0 + 0x73u, 1u);
	io_write8(a0 + 0x75u, 0u);
}

uint32_t func_04D1E4(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	io_write32(a0 + 0x48u, 0x15838u);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write32(a0 + 0x48u, 0x1588Cu);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(data_015a1c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		io_write8(a0 + 0x74u, 1u);
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x13u, 0x1Eu);
	io_write8(a0 + 0x16u, 0u);
	return d6;
}

void func_04D238(uint32_t d7, uint32_t a0)
{
	uint8_t d7_2 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x72u) == 0u)
	{
		if ((io_read8(a0 + 0x16u) & 4u) == 0u)
			return;
		d7 = func_014526(d7);
		d7_2 = data_04d296[d7 & 7u];
		if ((io_read8(a0 + 0x26u) & 0x80u) != 0u)
			d7_2 = (uint8_t)(0u - d7_2);
		io_write8(a0 + 0x28u, d7_2);
		io_write8(a0 + 0x26u, d7_2);
		io_write8(a0 + 0xA6u, d7_2);
		io_write8(a0 + 0x126u, d7_2);
		if (io_read8(a0 + 0x20u) == 0x31u)
			io_write8(a0 + 0x1A6u, d7_2);
		io_write8(a0 + 0x13u, 0x1Fu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	else
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((io_read8(a0 + 0x16u) & 4u) == 0u)
				return;
			d7 = func_014526(d7);
			d7_2 = data_04d296[d7 & 7u];
			if ((io_read8(a0 + 0x26u) & 0x80u) != 0u)
				d7_2 = (uint8_t)(0u - d7_2);
			io_write8(a0 + 0x28u, d7_2);
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			if (io_read8(a0 + 0x20u) == 0x31u)
				io_write8(a0 + 0x1A6u, d7_2);
			io_write8(a0 + 0x13u, 0x1Fu);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			return;
		}
	}
}

void func_04D29E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04D2AA(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		func_04CFA2(a0);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 7u);
		io_write8(a0 + 0x74u, TABLE8(data_015a1c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04D2F2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, 1u);
		io_write8(a0 + 0x72u, 0u);
		io_write8(a0 + 0x13u, 0x1Eu);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_04D310(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04D338(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04D44C(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04D4C2(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04D602(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_04D6BA((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04D338(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_3 = 0;
	uint16_t d7 = 0;
	uint32_t d7_2 = 0, ignored = 0, ignored_2 = 0;

	d7 = io_read16(a0 + 0x22u);
	if (d7 == 0x15u || d7 == 0x16u)
	{
		io_write8(a0 + 0x2Au, 0x28u);
		io_write8(a0 + 0x73u, 0u);
	}
	else if (unk_104300 == 4u || (io_read8(a0 + 2u) & 0x20u) == 0u)
	{
		func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7_2 = d1;
		func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7_2, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		r46 = (r46 & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r46, 1u, extend, 8);
		d7_3 = io_read8(a0 + 0x6Fu) & 0xFu;
		if (d7_3 == 3u)
		{
			io_write8(a0 + 0x2Au, 0x22u);
			io_write8(a0 + 0x73u, 0u);
		}
		else if (d7_3 == 5u)
		{
			d7_3 = 6u;
			func_00B18C(d7_3, 0u);
			io_write8(a0 + 0x2Au, 0x24u);
			io_write8(a0 + 0x73u, 0u);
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
			d7_3 = 0x40u;
			if ((io_read8(a0 + 0x6Fu) & 0x80u) == 0u)
				d7_3 = (uint8_t)(0u - d7_3);
			io_write8(a0 + 0x26u, d7_3);
			io_write8(a0 + 0xA6u, d7_3);
			io_write8(a0 + 0x126u, d7_3);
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
					d7 = io_read16(a0 + 0x54u);
					carry = d7 < 0x18u;
					extend = carry;
					io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7 - 0x18u), 4u, extend, 16));
				}
			}
			d7_3 = 6u;
			func_00B18C(d7_3, 0u);
			io_write8(a0 + 0x13u, 0x20u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	else
	{
		io_write8(a0 + 0x2Au, 0x2Au);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_04d412(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 0x23u);
	mem_write8(a0 + 0x73u, 0u);
}

void func_04D44C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_04D4C2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, d5_2 = 0, d7_2 = 0;
	uint16_t stack = 0, saved_r44 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = 0xFFF0u;
		*p_d5 = d5;
		func_04715C(d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	if (io_read8(a0 + 0x75u) != 0u && io_read8(a0 + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16))
	{
		*p_d6 = func_04719A(*p_d6, a0);
		*p_d5 = d5;
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = 0xFFF0u;
	func_04715C(d3, d7, a0, p_d4, &d5, p_d6, p_a5);
	if (unk_104300 == 4u && (int16_t)io_read16(a0 + 0x54u) < 0x10)
	{
		io_write16(a0 + 0x54u, 0x10u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		d5 = (d5 & ~0xFFFFu) | 0x240u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
		*p_d5 = d5;
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7_2 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, 0u, p_d4, &d5, p_d6, &d7_2, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 == 0xBu || (uint8_t)r44 == 0xCu)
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		d5 = (d5 & ~0xFFFFu) | 0x240u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 >= 8u || (uint8_t)r44 == 5u)
	{
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		if (unk_104300 == 5u && unk_106032 >= 0x9E0u)
		{
			*p_d5 = d5;
			return;
		}
	}
	else if ((uint8_t)r44 != 6u)
	{
		if (io_read8(a0 + 0x75u) != 0u && (r44 & 0x400u) != 0u)
		{
			*p_d5 = d5;
			return;
		}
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		d5 = (d5 & ~0xFFFFu) | 0x240u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
		*p_d5 = d5;
		return;
	}
	io_write16(a0 + 0x78u, 0u);
	saved_r44 = r44;
	stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7_2 = 0xFFE8u;
	func_047226(d3, a0, 0u, p_d4, &d5, p_d6, &d7_2, p_a5, &carry, &extend);
	if (carry && ((uint8_t)*p_d4 == 3u || (uint8_t)*p_d4 == 6u))
	{
		*p_d4 = (int16_t)saved_r44;
		r44 = *p_d4;
		d5_2 = (int16_t)stack;
		r45 = d5_2;
		*p_d5 = d5_2;
		return;
	}
	*p_d4 = (int16_t)saved_r44;
	r44 = *p_d4;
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
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d4 &= ~0xFFu;
	d5 = (d5 & ~0xFFFFu) | 0x240u;
	r45 = d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
	*p_d5 = d5;
}

void func_04D602(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;
	uint16_t stack = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = 0xFFF0u;
	func_04715C(d3, d7, a0, p_d4, &d5, &d6, p_a5);
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
	{
		if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
		{
			d6 = (uint16_t)d0;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7_2 = palettes_00fff0_ADDRESS;
			func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry)
			{
				if ((uint8_t)r44 == 0xBu || (uint8_t)r44 == 0xCu)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
					io_write16(a0 + 0x7Au, 0u);
					io_write16(a0 + 0x78u, 0u);
					io_write16(a0 + 0x7Eu, 0u);
					io_write16(a0 + 0x7Cu, 0u);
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
						d7_2 = 0xFFE8u;
						func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
						r44 = *p_d4 & 0xFFFFu;
						if (carry == 0u || ((uint8_t)r44 != 3u && (uint8_t)r44 != 6u))
						{
							d5 = (d5 & ~0xFFFFu) | stack;
							r45 = d5 & 0xFFFFu;
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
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
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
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
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x74u, 0x3Fu);
		}
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D6BA(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = palettes_00fff0_ADDRESS;
	func_0470E8(d3, a0, p_d4, p_d5, &d6, &d7, &ignored);
	d6 = r46 & ~0xFFFFu;
	r41 = (r41 & ~0xFFFFu) | 0xFFF0u;
	*p_d6 = d6;
	func_04D6C8(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
}

void func_04D6C8(uint16_t d0, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	d6 = LINKED(d6, data_04d71c[(uint16_t)d6 / 2u]);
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

void func_04D724(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04D74C(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04D796(d0, d1, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_04D7D2(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_04D7F8(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04D816(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04D74C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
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
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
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
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D796(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint8_t sr_system, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_047226(d3, a0, sr_system, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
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

void func_04D7D2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	io_write8(a0 + 0x13u, 0x22u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0x20u;
	func_00B18C(d7, 0u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047064(d0, d1, d3, a0, 0u, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04D7F8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_04D816(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	*p_d6 = r46 & ~0xFFFFu;
	func_04D6C8(d0, d3, a0, 0u, p_d4, p_d5, p_d6, p_a5);
}

void unreached_04d824(uint8_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint8_t sr_system)
{
	switch ((uint32_t)(int8_t)mem_read8(a0 + 0x73u))
	{
	case 0:
		func_04D84C(d0, d3, d4, d5, a0, sr_system);
		return;
	case 1:
		func_04D852(d0, d3, d4, d5, a0, sr_system);
		return;
	case 2:
		func_04D858(d0, d3, d4, d5, a0);
		return;
	case 3:
		func_04D880(a0);
		return;
	case 4:
		func_04D894(d0, d3, d4, d5, d6, a0, sr_system);
		return;
	}
}

void func_04D84C(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04D74C(d0, d1, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
}

void func_04D852(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04D796(d0, d1, d3, a0, sr_system, &d4, &d5, &ignored, &ignored_2);
}

void func_04D858(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, &d4, &d5, &ignored, &ignored_2, &ignored_3);
	mem_write8(a0 + 0x13u, 0x23u);
	mem_write8(a0 + 0x16u, 0u);
	mem_write8(a0 + 0x73u, mem_read8(a0 + 0x73u) + 1u);
	mem_write8(a0 + 6u, 2u);
	mem_write8(a0 + 0x86u, 2u);
	mem_write8(a0 + 0x106u, 2u);
}

void func_04D880(uint32_t a0)
{
	if ((mem_read8(a0 + 0x16u) & 4u) != 0u)
	{
		mem_write8(a0 + 0x73u, mem_read8(a0 + 0x73u) + 1u);
		mem_write16(a0 + 0x74u, 0x3Fu);
	}
}

void func_04D894(uint8_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0, uint8_t sr_system)
{
	uint32_t ignored = 0;

	func_04D6C8(d0, d3, a0, sr_system, &d4, &d5, &d6, &ignored);
}

void func_04D89A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04D8C2(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04D936(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04D97C(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_04DA84(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_04DA8A((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04D8C2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_04D936(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_04D97C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, d5_2 = 0, d7_2 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = 0xFFF0u;
		*p_d5 = d5;
		func_04715C(d3, d7, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	if (io_read8(a0 + 0x75u) != 0u && io_read8(a0 + 0x74u) <= (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16))
	{
		*p_d6 = func_04719A(*p_d6, a0);
		*p_d5 = d5;
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = 0xFFF0u;
	func_04715C(d3, d7, a0, p_d4, &d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7_2 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, 0u, p_d4, &d5, p_d6, &d7_2, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 == 0xBu || (uint8_t)r44 == 0xCu)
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		d5 = (d5 & ~0xFFFFu) | 0x240u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 >= 8u || (uint8_t)r44 == 5u)
	{
		*p_d5 = d5;
		return;
	}
	if ((uint8_t)r44 == 3u || (uint8_t)r44 == 6u)
	{
		io_write16(a0 + 0x78u, 0u);
		saved_r44 = r44;
		stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7_2 = 0xFFE8u;
		func_047226(d3, a0, 0u, p_d4, &d5, p_d6, &d7_2, p_a5, &carry, &extend);
		if (carry && ((uint8_t)*p_d4 == 3u || (uint8_t)*p_d4 == 6u))
		{
			*p_d4 = (int16_t)saved_r44;
			r44 = *p_d4;
			d5_2 = (int16_t)stack;
			r45 = d5_2;
			*p_d5 = d5_2;
			return;
		}
		*p_d4 = (int16_t)saved_r44;
		r44 = *p_d4;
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
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d4 &= ~0xFFu;
		d5 = (d5 & ~0xFFFFu) | 0x240u;
		r45 = d5 & 0xFFFFu;
		a4 = a0;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
		*p_d5 = d5;
		return;
	}
	if (io_read8(a0 + 0x75u) != 0u && (r44 & 0x400u) != 0u)
	{
		*p_d5 = d5;
		return;
	}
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
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d4 &= ~0xFFu;
	d5 = (d5 & ~0xFFFFu) | 0x240u;
	r45 = d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
	*p_d5 = d5;
}

void func_04DA84(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_04D602(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04DA8A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	func_04D6BA(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_04DA90(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	d7 = 0u;
	a6 = unk_106000_ADDRESS;
	count = 0x1FFu;
	do
	{
		mem_write32(a6, d7);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	func_0024BA(&ignored, &ignored_2);
	func_04DB9A();
	func_04DAC8();
	unk_1060AD = 0u;
	unk_10619C = 0u;
	unk_106043 = 0u;
	unk_106042 = 0u;
}

void func_04DAC8(void)
{
	switch ((uint32_t)(int8_t)unk_104300)
	{
	case 1:
		func_04DAFE();
		return;
	case 0:
	case 2:
	case 3:
	case 5:
	case 6:
	case 7:
		func_04DB4A();
		return;
	case 4:
		func_04DB4C();
		return;
	}
}

void func_04DAFE(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612A = 0x10u;
	unk_10612C = 8u;
	unk_106121 = 9u;
	unk_106163 = 2u;
	func_04DB4A();
}

void func_04DB4A(void)
{
}

void func_04DB4C(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612E = 0x10u;
	unk_106130 = 8u;
	unk_106121 = 0xDu;
	unk_106163 = 2u;
}

void func_04DB9A(void)
{
	uint32_t a6 = 0;

	a6 = TABLE32(area_records, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2));
	unk_106008 = mem_read8(a6);
	a6++;
	unk_10600C = mem_read8(a6);
	a6++;
	unk_10600A = mem_read16(a6);
	a6 += 2u;
	unk_10600E = mem_read16(a6);
	a6 += 2u;
	unk_106010 = (unk_106010 & 0xFFu) | ((mem_read8(a6) & 0xFFu) << 8u);
	a6++;
	unk_106009 = mem_read8(a6);
	unk_106196 = unk_106009;
	a6++;
	unk_106044 = mem_read16(a6);
	a6 += 2u;
	unk_10608A = mem_read32(a6);
	a6 += 4u;
	unk_10608E = mem_read32(a6);
	a6 += 4u;
	unk_10603A = mem_read32(a6);
	a6 += 4u;
	unk_10603E = mem_read32(a6);
	a6 += 4u;
	unk_106092 = mem_read32(a6);
	a6 += 4u;
	unk_106096 = mem_read32(a6);
	a6 += 4u;
	unk_10604C = mem_read32(a6);
	a6 += 4u;
	unk_106050 = mem_read32(a6);
	a6 += 4u;
	unk_106082 = mem_read32(a6);
	a6 += 4u;
	unk_106086 = mem_read32(a6);
	a6 += 4u;
	unk_106012 = (unk_106012 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106016 = (unk_106016 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_106186 = (unk_106186 & 0xFFFFu) | (((uint16_t)(unk_106016 >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601E = (unk_10601E & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	unk_10618A = (unk_10618A & 0xFFFFu) | (((uint16_t)(unk_10601E >> 16u) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_1060A2 = mem_read32(a6);
	a6 += 4u;
	unk_1060AE = mem_read32(a6);
	a6 += 4u;
	unk_1060A6 = mem_read32(a6);
	a6 += 4u;
	unk_1060B2 = mem_read32(a6);
	a6 += 4u;
	unk_106032 = mem_read16(a6);
	a6 += 2u;
	unk_106036 = (unk_106036 & 0xFFFFu) | ((mem_read16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	io_write8(PRIORITY_5C0709, mem_read8(a6));
	a6++;
	io_write8(PRIORITY_5C0707, mem_read8(a6));
	a6++;
	io_write8(TILES_603B00, mem_read8(a6));
	a6++;
	io_write8(TILES_603E00, mem_read8(a6));
	a6++;
	unk_1060F8 = mem_read8(a6);
	a6++;
	unk_1060F9 = mem_read8(a6);
	a6++;
	unk_1060FA = mem_read8(a6);
	a6++;
	unk_1060FB = mem_read8(a6);
	a6++;
	unk_1060FC = mem_read8(a6);
	a6++;
	unk_1060FD = mem_read8(a6);
	a6++;
	unk_1060FE = mem_read8(a6);
	a6++;
	unk_1060FF = mem_read8(a6);
	a6++;
	unk_10610C = mem_read32(a6);
	a6 += 4u;
	unk_106110 = mem_read32(a6);
	a6 += 4u;
	unk_1060EE = mem_read32(a6);
	a6 += 4u;
	unk_1060F2 = mem_read32(a6);
	a6 += 4u;
	unk_1060E6 = mem_read32(a6);
	unk_1060EA = mem_read32(a6 + 4u);
}

void func_04DCDC(void)
{
	unk_106043 = 1u;
	switch ((uint32_t)(int8_t)unk_106042)
	{
	case 0:
		func_04DD02();
		return;
	case 1:
		func_04DDE8();
		return;
	}
}

void func_04DD02(void)
{
	uint16_t d7 = 0;
	uint32_t d1 = 0, d2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	unk_106004 = 0u;
	unk_106006 = 0u;
	unk_104302 = 0u;
	unk_1060AC = 1u;
	unk_10609A = unk_106012;
	unk_10609E = unk_10601A;
	unk_1060AB = unk_106008;
	unk_106008 = (unk_106008 | 0x11u) & 0x7Fu;
	d1 = 0x40000u;
	unk_1060AA = 0x58u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 1u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_106012 += d2;
	unk_106012 &= ~0x1FFFFFu;
	unk_1040F8 = d1;
	d1 = 0x40000u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 4u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_10601A += d2;
	unk_10601A &= ~0x1FFFFFu;
	unk_104100 = d1;
	if (unk_104300 == 4u)
		unk_10601A = 0u;
	d7 = 0x1300u;
	func_002666(d7);
	unk_106042++;
}

void func_04DDE8(void)
{
	if (unk_1060AC == 0u)
		unk_106043 = 0u;
}

void func_04DDF8(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint32_t a3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	func_05CB96(p_d2, p_d3, p_d5, p_a5);
	func_05CBBA(p_d2, p_d3, p_d5, p_a5);
	func_05CCA4(p_d2, p_d3, p_d5, p_a5);
	func_04DF12(p_d2, p_d3, p_d4, p_d5);
	func_04E0C2(p_d2, p_d3, p_d4, p_d5);
	func_04E438(&ignored, &ignored_2, p_d2, p_d3, p_d4, p_d5, &ignored_3, p_a5, &ignored_4);
	func_04E6A6(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &ignored_3, p_a5, &ignored_4);
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106009 = unk_106196;
	unk_104302 = unk_106197;
	unk_1060AD = unk_10619C;
	a3 = unk_106118_ADDRESS;
	*p_d0 = (*p_d0 & ~0xFFu) | unk_106198;
	r41 = (r41 & ~0xFFu) | unk_10619A;
	func_04E1DC((uint8_t)*p_d0, a3, p_d5, p_a5);
	unk_106198 = 0u;
	a3 = unk_106119_ADDRESS;
	*p_d0 = (*p_d0 & ~0xFFu) | unk_106199;
	r41 = (r41 & ~0xFFu) | unk_10619B;
	func_04E1DC((uint8_t)*p_d0, a3, p_d5, p_a5);
	unk_106199 = 0u;
	if (unk_106104 == 0u || (int8_t)unk_106104 < 0)
	{
		return;
	}
	if (unk_10611F != 0u)
	{
		t1 = unk_10611F;
		unk_10611F = t1 - 1u;
		if (t1 != 1u)
		{
			return;
		}
	}
	if (unk_106120 == 0u)
	{
		unk_10611F = 0x10u;
		d7 = 0xDu;
		func_00B18C(d7, ignored_4);
		return;
	}
	unk_10611F = 0x18u;
	*p_d0 = (*p_d0 & ~0xFFu) | unk_106156;
	*p_d0 = (*p_d0 & ~0xFFu) | (uint8_t)(*p_d0 + 1u);
	unk_106156 = *p_d0;
	if ((uint8_t)*p_d0 < 2u)
	{
		if (unk_1060AD != 0u)
		{
			d7 = 0x5Eu;
			func_00B18C(d7, ignored_4);
			return;
		}
		d7 = 0xEu;
		func_00B18C(d7, ignored_4);
		return;
	}
	if ((uint8_t)*p_d0 == 2u)
	{
		return;
	}
	unk_106156 = 0u;
	if (unk_1060AD != 0u)
	{
		d7 = 0x5Eu;
		func_00B18C(d7, ignored_4);
		return;
	}
	d7 = 0xEu;
	func_00B18C(d7, ignored_4);
}

void func_04DF12(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3_2 = 0, d4_2 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	func_04E04E();
	unk_10618E = 0u;
	unk_106192 = 0u;
	if ((unk_106008 & 8u) == 0u)
	{
		func_04E658(&d1, &d6, &d7);
		r46 = d6 & ~0xFFFFu;
		if (d1 == 0u)
		{
			t1 = (d6 & 0xFFFFu) | r46;
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		d2 = AT32(unk_106032, -2) + d1;
		AT32(unk_106032, -2) = d2;
		*p_d5 = d1;
		d4_2 = unk_106044;
		d4_2 = (d4_2 << 16) | (d4_2 >> 16);
		t2 = d2;
		d3_2 = t2 - d4_2;
		if ((int32_t)d4_2 <= (int32_t)t2)
		{
			AT32(unk_106032, -2) = d4_2;
			unk_10619C = 1u;
			unk_106197 &= 0x7Fu;
			d1 -= d3_2;
			r42 = d2 & 0xFF00u;
			func_04DFF8(d1, (uint8_t)d7, &d3, p_d4);
		}
		else
		{
			a1 = unk_10608A;
			d3_2 = mem_read16(a1);
			a1 += 2u;
			if (d3_2 == 0xFFFFu)
			{
				r42 = d2 & 0xFF00u;
				r49 = a1;
				func_04DFF8(d1, (uint8_t)d7, &d3, p_d4);
			}
			else
			{
				d3_2 = (d3_2 << 16) | (d3_2 >> 16);
				t3 = d2;
				t4 = t3 - d3_2;
				zero = t4 == 0u;
				d2 = t4;
				if (t3 < d3_2)
				{
					r42 = d2 & 0xFF00u;
					r49 = a1;
					func_04DFF8(d1, (uint8_t)d7, &d3, p_d4);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_1040F8 || mem_read32(a1 + 4u) != unk_1040FC))
					{
						AT32(unk_106032, -2) = d3_2;
						d1 -= d2;
					}
					func_04DFF8(d1, (uint8_t)d7, &ignored, p_d4);
					unk_1060A2 = mem_read32(a1);
					a1 += 4u;
					d3 = mem_read32(a1);
					unk_1060AE = d3;
					a1 += 4u;
					d3 = (d3 & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~3u;
					unk_106196 |= d3;
					a1++;
					d3 = (d3 & ~0xFFu) | mem_read8(a1);
					unk_106197 = d3;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106198 = mem_read8(a1);
					unk_10619A = d1_2;
					a1++;
					unk_10608A = a1;
					r42 = d2 & 0xFF00u;
					r43 = d3 & 0xFF00u;
					r49 = a1;
				}
			}
		}
	}
	*p_d2 = d2;
	*p_d3 = d3;
}

void func_04DFF8(uint32_t d1, uint8_t d7, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if (d7 == 0u)
	{
		d3 = unk_1040F8;
		d4 = unk_1040FC;
		func_04E042(d1, &d3, &d4);
	}
	else
	{
		t1 = unk_1040F8;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_1040F8 >= 0)
				d3 = d1;
			else
				d3 = 0u - d1;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = d1;
			else
				d4 = 0u - d1;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_10618E = d3;
	unk_106192 = d4;
	r43 = d3 & 0xFF00u;
	r44 = d4 & 0xFFFFu;
	*p_d3 = d3;
	*p_d4 = d4;
}

void func_04E042(uint32_t d1, uint32_t *p_d3, uint32_t *p_d4)
{
	d1 = d1 >> 8;
	*p_d3 = (uint32_t)(int16_t)(*p_d3 >> 8) * (int16_t)d1;
	*p_d4 = (uint32_t)(int16_t)(*p_d4 >> 8) * (int16_t)d1;
}

void func_04E04E(void)
{
	if ((unk_106118 & 0x40u) != 0u && unk_105856 != 0u)
	{
		unk_1040F8 = pose_008000_ADDRESS;
		unk_1060A2 = pose_008000_ADDRESS;
		unk_1040FC = 0xFFFF8000u;
		unk_1060AE = 0xFFFF8000u;
		unk_104100 = func_001000_ADDRESS;
		unk_1060A6 = func_001000_ADDRESS;
		unk_104104 = 0xFFFFF000u;
		unk_1060B2 = 0xFFFFF000u;
		unk_106118 &= 0xBFu;
		unk_106008 |= 0x11u;
	}
}

void func_04E0C2(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t zero = 0;
	uint8_t d1_2 = 0;
	uint32_t a1 = 0, d1 = 0, d3_2 = 0, d4_2 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	unk_106190 = 0u;
	unk_106194 = 0u;
	if ((unk_106008 & 0x80u) == 0u)
	{
		func_04E820(&d1, &d6, &d7);
		r46 = d6 & ~0xFFFFu;
		if (d1 == 0u)
		{
			t1 = (d6 & 0xFFFFu) | r46;
			d1 = t1;
			if ((int32_t)t1 < 0)
				d1 = 0u - d1;
		}
		else if ((int32_t)d1 < 0)
			d1 = 0u - d1;
		d2 = unk_106036 + d1;
		*p_d5 = d1;
		unk_106036 = d2;
		d4_2 = unk_106044;
		d4_2 = (d4_2 << 16) | (d4_2 >> 16);
		t2 = d2;
		d3_2 = t2 - d4_2;
		if ((int32_t)d4_2 <= (int32_t)t2)
		{
			unk_106036 = d4_2;
			d1 -= d3_2;
			r42 = d2 & 0xFF00u;
			func_04E190(d1, (uint8_t)d7, &d3, p_d4);
		}
		else
		{
			a1 = unk_10608E;
			d3_2 = mem_read16(a1);
			a1 += 2u;
			if (d3_2 == 0xFFFFu)
			{
				r42 = d2 & 0xFF00u;
				r49 = a1;
				func_04E190(d1, (uint8_t)d7, &d3, p_d4);
			}
			else
			{
				d3_2 = (d3_2 << 16) | (d3_2 >> 16);
				t3 = d2;
				t4 = t3 - d3_2;
				zero = t4 == 0u;
				d2 = t4;
				if (t3 < d3_2)
				{
					r42 = d2 & 0xFF00u;
					r49 = a1;
					func_04E190(d1, (uint8_t)d7, &d3, p_d4);
				}
				else
				{
					if (zero == 0u && (mem_read32(a1) != unk_104100 || mem_read32(a1 + 4u) != unk_104104))
					{
						unk_106036 = d3_2;
						d1 -= d2;
					}
					func_04E190(d1, (uint8_t)d7, &ignored, p_d4);
					unk_1060A6 = mem_read32(a1);
					a1 += 4u;
					d3 = mem_read32(a1);
					unk_1060B2 = d3;
					a1 += 4u;
					d3 = (d3 & ~0xFFu) | mem_read8(a1);
					unk_106196 &= ~0xCu;
					unk_106196 |= d3;
					a1++;
					d3 = (d3 & ~0xFFu) | mem_read8(a1);
					unk_106197 |= d3;
					a1++;
					d1_2 = mem_read8(a1);
					a1++;
					unk_106199 = mem_read8(a1);
					unk_10619B = d1_2;
					a1++;
					unk_10608E = a1;
					r42 = d2 & 0xFF00u;
					r43 = d3 & 0xFF00u;
					r49 = a1;
				}
			}
		}
	}
	*p_d2 = d2;
	*p_d3 = d3;
}

void func_04E190(uint32_t d1, uint8_t d7, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d3 = 0, d4 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((uint8_t)d7 == 0u)
	{
		d3 = unk_104100;
		d4 = unk_104104;
		func_04E042(d1, &d3, &d4);
	}
	else
	{
		t1 = unk_104100;
		d3 = t1;
		if (t1 != 0u)
		{
			if ((int32_t)unk_104100 >= 0)
				d3 = d1;
			else
				d3 = 0u - d1;
		}
		t2 = unk_1040FC;
		d4 = t2;
		if (t2 != 0u)
		{
			if ((int32_t)unk_1040FC >= 0)
				d4 = d1;
			else
				d4 = 0u - d1;
		}
	}
	d3 = d3 >> 8;
	d4 = d4 >> 8;
	unk_106190 = d3;
	unk_106194 = d4;
	r43 = d3 & 0xFF00u;
	r44 = d4 & 0xFFFFu;
	*p_d3 = d3;
	*p_d4 = d4;
}

void func_04E1DC(uint8_t d0, uint32_t a3, uint32_t *p_d5, uint32_t *p_a5)
{
	uint8_t d1 = 0;
	uint16_t d0_2 = 0;
	uint32_t a2 = 0;
	uint16_t t1 = 0;

	t1 = d0 & 0xFFu;
	d0_2 = t1;
	if (t1 == 0u || d0_2 >= 0x18u)
		func_04E2EE();
	else
	{
		a2 = code_table_04e1fa[d0_2 & 0x3FFFu];
		r50 = a2;
		switch (a2)
		{
		case func_04E25A_ADDRESS:
			func_04E25A();
			break;
		case func_04E278_ADDRESS:
			func_04E278();
			break;
		case func_04E280_ADDRESS:
			func_04E280();
			break;
		case func_04E292_ADDRESS:
			func_04E292(a3);
			break;
		case func_04E2B4_ADDRESS:
			d1 = (uint8_t)(r41 & 0xFFu);
			func_04E2B4(d1, a3);
			break;
		case func_04E2EE_ADDRESS:
			func_04E2EE();
			return;
		case func_04E2F0_ADDRESS:
			func_04E2F0();
			break;
		case func_04E302_ADDRESS:
			func_04E302();
			break;
		case func_04E30C_ADDRESS:
			func_04E30C();
			break;
		case func_04E316_ADDRESS:
			func_04E316();
			break;
		case func_04E33C_ADDRESS:
			func_04E33C();
			break;
		case func_04E346_ADDRESS:
			func_04E346();
			break;
		case func_04E350_ADDRESS:
			func_04E350();
			break;
		case func_04E362_ADDRESS:
			func_04E362();
			break;
		case func_04E374_ADDRESS:
			func_04E374();
			break;
		case func_04E37E_ADDRESS:
			func_04E37E();
			break;
		case func_04E388_ADDRESS:
			func_04E388(p_d5, p_a5);
			break;
		case func_04E3A0_ADDRESS:
			func_04E3A0();
			break;
		case func_04E3AA_ADDRESS:
			func_04E3AA();
			break;
		case func_04E3B4_ADDRESS:
			func_04E3B4();
			break;
		case func_04E3C6_ADDRESS:
			func_04E3C6();
			break;
		case func_04E3D8_ADDRESS:
			func_04E3D8();
			break;
		case func_04E3E2_ADDRESS:
			func_04E3E2();
			break;
		case func_04F5AE_ADDRESS:
			func_04F5AE();
			break;
		}
	}
}

void func_04E25A(void)
{
	unk_104100 = 0xFFFF8000u;
	unk_1060A6 = 0xFFFF8000u;
	unk_106104 = 1u;
}

void func_04E278(void)
{
	unk_106104 = 0u;
}

void func_04E280(void)
{
	unk_106104 = 0x81u;
	unk_106119 |= 2u;
}

void func_04E292(uint32_t a3)
{
	uint8_t d1 = 0;

	if ((mem_read8(a3) & 1u) != 0u)
	{
		func_04E2EE();
		return;
	}
	unk_106104 = 1u;
	unk_106009 |= 4u;
	unk_106196 |= 4u;
	d1 = 3u;
	func_04E2B4(d1, a3);
}

void func_04E2B4(uint8_t d1, uint32_t a3)
{
	uint16_t d0 = 0, d2 = 0;
	uint32_t a2 = 0;
	uint8_t t1 = 0;

	d0 = (uint16_t)((d1 & 0xFEu) << 1);
	a2 = data_04e430_ADDRESS;
	d2 = data_04e430[d0 / 2u];
	d0 = rom_04E432[d0 / 2u];
	t1 = d1 & 1u;
	r41 = t1;
	if (t1 != 0u)
	{
		unk_106116 = d2;
		unk_10611C = d0;
	}
	else
	{
		unk_106114 = d2;
		unk_10611A = d0;
	}
	mem_write8(a3, mem_read8(a3) | 1u);
	r40 = d0 & 0xFF00u;
	r42 = d2;
	r50 = a2;
	func_04E2EE();
}

void func_04E2EE(void)
{
}

void func_04E2F0(void)
{
	unk_1060AD = 1u;
	unk_10619C = 1u;
}

void func_04E302(void)
{
	unk_10611E = 1u;
}

void func_04E30C(void)
{
	unk_106120 = 1u;
}

void func_04E316(void)
{
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	unk_106118 &= ~4u;
}

void func_04E33C(void)
{
	unk_10611E |= 0x80u;
}

void func_04E346(void)
{
	unk_104318 = 1u;
}

void func_04E350(void)
{
	unk_106118 |= 0x80u;
	unk_106119 |= 0x80u;
}

void func_04E362(void)
{
	unk_106118 &= 0x7Fu;
	unk_106119 &= 0x80u;
}

void func_04E374(void)
{
	unk_106118 |= 0x40u;
}

void func_04E37E(void)
{
	unk_106008 &= 0xEEu;
}

void func_04E388(uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	a6 = colour_cycles_011c56_ADDRESS;
	*p_a5 = func_00CE6A(a6);
	a6 = palette_record_0107b8_ADDRESS;
	func_00D04E(a6, p_d5, &ignored, p_a5);
}

void func_04E3A0(void)
{
	unk_106118 |= 8u;
}

void func_04E3AA(void)
{
	unk_106118 &= ~8u;
}

void func_04E3B4(void)
{
	unk_106119 |= 0x20u;
	unk_106008 |= 0x11u;
}

void func_04E3C6(void)
{
	unk_106119 &= 0xDFu;
	unk_106008 &= 0xEEu;
}

void func_04E3D8(void)
{
	unk_106119 |= 0x10u;
}

void func_04E3E2(void)
{
	unk_106119 &= 0xEFu;
}

void func_04E3EC(void)
{
	uint8_t d7 = 0;

	unk_10619D = 0x80u;
	unk_106184 = 1u;
	d7 = 0x54u;
	func_00B18C(d7, 0u);
}

void func_04E422(void)
{
	unk_10619D = 0u;
	unk_106184 = 0u;
}

void func_04E438(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, d1 = 0;
	uint32_t t1 = 0, t2 = 0;

	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	if (unk_1060AD != 0u)
		func_04E566(&d0_2, &d1, p_a6);
	else
	{
		d6 = (uint32_t)(int16_t)unk_106192 << 8;
		r46 = d6;
		unk_106012 += (uint32_t)(int16_t)unk_10618E << 8;
		unk_106186 += d6;
		if ((unk_106118 & 4u) != 0u)
		{
			d1 = unk_1040F8;
			d0 = unk_10612A;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				func_001ED4();
			unk_106122 += d1;
			d1 = unk_1040F8;
			d0 = unk_10612C;
			d1 = d0 == 0u ? d1 : m68k_divu(d1, d0);
			if (d0 == 0u)
				func_001ED4();
			unk_106164 += d1;
		}
		if ((unk_106118 & 1u) != 0u)
		{
			t1 = (int16_t)unk_106114;
			d0_2 = t1;
			if ((int32_t)t1 < 0)
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				t2 = unk_1040F8;
				d0_2 = t2;
				if ((int32_t)t2 < 0 || (uint16_t)(d0_2 >> 8) <= unk_10611A)
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
			else
			{
				d0_2 = d0_2 << 8;
				unk_1040F8 += d0_2;
				unk_1060A2 += d0_2;
				if (unk_10611A <= (uint16_t)(unk_1040F8 >> 8))
				{
					d0_2 = (uint32_t)(int16_t)unk_10611A << 8;
					unk_1040F8 = d0_2;
					unk_1060A2 = d0_2;
					unk_106114 = 0u;
					unk_106118 &= ~1u;
				}
			}
		}
		unk_106016 = unk_106186;
		func_04F21A(p_d2, p_d3, p_d4, p_d5, &d6, p_a5, p_a6);
		func_04E530(&d0_2, &d1, p_a6);
	}
	*p_d0 = d0_2;
	*p_d1 = d1;
	*p_d6 = d6;
}

void func_04E530(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6)
{
	AT32(unk_1040C8, -3) = unk_106012 - 0x15A0000u;
	unk_106132 = unk_106122 - 0x15A0000u;
	unk_10616C = unk_106164 - 0x15A0000u;
	func_04E566(p_d0, p_d1, p_a6);
}

void func_04E566(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6)
{
	uint32_t d0 = 0, d1 = 0;

	unk_106016 = unk_106186;
	*p_a6 = func_04E5A2(*p_a6);
	d1 = unk_106016;
	unk_10614A += (uint16_t)unk_106150;
	d0 = AT32(unk_10614A, -2);
	d1 += d0;
	unk_106016 = d1;
	d1 = 0u - (d1 + 0x80000u);
	unk_1040CC = d1;
	r40 = d0 & 0xFFFFu;
	*p_d0 = d0;
	*p_d1 = d1;
}

uint32_t func_04E5A2(uint32_t a6)
{
	uint32_t a6_2 = 0;
	uint8_t t1 = 0;

	if (unk_10619D != 0u && (int8_t)unk_10619D >= 0)
	{
		t1 = unk_10619D;
		unk_10619D = t1 - 1u;
		if (t1 == 1u)
		{
			func_04E422();
			return a6;
		}
	}
	a6_2 = code_table_04e5ce[unk_106184];
	switch (a6_2)
	{
	case func_04E5DE_ADDRESS:
		func_04E5DE();
		return a6_2;
	case func_04E5F8_ADDRESS:
		func_04E5F8();
		return a6_2;
	case func_04E608_ADDRESS:
		func_04E608();
		return a6_2;
	case func_04E630_ADDRESS:
		func_04E630();
		return a6_2;
	}
	unreachable();
}

void func_04E5DE(void)
{
	AT32(unk_10614A, -2) = 0u;
	unk_106150 = 0u;
	unk_10614E = 0u;
	unk_106154 = 0u;
}

void func_04E5F8(void)
{
	unk_106162 = 2u;
	unk_106184++;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
	unk_106154 = 1u;
}

void func_04E608(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_106162 = 4u;
	unk_106150 = (unk_106150 & 0xFFFF0000u) | 0xFFFFu;
	unk_106154 = 0xFFFFu;
	unk_106184++;
}

void func_04E630(void)
{
	uint8_t t1 = 0;

	t1 = unk_106162;
	unk_106162 = t1 - 1u;
	if (t1 == 1u)
	{
		unk_106162 = 4u;
		unk_106184--;
		unk_106150 = (unk_106150 & 0xFFFF0000u) | 0x1u;
		unk_106154 = 1u;
	}
}

void func_04E658(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d3 = 0, d4 = 0, d7 = 0;

	d7 = 0u;
	if (unk_1060AD != 0u)
	{
		*p_d1 = 0u;
		*p_d6 = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 1u) != 0u)
	{
		d7 = (uint8_t)(d7 + 1u);
		*p_d1 = unk_1040F8;
		*p_d6 = unk_1040FC;
	}
	else
	{
		d3 = unk_1040F8;
		d4 = unk_1040FC;
		func_04E8C0(d3, d4, p_d1, p_d6);
	}
	*p_d7 = d7;
}

void func_04E6A6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d0 = 0;
	uint32_t d0_2 = 0, ignored = 0;
	uint32_t t1 = 0;

	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	if (unk_104300 == 4u)
	{
		func_04E8B0(p_d1, p_d6, &ignored);
		r46 = (r46 & 0xFFFFu) | (*p_d6 & ~0xFFFFu);
	}
	else
	{
		if (unk_106104 == 0u && unk_1060AD != 0u)
		{
			*p_d0 = d0_2;
			func_04E7E6(p_d0, p_d1);
			return;
		}
		*p_d1 = (uint32_t)(int16_t)unk_106190 << 8;
		*p_d6 = (uint32_t)(int16_t)unk_106194 << 8;
		r46 = *p_d6;
	}
	unk_10601A += *p_d1;
	unk_10618A += (*p_d6 & 0xFFFFu) | (r46 & ~0xFFFFu);
	if ((unk_106119 & 4u) != 0u)
	{
		*p_d1 = unk_104100;
		d0 = unk_10612E;
		*p_d1 = d0 == 0u ? *p_d1 : m68k_divu(*p_d1, d0);
		if (d0 == 0u)
			func_001ED4();
		unk_106126 += *p_d1;
		*p_d1 = unk_104100;
		d0 = unk_106130;
		*p_d1 = d0 == 0u ? *p_d1 : m68k_divu(*p_d1, d0);
		if (d0 == 0u)
			func_001ED4();
		unk_106168 += *p_d1;
	}
	if ((unk_106119 & 1u) == 0u)
	{
		unk_10601E = unk_10618A;
		func_04F222(p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		*p_d0 = d0_2;
		func_04E7B0(p_d0, p_d1);
		return;
	}
	t1 = (int16_t)unk_106116;
	d0_2 = t1;
	if ((int32_t)t1 < 0)
	{
		d0_2 = d0_2 << 8;
		unk_104100 += d0_2;
		unk_1060A6 += d0_2;
		if ((int16_t)unk_10611C < (int16_t)(unk_104100 >> 8))
		{
			unk_10601E = unk_10618A;
			func_04F222(p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
			*p_d0 = d0_2;
			func_04E7B0(p_d0, p_d1);
			return;
		}
		d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
		unk_104100 = d0_2;
		unk_1060A6 = d0_2;
		unk_106119 &= ~1u;
		unk_10601E = unk_10618A;
		func_04F222(p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		*p_d0 = d0_2;
		func_04E7B0(p_d0, p_d1);
		return;
	}
	d0_2 = d0_2 << 8;
	unk_104100 += d0_2;
	unk_1060A6 += d0_2;
	if ((uint16_t)(unk_104100 >> 8) < unk_10611C)
	{
		unk_10601E = unk_10618A;
		func_04F222(p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		*p_d0 = d0_2;
		func_04E7B0(p_d0, p_d1);
		return;
	}
	d0_2 = (uint32_t)(int16_t)unk_10611C << 8;
	unk_104100 = d0_2;
	unk_1060A6 = d0_2;
	unk_106119 &= ~1u;
	unk_10601E = unk_10618A;
	func_04F222(p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
	*p_d0 = d0_2;
	func_04E7B0(p_d0, p_d1);
}

void func_04E7B0(uint32_t *p_d0, uint32_t *p_d1)
{
	unk_1040D0 = unk_10601A - 0x15A0000u;
	unk_10613E = unk_106126 - 0x15A0000u;
	unk_106178 = unk_106168 - 0x15A0000u;
	func_04E7E6(p_d0, p_d1);
}

void func_04E7E6(uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t d0 = 0, d1 = 0;

	unk_10601E = unk_10618A;
	d1 = unk_10601E;
	unk_10614E += unk_106154;
	d0 = (((uint32_t)unk_10614E << 16u) | (unk_106150 >> 16u));
	d1 += d0;
	unk_10601E = d1;
	d1 = 0u - (d1 + 0x80000u);
	unk_1040D4 = d1;
	r40 = d0 & 0xFFFFu;
	r41 = d1 & 0xFF00u;
	*p_d0 = d0;
	*p_d1 = d1;
}

void func_04E820(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d3 = 0, d4 = 0;

	*p_d7 = 0u;
	if (unk_106104 != 0u)
	{
		if ((unk_106119 & 2u) != 0u)
		{
			unk_104100 = unk_1040F8;
			unk_1060A6 = unk_1060A2;
			unk_104104 = unk_1040FC;
			unk_1060B2 = unk_1060AE;
		}
		if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
			func_04E8B0(p_d1, p_d6, p_d7);
		else if (unk_104300 == 5u)
		{
			d3 = unk_1040F8;
			d4 = unk_1040FC;
			func_04E8C0(d3, d4, p_d1, p_d6);
		}
		else
		{
			d3 = unk_104100;
			d4 = unk_104104;
			func_04E8C0(d3, d4, p_d1, p_d6);
		}
	}
	else if (unk_1060AD != 0u)
	{
		*p_d1 = 0u;
		*p_d6 = 0u;
	}
	else if ((unk_104302 & 0x80u) != 0u || (unk_106008 & 0x10u) != 0u)
		func_04E8B0(p_d1, p_d6, p_d7);
	else if (unk_104300 == 5u)
	{
		d3 = unk_1040F8;
		d4 = unk_1040FC;
		func_04E8C0(d3, d4, p_d1, p_d6);
	}
	else
	{
		d3 = unk_104100;
		d4 = unk_104104;
		func_04E8C0(d3, d4, p_d1, p_d6);
	}
}

void func_04E8B0(uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7)
{
	uint8_t d7 = (uint8_t)*p_d7;

	d7++;
	*p_d1 = unk_104100;
	*p_d6 = unk_104104;
	*p_d7 = (*p_d7 & 0xFFFFFF00u) | d7;
}

void func_04E8C0(uint32_t d3, uint32_t d4, uint32_t *p_d1, uint32_t *p_d6)
{
	*p_d1 = (uint32_t)(int16_t)unk_106000 * (int16_t)(d3 >> 8);
	*p_d6 = (uint32_t)(int16_t)unk_106002 * (int16_t)(d4 >> 8);
}

void func_04E8D6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d7 = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0, t2 = 0;

	unk_10604A = 0u;
	unk_10604B = 0u;
	unk_106054 = 0u;
	unk_106055 = 0u;
	func_04F22A();
	func_04F23C(p_d2, p_d5, p_d6, p_a5, p_a6);
	do
	{
		d1 = 0x40000u;
		d7 = 1u;
		func_04DFF8(d1, d7, &ignored, &ignored_2);
		d1 = 0x40000u;
		d7 = 1u;
		func_04E190(d1, d7, p_d3, p_d4);
		func_04E438(&ignored_3, &ignored_4, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		func_04E6A6(p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		t1 = unk_1060AA;
		unk_1060AA = t1 - 1u;
	} while (t1 != 1u);
	if (unk_104300 == 4u)
	{
		unk_1060AA = 0x28u;
		do
		{
			d1 = 0x40000u;
			d7 = 1u;
			func_04E190(d1, d7, p_d3, p_d4);
			func_04E6A6(p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
			t2 = unk_1060AA;
			unk_1060AA = t2 - 1u;
		} while (t2 != 1u);
	}
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_106012 >> 16u);
		if ((uint16_t)(unk_10609A >> 16u) <= (uint16_t)d1)
			break;
		d1 = 0x40000u;
		d7 = 1u;
		func_04DFF8(d1, d7, p_d3, p_d4);
		func_04E438(p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
	}
	unk_106012 = unk_10609A;
	unk_106022 = unk_106012;
	unk_106026 = unk_106186;
	unk_1040F8 = unk_1060A2;
	unk_1040FC = unk_1060AE;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	for (;;)
	{
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		r41 = (r41 & ~0xFFFFu) | (d1 & 0xFFFFu);
		if ((uint16_t)(unk_10609E >> 16u) <= (uint16_t)d1)
			break;
		d1 = 0x40000u;
		d7 = 1u;
		func_04E190(d1, d7, p_d3, p_d4);
		func_04E6A6(p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
	}
	unk_10601A = unk_10609E;
	unk_10602A = unk_10601A;
	unk_10602E = unk_10618A;
	unk_104100 = unk_1060A6;
	unk_104104 = unk_1060B2;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_106008 = unk_1060AB;
	d1 = (d1 & ~0xFFu) | unk_10600C;
	if ((int8_t)d1 > 1)
	{
		func_04F464(p_d3, p_d4, p_d5, p_d6);
		func_04F476(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
		do
		{
			func_04F48A(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
			func_04F49E(p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, p_a6);
			d1 = (d1 & ~0xFFu) | unk_106055;
		} while ((uint8_t)d1 != 2u);
	}
	unk_1060AC = 0u;
	r41 = (r41 & ~0xFFu) | (d1 & 0xFFu);
	*p_d1 = d1;
}

void func_04EA60(uint32_t a1, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d7 = 0;
	uint16_t d3 = 0, d4 = 0;
	uint32_t a2 = 0, a3 = 0, d1 = 0, d5 = 0, d6 = 0;

	*p_d2 = AT16(unk_10600C, -1);
	d3 = (uint16_t)(unk_106012 >> 16u);
	d4 = (uint16_t)(unk_106186 >> 16u);
	d5 = unk_106008;
	d7 = unk_106009;
	a2 = unk_1060BA_ADDRESS;
	a3 = unk_1060F6_ADDRESS;
	func_04EAE8(*p_d2, d3, d4, d7, a2, a3, &d1, &d5, &d6, &a1);
	r46 = d6 & 0xFFu;
	unk_10606E = a1;
	unk_10607E = r46;
	unk_1060B6 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04EAA2(uint32_t a1, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d7 = 0;
	uint16_t d3 = 0, d4 = 0;
	uint32_t a2 = 0, a3 = 0, d1 = 0, d5 = 0, d6 = 0;

	d5 = unk_106008 >> 4;
	d7 = unk_106009 >> 2;
	*p_d2 = unk_106010;
	d3 = (uint16_t)(unk_10601A >> 16u);
	d4 = (uint16_t)(unk_10618A >> 16u);
	a2 = 0x1060BBu;
	a3 = unk_1060F7_ADDRESS;
	func_04EAE8(*p_d2, d3, d4, d7, a2, a3, &d1, &d5, &d6, &a1);
	r46 = d6 & 0xFFu;
	unk_106072 = a1;
	unk_10607F = r46;
	unk_1060B7 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04EAE8(uint32_t d2, uint16_t d3, uint16_t d4, uint8_t d7, uint32_t a2, uint32_t a3, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint8_t d5 = (uint8_t)*p_d5;
	uint16_t d0 = 0, d5_2 = 0, d6 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	d7 = (uint8_t)((d7 & 3u) | ((d5 & 0xFu) << 2));
	d6 = (uint16_t)d4;
	d5_2 = d2 >> 8;
	d1 = (uint16_t)((d1 & ~0xFFu) | 0x1Fu);
	if (unk_104300 == 7u)
		d1 = (uint16_t)((d1 & ~0xFFu) | 0x1Eu);
	d4 += 0x11u;
	t1 = d4;
	d0 = (uint16_t)(t1 - d2);
	if ((int16_t)t1 <= (int16_t)d2)
	{
		t2 = d6;
		d0 = (uint16_t)(t2 - 0xF8u);
		if (t2 < 0xF8u)
			d1 -= (uint16_t)(0u - d0) >> 2;
		mem_write8(a2, 1u);
		d6 = (uint16_t)(0u - ((((uint16_t)(d6 + 0x10u) >> 3) & 3u) - 3u));
		d2 = (uint16_t)(d2 - d4);
		d2 = d2 >> 2;
		d2 = d2 & ~7u;
	}
	else
	{
		d2 = 0u;
		d6 &= ~0xFFu;
		d0 = d0 >> 3;
		d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
		mem_write8(a3, (uint8_t)d0);
		d1 -= d0;
		mem_write8(a2, 3u);
	}
	if ((d7 & 1u) != 0u)
	{
		t3 = d3;
		d3 = (uint16_t)(t3 - 0x180u);
		if (t3 < 0x180u)
			mem_write8(a2, mem_read8(a2) & ~1u);
	}
	if ((d7 & 0x10u) != 0u)
		d3 &= 0x1FFu;
	d3 = d3 >> 5;
	d2 = (uint16_t)(d2 + ((d3 & 7u) + (((uint32_t)(d3 >> 3) * d5_2) << 6)));
	if ((d7 & 8u) != 0u)
		d2 = (uint16_t)(d2 << 1);
	*p_a1 += d2;
	r44 = d4;
	r45 = d5_2;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_04EB8E(uint32_t a1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;
	uint8_t d5 = 0, d7 = 0;
	uint16_t d3 = 0, d4 = 0;
	uint32_t a2 = 0, d1 = 0;

	*p_d2 = AT16(unk_10600C, -1);
	d3 = (uint16_t)(unk_106012 >> 16u);
	d4 = (uint16_t)(unk_106186 >> 16u);
	d5 = unk_106008;
	d7 = unk_106009;
	a2 = unk_1060BC_ADDRESS;
	d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
	func_04EC0A(*p_d2, d3, d4, d5, d7, a2, p_d0, &d1, &d6, &a1);
	r46 = d6 & 0xFFu;
	unk_106076 = a1;
	unk_106080 = r46;
	unk_1060B8 = d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04EBCA(uint32_t a1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;
	uint8_t d5 = 0, d7 = 0;
	uint16_t d3 = 0, d4 = 0;
	uint32_t a2 = 0, d1 = 0;

	d5 = unk_106008 >> 4;
	d7 = unk_106009 >> 2;
	*p_d2 = unk_106010;
	d3 = (uint16_t)(unk_10601A >> 16u);
	d4 = (uint16_t)(unk_10618A >> 16u);
	a2 = 0x1060BDu;
	d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
	func_04EC0A(*p_d2, d3, d4, d5, d7, a2, p_d0, &d1, &d6, &a1);
	r46 = d6 & 0xFFu;
	unk_10607A = a1;
	unk_106081 = r46;
	unk_1060B9 = d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04EC0A(uint32_t d2, uint16_t d3, uint16_t d4, uint8_t d5, uint8_t d7, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_a1)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d0 = 0, d3_2 = 0, d5_2 = 0;
	uint32_t d0_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	d7 = (uint8_t)((d7 & 3u) | ((d5 & 0xFu) << 2));
	d5_2 = (uint16_t)d2;
	d4 += 0x11u;
	if ((d7 & 2u) == 0u)
	{
		d6 = (uint16_t)d4;
		if ((int16_t)d4 <= (int16_t)d2)
		{
			mem_write8(a2, 1u);
			d6 = (uint16_t)(0u - ((((uint16_t)(d6 - 1u) >> 3) & 3u) - 3u));
			d2 = (uint16_t)(d2 - d4);
			d2 = d2 >> 2;
			d2 = d2 & ~7u;
		}
		else
			mem_write8(a2, 0u);
	}
	else
	{
		t1 = d4;
		d4 = (uint16_t)(t1 - 0xF0u);
		if (t1 < 0xF0u)
			mem_write8(a2, 0u);
		else
		{
			d6 = (uint16_t)d4;
			if ((int16_t)d4 <= (int16_t)d2)
			{
				mem_write8(a2, 1u);
				d6 = (uint16_t)(0u - ((((uint16_t)(d6 - 1u) >> 3) & 3u) - 3u));
				d2 = (uint16_t)(d2 - d4);
				d2 = d2 >> 2;
				d2 = d2 & ~7u;
			}
			else
				mem_write8(a2, 0u);
		}
	}
	d5_2 = d5_2 >> 8;
	d1 = (uint16_t)((d1 & ~0xFFu) | 8u);
	d0 = 0x160u;
	if ((d7 & 1u) != 0u)
		d0 = 0x180u;
	t2 = d3;
	d3_2 = (uint16_t)(t2 - d0);
	if (t2 < d0)
		d3_2 += 0x20u;
	if ((d7 & 0x10u) != 0u)
		d3_2 &= 0x1FFu;
	d3_2 = d3_2 >> 5;
	d0_2 = d3_2 >> 3;
	d6 |= d0_2 << 7;
	d0_2 = d0_2 * d5_2;
	d0_2 = (uint16_t)(d0_2 << 6);
	d3_2 &= 7u;
	d1 -= d3_2;
	d2 = (uint16_t)(d2 + (d3_2 + d0_2));
	if ((d7 & 8u) != 0u)
		d2 = (uint16_t)(d2 << 1);
	*p_a1 += d2;
	*p_d0 = d0_2;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

uint32_t func_04EC98(uint32_t d3)
{
	uint8_t d2 = 0, d7 = 0;
	uint16_t d1 = 0;
	uint32_t a2 = 0, a3 = 0;

	a2 = TILE_RAM + 0x1000u;
	d1 = (uint16_t)(unk_106012 >> 16u);
	d2 = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	d7 = unk_106009;
	r49 = unk_1060BA_ADDRESS;
	func_04ECFA(d1, d2, d7, &d3, &a2, &a3);
	r50 = a2;
	r51 = a3;
	if ((unk_106008 & 2u) != 0u)
		unk_106066 = (a3 & ~0xFFFFu) | (r51 & 0xFFFFu);
	unk_106056 = r50;
	return d3;
}

uint32_t func_04ECD0(uint32_t d3)
{
	uint8_t d2 = 0, d7 = 0;
	uint16_t d1 = 0;
	uint32_t a2 = 0, a3 = 0;

	d7 = unk_106009 >> 2;
	a2 = TILE_RAM + 0x2000u;
	d1 = (uint16_t)(unk_10601A >> 16u);
	d2 = (uint8_t)(uint16_t)(unk_10618A >> 16u);
	r49 = 0x1060BBu;
	func_04ECFA(d1, d2, d7, &d3, &a2, &a3);
	r50 = a2;
	r51 = a3;
	unk_10605A = r50;
	return d3;
}

void func_04ECFA(uint16_t d1, uint16_t d2, uint8_t d7, uint32_t *p_d3, uint32_t *p_a2, uint32_t *p_a3)
{
	uint16_t d3 = 0;

	*p_a3 = 0x106800u;
	d1 += 0x60u;
	d2 = (uint16_t)((uint32_t)((uint8_t)~d2 >> 3) << 6);
	d3 = (uint16_t)d2;
	if ((d7 & 1u) != 0u)
		d1 -= 0x180u;
	d1 = (d1 & 0x1E0u) >> 3;
	d2 += d1;
	d3 = (uint16_t)((uint32_t)(d3 + d1) << 1);
	*p_a2 += d3;
	*p_a3 += d2;
	r42 = d2;
	r43 = d3 & 0xFF00u;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
}

uint32_t func_04ED2C(uint32_t d3)
{
	uint8_t d2 = 0, d7 = 0;
	uint16_t d1 = 0;
	uint32_t a2 = 0, a3 = 0;

	a2 = TILE_RAM + 0x1000u;
	d1 = (uint16_t)(unk_106012 >> 16u);
	d2 = (uint8_t)(uint16_t)(unk_106186 >> 16u);
	d7 = unk_106009;
	func_04EDAC(d1, d2, d7, &d3, &a2, &a3);
	if ((unk_106008 & 2u) != 0u)
		unk_10606A = a3;
	unk_10605E = a2;
	return d3;
}
