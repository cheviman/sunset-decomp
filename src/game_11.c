/**
 *    Name:        game_11.c
 *    Description: the game's functions, part 11 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_02110A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	if (d7 < 0x50u)
		d7 = 0x50u;
	if (d7 > 0xB0u)
		d7 = 0xB0u;
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02116A(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x73u, 4u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	d7 = 0xAu;
	func_00B18C(d7, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x73u, 5u);
		io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_0211C2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 4u);
}

void func_0211D2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	}
}

void func_0211F6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
		if (io_read8(a4 + 0x12u) == 0u)
			io_write8(a0 + 0x73u, 4u);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02120E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	if (d7 < 0x50u)
		d7 = 0x50u;
	if (d7 > 0xB0u)
		d7 = 0xB0u;
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, 2u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02125C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02127C(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 1:
		func_0212EA(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 2:
		func_021346(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02127C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	a6 = child_script_0212c6_ADDRESS;
	if (unk_105CA1 != 0u)
	{
		a6 = child_script_0212d8_ADDRESS;
		if (unk_105CA2 != 0u)
		{
			io_write8(a0 + 0x2Au, 1u);
			return;
		}
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 8u);
	io_write8(a0 + 0x106u, 8u);
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0212EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_013D5C(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		if (*p_d0 == 0xFu)
		{
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
			if (io_read8(a0 + 0x75u) == 0u || (unk_105CA1 != 0u && unk_105CA2 != 0u))
				func_021318(a0);
			else
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_021318(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 0x20u);
	io_write8(a0 + 0x106u, 0x20u);
}

void func_021346(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	a6 = child_script_0212c6_ADDRESS;
	if (unk_105CA1 == 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	}
	else
	{
		a6 = child_script_0212d8_ADDRESS;
		if (unk_105CA2 != 0u)
			func_021318(a0);
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
			func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02136C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0213A4(a0, p_d0, &d2, &d3, p_d4, &d5, p_d6, p_a2, p_a5);
		break;
	case 1:
		func_0213EE(a0);
		break;
	case 2:
		func_021402(d3, a0, *p_a2, p_d4, &d5, p_d6, p_a5);
		break;
	case 3:
		func_021466(d3, a0, *p_a2, p_d4, &d5, p_d6, p_a5);
		break;
	case 4:
		d5 = func_0214B0(d5, a0);
		break;
	case 5:
		func_0214EC(a0);
		break;
	case 6:
		d5 = func_021502(d5, a0);
		break;
	case 7:
		func_02152A(a0);
		break;
	case 8:
		func_02153C();
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = d5;
}

void func_0213A4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 8u);
	io_write8(a0 + 0x106u, 8u);
	a6 = child_script_0213e4_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	d7 = 0xFEu;
	func_00B18C(d7, a6);
	d7 = 9u;
	func_00B18C(d7, a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0213EE(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x7Eu, 0xFFD0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_021402(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	*p_d6 = 0u;
	d7 = 0xFFE0u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d4 &= ~0xFFu;
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
	a4 = a0;
	func_014904((uint16_t)*p_d5, a4, p_d4, p_d6);
	d7_2 = 0x4Eu;
	func_00B18C(d7_2, 0u);
}

void func_021466(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		return;
	*p_d6 = 0u;
	d7 = 0xFFE0u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

uint32_t func_0214B0(uint32_t d5, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t d5_2 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d5;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x72u, 0x84u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d5_2 = func_009724();
	d7 = 0x27u;
	func_00B18C(d7, 0u);
	return d5_2;
}

void func_0214EC(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 6u);
		io_write8(a0 + 0x16u, 0u);
	}
}

uint32_t func_021502(uint32_t d5, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 0x80u);
		unk_105830 = 1u;
		d5 = func_009728();
	}
	return d5;
}

void func_02152A(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		unk_104007++;
	}
}

void func_02153C(void)
{
}

void func_02153E(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021548, 0xCu + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02155E_ADDRESS:
		*p_d4 = func_02155E(a0);
		break;
	case func_021594_ADDRESS:
		func_021594();
		break;
	case func_021596_ADDRESS:
		func_021596(a0);
		break;
	case func_0215C6_ADDRESS:
		func_0215C6(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_021636_ADDRESS:
		func_021636(a0);
		break;
	}
}

uint32_t func_02155E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x302DEu);
	a6 = type_8_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_021594(void)
{
}

void func_021596(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x80u);
	d7 = 0x40u;
	if (io_read16(a0 + 0x50u) < 0x108u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 6u, 0x40u);
	io_write16(a0 + 0x7Eu, 0xFFD0u);
}

void func_0215C6(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	*p_d6 = 0u;
	d7 = palettes_00fff0_ADDRESS;
	func_047226(d3, a0, a2, 0u, &d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		io_write8(a0 + 0x6Eu, 4u);
		d7_2 = 0x23u;
		func_00B18C(d7_2, 0u);
		d7_2 = 0x24u;
		func_00B18C(d7_2, ignored);
		d4 = (d4 & ~0xFFu) | 0x10u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			d4 = (d4 & ~0xFFFFu) | (uint16_t)(0u - d4);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		*p_d5 = (*p_d5 & ~0xFFFFu) | 0x280u;
		a4 = a0;
		*p_d4 = d4;
		func_014904((uint16_t)*p_d5, a4, p_d4, p_d6);
		return;
	}
	*p_d4 = d4;
}

void func_021636(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
}

void func_02164A(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_021662(a0);
		break;
	case 4:
		func_021696(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_021702();
		break;
	}
}

uint32_t func_021662(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x303B6u);
	a6 = type_13_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0xC0u);
	io_write16(a0 + 0x7Eu, 0xFFD0u);
	return d4;
}

void func_021696(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	*p_d6 = 0u;
	d7 = 0xFFF4u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		if (io_read16(a0 + 0x78u) != 0u)
		{
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Cu, (int16_t)(0u - io_read16(a0 + 0x7Cu)) >> 2);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			d7_2 = 0x41u;
			func_00B18C(d7_2, 0u);
			return;
		}
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 6u, 4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_021702(void)
{
}

uint32_t func_021704(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_021718(a0);
	case 4:
		func_021740();
		return d4;
	}
	unreachable();
}

uint32_t func_021718(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x304E6u);
	a6 = part_records_021738_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_021740(void)
{
}

uint32_t func_021742(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_021740();
		return d4;
	case 0:
		return func_021756(a0);
	}
	unreachable();
}

uint32_t func_021756(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x30570u);
	a6 = part_records_021738_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_021776(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_021796(a0);
		break;
	case 4:
		func_0217DC(a0);
		break;
	}
	a6 = box_01449e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_021796(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x30CCEu);
	return func_02179E(a0);
}

uint32_t func_02179E(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0217cc_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x86u, 0x80u);
	unk_105801 = 0x20u;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d7 = 3u;
	func_00B18C(d7, a6);
	return d4;
}

void func_0217DC(uint32_t a0)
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

uint32_t func_0217FA(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_02181A(a0);
		break;
	case 4:
		func_0217DC(a0);
		break;
	}
	a6 = box_01449e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02181A(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x30FD0u);
	return func_02179E(a0);
}

uint32_t func_021826(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021830, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02184E_ADDRESS:
		d4 = func_02184E(a0);
		break;
	case func_021898_ADDRESS:
		func_021898();
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02184E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x312D2u);
	a6 = type_16_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_021898(void)
{
}

uint32_t func_02189A(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218a4, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_021898_ADDRESS:
		func_021898();
		break;
	case func_0218C2_ADDRESS:
		d4 = func_0218C2(a0);
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_0218C2(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0x29u);
	io_write8(a0 + 0x16Cu, 0x2Cu);
	io_write8(a0 + 0x1ECu, 0x29u);
	io_write8(a0 + 0x26Cu, 0x29u);
	io_write8(a0 + 0xECu, 0x31u);
	return func_02184E(a0);
}

uint32_t func_0218E4(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0218ee, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_021898_ADDRESS:
		func_021898();
		break;
	case func_02190C_ADDRESS:
		d4 = func_02190C(a0);
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_02190C(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0x2Au);
	io_write8(a0 + 0x16Cu, 0x2Cu);
	io_write8(a0 + 0x1ECu, 0x2Au);
	io_write8(a0 + 0x26Cu, 0x2Au);
	io_write8(a0 + 0xECu, 0x31u);
	return func_02184E(a0);
}

void func_02192E(uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_021942(a0);
		return;
	case 4:
		func_021948();
		return;
	}
}

void func_021942(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_021948(void)
{
}

uint32_t func_02194A(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_021954, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_021966_ADDRESS:
		return func_021966(a0);
	case func_0219EE_ADDRESS:
		func_0219EE(a0);
		return d4;
	case func_021A16_ADDRESS:
		func_021A16();
		return d4;
	case func_021A18_ADDRESS:
		func_021A18();
		return d4;
	}
	unreachable();
}

uint32_t func_021966(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x321FAu);
	a6 = dark_horse_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_0219EE(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0;

	a4 = a0 + 0x180u;
	func_014226(a4);
	a4 = a0 + 0x200u;
	func_014226(a4);
	a4 = a0 + 0x280u;
	func_014226(a4);
	d7 = 0x88u;
	func_020EF0(d7, a0);
}

void func_021A16(void)
{
}

void func_021A18(void)
{
}

void func_021A1A(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;

	if (io_read8(a0 + 0x31u) == 0xFFu)
	{
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
		d7 = 0xFEu;
		func_00B18C(d7, 0u);
		d7 = 9u;
		func_00B18C(d7, ignored);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		unk_104317 = 1u;
		unk_104308 = 1u;
		unk_104007++;
	}
}

uint32_t func_021A5C(uint32_t a0, uint32_t left_caller)
{
	uint32_t left_caller_2 = 0;

	if ((int8_t)io_read8(a0 + 0x31u) >= 0)
		return left_caller;
	io_write8(a0 + 0x2Au, 5u);
	io_write8(a0 + 0x73u, 0u);
	left_caller_2 = 1u;
	return left_caller_2;
}

void func_021A72(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch (io_read8(*p_a0 + 0x2Au))
	{
	case 0:
		func_021A9E(*p_a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		return;
	case 1:
		func_021BB6(*p_a0);
		return;
	case 2:
		func_021BFC(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 3:
		func_021DAC(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6);
		return;
	case 4:
		func_021F7C(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 5:
		*p_d5 = func_0220A2(*p_d5, *p_a0);
		return;
	}
}

void func_021A9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_021ACE(a0);
		break;
	case 1:
		func_021ADA(a0);
		break;
	case 2:
		func_021AFA(a0);
		break;
	case 3:
		func_021B0E(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 4:
		*p_d5 = func_021B50(*p_d5, a0);
		break;
	case 5:
		func_021B7E(a0);
		break;
	case 6:
		func_021BA4(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_021ACE(uint32_t a0)
{
	io_write8(a0 + 0x72u, 0x80u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_021ADA(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		io_write16(a0 + 0x78u, 0u - io_read16(a0 + 0x76u));
	}
}

void func_021AFA(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) <= 0x160u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Au, 0x40u);
	}
}

void func_021B0E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	if ((int16_t)io_read16(a0 + 0x78u) >= 0)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 4u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x72u, 0xBEu);
		a6 = child_script_021b48_ADDRESS;
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
		if (*p_d0 == 0xFu)
			io_write32(*p_a2 + 0x40u, a0);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_021B50(uint32_t d5, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x72u, 0x40u);
		unk_104318 = 0u;
		d5 = func_009728();
	}
	return d5;
}

void func_021B7E(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x72u, 0x48u);
	d7 = 0x13u;
	func_00B18C(d7, 0u);
}

void func_021BA4(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
	}
}

void func_021BB6(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		break;
	}
	func_021BCE(a0);
}

void func_021BCE(uint32_t a0)
{
	uint32_t d7 = 0, left_caller = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	d7 = func_0146C0();
	if (d7 == 0u)
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write16(a0 + 0x72u, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 2u);
	io_write16(a0 + 0x72u, 0u);
}

void func_021BFC(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(*p_a0 + 0x73u))
	{
	case 0:
		func_021C30(*p_a0);
		return;
	case 1:
		func_021C42(*p_a0);
		return;
	case 2:
		func_021C6C(*p_a0);
		return;
	case 3:
		func_021C8E(*p_a0);
		return;
	case 4:
		func_021CC2(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 5:
		func_021D0E(*p_a0);
		return;
	case 6:
		func_021D30(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 7:
		func_021D8E(*p_a0);
		return;
	}
}

void func_021C30(uint32_t a0)
{
	uint32_t left_caller = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_021C42(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t left_caller = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x72u, 0x38u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0x13u;
	func_00B18C(d7, 0u);
}

void func_021C6C(uint32_t a0)
{
	uint32_t left_caller = 0;
	uint8_t t1 = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 0xBu);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_021C8E(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
	d7 = io_read16(a0 + 0x76u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x78u, d7);
}

void func_021CC2(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = *p_a0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_021A1A(a0);
	if (io_read16(a0 + 0x50u) >= 8u && io_read16(a0 + 0x50u) < 0x1F8u)
		return;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write8(a0 + 0x2Bu, io_read8(a0 + 0x2Bu) ^ 1u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
	if ((int8_t)io_read8(a0 + 0x31u) < 0)
	{
		func_013032(p_d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, &ignored, &ignored_2, p_a5, &ignored_3);
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 0x10u);
	*p_a0 = a0;
}

void func_021D0E(uint32_t a0)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	func_021A1A(a0);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = io_read16(a0 + 0x76u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x78u, d7);
}

void func_021D30(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = *p_a0;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_021A1A(a0);
	if (io_read16(a0 + 0x50u) >= 0xC0u && io_read16(a0 + 0x50u) < 0x140u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 1u);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		if ((int8_t)io_read8(a0 + 0x31u) < 0)
		{
			func_013032(p_d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, &ignored, &ignored_2, p_a5, &ignored_3);
			io_write8(a0 + 0x13u, 0xCu);
			io_write8(a0 + 0x16u, 0u);
		}
		else
		{
			a6 = child_script_021b48_ADDRESS;
			func_013D4C(a0, a6, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
			if (*p_d0 == 0xFu)
				io_write32(*p_a2 + 0x40u, a0);
		}
	}
	*p_a0 = a0;
}

void func_021D8E(uint32_t a0)
{
	uint32_t left_caller = 0;
	uint8_t t1 = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller != 0u)
		return;
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 3u);
		io_write8(a0 + 0x73u, 0u);
	}
}

void func_021DAC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;
	uint32_t left_caller = 0;

	func_021A1A(a0);
	left_caller = 0u;
	left_caller = func_021A5C(a0, left_caller);
	if (left_caller == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			func_021DEC(a0);
			break;
		case 4:
			func_021E10(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6);
			break;
		case 8:
			func_021E24(a0, &d5, &d6);
			break;
		case 12:
			func_021E88(a0);
			break;
		case 16:
			func_021EE6(a0);
			break;
		case 20:
			func_021EF6(a0);
			break;
		case 24:
			func_021F0A(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6);
			break;
		case 28:
			func_021F22(a0, &d5, &d6);
			break;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_021DEC(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x157E4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, TABLE8(data_0159fc, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

void func_021E10(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;

	func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
	if (io_read8(a4 + 0x12u) == 0u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write16(a0 + 0x72u, 0u);
	}
	else
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_021E24(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;
	uint8_t t1 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = (uint8_t)(io_read8(a0 + 0x28u) - 0x80u);
	if (d7 < 0x20u)
		d7 = 0x20u;
	if (d7 > 0xE0u)
		d7 = 0xE0u;
	d7 -= 0x80u;
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0x3A6u, d7);
	io_write8(a0 + 0x426u, d7);
	io_write8(a0 + 0x4A6u, d7);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_021E88(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x73u, 5u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) & ~4u);
	io_write8(a0 + 0x416u, io_read8(a0 + 0x416u) & ~4u);
	io_write8(a0 + 0x496u, io_read8(a0 + 0x496u) & ~4u);
	d7 = 0xAu;
	func_00B18C(d7, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x73u, 6u);
		io_write8(a0 + 0x72u, TABLE8(data_0159fc, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_021EE6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 5u);
}

void func_021EF6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write16(a0 + 0x72u, 0u);
	}
}

void func_021F0A(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
		if (io_read8(a4 + 0x12u) == 0u)
			io_write8(a0 + 0x73u, 5u);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_021F22(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = (uint8_t)(io_read8(a0 + 0x28u) - 0x80u);
	if (d7 < 0x20u)
		d7 = 0x20u;
	if (d7 > 0xE0u)
		d7 = 0xE0u;
	d7 -= 0x80u;
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0x3A6u, d7);
	io_write8(a0 + 0x426u, d7);
	io_write8(a0 + 0x4A6u, d7);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, 3u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_021F7C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(*p_a0 + 0x73u))
	{
	case 0:
		func_021FA0(*p_a0);
		return;
	case 1:
		func_021FB0(*p_a0);
		return;
	case 2:
		func_021FEA(*p_a0);
		return;
	case 3:
		func_022026(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	}
}

void func_021FA0(uint32_t a0)
{
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_021FB0(uint32_t a0)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x72u, 0x60u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Cu, 0x500u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d7 = 0x200u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x78u, d7);
	d7_2 = 0x13u;
	func_00B18C(d7_2, 0u);
}

void func_021FEA(uint32_t a0)
{
	func_021A1A(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 0x296u, io_read8(a0 + 0x296u) & ~4u);
		io_write8(a0 + 0x316u, io_read8(a0 + 0x316u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_022026(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = *p_a0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	func_021A1A(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) <= -0x800)
		io_write16(a0 + 0x7Eu, 0u);
	if (io_read16(a0 + 0x54u) <= 0x40u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0x54u, 0x40u);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		if ((int8_t)io_read8(a0 + 0x31u) < 0)
		{
			func_013032(p_d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, &ignored, &ignored_2, p_a5, &ignored_3);
			io_write8(a0 + 0x13u, 0xCu);
			io_write8(a0 + 0x16u, 0u);
		}
		if (io_read16(a0 + 0x50u) < 0xB0u || io_read16(a0 + 0x50u) >= 0x150u)
		{
			left_caller = 0u;
			left_caller = func_021A5C(a0, left_caller);
			if (left_caller == 0u)
			{
				io_write8(a0 + 0x2Au, 2u);
				io_write16(a0 + 0x72u, 0u);
			}
		}
		else
		{
			left_caller = 0u;
			left_caller = func_021A5C(a0, left_caller);
			if (left_caller == 0u)
			{
				io_write8(a0 + 0x2Au, 3u);
				io_write16(a0 + 0x72u, 0u);
			}
		}
	}
	*p_a0 = a0;
}

uint32_t func_0220A2(uint32_t d5, uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0220CA(a0);
		return d5;
	case 1:
		return func_0220E0(d5, a0);
	case 2:
		func_022102(a0);
		return d5;
	case 3:
		func_022132(a0);
		return d5;
	case 4:
		func_02215A();
		return d5;
	}
	unreachable();
}

void func_0220CA(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 0xC8u);
	io_write8(a0 + 0x13u, 8u);
	io_write8(a0 + 0x16u, 0u);
}

uint32_t func_0220E0(uint32_t d5, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		d5 = func_009728();
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 9u);
		io_write8(a0 + 0x16u, 0u);
	}
	return d5;
}

void func_022102(uint32_t a0)
{
	uint16_t d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x16u, 0u);
	d7 = 0x200u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x78u, d7);
	unk_105830 = 1u;
}

void func_022132(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) < 8u || io_read16(a0 + 0x50u) >= 0x1F8u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		unk_104007++;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
	}
}

void func_02215A(void)
{
}

void func_02215C(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a2)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_022170(a0);
		break;
	case 4:
		*p_a2 = func_02219E(a0, *p_a2);
		break;
	}
}

uint32_t func_022170(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x33ED8u);
	a6 = type_62_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x32u, 0x78u);
	return d4;
}

uint32_t func_02219E(uint32_t a0, uint32_t a2)
{
	uint32_t d7 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	t1 = io_read32(a0 + 0x40u);
	d7 = t1;
	if (t1 == 0u)
	{
		if (unk_104007 == 0u)
		{
			t2 = io_read16(a0 + 0x32u);
			io_write16(a0 + 0x32u, t2 - 1u);
			if (t2 == 1u)
				io_write16(a0 + 2u, 0u);
			return a2;
		}
	}
	else
	{
		a2 = d7;
		if (mem_read8(a2 + 0x2Au) < 4u)
		{
			if (unk_104007 == 0u)
			{
				t2 = io_read16(a0 + 0x32u);
				io_write16(a0 + 0x32u, t2 - 1u);
				if (t2 == 1u)
					io_write16(a0 + 2u, 0u);
				return a2;
			}
			io_write16(a0 + 2u, 0u);
			return a2;
		}
	}
	io_write16(a0 + 2u, 0u);
	return a2;
}

uint32_t func_0221C2(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0221cc, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0221DE_ADDRESS:
		return func_0221DE(a0);
	case func_022266_ADDRESS:
		func_022266(a0);
		return d4;
	case func_02227A_ADDRESS:
		func_02227A(a0);
		return d4;
	case func_0222A8_ADDRESS:
		func_0222A8();
		return d4;
	}
	unreachable();
}

uint32_t func_0221DE(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x33F12u);
	a6 = el_greco_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_022266(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0;

	a4 = a0 + 0x500u;
	func_014226(a4);
	d7 = 0x8Au;
	func_020EF0(d7, a0);
}

void func_02227A(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(a0 + 0x2Au, 8u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_0222A8(void)
{
}

void func_0222AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_0222E2(a0, p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 1:
		func_0223C0(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 2:
		func_0225D0(a0);
		break;
	case 3:
		func_0226AE(a0);
		break;
	case 4:
		func_0226EE(a0);
		break;
	case 5:
		func_022738(a0);
		break;
	case 6:
		func_022770(a0, *p_a2, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 7:
		func_0229A0(a0, *p_a2, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_022A14(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0222E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_022312(a0);
		break;
	case 1:
		func_02231E(a0);
		break;
	case 2:
		*p_d5 = func_022336(*p_d5, a0);
		break;
	case 3:
		func_022358(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 4:
		func_022386(a0);
		break;
	case 5:
		func_02239C(a0);
		break;
	case 6:
		func_0223A8(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_022312(uint32_t a0)
{
	io_write8(a0 + 0x72u, 0x80u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02231E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x416u, io_read8(a0 + 0x416u) & ~4u);
		io_write8(a0 + 0x72u, 0x56u);
	}
}

uint32_t func_022336(uint32_t d5, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		d5 = func_009728();
	}
	return d5;
}

void func_022358(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	if ((io_read8(a0 + 0x316u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_104318 = 0u;
	io_write8(a0 + 0x72u, 0x20u);
	a6 = child_script_02237e_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_022386(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_02239C(uint32_t a0)
{
	io_write8(a0 + 0x72u, 1u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_0223A8(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, 0x40u);
	}
}

void func_0223C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = 0, d2 = 0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		break;
	}
	func_0223D8(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a5);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0223D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t a4 = 0, a6 = 0, d1 = 0, d2 = 0, d7 = 0, ignored = 0;
	uint8_t t1 = 0;

	func_02251A(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a5);
	if ((int16_t)io_read16(a0 + 0x40u) >= 0)
	{
		*p_d6 = (*p_d6 & ~0xFFu) | io_read8(a0 + 0x42u);
		*p_d6 = (*p_d6 & ~0xFFu) | ((uint8_t)*p_d6 >> 7);
		*p_d6 = *p_d6 ^ 1u;
		d7 = (uint16_t)(io_read16(a0 + 0x54u) + 0xBu - io_read16(a0 + 0xC0u));
		if (d7 > 0x10u)
		{
			if (io_read8(a0 + 0x30u) == 0u || (uint8_t)*p_d6 != io_read8(a0 + 0x2Bu))
			{
				io_write8(a0 + 0x2Bu, *p_d6);
				io_write8(a0 + 0x2Au, 5u);
				io_write8(a0 + 0x73u, 0u);
				*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
				*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
				return;
			}
		}
		else if (io_read8(a0 + 0x30u) != 0u || (uint8_t)*p_d6 != io_read8(a0 + 0x2Bu))
		{
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 4u);
			io_write8(a0 + 0x73u, 0u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
	}
	if (io_read8(a0 + 0x32u) != 0u)
	{
		t1 = io_read8(a0 + 0x32u);
		io_write8(a0 + 0x32u, t1 - 1u);
		if (t1 != 1u)
		{
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
	}
	func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, &d7, &a4);
	if (io_read8(a4 + 0x12u) == 0u)
	{
		*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
		*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
		return;
	}
	func_014696(a4, &ignored, &a6, &zero);
	if ((uint16_t)d1 < 0x60u)
	{
		carry = mem_read16(a6 + 0x50u) < io_read16(a0 + 0x50u);
		extend = carry;
		*p_d6 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		carry = mem_read16(a6 + 0x54u) < io_read16(a0 + 0x54u);
		extend = carry;
		*p_d5 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
		if (io_read8(a0 + 0x30u) != 0u)
		{
			if (*p_d5 == 0u)
			{
				if ((uint16_t)d2 < 0x22u)
				{
					io_write8(a0 + 0x2Bu, *p_d6);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
					*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
					*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
					return;
				}
				carry = func_0225B0((uint8_t)*p_d6, a0);
				if (carry)
				{
					io_write8(a0 + 0x2Bu, *p_d6);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
					*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
					*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
					return;
				}
				io_write8(a0 + 0x2Bu, *p_d6);
				io_write8(a0 + 0x2Au, 6u);
				io_write8(a0 + 0x73u, 0u);
				io_write8(a0 + 0x32u, 4u);
				*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
				*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
				return;
			}
			if ((uint16_t)d2 < 0x32u && ((uint16_t)d1 < 0x20u || (uint16_t)d1 >= 0x30u))
			{
				io_write8(a0 + 0x2Bu, *p_d6);
				io_write8(a0 + 0x2Au, 3u);
				io_write8(a0 + 0x73u, 0u);
				*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
				*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
				return;
			}
			carry = func_0225B0((uint8_t)*p_d6, a0);
			if (carry)
			{
				io_write8(a0 + 0x2Bu, *p_d6);
				io_write8(a0 + 0x2Au, 3u);
				io_write8(a0 + 0x73u, 0u);
				*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
				*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
				return;
			}
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 7u);
			io_write8(a0 + 0x73u, 0u);
			io_write8(a0 + 0x32u, 4u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		if ((uint16_t)d2 < 0x22u)
		{
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		if (*p_d5 == 0u)
		{
			carry = func_0225B0((uint8_t)*p_d6, a0);
			if (carry)
			{
				io_write8(a0 + 0x2Bu, *p_d6);
				io_write8(a0 + 0x2Au, 2u);
				io_write8(a0 + 0x73u, 0u);
				*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
				*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
				return;
			}
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 6u);
			io_write8(a0 + 0x73u, 0u);
			io_write8(a0 + 0x32u, 4u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		if ((uint16_t)d2 < 0x32u)
		{
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 3u);
			io_write8(a0 + 0x73u, 0u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		carry = func_0225B0((uint8_t)*p_d6, a0);
		if (carry)
		{
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 3u);
			io_write8(a0 + 0x73u, 0u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		io_write8(a0 + 0x2Bu, *p_d6);
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, 4u);
		*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
		*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
		return;
	}
	carry = mem_read16(a6 + 0x50u) < io_read16(a0 + 0x50u);
	extend = carry;
	*p_d6 = m68k_shift(M68K_ROXL, 0u, 1u, extend, 8);
	if (mem_read16(a6 + 0x54u) < io_read16(a0 + 0x54u))
	{
		carry = func_0225B0((uint8_t)*p_d6, a0);
		if (carry)
		{
			io_write8(a0 + 0x2Bu, *p_d6);
			io_write8(a0 + 0x2Au, 3u);
			io_write8(a0 + 0x73u, 0u);
			*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
			*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
			return;
		}
		io_write8(a0 + 0x2Bu, *p_d6);
		io_write8(a0 + 0x2Au, 7u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, 4u);
		*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
		*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
		return;
	}
	carry = func_0225B0((uint8_t)*p_d6, a0);
	if (carry)
	{
		io_write8(a0 + 0x2Bu, *p_d6);
		io_write8(a0 + 0x2Au, 2u);
		io_write8(a0 + 0x73u, 0u);
		*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
		*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
		return;
	}
	io_write8(a0 + 0x2Bu, *p_d6);
	io_write8(a0 + 0x2Au, 6u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x32u, 4u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_02251A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0;
	uint32_t a5 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	io_write16(a0 + 0x40u, 0xFFFFu);
	d7 = io_read8(a0 + 0x30u);
	d7 = (uint16_t)(d7 << 3);
	d0 = (uint16_t)(io_read16(a0 + 0x50u) + data_0225a0[d7 / 2u]);
	d1 = (uint16_t)(io_read16(a0 + 0x54u) + rom_0225A2[d7 / 2u]);
	d2 = rom_0225A4[d7 / 2u];
	d3 = rom_0225A6[d7 / 2u];
	a5 = SPRITE_RAM + 0x2880u;
	do
	{
		if ((io_read8(a5 + 0x60u) & 0x80u) != 0u)
		{
			d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
			t1 = io_read16(a5 + 0x50u);
			d4 = (uint16_t)(t1 - d0);
			if (t1 < d0)
				d4 = (uint16_t)(0u - d4);
			if (d4 <= d6)
			{
				d7 = io_read16(a5 + 0x66u);
				d7 = (uint16_t)(d7 + d3);
				t2 = io_read16(a5 + 0x54u);
				d5 = (uint16_t)(t2 - d1);
				if (t2 < d1)
					d5 = (uint16_t)(0u - d5);
				if (d5 <= d7 && d4 <= io_read16(a0 + 0x40u))
				{
					io_write16(a0 + 0x40u, d4);
					io_write8(a0 + 0x42u, io_read8(a5 + 0x26u));
					io_write16(a0 + 0xC0u, io_read16(a5 + 0x54u));
				}
			}
		}
		a5 += 0x80u;
	} while (a5 != SPRITE_RAM + 0x3880u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = d7;
	*p_a5 = a5;
}

uint32_t func_0225B0(uint8_t d6, uint32_t a0)
{
	uint32_t carry = 0;

	if (d6 != 0u)
	{
		if (io_read16(a0 + 0x50u) >= 0x90u)
		{
			carry = 0u;
			return carry;
		}
		carry = 1u;
		return carry;
	}
	if (io_read16(a0 + 0x50u) >= 0x170u)
	{
		carry = 1u;
		return carry;
	}
	carry = 0u;
	return carry;
}
