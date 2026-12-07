/**
 *    Name:        game_24.c
 *    Description: the game's functions, part 24 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_04B09C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_04B7DE(a0, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(a0 + 0x73u) != 0u)
	{
		func_04B172(a0, p_d0, p_d3, &d4, &d5, p_d6);
		io_write8(a0 + 0x73u, 1u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		a4 = a0;
		d5 = io_read16(a4 + 0x76u);
		r45 = d5;
		*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_left_caller = left_caller;
}

void unreached_04b0d0(uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471CE(a0, &ignored, &carry);
	if (carry == 0u)
		return;
	if (mem_read8(a0 + 0x72u) != 0u)
	{
		t1 = mem_read8(a0 + 0x72u);
		mem_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(a0 + 0x2Au, 0x18u);
			mem_write8(a0 + 0x73u, 0u);
			mem_write16(a0 + 0x7Au, 0u);
			mem_write16(a0 + 0x78u, 0u);
			mem_write16(a0 + 0x7Eu, 0u);
			mem_write16(a0 + 0x7Cu, 0u);
		}
		return;
	}
	mem_write8(a0 + 0x2Au, 0x18u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void func_04B0F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint32_t d5 = *p_d5;

	func_04B09C(a0, p_d0, p_d3, p_d4, &d5, p_d6, p_left_caller);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_04B0FE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t a4 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_04B7DE(a0, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else if (io_read8(a0 + 0x73u) != 0u)
	{
		func_04B172(a0, p_d0, p_d3, &d4, &d5, p_d6);
		io_write8(a0 + 0x73u, 1u);
		if (io_read16(a0 + 0x50u) >= 0x160u)
		{
			io_write16(a0 + 0x76u, 0x300u);
			io_write8(a0 + 0x2Au, 1u);
			io_write8(a0 + 0x73u, 0u);
		}
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		d4 = (d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		a4 = a0;
		d5 = io_read16(a4 + 0x76u);
		r45 = d5;
		*p_d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
	}
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_left_caller = left_caller;
}

void func_04B14A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint32_t d5 = *p_d5;

	func_04B0FE(a0, p_d0, p_d3, p_d4, &d5, p_d6, p_left_caller);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_04B150(void)
{
}

void func_04B152(void)
{
}

void func_04B154(void)
{
}

void func_04B156(void)
{
}

void func_04B158(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_04B172(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d6 = func_04B1A2(d6, a0);
		break;
	case 4:
		func_04B1D6(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_04B1FA(a0, &d5, &d6);
		break;
	case 12:
		func_04B23A(a0);
		break;
	case 16:
		func_04B24E(a0);
		break;
	case 20:
		func_04B296(a0);
		break;
	case 24:
		func_04B2A6(a0);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_04B1A2(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;

	func_0471CE(a0, &d6, &carry);
	if (carry)
	{
		io_write32(a0 + 0x48u, 0x15790u);
		io_write8(a0 + 0x36u, 0u);
		io_write8(a0 + 0x74u, TABLE8(data_01599c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(a0 + 0x72u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	return d6;
}

void func_04B1D6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
			func_04B2A6(a0);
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
				func_04B2A6(a0);
			else
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04B1FA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x226u, d7);
	io_write8(a0 + 0x13u, 0xCu);
	io_write8(a0 + 0x16u, 0u);
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 > 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	else
	{
		func_0471CE(a0, &d6, &carry);
		if (carry == 0u)
			func_04B2A6(a0);
		else
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04B23A(uint32_t a0)
{
	if ((io_read8(a0 + 0x216u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
}

void func_04B24E(uint32_t a0)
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
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x75u, 1u);
		io_write8(a0 + 0x72u, 0x10u);
		io_write8(a0 + 0x74u, TABLE8(data_01599c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04B296(uint32_t a0)
{
	if ((io_read8(a0 + 0x216u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 6u);
}

void func_04B2A6(uint32_t a0)
{
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
}

void func_04B2B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_left_caller)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_04B7DE(a0, left_caller);
	if (left_caller != 0u)
		left_caller = 0u;
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			func_04B2EE(a0);
			break;
		case 4:
			func_04B30C(a0);
			break;
		case 8:
			func_04B31C(d7, a0);
			break;
		case 12:
			func_04B33E(a0);
			break;
		case 16:
			func_04B36E((uint16_t)*p_d5, (uint16_t)*p_d6, a0, p_d0, p_d3, p_d4);
			break;
		case 20:
			func_04B3D8(a0);
			break;
		case 24:
			func_04B3F4();
			break;
		}
		func_04B7FA(a0, p_d5, p_d6);
	}
	*p_left_caller = left_caller;
}

void func_04B2EE(uint32_t a0)
{
	uint8_t d4 = 0;
	uint16_t d5 = 0;
	uint32_t a4 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_04B850(a0);
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x16u, 0u);
	d4 = io_read8(a0 + 0x26u);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	r45 = d5;
	func_014904(d4, d5, a4);
}

void func_04B30C(uint32_t a0)
{
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_04B31C(uint32_t d7, uint32_t a0)
{
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = func_014526(d7);
	io_write16(a0 + 0x74u, (d7 & 0x20u) + 0x60u);
}

void func_04B33E(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x74u) <= (int16_t)io_read16(a0 + 0x50u))
	{
		io_write16(a0 + 0x7Cu, 0x180u);
		if ((int16_t)io_read16(a0 + 0x54u) >= 0x36)
		{
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x75u, 0u);
			io_write8(a0 + 0x13u, 0xDu);
			io_write8(a0 + 0x16u, 0u);
		}
	}
}

void func_04B36E(uint16_t d5, uint16_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4)
{
	func_04B374(d5, d6, a0, p_d0, p_d3, p_d4);
}

void func_04B374(uint32_t d5, uint32_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_04B1D6(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		return;
	case 8:
		func_04B1FA(a0, &ignored, &ignored_2);
		return;
	case 12:
		func_04B23A(a0);
		return;
	case 16:
		func_04B24E(a0);
		return;
	case 20:
		func_04B296(a0);
		return;
	case 24:
		func_04B2A6(a0);
		return;
	case 0:
		func_04B3A4(a0);
		return;
	}
}

void func_04B3A4(uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471CE(a0, &ignored, &carry);
	if (carry)
	{
		io_write32(a0 + 0x48u, 0x157ACu);
		io_write8(a0 + 0x36u, 0u);
		io_write8(a0 + 0x74u, TABLE8(data_0159bc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(a0 + 0x72u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
}

void func_04B3D8(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Cu, 0xFF40u);
	io_write16(a0 + 0x7Au, 0xFFF5u);
}

void func_04B3F4(void)
{
}

void func_04B3F6(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_04B416(a0);
		return;
	case 1:
		func_04B43E(a0);
		return;
	case 2:
		func_04B4E6(a0);
		return;
	}
}

void func_04B416(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	d7 = 6u;
	func_00B18C(d7, 0u);
}

void unreached_04b432(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 0x24u);
	mem_write8(a0 + 0x73u, 0u);
}

void func_04B43E(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a1 = 0;

	io_write8(a0 + 0x21u, 3u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x7Au, 0xFFE0u);
	io_write8(a0 + 0x13u, 0x20u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x5Cu, 0u);
	io_write16(a0 + 0xDCu, 0u);
	io_write16(a0 + 0x15Cu, 0u);
	io_write8(a0 + 0x6Cu, io_read8(a0 + 0xECu));
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0x13u;
	func_00B18C(d7, 0u);
	a1 = a0 + 0x180u;
	io_write8(a1 + 0x20u, 0xFu);
	io_write8(a1 + 0x21u, 3u);
	io_write32(a1 + 0x4Cu, io_read32(a0 + 0x4Cu));
	io_write8(a1 + 0x2Au, 0x22u);
	io_write16(a1 + 0x5Cu, 0u);
	io_write16(a1 + 0xDCu, 0u);
	io_write16(a1 + 0x15Cu, 0u);
	io_write16(a1 + 0x22u, io_read16(a0 + 0x22u));
	io_write8(a1 + 0x71u, io_read8(a0 + 0x71u));
	io_write16(a1 + 0x76u, io_read16(a0 + 0x76u));
	io_write16(a1 + 0x50u, io_read16(a0 + 0x50u));
	d7_2 = (uint16_t)(io_read16(a0 + 0x54u) + 0x18u);
	io_write16(a1 + 0x54u, d7_2);
	io_write16(a1 + 0x74u, d7_2 - 0x38u);
	io_write8(a1 + 0x16Cu, io_read8(a0 + 0x1ECu));
	d7 = io_read8(a0 + 0x16Cu);
	io_write8(a0 + 0x16Cu, 0u);
	io_write8(a1 + 0x6Cu, d7);
	io_write8(a1 + 0xECu, d7);
	r49 = a1;
}

void func_04B4E6(uint32_t a0)
{
	if (io_read16(a0 + 0x78u) < 0x20u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
	}
}

void func_04B4FA(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_04B51E(a0);
		return;
	case 1:
		func_04B540(a0);
		return;
	case 2:
		func_04B58E(a0);
		return;
	case 3:
		func_04B5B6();
		return;
	}
}

void func_04B51E(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x22u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x78u, io_read16(a0 + 0x76u));
	io_write16(a0 + 0x7Cu, 0x300u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_04B540(uint32_t a0)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	t1 = io_read16(a0 + 0x74u);
	t2 = io_read16(a0 + 0x54u) - 0x20u;
	d7 = (uint16_t)(t2 - t1);
	if ((int16_t)t2 <= (int16_t)t1)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + (0u - d7));
		io_write16(a0 + 0x7Au, 0xFFF0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0xECu, io_read8(a0 + 0x16Cu));
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_04B58E(uint32_t a0)
{
	if (io_read16(a0 + 0x78u) >= 0x10u)
	{
		func_04B5B6();
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write8(a0 + 0x13u, 0x26u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x16Cu, io_read8(a0 + 0x6Cu));
	io_write8(a0 + 0x6Cu, io_read8(a0 + 0xECu));
}

void func_04B5B6(void)
{
}

void unreached_04b5b8(uint16_t d0, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a0)
{
	uint8_t d7_2 = 0;
	uint32_t d7 = 0, ignored = 0;
	uint16_t t1 = 0;

	d6 = LINKED(d6, (uint16_t)d0);
	r46 = d6 & 0xFFFFu;
	d7 = palettes_00fff0_ADDRESS;
	func_0470E8(d3, a0, &d4, &d5, &d6, &d7, &ignored);
	d6 = LINKED(d6, mem_read16(a0 + 0x74u));
	d7_2 = (uint8_t)(uint16_t)d6;
	d6 = LINKED(d6, (uint16_t)d6 >> 4);
	d6 = LINKED(d6, (uint16_t)(d6 << 1));
	d6 = LINKED(d6, data_04b612[(uint16_t)d6 / 2u]);
	if ((d6 & shl32(1u, (int)(d7_2 & 0xFu))) != 0u)
	{
		mem_write8(a0 + 2u, mem_read8(a0 + 2u) | 0x80u);
		mem_write8(a0 + 0x82u, mem_read8(a0 + 0x82u) | 0x80u);
	}
	else
	{
		mem_write8(a0 + 2u, mem_read8(a0 + 2u) & 0x7Fu);
		mem_write8(a0 + 0x82u, mem_read8(a0 + 0x82u) & 0x7Fu);
	}
	t1 = mem_read16(a0 + 0x74u);
	mem_write16(a0 + 0x74u, t1 - 1u);
	if (t1 == 0u)
	{
		mem_write16(a0 + 2u, 0u);
		mem_write16(a0 + 0x60u, 0u);
		mem_write16(a0, 0u);
		mem_write16(a0 + 6u, 0u);
	}
}

void func_04B61A(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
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
		func_04B642(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_04B6B2(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04B6F8(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
	case 16:
		*p_left_caller = func_04B7DE(a0, *p_left_caller);
		return;
	}
}

void func_04B642(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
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
			d7_3 = io_read16(a0 + 0x54u);
			carry = d7_3 < 0x18u;
			extend = carry;
			io_write8(a0 + 0x74u, m68k_shift(M68K_ROR, (uint16_t)(d7_3 - 0x18u), 4u, extend, 16));
		}
	}
	io_write8(a0 + 0x13u, 0x24u);
	io_write8(a0 + 0x16u, 0u);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04B6B2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_04B6F8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, d7_2 = 0, ignored = 0;
	uint16_t stack = 0, saved_r44 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
	{
		d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7 = 0xFFF0u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6, p_a5);
	}
	else if (io_read8(a0 + 0x75u) == 0u || (uint8_t)m68k_shift(M68K_ROR, io_read16(a0 + 0x54u), 4u, extend, 16) < io_read8(a0 + 0x74u))
	{
		d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7 = 0xFFF0u;
		func_04715C(d3, d7, a0, &d4, &d5, &d6, &ignored);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7_2 = palettes_00fff0_ADDRESS;
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7_2, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
		if (carry && (uint8_t)r44 < 8u)
		{
			if ((uint8_t)r44 == 3u)
			{
				io_write16(a0 + 0x78u, 0u);
				saved_r44 = r44;
				stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
				d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
				d7_2 = 0xFFE8u;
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
					io_write16(a0 + 0x7Au, 0u);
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
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x7Eu, 0xFFC0u);
				d4 &= ~0xFFu;
				d5 = (d5 & ~0xFFFFu) | 0x240u;
				r45 = d5 & 0xFFFFu;
				a4 = a0;
				d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
			}
		}
	}
	else
		d6 = func_04719A(d6, a0);
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

uint32_t func_04B7DE(uint32_t a0, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((io_read8(a0 + 2u) & 8u) == 0u)
		return left_caller;
	io_write8(a0 + 0x2Au, 0x20u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x75u, 0u);
	left_caller_2 = 1u;
	return left_caller_2;
}

void func_04B7FA(uint32_t a0, uint32_t *p_d5, uint32_t *p_count)
{
	uint8_t d7 = 0;
	uint16_t count = 0, d4 = 0;
	uint32_t d5 = 0;
	uint16_t t1 = 0;

	d4 = io_read16(a0 + 0x54u);
	d5 = 0u;
	count = 5u;
	do
	{
		if ((int16_t)TABLE16(data_04b834, 0x2u + (uint32_t)(int16_t)d5) <= (int16_t)d4)
			break;
		d5 = (uint16_t)(d5 + 4u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = (uint8_t)TABLE16(data_04b834, (uint32_t)(int16_t)d5);
	io_write8(a0 + 6u, d7);
	io_write8(a0 + 0x86u, d7);
	io_write8(a0 + 0x106u, d7);
	io_write8(a0 + 0x186u, d7);
	io_write8(a0 + 0x206u, d7);
	io_write8(a0 + 0x286u, d7);
	r44 = d4;
	r45 = d5 & 0xFFu;
	r46 = count & 0xFFu;
	*p_d5 = d5;
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

void func_04B850(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)((int8_t)io_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		if ((io_read8(a6 + 2u) & 4u) != 0u)
		{
			d7 = io_read8(a6 + 0x19u) & 0x9Fu;
			if (unk_104300 != 6u || (int16_t)io_read16(a0 + 0x54u) < 0x90)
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

void func_04B894(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d2 = 0;

	d0 = (d0 & ~0xFFFFu) | data_04b8c0;
	r40 = (r40 & ~0xFFFFu) | (d0 & 0xFFFFu);
	r41 = (r41 & ~0xFFFFu) | rom_04B8C2;
	d2 = rom_04B8C4;
	r42 = (r42 & ~0xFFFFu) | d2;
	d3 = (d3 & ~0xFFFFu) | rom_04B8C6;
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		r42 = (r42 & ~0xFFFFu) | (uint16_t)(0u - d2);
	switch (io_read8(a0 + 0x2Au))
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
		func_04B964((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 1:
		func_04BB68((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 2:
		func_04BCB2((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 3:
		func_04BDF8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 4:
		func_04BEF2((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 5:
		func_04BFEA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 6:
		func_04C2EE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 7:
		func_04C4C8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 10:
		func_04CAA2(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 11:
	case 20:
		func_04CB56(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 12:
		func_04C5CA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 13:
		func_04C668((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 14:
		func_04C6FA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 15:
		func_04C7C6((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 16:
		func_04C886((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 21:
		func_04CC98(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 22:
		func_04C230((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 24:
	case 25:
	case 26:
		func_04CD08(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 27:
	case 28:
	case 29:
		func_04CFAC(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 30:
	case 31:
		func_04D150((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 32:
	case 33:
		func_04D310((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 34:
		func_04D724((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 36:
	case 37:
		func_04D89A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d0 = d0;
	*p_d3 = d3;
}

void func_04B964(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = 0x25u;
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = LINKED(r44, d4 & 0xFFFFu);
			if (carry == 0u || (uint8_t)r44 != 5u)
			{
				d6 = (uint16_t)r42;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
				func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = LINKED(r44, d4 & 0xFFFFu);
				if (carry == 0u)
					func_04BA46(a0);
				else if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_04BA5A(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
				}
				else
				{
					d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = LINKED(r44, d4 & 0xFFFFu);
					if (carry == 0u)
						func_04BA32(a0);
					else
					{
						switch ((uint32_t)(int8_t)r44)
						{
						case 5:
							func_04BA32(a0);
							break;
						case 3:
							d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
							d1 = (uint16_t)(r41 & 0xFFFFu);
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
						case 0:
						case 7:
						case 9:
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
						case 10:
							func_04BB44(a0, *p_a5);
							break;
						}
					}
				}
			}
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_04BB08(a0);
			}
		}
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x13u, 0u);
			io_write8(a0 + 0x16u, 0u);
			d7 = func_014526(d7);
			io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 1u);
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04BA32(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BA46(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 6u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BA5A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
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
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
			func_04BA32(a0);
		else
		{
			d7_2 = (uint8_t)(0u - io_read8(a0 + 0x26u));
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			io_write8(a0 + 0x2Au, 1u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04BABC(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 5u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BABE(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BAEC(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 3u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BAF4(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BB08(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x11u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BB1C(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BB30(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x26u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BB44(uint32_t a0, uint32_t a5)
{
	io_write32(a0 + 0xC0u, a5);
	io_write16(a0 + 0x52u, io_read16(a5 + 0x52u));
	io_write16(a0 + 0x56u, io_read16(a5 + 0x56u));
	io_write8(a0 + 0x2Au, 0xBu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04BB68(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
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
			func_04BA32(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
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
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_04BA46(a0);
		return;
	}
	if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_04BA32(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_04BA46(a0);
		return;
	case 3:
	case 6:
		func_04BABC(a0);
		return;
	case 1:
		func_04BABE(a0);
		return;
	case 2:
		func_04BAEC(a0);
		return;
	case 4:
		func_04BAF4(a0);
		return;
	case 7:
	case 8:
	case 9:
	case 13:
	case 14:
	case 15:
		func_04BB1C(a0);
		return;
	case 10:
		func_04BB44(a0, *p_a5);
		return;
	case 0:
	case 11:
	case 12:
		*p_d6 = func_04BC32(*p_d6, a0);
		return;
	}
}

uint32_t func_04BC32(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u || unk_105856 != 0u)
	{
		if (unk_10432B == 0u || unk_104318 != 0u)
			return d6;
		d7 = 0x40u;
		if (io_read16(a0 + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(a0 + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(a0 + 0x26u))
					return d6;
				io_write8(a0 + 0x26u, d7);
				io_write8(a0 + 0xA6u, d7);
				io_write8(a0 + 0x126u, d7);
				io_write8(a0 + 0x2Au, 1u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				return d6;
			}
			return d6;
		}
		if (d7 == io_read8(a0 + 0x26u))
			return d6;
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	if (io_read8(a0 + 0x72u) == 0u)
	{
		io_write8(a0 + 0x2Au, 0x18u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		if (unk_10432B == 0u || unk_104318 != 0u)
			return d6;
		d7 = 0x40u;
		if (io_read16(a0 + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(a0 + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(a0 + 0x26u))
					return d6;
				io_write8(a0 + 0x26u, d7);
				io_write8(a0 + 0xA6u, d7);
				io_write8(a0 + 0x126u, d7);
				io_write8(a0 + 0x2Au, 1u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				return d6;
			}
			return d6;
		}
		if (d7 == io_read8(a0 + 0x26u))
			return d6;
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	io_write8(a0 + 0x2Au, 0x18u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_04BCB2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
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
			func_04BA32(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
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
	if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)(((d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x48u);
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u))
		{
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry == 0u)
			{
				func_04BA32(a0);
				return;
			}
			d7_2 = (uint8_t)(0u - io_read8(a0 + 0x26u));
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x2Au, 0x16u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_04BA32(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_04BA32(a0);
		return;
	case 1:
		func_04BABE(a0);
		return;
	case 2:
		func_04BAEC(a0);
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 13:
	case 14:
	case 15:
		func_04BB1C(a0);
		return;
	case 8:
		func_04BB30(a0);
		return;
	case 12:
		func_04BB44(a0, *p_a5);
		return;
	case 3:
	case 6:
		func_04BDF2(a0);
		return;
	case 4:
		*p_d6 = func_04BDF4(*p_d6, a0);
		return;
	}
}

void func_04BDF2(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x16u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

uint32_t func_04BDF4(uint32_t d6, uint32_t a0)
{
	return func_04BC32(d6, a0);
}

void func_04BDF8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_04BA32(a0);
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
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
		{
			func_04BA32(a0);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_04BA32(a0);
		return;
	case 3:
	case 6:
		func_04BABC(a0);
		return;
	case 4:
		func_04BAF4(a0);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_04BB1C(a0);
		return;
	case 8:
		func_04BB30(a0);
		return;
	case 10:
		func_04BB44(a0, *p_a5);
		return;
	case 1:
		*p_d6 = func_04BECC(*p_d6, a0);
		return;
	case 2:
		*p_d6 = func_04BEEA(*p_d6, a0);
		return;
	}
}

uint32_t func_04BECC(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		return func_04BC32(d6, a0);
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_04BEEA(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		return func_04BC32(d6, a0);
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_04BEF2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_04BA32(a0);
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
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_04BA32(a0);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_04BA32(a0);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 6:
		func_04BABC(a0);
		return;
	case 4:
		func_04BAF4(a0);
		return;
	case 0:
	case 7:
	case 9:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_04BB1C(a0);
		return;
	case 8:
		func_04BB30(a0);
		return;
	case 10:
		func_04BB44(a0, *p_a5);
		return;
	case 1:
		*p_d6 = func_04BFC6(*p_d6, a0);
		return;
	case 2:
		*p_d6 = func_04BFE0(*p_d6, a0);
		return;
	}
}

uint32_t func_04BFC6(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		return func_04BC32(d6, a0);
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_04BFE0(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		return func_04BC32(d6, a0);
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_04BFEA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04C016(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04C08A(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04C1A4(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04C016(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BA32(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		d6_2 = d2;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = (uint16_t)(d3 + 0x28u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6_2, &d7, p_a5, &carry, &extend);
		if (carry)
		{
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
		else
		{
			d4 = (d4 & ~0xFFu) | 8u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x540u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_04C08A(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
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
			if (carry && ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u))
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
					if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
					{
						stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
						d6 = (uint16_t)d0;
						r46 = (r46 & ~0xFFFFu) | d6;
						d7 = (uint16_t)(d1 - 8u);
						r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
						func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
						r44 = d4 & 0xFFFFu;
						if (carry == 0u || ((uint8_t)r44 != 6u && (uint8_t)r44 != 3u))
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
					else
					{
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
					}
				}
			}
			else
				func_04C10E(a0);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_04BB08(a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C10E(uint32_t a0)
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

void func_04C1A4(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04BA32(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_04BA32(a0);
			break;
		case 8:
			func_04BB30(a0);
			break;
		case 10:
			func_04BB44(a0, *p_a5);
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
			func_04C208(a0);
			break;
		case 4:
			func_04C21C(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C208(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xEu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04C21C(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0xFu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04C230(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04C25C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_04C29E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_04C2E8(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04C25C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BA32(a0);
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

void func_04C29E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d2 = 0;

	func_04C2A8(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	d2 = (uint16_t)(r42 & 0xFFFFu);
	d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
	func_04C08A(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C2A8(uint32_t a0)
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

void func_04C2E8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04C1A4(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C2EE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04C31A(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_04C390(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04C464(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04C31A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BA32(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 6u);
		io_write8(a0 + 0x16u, 0u);
		if (unk_104300 != 5u || unk_105856 == 0u)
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
			d4 = (d4 & ~0xFFu) | 0x10u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x640u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_04C390(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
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
			if (carry && ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u))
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
					if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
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
					else
					{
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
				func_04C10E(a0);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_04BB08(a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C464(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04BA32(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_04BA32(a0);
			break;
		case 8:
			func_04BB30(a0);
			break;
		case 10:
			func_04BB44(a0, *p_a5);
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
			func_04C208(a0);
			break;
		case 4:
			func_04C21C(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C4C8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04C4F4(a0);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04C512(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04C566(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C4F4(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_04C512(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BB08(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C566(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_04BA32(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		switch ((uint32_t)(int8_t)r44)
		{
		case 5:
			func_04BA32(a0);
			break;
		case 8:
			func_04BB30(a0);
			break;
		case 10:
			func_04BB44(a0, *p_a5);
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
			func_04C208(a0);
			break;
		case 4:
			func_04C21C(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C5CA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, left_caller = 0;

	d1 = 0x20u;
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		r41 = d1;
		return;
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &d7, p_a5);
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
			*p_d6 = func_04C63E(*p_d6, a0);
			return;
		}
		io_write8(a0 + 0x2Au, 0x10u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		r41 = d1;
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 0x18u);
	io_write8(a0 + 0x13u, 0xCu);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	*p_d4 &= ~0xFFu;
	io_write8(a0 + 0x26u, *p_d4);
	io_write8(a0 + 0x27u, *p_d4);
	*p_d5 = 0x140u;
	r45 = *p_d5;
	a4 = a0;
	r41 = d1;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

uint32_t func_04C63E(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		return d6;
	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 != 1u)
			return d6;
	}
	io_write8(a0 + 0x2Au, 0x1Bu);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_04C668(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, left_caller = 0;

	d1 = 0xFF90u;
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
	{
		r41 = d1;
		return;
	}
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &d7, p_a5);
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
			*p_d6 = func_04C63E(*p_d6, a0);
			return;
		}
		d7_2 = 0xC0u;
		if (io_read16(a0 + 0x50u) < 0x100u)
			d7_2 = 0x40u;
		io_write8(a0 + 0x26u, d7_2);
		io_write8(a0 + 0xA6u, d7_2);
		io_write8(a0 + 0x126u, d7_2);
		io_write8(a0 + 0x2Au, 6u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		r41 = d1;
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 0x18u);
	io_write8(a0 + 0x13u, 0xDu);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	*p_d4 = (*p_d4 & ~0xFFu) | 0x80u;
	io_write8(a0 + 0x26u, *p_d4);
	io_write8(a0 + 0x27u, *p_d4);
	*p_d5 = 0x140u;
	r45 = *p_d5;
	a4 = a0;
	r41 = d1;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
}

void func_04C6FA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04C722(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04C752(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C722(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BA32(a0);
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

void func_04C752(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04BA32(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 5:
				func_04BA32(a0);
				break;
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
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
			case 0:
			case 7:
			case 9:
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
			case 10:
				func_04BB44(a0, *p_a5);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C7C6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04C7EE(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04C818(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C7EE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04BA32(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0xFu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C818(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04BA32(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 5:
				func_04BA32(a0);
				break;
			case 3:
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_04BA5A(d0, d1, d2, d3, a0, p_d4, p_d5, &d6, p_a5);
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
			case 0:
			case 7:
			case 9:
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
			case 10:
				func_04BB44(a0, *p_a5);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C886(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04C8B0(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_04C8F4(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04C92E(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_04C988(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_04C8B0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0x10u);
	io_write8(a0 + 0x16u, 0u);
	d7 = 0xC0u;
	if (io_read16(a0 + 0x50u) < 0x100u)
		d7 = 0x40u;
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C8F4(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint16_t d1 = 0;
	uint32_t a4 = 0, ignored = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, &d5, &ignored, p_a5);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	*p_d4 &= ~0xFFu;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d5 = (d5 & ~0xFFFFu) | 0x640u;
	r45 = d5 & 0xFFFFu;
	a4 = a0;
	*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)d5, a4);
	*p_d5 = d5;
}

void func_04C92E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0)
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
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 6u, 0x20u);
			io_write8(a0 + 0x86u, 0x20u);
			io_write8(a0 + 0x106u, 0x20u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04C988(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
			func_04BA32(a0);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
			switch ((uint32_t)(int8_t)r44)
			{
			case 5:
				func_04BA32(a0);
				break;
			case 8:
				func_04BB30(a0);
				break;
			case 10:
				func_04BB44(a0, *p_a5);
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
				func_04C208(a0);
				break;
			case 4:
				func_04C21C(a0);
				break;
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_04c9fc(uint16_t d0, uint16_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t a0, uint8_t sr_system)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d4_2 = 0;
	uint16_t d1 = 0, d5_2 = 0;
	uint32_t a4 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;
	uint8_t t1 = 0;

	d1 = 0x25u;
	d3 = (d3 & ~0xFFFFu) | 0x25u;
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	func_0470E4(d0, d1, d3, a0, &d4, &d5, &ignored_2, &ignored_3, &ignored);
	if (mem_read8(a0 + 0x73u) == 0u)
	{
		d6 = (uint16_t)d0;
		r46 = d6;
		d7 = d1;
		func_047226(d3, a0, sr_system, &d4, &d5, &d6, &d7, &ignored, &carry, &extend);
		if (carry == 0u)
		{
			func_04BA32(a0);
			return;
		}
		mem_write8(a0 + 0x73u, mem_read8(a0 + 0x73u) + 1u);
		mem_write16(a0 + 0x54u, mem_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		mem_write8(a0 + 0x13u, 0x11u);
		mem_write8(a0 + 0x16u, 0u);
		d4_2 = mem_read8(a0 + 0x26u);
		d5_2 = 0x100u;
		r45 = 0x100u;
		a4 = a0;
		func_014904(d4_2, d5_2, a4);
		return;
	}
	d6 = (uint16_t)d2;
	r46 = d6;
	d7 = (uint16_t)d3;
	func_047226(d3, a0, sr_system, &d4, &d5, &d6, &d7, &ignored, &carry, &extend);
	if (carry == 0u || (uint8_t)d4 != 5u)
	{
		mem_write16(a0 + 0x54u, mem_read16(a0 + 0x54u) - 8u);
		func_04BA32(a0);
		return;
	}
	d6 = (uint16_t)d0;
	r46 = d6;
	d7 = d1;
	func_047226(d3, a0, sr_system, &d4, &d5, &d6, &d7, &ignored, &carry, &extend);
	if (carry == 0u)
	{
		func_04BA32(a0);
		return;
	}
	mem_write16(a0 + 0x54u, mem_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
	if ((uint8_t)d4 != 5u)
	{
		func_04BA32(a0);
		return;
	}
	func_0471C6(a0, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
		return;
	if (mem_read8(a0 + 0x72u) != 0u)
	{
		t1 = mem_read8(a0 + 0x72u);
		mem_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			mem_write8(a0 + 0x2Au, 0x2Bu);
			mem_write8(a0 + 0x73u, 0u);
			mem_write16(a0 + 0x7Au, 0u);
			mem_write16(a0 + 0x78u, 0u);
			mem_write16(a0 + 0x7Eu, 0u);
			mem_write16(a0 + 0x7Cu, 0u);
		}
		return;
	}
	mem_write8(a0 + 0x2Au, 0x2Bu);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void func_04CAA2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04CAD2((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d6 = func_04CB0C(d6, a0);
			break;
		case 2:
			func_04CB2A(a0, &d0, p_d3, p_d4, p_d5, &d6);
			break;
		case 3:
			func_04CB2E(a0);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CAD2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write8(a0 + 0x74u, 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x20u) == 0x31u)
			io_write8(a0 + 0x1A6u, io_read8(a0 + 0x26u));
		io_write8(a0 + 0x13u, 0xAu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_04CB0C(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry)
	{
		t1 = io_read8(a0 + 0x74u);
		io_write8(a0 + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x13u, 0x18u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	return d6;
}

void func_04CB2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_04CE76(a0);
		break;
	case 4:
		func_04CEB2(d7, a0, p_d0, p_d3, p_d4, &d5, &d6);
		break;
	case 8:
		func_04CEDC(a0, &d5, &d6);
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
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CB2E(uint32_t a0)
{
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01595c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, 1u);
}

void func_04CB56(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04CB7C((uint16_t)*p_d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_04CC3C(a0, p_d0, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			func_04CC42((uint16_t)*p_d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CB7C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	func_0470CE(a0);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, &ignored_2);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write8(a0 + 0x1A6u, io_read8(a0 + 0x26u));
	io_write8(a0 + 0x13u, 0x18u);
	io_write8(a0 + 0x16u, 0u);
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04CBAE(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CBAE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a5 = 0, d7 = 0;
	uint32_t t1 = 0, t2 = 0;

	if (io_read8(a0 + 0x2Au) == 0xBu)
	{
		a5 = io_read32(a0 + 0xC0u);
		t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
		io_write16(a0 + 0x52u, t1);
		io_write16(a0 + 0x50u, t1 >> 16);
		t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
		io_write16(a0 + 0x56u, t2);
		io_write16(a0 + 0x54u, t2 >> 16);
	}
	else
	{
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
				t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
				io_write16(a0 + 0x52u, t1);
				io_write16(a0 + 0x50u, t1 >> 16);
				t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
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
				if (io_read8(a0 + 0x20u) != 0x31u)
				{
					t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
					io_write16(a0 + 0x52u, t1);
					io_write16(a0 + 0x50u, t1 >> 16);
					t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
					io_write16(a0 + 0x56u, t2);
					io_write16(a0 + 0x54u, t2 >> 16);
				}
				else
				{
					io_write8(a0 + 0x186u, 0x20u);
					t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8);
					io_write16(a0 + 0x52u, t1);
					io_write16(a0 + 0x50u, t1 >> 16);
					t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
					io_write16(a0 + 0x56u, t2);
					io_write16(a0 + 0x54u, t2 >> 16);
				}
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_04CC3C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d7 = 0;

	d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04CBAE((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d6 = func_04CC8C(d6, a0);
		break;
	case 4:
		func_04CEB2(d7, a0, &d0, p_d3, p_d4, p_d5, &d6);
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
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CC42(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_04CBAE(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 0x13u, 0x18u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, 1u);
	io_write8(a0 + 0x75u, 0u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_04CC8C(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry)
	{
		func_04CE76(a0);
		return d6;
	}
	return d6;
}

void func_04CC98(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_04CB7C((uint16_t)d0, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 4:
			func_04CC3C(a0, &d0, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 8:
			func_04CCC4(d7, a0);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CCC4(uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFu) | 0x40u;
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		d7 = (d7 & ~0xFFu) | (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	if (io_read8(a0 + 0x20u) == 0x31u)
		io_write8(a0 + 0x1A6u, d7);
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, ((uint8_t)d7 >> 2) + 0x40u);
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x74u, 0u);
}

void func_04CD08(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0, d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04CD34((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 4:
			func_04CD6E(a0, &d0, &d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 8:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04CD8A((uint16_t)d0, d1, d3, d7, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04CD34(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_04CE22(a0);
	else
	{
		d4 = (d4 & ~0xFFu) | (r44 & 0xFFu);
		func_047070((uint8_t)d4, a0, *p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		if (io_read8(a0 + 0x20u) == 0x31u)
			io_write8(a0 + 0x1A6u, io_read8(a0 + 0x26u));
		io_write8(a0 + 0x13u, 0x18u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}
