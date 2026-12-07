/**
 *    Name:        game_22.c
 *    Description: the game's functions, part 22 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_047C16(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		if (unk_104317 != 0u)
		{
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) == 0u)
			{
				io_write8(a0 + 0x75u, 6u);
				io_write8(a0 + 0x13u, 0x1Cu);
				io_write8(a0 + 0x16u, 0u);
			}
		}
		else
		{
			t1 = io_read8(a0 + 0x74u);
			io_write8(a0 + 0x74u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
				func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u)
				{
					io_write8(a0 + 0x75u, 6u);
					io_write8(a0 + 0x13u, 0x1Cu);
					io_write8(a0 + 0x16u, 0u);
				}
			}
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047C40(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
		io_write8(a0 + 0x13u, 0x1Cu);
		io_write8(a0 + 0x16u, 0u);
	}
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		d7 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047C80(uint32_t a0)
{
	func_047998(a0);
}

void func_047C84(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0x1Cu);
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

void func_047CD2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, 6u);
		io_write8(a0 + 0x13u, 0x1Cu);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_047CEC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d6_2 = 0;
	uint32_t d5_2 = 0, d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	r46 = 0x60u;
	d7 = 0xF0u;
	d6_2 = 0x60u;
	func_045946(d6_2, &d5_2, &d7);
	io_write8(a0 + 0x74u, d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6_2;
}

void func_047D10(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
			io_write8(a0 + 0x13u, 0x1Cu);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047D28(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
		io_write8(a0 + 0x13u, 0x1Cu);
		io_write8(a0 + 0x16u, 0u);
	}
	else
	{
		d7 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x13u, 0x1Du);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, 3u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047D60(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
		case 2:
			func_047B3A(a0);
			break;
		case 1:
			func_047D86(a0, p_d0, p_d3, p_d4, &d5, &d6);
			break;
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047D86(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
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
	case 0:
		d6 = func_047DBE(d6, a0);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_047DBE(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;

	func_0471D6(a0, &d6, &carry);
	if (carry)
	{
		func_047B96(a0);
		return d6;
	}
	return d6;
}

void func_047DCA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a1 = 0, left_caller = 0;

	a1 = io_read32(a0 + 0x40u);
	if (mem_read8(a1 + 0x2Au) == 1u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
		io_write8(a0 + 0x2Au, 0x28u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x75u, 0u);
		r49 = a1;
	}
	else
	{
		d6 = func_047E0A(d6, a0, a1);
		left_caller = 0u;
		left_caller = func_047098(a0, left_caller);
		if (left_caller != 0u)
			r49 = a1;
		else
		{
			switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
			{
			case 2:
				r49 = a1;
				func_047B3A(a0);
				break;
			case 0:
				r49 = a1;
				func_047E62(a0);
				break;
			case 1:
				r49 = a1;
				func_047E88(a0, p_d0, p_d3, p_d4, &d5, &d6);
				break;
			}
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_047E0A(uint32_t d6, uint32_t a0, uint32_t a1)
{
	uint16_t d7 = 0;

	d6 = (d6 & ~0xFFFFu) | mem_read16(a1 + 0x50u);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + data_047e52);
	d7 = (uint16_t)(mem_read16(a1 + 0x54u) + rom_047E54);
	io_write16(a0 + 0x50u, d6);
	io_write16(a0 + 0x54u, d7);
	d6 = (d6 & ~0xFFu) | mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)mem_read8(a1 + 0x30u) << 2)) + ((uint8_t)unk_104176 & 7u));
	io_write8(a0 + 0x5Du, d6);
	io_write8(a0 + 0xDDu, d6);
	io_write8(a0 + 0x15Du, d6);
	r46 = d6 & 0xFFu;
	return d6;
}

void func_047E62(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x19u, 0x20u);
	io_write8(a0 + 0x99u, 0x20u);
	io_write8(a0 + 0x119u, 0x20u);
	io_write8(a0 + 0x13u, 0x1Bu);
	io_write8(a0 + 0x16u, 0u);
}

void func_047E88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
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
	case 0:
		d6 = func_047EC0(d6, a0);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_047EC0(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry)
	{
		io_write32(a0 + 0x48u, 0x157C8u);
		io_write8(a0 + 0x36u, 0u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	return d6;
}

void func_047F02(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_047F2E(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			d6 = func_047F54(d6, a0);
			break;
		case 2:
			func_047F56(a0);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_047F2E(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		io_write8(a0 + 0x13u, 0x1Eu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_047F54(uint32_t d6, uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 0:
		return func_047FA8(d6, a0);
	case 1:
		func_047FC8(a0);
		return d6;
	case 2:
		func_047FD4(a0);
		return d6;
	case 3:
		func_047FEE(a0);
		return d6;
	case 4:
		func_047FF2(a0);
		return d6;
	case 5:
		func_048046(a0);
		return d6;
	case 6:
		func_04805C(a0);
		return d6;
	case 7:
		func_048066(a0);
		return d6;
	case 8:
		func_048072(a0);
		return d6;
	}
	unreachable();
}

void func_047F56(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x75u, 0u);
	io_write32(a0 + 0x48u, 0x156CCu);
	io_write8(a0 + 0x36u, 0u);
}

uint32_t func_047FA8(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry)
	{
		io_write32(a0 + 0x48u, 0x15720u);
		io_write8(a0 + 0x36u, 0u);
		io_write8(a0 + 0x74u, 1u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	return d6;
}

void func_047FC8(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_047FD4(uint32_t a0)
{
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x28u, 0xC0u);
	io_write8(a0 + 0x26u, 0xC0u);
	io_write8(a0 + 0xA6u, 0xC0u);
	io_write8(a0 + 0x126u, 0xC0u);
}

void func_047FEE(uint32_t a0)
{
	func_047998(a0);
}

void func_047FF2(uint32_t a0)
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
		io_write8(a0 + 0x75u, 7u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x74u, 0x10u);
}

void func_048046(uint32_t a0)
{
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		t1 = io_read8(a0 + 0x74u);
		io_write8(a0 + 0x74u, t1 - 1u);
		if (t1 == 1u)
			io_write8(a0 + 0x75u, 6u);
	}
}

void func_04805C(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x75u, 0u);
}

void func_048066(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_048072(uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x1Eu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x75u, 2u);
	func_047FD4(a0);
}

void func_048086(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	d1 = 0x25u;
	d3 = (d3 & ~0xFFFFu) | 0x25u;
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		r41 = d1;
	else
	{
		d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
		func_0470E4((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			r41 = d1;
			func_0480B8((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			r41 = (r41 & ~0xFFFFu) | 0x25u;
			func_0480DC(a0, &d0, &d3, p_d4, p_d5, &d6, p_a5);
			break;
		case 2:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			r41 = d1;
			func_0480EE((uint16_t)d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0480B8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_048102(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 0x2Bu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0480DC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)((*p_d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)r41;
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
		func_048102(a0);
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d7_2 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
		switch ((uint32_t)(int16_t)d7_2)
		{
		case 0:
			func_04815E(a0);
			break;
		case 4:
			func_04819C(d7_2, a0, p_d0, p_d3, p_d4, p_d5, &d6);
			break;
		case 8:
			func_0481B6(a0, p_d5, &d6);
			break;
		case 12:
			func_0481EE(a0);
			break;
		case 16:
			func_048202(a0);
			break;
		case 20:
			func_048250(a0);
			break;
		case 24:
			func_048260(d7_2, a0);
			break;
		case 28:
			func_04829A(d7_2, a0, p_d0, p_d3, p_d4, p_d5, &d6);
			break;
		case 32:
			func_0482B2(a0, p_d5, &d6);
			break;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0480EE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 != 5u)
		func_048102(a0);
	else
		func_045C66(a0);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048102(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	d7 = (uint8_t)((io_read8(a0 + 0x26u) & 0x80u) + 0x40u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
}

void func_04815E(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x1573Cu);
	if (io_read8(a0 + 0x20u) != 6u)
		io_write32(a0 + 0x48u, 0x15758u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x74u, 1u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04819C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
			func_048268(d7, a0);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0481B6(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &d7);
	func_0471C6(a0, &d6, &d7, &carry);
	if (carry == 0u)
		func_048268(d7, a0);
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		d7_2 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7_2);
		io_write8(a0 + 0xA6u, d7_2);
		io_write8(a0 + 0x126u, d7_2);
		io_write8(a0 + 0x13u, 0x2Bu);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0481EE(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
}

void func_048202(uint32_t a0)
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
		io_write8(a0 + 0x75u, 7u);
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_048250(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 6u);
}

void func_048260(uint16_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	func_048268(d7, a0);
}

void func_048268(uint32_t d7, uint32_t a0)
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

void func_04829A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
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
			io_write8(a0 + 0x75u, 6u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0482B2(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u)
		io_write8(a0 + 0x75u, 6u);
	else
	{
		d7 = io_read8(a0 + 0x28u);
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x13u, 0x2Bu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x75u, 3u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0482EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint16_t d1 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
		{
		case 0:
			d0 = (d0 & ~0xFF00u) | (r40 & 0xFF00u);
			d1 = (uint16_t)(r41 & 0xFFFFu);
			func_04830C((uint16_t)d0, d1, *p_d3, a0, p_d4, p_d5, &d6, p_a5);
			break;
		case 1:
			func_0483E4(a0, &d0, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		}
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04830C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t a5 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_0470CE(a0);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, &a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
		func_047884(a0);
	else if ((uint8_t)r44 != 0xFu)
		func_047820(d0, d1, d3, a0, p_d4, p_d5, &d6, &a5);
	else
	{
		io_write32(a0 + 0x40u, a5);
		io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) & 0xCFu);
		io_write8(a5 + 0x31u, 2u);
		io_write8(a5 + 0x34u, 0u);
		d7_2 = io_read8(a5 + 0x26u);
		io_write8(a0 + 0x26u, d7_2);
		io_write8(a0 + 0xA6u, d7_2);
		io_write8(a0 + 0x126u, d7_2);
		io_write8(a0 + 0x13u, 0x12u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x75u, 0u);
		func_048364(a0, p_d5, &d6, &a5);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_048364(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d5 = 0, d6 = 0, d7 = 0;
	uint32_t a5 = 0, d5_2 = 0;

	a5 = io_read32(a0 + 0x40u);
	mem_write32(a5 + 0x40u, a0);
	d5 = (uint16_t)((uint32_t)((uint8_t)(io_read8(a0 + 0x26u) + 8u) >> 4) << 1);
	d6 = (uint16_t)((int8_t)data_0483b4[d5] + mem_read16(a5 + 0x50u));
	d7 = (uint16_t)((int8_t)rom_0483B5[d5] + mem_read16(a5 + 0x54u));
	io_write16(a0 + 0x50u, d6);
	io_write16(a0 + 0x54u, d7);
	d5_2 = io_read8(a0 + 0x26u);
	d5_2 = d5_2 >> 4;
	io_write8(a0 + 6u, data_0483d4[d5_2]);
	r45 = d5_2;
	r46 = d6 & 0xFFu;
	*p_d5 = d5_2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a5 = a5;
}

void func_0483E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t d5_2 = 0, d6_2 = 0;

	func_0483EC(d5, d6, a0, p_d0, p_d3, p_d4);
	func_048364(a0, &d5_2, &d6_2, p_a5);
	*p_d5 = d5_2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_0483EC(uint16_t d5, uint16_t d6, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x75u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_04840C(a0);
		return;
	case 4:
		func_04841E(d5, d6, d7, a0, p_d0, p_d3, p_d4);
		return;
	case 8:
		func_04843C(a0);
		return;
	}
}

void func_04840C(uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	func_0471C6(a0, &ignored, &ignored_2, &carry);
	if (carry)
	{
		io_write8(a0 + 0x72u, 0u);
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
}

void func_04841E(uint32_t d5, uint32_t d6, uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) != 0u)
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
		return;
	}
	func_0145F4(a0, p_d0, p_d3, p_d4, &d5, &d6, &d7, &a4);
	if (io_read8(a4 + 0x12u) != 0u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_04843C(uint32_t a0)
{
	uint32_t zero = 0, carry = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &ignored_2, &ignored_3, &d7);
	io_write8(a4 + 0x27u, io_read8(a4 + 0x28u));
	io_write8(a4 + 0x29u, 0x10u);
	d7 = func_0144D6(d7, a4);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x13u, 0x12u);
	io_write8(a0 + 0x16u, 0u);
	a5 = io_read32(a0 + 0x40u);
	mem_write8(a5 + 0x26u, d7);
	mem_write8(a5 + 0xA6u, d7);
	mem_write8(a5 + 0x126u, d7);
	mem_write8(a5 + 0x13u, 0u);
	mem_write8(a5 + 0x16u, 0u);
	if (mem_read8(a5 + 0x31u) == 2u)
	{
		func_0471C6(a0, &ignored_3, &ignored, &carry);
		if (carry == 0u)
		{
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
			io_write8(a0 + 0x72u, 8u);
			return;
		}
		t1 = io_read8(a0 + 0x27u) - io_read8(a0 + 0x26u);
		d7_2 = t1;
		if ((int8_t)t1 < 0)
			d7_2 = (uint8_t)(0u - d7_2);
		if (d7_2 <= 0x20u)
		{
			io_write8(a0 + 0x13u, 0x13u);
			io_write8(a0 + 0x16u, 0u);
			mem_write8(io_read32(a0 + 0x40u) + 0x31u, 3u);
		}
	}
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	io_write8(a0 + 0x72u, 8u);
}

void func_0484D0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
			func_045B56(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 1u);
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
		func_045B6A(a0);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_045B56(a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 3:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_045C1A((uint16_t)*p_d4, a0);
		return;
	case 1:
		func_045C1C(a0);
		return;
	case 2:
		func_045C4A(a0);
		return;
	case 4:
		func_045C52(a0);
		return;
	case 5:
		func_045C66(a0);
		return;
	case 6:
		func_045C7A();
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
		func_045C7C(a0);
		return;
	case 8:
		func_0485BC();
		return;
	}
}

void func_0485BC(void)
{
}

void func_0485BE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_0485E6(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_0486FA(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_048770(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_048898(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_048950((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0485E6(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		d6 = (d6 & ~0xFFu) | m68k_shift(M68K_ROXR, (uint8_t)r46, 1u, extend, 8);
		d7_3 = io_read8(a0 + 0x6Fu) & 0xFu;
		if (d7_3 == 3u)
		{
			io_write8(a0 + 0x2Au, 0x22u);
			io_write8(a0 + 0x73u, 0u);
			r46 = d6 & 0xFFu;
		}
		else if ((uint8_t)d6 == 0u || d7_3 != 4u)
		{
			if (d7_3 == 5u)
			{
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
				d7_3 = 0x67u;
				func_00B18C(d7_3, 0u);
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
	}
	else
	{
		io_write8(a0 + 0x2Au, 0x2Au);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0486FA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048770(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
}

void func_048898(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048950(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = palettes_00fff0_ADDRESS;
	func_0470E8(d3, a0, p_d4, p_d5, &d6, &d7, &ignored);
	d6 = r46 & ~0xFFFFu;
	r41 = (r41 & ~0xFFFFu) | 0xFFF0u;
	*p_d6 = d6;
	func_04895E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_04895E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	d6 = LINKED(d6, bit_masks_0489b2[(uint16_t)d6 / 2u]);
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

void func_0489BA(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0489E2(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_048A2C(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_048A68(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_048A8E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_048AAC(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0489E2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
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

void func_048A2C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048A68(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048A8E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048AAC(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &ignored, &ignored_2, &ignored_3);
	*p_d6 = r46 & ~0xFFFFu;
	func_04895E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_048ABA(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_048AE2(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		func_048AE8(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		func_048AEE(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_048B16(a0);
		return;
	case 4:
		func_048B2A(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_048AE2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0489E2(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048AE8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_048A2C(d0, d1, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048AEE(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0;
	uint32_t d6 = 0, ignored = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, &d6, &ignored, p_a5);
	io_write8(a0 + 0x13u, 0x23u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048B16(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x74u, 0x3Fu);
	}
}

void func_048B2A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	*p_d6 = r46 & ~0xFFFFu;
	func_04895E(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

void func_048B30(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		func_048B58(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_048BD6(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_048C1C(d0, d3, a0, extend, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_048D24(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 16:
		func_048D2A((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_048B58(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	d7_2 = 6u;
	func_00B18C((uint8_t)d7_2, 0u);
	io_write8(a0 + 0x13u, 0x24u);
	io_write8(a0 + 0x16u, 0u);
	func_0145BA(d7_2, a0);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048BD6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048C1C(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t extend, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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

void func_048D24(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = 0;

	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	func_048898(d0, d3, a0, p_d4, p_d5, &d6, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_048D2A(uint8_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	func_048950(d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
}

uint32_t func_048D30(uint32_t d6, uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		return func_048D54(d6, a0);
	case 1:
		return func_048D90(d6, a0);
	case 2:
		func_048DFC(a0);
		return d6;
	case 3:
		func_048E3E(a0);
		return d6;
	}
	unreachable();
}

uint32_t func_048D54(uint32_t d6, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a1 = 0;

	r49 = io_read32(a0 + 0x40u);
	a1 = r49;
	d6 = func_047E0A(d6, a0, a1);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~8u);
	io_write8(a0 + 0x2Bu, 0u);
	io_write8(a0 + 0x26u, 0xC0u);
	io_write8(a0 + 0xA6u, 0xC0u);
	io_write8(a0 + 0x126u, 0xC0u);
	io_write8(a0 + 0x13u, 0x28u);
	io_write8(a0 + 0x16u, 0u);
	d7 = 6u;
	func_00B18C(d7, 0u);
	return d6;
}

uint32_t func_048D90(uint32_t d6, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a1 = 0;

	r49 = io_read32(a0 + 0x40u);
	a1 = r49;
	d6 = func_047E0A(d6, a0, a1);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) - 0x10u);
		io_write8(a0 + 0x5Du, 0u);
		io_write8(a0 + 0xDDu, 0u);
		io_write8(a0 + 0x15Du, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
		d7 = (uint8_t)(uint16_t)(0u - io_read8(a0 + 0x26u));
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write16(a0 + 0x78u, 0x300u);
		io_write16(a0 + 0x7Cu, 0x200u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
	return d6;
}

void func_048DFC(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0 && (int16_t)io_read16(a0 + 0x54u) <= 0x40)
	{
		io_write16(a0 + 0x54u, 0x40u);
		io_write16(a0 + 0x7Au, 0xFFE0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_048E3E(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x78u) < 0)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
	}
}

void func_048E4A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a1 = 0, left_caller = 0;

	a1 = io_read32(a0 + 0x40u);
	if (mem_read8(a1 + 0x2Au) == 1u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
		io_write8(a0 + 0x2Au, 0x28u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x75u, 0u);
		r49 = a1;
	}
	else
	{
		*p_d6 = func_047E0A(*p_d6, a0, a1);
		left_caller = 0u;
		left_caller = func_047098(a0, left_caller);
		if (left_caller != 0u)
			r49 = a1;
		else
		{
			switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
			{
			case 0:
				r49 = a1;
				func_048E92(a0);
				break;
			case 1:
				r49 = a1;
				func_048EBC(a0, p_d0, &d3, p_d4, p_d5, p_d6, p_a5);
				break;
			}
		}
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_048E92(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 0u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x19u, 0x20u);
	io_write8(a0 + 0x99u, 0x20u);
	io_write8(a0 + 0x119u, 0x20u);
	io_write8(a0 + 0x13u, 0x29u);
	io_write8(a0 + 0x16u, 0u);
}

void func_048EBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x75u))
	{
	case 0:
		d6 = func_048EE0(d6, a0);
		break;
	case 1:
		d6 = func_048F04(d6, a0);
		break;
	case 2:
		func_048F24(a0, p_d0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 3:
		func_048F80(a0);
		break;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = d6;
}

uint32_t func_048EE0(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry)
	{
		io_write8(a0 + 0x74u, TABLE8(data_01597c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	}
	return d6;
}

uint32_t func_048F04(uint32_t d6, uint32_t a0)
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
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
	}
	return d6;
}

void func_048F24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x72u);
	a6 = TABLE32(child_script_table_048f72, (uint32_t)(int16_t)(((d7 & ~0xFFu) | TABLE8(data_048f6a, (uint32_t)(int16_t)d7)) << 2));
	func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
	*p_d0 = r40 & 0xFFu;
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) + 1u);
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) & 7u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_048F80(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x75u, 0u);
}

void func_048F8E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_048FB6(a0);
		break;
	case 1:
		func_048FFC(a0, &d5, p_d6);
		break;
	case 2:
		func_04904A(a0);
		break;
	case 3:
		func_04909E(a0);
		break;
	case 4:
		func_0490E4();
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_048FB6(uint32_t a0)
{
	uint8_t d7 = 0;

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
	d7 = 6u;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x13u, 0x20u);
	io_write8(a0 + 0x16u, 0u);
}

void func_048FFC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	d4 = 0xF0u;
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		d4 = (uint8_t)(0u - d4);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d5_2 = 0x300u;
	r45 = 0x300u;
	a4 = a0;
	*p_d6 = func_014904(d4, d5_2, a4);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_04904A(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0 && (int16_t)(io_read16(a0 + 0x54u) - 0x10u) <= 0x68)
	{
		io_write16(a0 + 0x54u, 0x78u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0x180u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
	}
}

void func_04909E(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) < 0 && (int16_t)(io_read16(a0 + 0x54u) - 0x10u) <= 0x68)
	{
		io_write16(a0 + 0x54u, 0x78u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_0490E4(void)
{
}

void func_0490E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d2 = 0, d7_2 = 0;
	uint32_t a6 = 0, d7 = 0;
	uint32_t t1 = 0;

	d0 = (d0 & ~0xFFFFu) | box_04912e;
	r40 = (r40 & ~0xFFFFu) | (d0 & 0xFFFFu);
	r41 = (r41 & ~0xFFFFu) | rom_049130;
	d2 = rom_049132;
	r42 = (r42 & ~0xFFFFu) | d2;
	d3 = (d3 & ~0xFFFFu) | rom_049134;
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		r42 = (r42 & ~0xFFFFu) | (uint16_t)(0u - d2);
	switch (io_read8(a0 + 0x2Au))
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
		func_0491D2((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 1:
		func_0493BA((uint16_t)d0, a0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 2:
		func_0494E0((uint16_t)d0, a0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 3:
		func_049670((uint16_t)d0, a0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 4:
		func_04976A((uint16_t)d0, a0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 5:
		func_049862((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 6:
		func_049A90((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 7:
		func_049BD2((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 8:
		func_049CC2((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 9:
		func_049FCC((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 14:
		func_04A15A((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 15:
		func_04A21A((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 16:
		func_04A2DA((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 19:
		func_04A478((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 22:
		func_0499D2((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 23:
		func_049F1C((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 24:
	case 26:
		func_04A4B8(a0, &d0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 25:
		func_04A7EE((uint16_t)d0, a0, &d3, p_d4, p_d5, &d6, p_a5);
		break;
	case 32:
	case 33:
		func_04A9A4((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 34:
		func_04AC90((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 35:
		func_04AD72((uint8_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 36:
	case 37:
		func_04ADDC((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	case 38:
		func_04A8BC((uint16_t)d0, d3, a0, p_d4, p_d5, &d6, p_a5);
		break;
	}
	t1 = io_read32(a0 + 0x40u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = d7;
		d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		d7_2 = (uint16_t)(io_read16(a0 + 0x54u) - 0x20u);
		mem_write16(a6 + 0x50u, d6);
		mem_write16(a6 + 0x54u, d7_2);
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = d6;
}

void func_0491D2(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, &d4, p_d5, &ignored, &ignored_2, &ignored_3);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			d6 = (uint16_t)r42;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = LINKED(r44, d4 & 0xFFFFu);
			if (carry == 0u)
			{
				io_write8(a0 + 0x2Au, 6u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
			}
			else if ((uint8_t)r44 != 3u)
			{
				d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)r41;
				func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = LINKED(r44, d4 & 0xFFFFu);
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
					switch ((uint32_t)(int8_t)r44)
					{
					case 3:
						d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
						d1 = (uint16_t)(r41 & 0xFFFFu);
						d2 = (uint16_t)(r42 & 0xFFFFu);
						d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
						func_0492B8(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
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
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
				d1 = (uint16_t)(r41 & 0xFFFFu);
				d2 = (uint16_t)(r42 & 0xFFFFu);
				d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
				func_0492B8(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
			}
		}
		else
		{
			d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)r41;
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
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
				io_write8(a0 + 0x13u, 0u);
				io_write8(a0 + 0x16u, 0u);
				d7 = func_014526(d7);
				io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 1u);
			}
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0492B8(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
		{
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else
			func_0492DA(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0492DA(uint32_t a0)
{
	io_write8(a0 + 0x26u, 0u - io_read8(a0 + 0x26u));
	io_write8(a0 + 0xA6u, 0u - io_read8(a0 + 0xA6u));
	io_write8(a0 + 0x126u, 0u - io_read8(a0 + 0x126u));
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void unreached_0492fa(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) != 0u)
	{
		unreached_04931a(a0);
		return;
	}
	if ((d4 & 0x400u) != 0u)
	{
		unreached_04932e(a0);
		return;
	}
	mem_write8(a0 + 0x2Au, 5u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void unreached_04931a(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 8u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void unreached_04932e(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 9u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void func_049342(uint32_t a0)
{
	func_0492DA(a0);
}

void func_049344(uint32_t a0)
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

void func_049372(uint32_t a0)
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

void func_04937A(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_04938E(void)
{
}

void func_049390(void)
{
}

void func_049392(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0493A6(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x26u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0493BA(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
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
	func_0470E4(d0, d1, *p_d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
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
	d7 = (uint16_t)((*p_d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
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
	case 7:
	case 8:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_049392(a0);
		return;
	case 0:
		func_049478((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	}
}

void func_049478(uint8_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	func_0494AC(d0, a0, p_d3, &d5, &d6, p_a5);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_04947a(uint8_t d0, uint32_t d3, uint16_t d4, uint32_t d7, uint32_t a0)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = (d7 & ~0xFFu) | mem_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	if ((uint8_t)d7 < 0x1Eu)
	{
		func_0494AC(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	d7 = func_014526(d7);
	if ((uint8_t)d7 >= 0x40u)
	{
		func_0494AC(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((uint8_t)d7 >= 0x20u)
	{
		if ((d4 & 0x200u) != 0u)
		{
			unreached_04931a(a0);
			return;
		}
		func_0494AC(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	if ((d4 & 0x400u) == 0u)
	{
		func_0494AC(d0, a0, &d3, &ignored, &ignored_2, &ignored_3);
		return;
	}
	unreached_04932e(a0);
}

void func_0494AC(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u || io_read32(a0 + 0x40u) == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04A7BE(d0, a0, p_d3, &d5, &d6, p_a5);
	}
	else if (io_read8(a0 + 0x72u) == 0u)
	{
		io_write8(a0 + 0x2Au, 0x18u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		func_04A7BE(d0, a0, p_d3, &d5, &d6, p_a5);
	}
	else
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x2Au, 0x18u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			func_04A7BE(d0, a0, p_d3, &d5, &d6, p_a5);
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0494E0(uint16_t d0, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, *p_d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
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
	d7 = (uint16_t)((*p_d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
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
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)(((*p_d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x48u);
		func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry && (uint8_t)r44 == 3u)
		{
			*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
			d7 = (uint16_t)r41;
			func_047226(*p_d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
			r44 = *p_d4 & 0xFFFFu;
			if (carry)
			{
				func_0495D2(a0);
				return;
			}
			io_write8(a0 + 0x2Au, 7u);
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
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 1:
		func_049344(a0);
		return;
	case 2:
		func_049372(a0);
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
	case 3:
		func_04963A(a0);
		return;
	case 4:
		func_04963C((uint8_t)d0, a0, p_d3, p_d5, p_d6, p_a5);
		return;
	}
}

void func_0495D2(uint32_t a0)
{
	io_write8(a0 + 0x26u, 0u - io_read8(a0 + 0x26u));
	io_write8(a0 + 0xA6u, 0u - io_read8(a0 + 0xA6u));
	io_write8(a0 + 0x126u, 0u - io_read8(a0 + 0x126u));
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void unreached_0495f2(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) != 0u)
	{
		unreached_049612(a0);
		return;
	}
	if ((d4 & 0x400u) != 0u)
	{
		unreached_049626(a0);
		return;
	}
	mem_write8(a0 + 0x2Au, 0x16u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void unreached_049612(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 0x17u);
	mem_write8(a0 + 0x73u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}
