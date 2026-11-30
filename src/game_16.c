/**
 *    Name:        game_16.c
 *    Description: the game's functions, part 16 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

uint32_t func_027368(uint32_t a0)
{
	uint32_t a1 = 0, ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
	a1 = unk_106158;
	if (mem_read8(a1 + 0x40u) != 0u)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

void func_02737A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t ignored = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		func_02734C(a0, &d5, &d6);
	}
	*p_a1 = unk_106158;
	if (mem_read8(*p_a1 + 0x40u) != 0u)
		func_0239FE(a0, &ignored, p_a1);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02739C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027454(a0, &d1, &d2, p_d4, &d5, &d6);
		break;
	case 4:
		*p_a1 = func_027536(a0);
		break;
	case 8:
		func_027548(a0, &d5, &d6, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0273B4(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027468(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0273C8(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02747E(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0273DC(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027494(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0273F0(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0274A8(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_027404(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0274BC(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_027418(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0274D0(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_02742C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0274E4(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_027440(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0274F8(a0, &d1, &d2, p_d4);
		break;
	case 4:
		*p_a1 = func_027558(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_027454(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d5 = 0, d6 = 0;

	func_02734C(a0, &d5, &d6);
	d0 = 0x19u;
	d1 = 0xFFC0u;
	d2 = 0u;
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027468(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x14u;
	d1 = 0xFF80u;
	d2 = 0x20u;
	io_write8(a0 + 0xFu, 0x20u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_02747E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x15u;
	d1 = 0xFF80u;
	io_write8(a0 + 0xFu, 0x20u);
	d2 = 0xFFD0u;
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_027494(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x16u;
	d1 = 0xFF80u;
	d2 = 0u;
	io_write8(a0 + 0xFu, 0x20u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_0274A8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x17u;
	d1 = 0xFF80u;
	d2 = 0xFF80u;
	io_write8(a0 + 0xFu, 0x20u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_0274BC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x18u;
	d1 = 0xFF80u;
	d2 = 0x80u;
	io_write8(a0 + 0xFu, 0x20u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_0274D0(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x15u;
	d1 = 0xFF80u;
	d2 = 0u;
	io_write8(a0 + 0xFu, 0x28u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_0274E4(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x17u;
	d1 = 0xFF80u;
	d2 = 0x20u;
	io_write8(a0 + 0xFu, 0x10u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_0274F8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4)
{
	uint8_t d0 = 0;
	uint16_t d1 = 0, d2 = 0;

	d0 = 0x14u;
	d1 = 0xFF80u;
	d2 = 0u;
	io_write8(a0 + 0xFu, 0x18u);
	*p_d4 = func_02750A(d0, d1, d2, a0);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

uint32_t func_02750A(uint8_t d0, uint16_t d1, uint16_t d2, uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_027360_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x37416u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, d0);
	io_write16(a0 + 0x78u, d1);
	io_write16(a0 + 0x7Cu, d2);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_027536(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return func_027558(a0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return func_027558(a0);
}

void func_027548(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		*p_a1 = func_027558(a0);
	else
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		func_02734C(a0, &d5, &d6);
		*p_a1 = func_027558(a0);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_027558(uint32_t a0)
{
	uint32_t a1 = 0, ignored = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 2u) == 0u)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

void func_02756C(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_02759C(a0);
		break;
	case 4:
		d1 = func_027600(d1, a0);
		break;
	case 8:
		func_02763A(a0, p_d4, p_d5, p_d6, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
}

void func_027584(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_0275B0(a0);
		break;
	case 4:
		d1 = func_027600(d1, a0);
		break;
	case 8:
		func_02763A(a0, p_d4, p_d5, p_d6, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
}

uint32_t func_02759C(uint32_t a0)
{
	io_write16(a0 + 0x50u, 0x120u);
	io_write8(a0 + 0x34u, 0x1Au);
	io_write8(a0 + 0x33u, 1u);
	return func_0275C0(a0);
}

uint32_t func_0275B0(uint32_t a0)
{
	io_write16(a0 + 0x50u, 0x120u);
	io_write8(a0 + 0x34u, 6u);
	io_write8(a0 + 0x33u, 0u);
	return func_0275C0(a0);
}

uint32_t func_0275C0(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0275f8_ADDRESS;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, 0x33u);
	io_write16(a0 + 0x54u, 0xA0u);
	io_write8(a0 + 0x18u, 3u);
	io_write16(a0 + 0x78u, 0xFE00u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_027600(uint32_t d1, uint32_t a0)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	func_027652(a0);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return d1;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x7Cu, 0x200u);
	d0 = 0x200u;
	d1 = (d1 & ~0xFFu) | 2u;
	if (io_read8(a0 + 0x33u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 &= ~0xFFu;
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x35u, d1);
	io_write16(a0 + 0x40u, io_read16(a0 + 0x50u));
	io_write16(a0 + 0x42u, io_read16(a0 + 0x54u));
	return d1;
}

void func_02763A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t ignored = 0;

	func_027690(a0, p_d4, p_d5, p_d6);
	if (unk_106158 != 0u)
	{
		*p_a1 = unk_106158;
		if (mem_read8(*p_a1 + 0x31u) == 5u)
		{
			unk_1040A0 |= 0x70u;
			io_write8(IO_1C0301, unk_1040A0);
			unk_1040AD |= 0x10u;
			io_write8(IO_1C0201, unk_1040AD);
			func_0239FE(a0, &ignored, p_a1);
			return;
		}
	}
	func_027652(a0);
}

void func_027652(uint32_t a0)
{
	if (io_read8(a0 + 0xFu) < 0x28u)
	{
		io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 2u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	}
}

void func_027690(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	switch ((uint16_t)((io_read8(a0 + 0x35u) & 3u) << 2))
	{
	case 0:
		func_0276B6(a0);
		break;
	case 4:
		func_0276D2(a0, p_d4, p_d5, p_d6);
		break;
	case 8:
		func_02774C(a0);
		break;
	case 12:
		func_027768(a0, p_d4, p_d5, p_d6);
		break;
	}
}

void func_0276B6(uint32_t a0)
{
	if (io_read16(a0 + 0x54u) >= 0xACu)
	{
		io_write8(a0 + 0x26u, 0x29u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
}

void func_0276D2(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t d4 = 0, d5_2 = 0, d6 = 0, d7 = 0, ignored = 0;

	io_write8(a0 + 0x26u, io_read8(a0 + 0x26u) - 4u);
	if (io_read8(a0 + 0x26u) < 0x57u && io_read8(a0 + 0x26u) >= 0x4Eu)
		io_write8(a0 + 0x26u, 0x57u);
	d4 = io_read8(a0 + 0x26u);
	d5 = 0x1800u;
	func_014912(d5, &d4, &d6, &d7, &ignored);
	d4 = (uint16_t)(io_read16(a0 + 0x40u) - 0x20u);
	d5_2 = io_read16(a0 + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	d4 = ((d4 << 16) | (d4 >> 16)) + d6;
	d5_2 = ((d5_2 << 16) | (d5_2 >> 16)) + ((uint32_t)(int16_t)d7 << 8);
	io_write32(a0 + 0x50u, d4);
	io_write32(a0 + 0x54u, d5_2);
	if (io_read8(a0 + 0x26u) == 0x57u)
	{
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		io_write16(a0 + 0x52u, 0u);
		io_write16(a0 + 0x56u, 0u);
		io_write16(a0 + 0x7Cu, 0x200u);
		io_write16(a0 + 0x78u, 0x200u);
	}
	*p_d4 = d4;
	*p_d5 = d5_2;
	*p_d6 = d6;
}

void func_02774C(uint32_t a0)
{
	if (io_read16(a0 + 0x54u) >= 0xACu)
	{
		io_write8(a0 + 0x26u, 0xD7u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
}

void func_027768(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t d4 = 0, d5_2 = 0, d6 = 0, d7 = 0, ignored = 0;

	io_write8(a0 + 0x26u, io_read8(a0 + 0x26u) + 4u);
	if (io_read8(a0 + 0x26u) >= 0xA9u && io_read8(a0 + 0x26u) < 0xB2u)
		io_write8(a0 + 0x26u, 0xA9u);
	d4 = io_read8(a0 + 0x26u);
	d5 = 0x1800u;
	func_014912(d5, &d4, &d6, &d7, &ignored);
	d4 = (uint16_t)(io_read16(a0 + 0x40u) + 0x20u);
	d5_2 = io_read16(a0 + 0x42u);
	d6 = (uint32_t)(int16_t)d6 << 8;
	d4 = ((d4 << 16) | (d4 >> 16)) + d6;
	d5_2 = ((d5_2 << 16) | (d5_2 >> 16)) + ((uint32_t)(int16_t)d7 << 8);
	io_write32(a0 + 0x50u, d4);
	io_write32(a0 + 0x54u, d5_2);
	if (io_read8(a0 + 0x26u) == 0xA9u)
	{
		io_write8(a0 + 0x35u, 0u);
		io_write16(a0 + 0x52u, 0u);
		io_write16(a0 + 0x56u, 0u);
		io_write16(a0 + 0x7Cu, 0x200u);
		io_write16(a0 + 0x78u, 0xFE00u);
	}
	*p_d4 = d4;
	*p_d5 = d5_2;
	*p_d6 = d6;
}

void func_0277E2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_0277F6(a0);
		break;
	case 4:
		*p_a1 = func_027822(a0, *p_a1);
		break;
	}
}

uint32_t func_0277F6(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = part_records_0275f8_ADDRESS;
	io_write32(a0 + 0x4Cu, 0x38F64u);
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, 0x33u);
	io_write8(a0 + 0x18u, 3u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_027822(uint32_t a0, uint32_t a1)
{
	uint32_t a1_2 = 0, ignored = 0;

	if (unk_106158 == 0u)
	{
		if (io_read8(a0 + 0xFu) < 0x20u)
		{
			io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 2u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		}
		return a1;
	}
	a1 = unk_106158;
	if (mem_read8(a1 + 0x31u) == 5u)
	{
		func_0239FE(a0, &ignored, &a1_2);
		return a1_2;
	}
	if (io_read8(a0 + 0xFu) < 0x20u)
	{
		io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 2u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	}
	return a1;
}

uint32_t func_027852(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02785c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02786E_ADDRESS:
		return func_02786E(a0);
	case func_0278C8_ADDRESS:
		func_0278C8(a0);
		return d4;
	case func_027914_ADDRESS:
		func_027914(a0);
		return d4;
	case func_02791E_ADDRESS:
		func_02791E();
		return d4;
	}
	unreachable();
}

uint32_t func_02786E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3BD4Cu);
	a6 = hawkeye_hank_hatfield_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x75u, 0u);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_0278C8(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x43u) == 0u)
	{
		io_write8(a0 + 0x31u, 1u);
		io_write16(a0 + 0xAu, 2u);
		func_027914(a0);
		return;
	}
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	io_write8(a0 + 0x186u, 0x40u);
	d7 = 0xFEu;
	func_00B18C(d7, 0u);
	func_027914(a0);
}

void func_027914(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = 0x87u;
	func_020EF0(d7, a0);
	func_02791E();
}

void func_02791E(void)
{
}

void func_02792E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;

	if (io_read16(a0 + 0x34u) != 0u)
		io_write16(a0 + 0x34u, io_read16(a0 + 0x34u) - 1u);
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_027968(a0, p_d0, p_d5, &d6, p_a1);
		break;
	case 1:
		func_027A3C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, &d6, p_a1);
		break;
	case 2:
		func_027D28(a0, p_d0, p_d1);
		break;
	case 3:
		*p_d0 = func_027EBA(*p_d0, a0);
		break;
	case 4:
		func_027F90(a0, p_d0, p_d1, &d2, p_d3, p_d5, &d6, p_a1, p_a2);
		break;
	case 5:
		func_0280DE(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, &d6, p_a1);
		break;
	case 6:
		func_0282A0(a0, p_d0, p_d1, &d2, p_a1, p_a2);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027968(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02798C(a0, p_d0, p_a1);
		break;
	case 1:
		func_0279A4(a0);
		break;
	case 2:
		func_0279D8(a0);
		break;
	case 3:
		func_027A02(a0, &d5, &d6);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02798C(uint32_t a0, uint32_t *p_count, uint32_t *p_a1)
{
	if (unk_106104 != 0u)
		return;
	func_0285EC(p_count, p_a1);
	io_write8(a0 + 0x72u, 0x30u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_0279A4(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		d7 = 0x28u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x72u, 0x48u);
	}
}

void func_0279D8(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x26u, 0x80u);
		io_write8(a0 + 0xA6u, 0x80u);
		io_write8(a0 + 0x126u, 0x80u);
		io_write8(a0 + 0x1A6u, 0x80u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_027A02(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d6_2 = 0;
	uint32_t d5_2 = 0, d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	unk_104318 = 0u;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	io_write32(a0 + 0x48u, 0x152C8u);
	d6_2 = 0x78u;
	d7 = 0x12Cu;
	func_045946(d6_2, &d5_2, &d7);
	io_write16(a0 + 0x34u, d7);
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6_2;
}

void func_027A3C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027A70(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, p_a1);
		break;
	case 4:
		func_027ABC(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, p_a1);
		break;
	case 8:
		func_027B44(a0, &d5, &d6);
		break;
	case 12:
		func_027BA8(a0);
		break;
	case 16:
		func_027BEC(a0);
		break;
	case 20:
		func_027BFC(d7, a0);
		break;
	case 24:
		func_027C72(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, p_a1);
		break;
	case 28:
		func_027CB0(a0, &d5, &d6);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027A70(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t a4 = 0, d7_2 = 0;

	carry = func_02856A(a0);
	if (carry == 0u)
	{
		if (io_read16(a0 + 0x34u) == 0u)
		{
			d6 = 0x78u;
			d7_2 = 0x12Cu;
			func_045946((uint16_t)d6, &d5, &d7_2);
			io_write16(a0 + 0x34u, d7_2);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_028526(a0, p_d0, p_a1, &carry);
			if (carry == 0u)
			{
				func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u)
				{
					d6 = 0x78u;
					d7_2 = 0x12Cu;
					func_045946((uint16_t)d6, &d5, &d7_2);
					io_write16(a0 + 0x34u, d7_2);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
				}
				else
				{
					func_027CEC(a0, &d5, &d6);
					io_write8(a0 + 0xF3u, 1u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
					io_write8(a0 + 0x13u, 3u);
					io_write8(a0 + 0x16u, 0u);
				}
			}
		}
	}
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		if (io_read8(a0 + 0x75u) != 1u)
		{
			io_write8(a0 + 0x2Au, 6u);
			io_write8(a0 + 0x73u, 0u);
		}
		else if (io_read16(a0 + 0x34u) == 0u)
		{
			d6 = 0x78u;
			d7_2 = 0x12Cu;
			func_045946((uint16_t)d6, &d5, &d7_2);
			io_write16(a0 + 0x34u, d7_2);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_028526(a0, p_d0, p_a1, &carry);
			if (carry == 0u)
			{
				func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u)
				{
					d6 = 0x78u;
					d7_2 = 0x12Cu;
					func_045946((uint16_t)d6, &d5, &d7_2);
					io_write16(a0 + 0x34u, d7_2);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
				}
				else
				{
					func_027CEC(a0, &d5, &d6);
					io_write8(a0 + 0xF3u, 1u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
					io_write8(a0 + 0x13u, 3u);
					io_write8(a0 + 0x16u, 0u);
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027ABC(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t a4 = 0, d7_2 = 0;

	carry = func_02856A(a0);
	if (carry == 0u)
	{
		if (io_read16(a0 + 0x34u) == 0u)
		{
			d6 = 0x78u;
			d7_2 = 0x12Cu;
			func_045946((uint16_t)d6, &d5, &d7_2);
			io_write16(a0 + 0x34u, d7_2);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_028526(a0, p_d0, p_a1, &carry);
			if (carry)
				func_027AFA(d7, a0);
			else
			{
				func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u || (io_read8(a4 + 0x60u) & 0x40u) == 0u)
				{
					d6 = 0x78u;
					d7_2 = 0x12Cu;
					func_045946((uint16_t)d6, &d5, &d7_2);
					io_write16(a0 + 0x34u, d7_2);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
				}
				else
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			}
		}
	}
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		if (io_read8(a0 + 0x75u) != 1u)
		{
			io_write8(a0 + 0x2Au, 6u);
			io_write8(a0 + 0x73u, 0u);
		}
		else if (io_read16(a0 + 0x34u) == 0u)
		{
			d6 = 0x78u;
			d7_2 = 0x12Cu;
			func_045946((uint16_t)d6, &d5, &d7_2);
			io_write16(a0 + 0x34u, d7_2);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_028526(a0, p_d0, p_a1, &carry);
			if (carry)
				func_027AFA(d7, a0);
			else
			{
				func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u || (io_read8(a4 + 0x60u) & 0x40u) == 0u)
				{
					d6 = 0x78u;
					d7_2 = 0x12Cu;
					func_045946((uint16_t)d6, &d5, &d7_2);
					io_write16(a0 + 0x34u, d7_2);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 0u);
				}
				else
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027AFA(uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	if ((d7 & 1u) != 0u)
	{
		io_write8(a0 + 0x2Au, 2u);
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0xF3u, 0u);
}

void unreached_027b2c(uint32_t a0)
{
	mem_write8(a0 + 0x2Au, 4u);
	mem_write8(a0 + 0x73u, 0u);
}

void func_027B44(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	carry = func_02856A(a0);
	if (carry == 0u)
	{
		func_027CEC(a0, &d5, &d6);
		if (io_read8(a0 + 0xF3u) != 0u)
		{
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
			io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
		}
		else
		{
			t1 = io_read8(a0 + 0x72u);
			io_write8(a0 + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
				io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
			}
			else
			{
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
				io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
			}
		}
	}
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		if (io_read8(a0 + 0x75u) != 1u)
		{
			io_write8(a0 + 0x2Au, 6u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_027CEC(a0, &d5, &d6);
			if (io_read8(a0 + 0xF3u) != 0u)
			{
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
				io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
			}
			else
			{
				t1 = io_read8(a0 + 0x72u);
				io_write8(a0 + 0x72u, t1 - 1u);
				if (t1 == 1u)
				{
					io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
					io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
					io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
				}
				else
				{
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
					io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
					io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
					io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
					io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
				}
			}
		}
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027BA8(uint32_t a0)
{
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
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0xF3u, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x73u, 6u);
		io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_027BEC(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 5u);
}

void func_027BFC(uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(a0 + 0xF5u) == 0u)
	{
		d7 = func_014526(d7);
		if ((d7 & 0xFu) >= 8u)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
			return;
		}
		io_write8(a0 + 0x73u, 1u);
		func_027C38(a0);
		return;
	}
	if (io_read8(a0 + 0xF5u) == 1u)
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0xF5u, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 2u);
	io_write8(a0 + 0xF5u, 0u);
}

void func_027C38(uint32_t a0)
{
	uint32_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
	io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)d7));
	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) + ((d7 & 0xFu) + 6u));
}

void func_027C72(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		carry = func_02856A(a0);
		if (carry == 0u)
		{
			func_028526(a0, p_d0, p_a1, &carry);
			if (carry)
				func_027AFA(d7, a0);
			else
			{
				t1 = io_read8(a0 + 0x72u);
				io_write8(a0 + 0x72u, t1 - 1u);
				if (t1 == 1u)
				{
					io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
					func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
					if (io_read8(a4 + 0x12u) == 0u)
						io_write8(a0 + 0x73u, 5u);
				}
			}
		}
		else
		{
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			if (io_read8(a0 + 0x75u) != 1u)
			{
				io_write8(a0 + 0x2Au, 6u);
				io_write8(a0 + 0x73u, 0u);
			}
			else
			{
				func_028526(a0, p_d0, p_a1, &carry);
				if (carry)
					func_027AFA(d7, a0);
				else
				{
					t1 = io_read8(a0 + 0x72u);
					io_write8(a0 + 0x72u, t1 - 1u);
					if (t1 == 1u)
					{
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
						if (io_read8(a4 + 0x12u) == 0u)
							io_write8(a0 + 0x73u, 5u);
					}
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027CB0(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = 0;
	uint32_t d5_2 = 0, d6_2 = 0;

	carry = func_02856A(a0);
	if (carry)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		if (io_read8(a0 + 0x75u) != 1u)
		{
			io_write8(a0 + 0x2Au, 6u);
			io_write8(a0 + 0x73u, 0u);
			return;
		}
	}
	func_027CEC(a0, &d5_2, &d6_2);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
	io_write8(a0 + 0x73u, 3u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_027CEC(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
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
	io_write8(a0 + 0x1A6u, d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027D28(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t d0 = *p_d0;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		*p_d1 = func_027D50(a0);
		break;
	case 1:
		d0 = func_027D8A(d0, a0);
		break;
	case 2:
		d0 = func_027DE0(d0, a0);
		break;
	case 3:
		d0 = func_027E24(d0, a0);
		break;
	case 4:
		func_027E68(a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
}

uint32_t func_027D50(uint32_t a0)
{
	uint32_t d1 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d1 = 0x40u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d1 = (uint8_t)(0u - d1);
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xA6u, d1);
	io_write8(a0 + 0x126u, d1);
	io_write8(a0 + 0x1A6u, d1);
	return d1;
}

uint32_t func_027D8A(uint32_t d0, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d0;
	d0 = (d0 & ~0xFFFFu) | 0x400u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write16(a0 + 0x7Cu, 0x180u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 8u);
	io_write16(a0 + 0x40u, d0);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	return d0;
}

uint32_t func_027DE0(uint32_t d0, uint32_t a0)
{
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x40u);
	if ((uint16_t)d0 < io_read16(a0 + 0x54u))
		return d0;
	io_write16(a0 + 0x54u, d0);
	func_01CCD6(a0);
	d0 = (d0 & ~0xFFFFu) | 0x20u;
	if (io_read8(a0 + 0x26u) != 0x40u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	return d0;
}

uint32_t func_027E24(uint32_t d0, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d0;
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 8u);
	d0 = (d0 & ~0xFFFFu) | 0x10u;
	if (io_read8(a0 + 0x26u) != 0x40u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	return d0;
}

void func_027E68(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(a0 + 0x75u) == 0u)
	{
		io_write8(a0 + 0xF5u, 2u);
		io_write8(a0 + 0xF3u, 1u);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	if (io_read8(a0 + 0x75u) == 1u)
	{
		io_write8(a0 + 0xF5u, 1u);
		io_write8(a0 + 0xF3u, 1u);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 5u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0xF3u, 1u);
	func_027C38(a0);
}

uint32_t func_027EBA(uint32_t d0, uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		return func_027EE6(d0, a0);
	case 1:
		return func_027F14(d0, a0);
	case 2:
		return func_027F48(d0, a0);
	case 3:
		func_027F62(a0);
		return d0;
	case 4:
		func_027F7E(a0);
		return d0;
	case 5:
		func_027F8E();
		return d0;
	}
	unreachable();
}

uint32_t func_027EE6(uint32_t d0, uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x18u);
	io_write16(a0 + 0x1C0u, d0);
	io_write16(a0 + 0x1FCu, 0u);
	io_write16(a0 + 0x1FEu, 0xFFC0u);
	return d0;
}

uint32_t func_027F14(uint32_t d0, uint32_t a0)
{
	uint8_t d7 = 0;

	d0 = func_0285A2(d0, a0);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		d7 = 0x42u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x72u, 0x42u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return d0;
}

uint32_t func_027F48(uint32_t d0, uint32_t a0)
{
	uint8_t t1 = 0;

	d0 = func_0285A2(d0, a0);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
	}
	return d0;
}

void func_027F62(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		unk_105830 = 1u;
		io_write16(a0 + 0x34u, 0x12Cu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_027F7E(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_027F8E();
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_104007++;
	func_027F8E();
}

void func_027F8E(void)
{
}

void func_027F90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	func_0284C8(a0, p_d0, &d1, p_a1, p_a2);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027FB4(d7, a0, p_d0, &d1, &d2, p_a1);
		break;
	case 4:
		func_028018(a0, p_d0, p_d5, &d6, p_a1);
		break;
	case 8:
		func_028060(a0, p_d0, &d1, &d2, &d3, p_d5, p_a1, p_a2);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027FB4(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a1)
{
	uint8_t d1 = 0;
	uint16_t d0 = 0, d2 = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d7 = func_014526(d7);
	*p_a1 = unk_1061C0(d7 & 3u);
	d2 = 0x100u;
	d1 = 0x40u;
	t1 = mem_read16(*p_a1 + 0x50u) - io_read16(a0 + 0x50u);
	d0 = t1;
	if ((int16_t)t1 < 0)
	{
		d2 = (uint16_t)(0u - d2);
		d1 = (uint8_t)(0u - d1);
		d0 = (uint16_t)(0u - d0);
	}
	if ((uint8_t)d0 == 0u)
		d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 1u));
	io_write8(a0 + 0x72u, (uint8_t)d0);
	io_write16(a0 + 0x78u, d2);
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xA6u, d1);
	io_write8(a0 + 0x126u, d1);
	io_write8(a0 + 0x1A6u, d1);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_028018(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t carry = 0;
	uint32_t d7 = 0;
	uint8_t t1 = 0;

	if (io_read16(a0 + 0x34u) == 0u)
	{
		d6 = 0x78u;
		d7 = 0x12Cu;
		func_045946(d6, &d5, &d7);
		io_write16(a0 + 0x34u, d7);
		io_write8(a0 + 0x2Au, 2u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		func_028526(a0, &d0, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(a0 + 0x72u);
			io_write8(a0 + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write16(a0 + 0x78u, 0u);
				if (io_read8(a0 + 0x75u) == 2u)
				{
					io_write8(a0 + 0x2Au, 5u);
					io_write8(a0 + 0x73u, 0u);
					io_write8(a0 + 0x13u, 6u);
					io_write8(a0 + 0x16u, 0u);
					io_write8(a0 + 0xF3u, 1u);
					func_027C38(a0);
				}
				else
				{
					io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
					io_write8(a0 + 0x2Au, 1u);
					io_write8(a0 + 0x73u, 0u);
					io_write8(a0 + 0x13u, 0xBu);
					io_write8(a0 + 0x16u, 0u);
					io_write8(a0 + 0xF3u, 0u);
					func_027C38(a0);
				}
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_028060(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_a1, uint32_t *p_a2)
{
	uint16_t d3 = (uint16_t)*p_d3;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a1 = 0, a2 = 0, count = 0, d5 = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	a1 = unk_1061C0_ADDRESS;
	count = 3u;
	d1 = 0xFFFFu;
	d5 = 0u;
	do
	{
		a2 = mem_read32(a1);
		a1 += 4u;
		if (mem_read8(a2 + 0x20u) == 0xEAu && mem_read8(a2 + 2u) != 0u)
		{
			d2 = (uint16_t)(mem_read16(a2 + 0x50u) - io_read16(a0 + 0x50u));
			d3 = (uint16_t)d2;
			if ((int16_t)d2 < 0)
				d2 = (uint16_t)(0u - d2);
			if (d2 < d1)
			{
				d1 = (uint16_t)d2;
				d5 = d3;
			}
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d2 = 0x100u;
	count = (count & ~0xFFu) | 0x40u;
	if ((int16_t)d5 < 0)
	{
		d2 = (uint16_t)(0u - d2);
		count = (count & ~0xFFu) | (uint8_t)(0u - count);
	}
	if ((uint8_t)d1 == 0u)
		d1 = (uint16_t)((d1 & ~0xFFu) | (uint8_t)(d1 + 1u));
	io_write8(a0 + 0x72u, (uint8_t)d1);
	io_write16(a0 + 0x78u, d2);
	io_write8(a0 + 0x26u, count);
	io_write8(a0 + 0xA6u, count);
	io_write8(a0 + 0x126u, count);
	io_write8(a0 + 0x1A6u, count);
	*p_count = count;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d5 = d5;
	*p_a1 = a1;
	*p_a2 = a2;
}

void func_0280DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02810E(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, p_a1);
		break;
	case 4:
		func_028130(a0, p_d0, &d5, &d6, p_a1);
		break;
	case 8:
		func_02818A(a0);
		break;
	case 12:
		func_0281E2(a0);
		break;
	case 16:
		func_0281F2(a0, p_d0, p_a1);
		break;
	case 20:
		func_02820C(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, p_a1);
		break;
	case 24:
		func_028234(a0, &d5, &d6);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02810E(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t a4 = 0, d7_2 = 0;

	if (io_read16(a0 + 0x34u) == 0u)
	{
		d6 = 0x78u;
		d7_2 = 0x12Cu;
		func_045946((uint16_t)d6, &d5, &d7_2);
		io_write16(a0 + 0x34u, d7_2);
		io_write8(a0 + 0x2Au, 2u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		func_028526(a0, p_d0, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) != 0u)
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_028130(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t d5 = 0, d6 = 0;
	uint8_t t1 = 0;

	func_02825C(a0, &d5, &d6);
	if (io_read8(a0 + 0xF3u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
	else
	{
		func_028526(a0, &d0, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(a0 + 0x72u);
			io_write8(a0 + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
				io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
			}
			else
			{
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) - 1u);
				io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
				io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
				io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
				io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02818A(uint32_t a0)
{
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
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0xF3u, 0u);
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

void func_0281E2(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 4u);
}

void func_0281F2(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_028526(a0, &d0, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			io_write8(a0 + 0x73u, 0u);
			func_027C38(a0);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
}

void func_02820C(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		func_028526(a0, p_d0, p_a1, &carry);
		if (carry)
		{
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			t1 = io_read8(a0 + 0x72u);
			io_write8(a0 + 0x72u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				func_0145F4(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u)
					io_write8(a0 + 0x73u, 4u);
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_028234(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = 0, d6 = 0;

	func_02825C(a0, &d5, &d6);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
	io_write8(a0 + 0x73u, 2u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02825C(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	if (d7 >= 0x80u)
	{
		if (d7 < 0xC0u)
			d7 = 0xC0u;
	}
	else if ((int8_t)d7 > 0x40)
		d7 = 0x40u;
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x1A6u, d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0282A0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0282D0(a0, &d1, &d2);
		break;
	case 1:
		func_028310(a0, p_d0, &d1, p_a1, p_a2);
		break;
	case 2:
		func_028344(a0);
		break;
	case 3:
		func_028360(a0);
		break;
	case 4:
		*p_d0 = func_0283BA(a0);
		break;
	case 5:
		func_028430(a0);
		break;
	case 6:
		func_028464(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0282D0(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint8_t d1_2 = 0;
	uint16_t d2_2 = 0;

	if (io_read16(a0 + 0x50u) < 0x118u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0x73u, 2u);
		return;
	}
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0x16u, 0u);
	d2_2 = 0x100u;
	d1_2 = 0x40u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
	{
		d2_2 = (uint16_t)(0u - d2_2);
		d1_2 = (uint8_t)(0u - d1_2);
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x78u, d2_2);
	io_write8(a0 + 0x26u, d1_2);
	io_write8(a0 + 0xA6u, d1_2);
	io_write8(a0 + 0x126u, d1_2);
	io_write8(a0 + 0x1A6u, d1_2);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2_2;
}

void func_028310(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;

	func_0284C8(a0, p_count, &d1, p_a1, p_a2);
	if (io_read16(a0 + 0x50u) >= 0x118u)
	{
		io_write16(a0 + 0x78u, 0xFF00u);
		d1 = (d1 & ~0xFFu) | 0xC0u;
		io_write8(a0 + 0x26u, d1);
		io_write8(a0 + 0xA6u, d1);
		io_write8(a0 + 0x126u, d1);
		io_write8(a0 + 0x1A6u, d1);
	}
	else
	{
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0x73u, 2u);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_028344(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 8u);
	io_write8(a0 + 0x16u, 0u);
	func_01CCD6(a0);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
}

void func_028360(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		io_write8(a0 + 0x106u, 0x20u);
		io_write8(a0 + 0x186u, 0x20u);
		io_write32(a0 + 0xD4u, io_read32(a0 + 0x54u));
		io_write16(a0 + 0xC2u, 0u);
		io_write16(a0 + 0xC0u, 0u);
		io_write16(a0 + 0xFEu, 0xFFC0u);
		io_write16(a0 + 0xFCu, 0x240u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write16(a0 + 0x40u, 0x64u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

uint32_t func_0283BA(uint32_t a0)
{
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0;

	t1 = io_read32(a0 + 0x50u) + 0x20000u;
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	io_write16(a0 + 0xD4u, io_read16(a0 + 0xD4u) - 4u);
	io_write16(a0 + 0xFCu, io_read16(a0 + 0xFCu) + io_read16(a0 + 0xFEu));
	d0 = (uint32_t)(int16_t)io_read16(a0 + 0xFCu) << 8;
	t2 = io_read32(a0 + 0xC0u) + d0;
	io_write16(a0 + 0xC2u, t2);
	io_write16(a0 + 0xC0u, t2 >> 16);
	if ((int32_t)t2 < 0)
	{
		io_write16(a0 + 0xC2u, 0u);
		io_write16(a0 + 0xC0u, 0u);
	}
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xD4u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + io_read16(a0 + 0xC0u));
	io_write16(a0 + 0x54u, d0);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x40u);
	if (io_read16(a0 + 0xD4u) <= (uint16_t)d0)
	{
		io_write16(a0 + 0x54u, d0);
		io_write16(a0 + 0xFEu, 0u);
		io_write16(a0 + 0xFCu, 0u);
		io_write16(a0 + 0xC2u, 0u);
		io_write16(a0 + 0xC0u, 0u);
		io_write16(a0 + 0xD6u, 0u);
		io_write16(a0 + 0xD4u, 0u);
		io_write16(a0 + 0x78u, 0x200u);
		io_write16(a0 + 0x7Cu, 0xFC00u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return d0;
}

void func_028430(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_028464(uint32_t a0)
{
	uint8_t d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x43u, 1u);
	io_write8(a0 + 0x72u, TABLE8(rank_pairs_01593c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	d7 = 0x40u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d7 = (uint8_t)(0u - d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x2Au, 5u);
	io_write8(a0 + 0x73u, 0u);
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xDFu);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
}

void func_0284C8(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint32_t a1 = 0, a2 = 0, count = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	a1 = unk_1061C0_ADDRESS;
	count = 3u;
	for (;;)
	{
		a2 = mem_read32(a1);
		a1 += 4u;
		if (mem_read8(a2 + 0x20u) == 0xEAu && mem_read8(a2 + 2u) != 0u)
		{
			t1 = mem_read16(a2 + 0x50u);
			t2 = io_read16(a0 + 0x50u) + 8u;
			d1 = (uint16_t)(t2 - t1);
			if (t1 <= t2 && d1 < 0x20u)
			{
				io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
				break;
			}
		}
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
			break;
		}
	}
	*p_count = count;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_a1 = a1;
	*p_a2 = a2;
}

uint32_t stream_handler_028506(uint32_t d0, uint32_t a0, uint32_t a4)
{
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 0x14u);
	io_write16(a4 + 0xCu, d0);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 1u);
	io_write16(a4 + 8u, d0);
	io_write16(a4 + 0x54u, d0);
	stream_handler_0136ca(a4);
	return d0;
}

void func_028526(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t a1 = *p_a1;
	uint32_t carry = *p_carry;

	carry = 0u;
	if (io_read8(a0 + 0xF3u) == 0u)
	{
		a1 = SPRITE_RAM + 0x2880u;
		do
		{
			if (io_read8(a1 + 2u) != 0u)
			{
				d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(a0 + 0x3Cu) + 0x28u);
				if (d0 < 0x50u)
				{
					d0 = (uint16_t)(io_read16(a1 + 0x54u) - io_read16(a0 + 0x3Eu) + 0x28u);
					carry = d0 < 0x50u;
					if (d0 < 0x50u)
						break;
				}
			}
			a1 += 0x80u;
			carry = a1 < SPRITE_RAM + 0x3880u;
		} while (a1 < SPRITE_RAM + 0x3880u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_a1 = a1;
	*p_carry = carry;
}

uint32_t func_02856A(uint32_t a0)
{
	uint32_t carry = 0;

	if (io_read8(a0 + 0x75u) != 0u)
	{
		carry = io_read16(a0 + 0xAu) < 0x50u;
		return carry;
	}
	carry = io_read16(a0 + 0xAu) < 0x100u;
	return carry;
}

void stream_handler_028580(uint32_t a0, uint32_t a4)
{
	if ((uint8_t)(((uint8_t)(io_read8(a4 + 0x26u) - 0x38u) >> 4) - 3u) >= 3u)
	{
		stream_handler_02859a(a0, a4);
		return;
	}
	io_write8(a4 + 6u, 0x10u);
}

void stream_handler_02859a(uint32_t a0, uint32_t a4)
{
	io_write8(a4 + 6u, io_read8(a0 + 6u));
}

uint32_t func_0285A2(uint32_t d0, uint32_t a0)
{
	uint32_t t1 = 0;

	if ((io_read8(a0 + 0x182u) & 0x40u) != 0u || io_read16(a0 + 0x1FEu) == 0u)
		return d0;
	io_write16(a0 + 0x1FCu, io_read16(a0 + 0x1FCu) + io_read16(a0 + 0x1FEu));
	if (io_read16(a0 + 0x1FCu) < 0xF900u)
		io_write16(a0 + 0x1FCu, 0xF900u);
	d0 = (uint32_t)(int16_t)io_read16(a0 + 0x1FCu) << 8;
	t1 = io_read32(a0 + 0x1D4u) + d0;
	io_write16(a0 + 0x1D6u, t1);
	io_write16(a0 + 0x1D4u, t1 >> 16);
	io_write16(a0 + 0x188u, io_read16(a0 + 0x1D4u));
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x1C0u);
	if (io_read16(a0 + 0x1D4u) <= (uint16_t)d0)
	{
		io_write16(a0 + 0x188u, d0);
		io_write16(a0 + 0x1FEu, 0u);
		io_write16(a0 + 0x1FCu, 0u);
	}
	return d0;
}

void func_0285EC(uint32_t *p_count, uint32_t *p_a1)
{
	uint32_t a1 = 0, a3 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = unk_1061C0_ADDRESS;
	count = 7u;
	do
	{
		mem_write16(a1 + 2u, 0u);
		mem_write16(a1, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 4u;
	} while (t1 != 0xFFFFu);
	a1 = unk_1061C0_ADDRESS;
	a3 = SPRITE_RAM + 0x200u;
	do
	{
		if (io_read8(a3 + 2u) != 0u && io_read8(a3 + 0x20u) == 0xEAu)
		{
			mem_write32(a1, a3);
			a1 += 4u;
		}
		a3 += 0x80u;
	} while (a3 < SPRITE_RAM + 0x900u);
	*p_count = count;
	*p_a1 = a1;
}

uint32_t func_028624(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02862e, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_028640_ADDRESS:
		return func_028640(a0);
	case func_02866E_ADDRESS:
		func_02866E(a0);
		return d4;
	case func_028674_ADDRESS:
		func_028674();
		return d4;
	}
	unreachable();
}

uint32_t func_028640(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3BD4Cu);
	a6 = type_minus_22_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_02866E(uint32_t a0)
{
	io_write8(a0 + 0x31u, 1u);
	func_028674();
}

void func_028674(void)
{
}

uint32_t func_028676(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_028680, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0286AE_ADDRESS:
		return func_0286AE(a0);
	case func_028756_ADDRESS:
		func_028756();
		return d4;
	case func_028758_ADDRESS:
		func_028758(a0);
		return d4;
	case func_028786_ADDRESS:
		func_028786();
		return d4;
	}
	unreachable();
}

uint32_t func_028692(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02869c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0286D2_ADDRESS:
		return func_0286D2(a0);
	case func_028756_ADDRESS:
		func_028756();
		return d4;
	case func_028758_ADDRESS:
		func_028758(a0);
		return d4;
	case func_028786_ADDRESS:
		func_028786();
		return d4;
	}
	unreachable();
}

uint32_t func_0286AE(uint32_t a0)
{
	io_write8(a0 + 0x43u, 0u);
	io_write8(a0 + 0x6Cu, 0x56u);
	io_write8(a0 + 0xECu, 0x56u);
	io_write8(a0 + 0x16Cu, 0x56u);
	io_write8(a0 + 0x1ECu, 0x56u);
	io_write8(a0 + 0x13u, 0u);
	return func_0286F6(a0);
}

uint32_t func_0286D2(uint32_t a0)
{
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x6Cu, 0x57u);
	io_write8(a0 + 0xECu, 0x57u);
	io_write8(a0 + 0x16Cu, 0x57u);
	io_write8(a0 + 0x1ECu, 0x57u);
	io_write8(a0 + 0x43u, 1u);
	return func_0286F6(a0);
}

uint32_t func_0286F6(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3D4AAu);
	unk_104318 = 1u;
	unk_106185 = 0u;
	a6 = smith_bros_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x75u, 0u);
	io_write16(a0 + 0x34u, 0x4B0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_028756(void)
{
}

void func_028758(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	if (unk_106185 != 0u)
	{
		unk_104317 = 1u;
		unk_104308 = 1u;
		unk_104007++;
	}
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
}

void func_028786(void)
{
}

void func_028788(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_0287AC(a0);
		break;
	case 1:
		func_028848(a0);
		break;
	case 2:
		func_0288DC(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	case 3:
		func_028A0C(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0287AC(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0287D0(a0);
		return;
	case 1:
		func_0287F6(a0);
		return;
	case 2:
		func_028814(a0);
		return;
	case 3:
		func_028826(a0);
		return;
	}
}
