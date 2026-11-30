/**
 *    Name:        game_05.c
 *    Description: the game's functions, part 05 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_00CA02(void)
{
	if ((unk_10405C & 0x10u) == 0u && (unk_104058 & 0x10u) != 0u)
		unk_105E09 = 0xFFu;
}

void func_00CA20(void)
{
	uint8_t d4 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	t1 = unk_104008;
	unk_104008 = t1 - 1u;
	if (t1 == 1u && unk_104006 != 0u)
	{
		unk_104006--;
		unk_104008 = 0x3Bu;
	}
	a4 = data_00ca54;
	d7 = unk_104006;
	d4 = 0u;
	func_008CCC(d4, d7, a4);
}

void func_00CA58(void)
{
	uint8_t t1 = 0;

	func_00CA02();
	if (unk_105E09 != 0u)
	{
		unk_104005 = 0u;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
	}
	else if (unk_104006 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			unk_104005 = 0u;
			unk_104006 = 0u;
			unk_104007 = 0u;
			unk_104008 = 0u;
			unk_104009 = 0u;
			return;
		}
	}
}

void func_00CA86(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d1 = 0, d3 = 0;
	uint32_t a0 = 0, d0 = 0, d1_2 = 0, d2 = 0, d3_2 = 0;

	d0 = 0u;
	d2 = 0u;
	d1 = 0u;
	d3 = 0u;
	func_00CB86(d1, d3, &d0, &d2, p_d4, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
	unk_105E00 = d0;
	unk_105E02 = d2;
	a0 = unk_105E04_ADDRESS;
	func_001E90();
	unk_1040A1 &= ~4u;
	io_write8(TILES_603A00, unk_1040A1);
	d0 = 0u;
	d2 = 0u;
	d1_2 = 0u;
	d3_2 = 0u;
	if (unk_105E09 == 0u)
	{
		unk_1040A4 = 0x3210u;
		io_write8(TILES_603E00, 0x10u);
		io_write8(TILES_603B00, 0x32u);
		func_00CC00(&d0, &d1_2, &d2, &d3_2, p_d4, p_a4);
		if (unk_105E09 == 0u)
		{
			unk_1040A4 = 0x7654u;
			io_write8(TILES_603E00, 0x54u);
			io_write8(TILES_603B00, 0x76u);
			func_00CC00(&d0, &d1_2, &d2, &d3_2, p_d4, p_a4);
			if (unk_105E09 == 0u)
			{
				unk_1040A4 = 0xBA98u;
				io_write8(TILES_603E00, 0x98u);
				io_write8(TILES_603B00, 0xBAu);
				func_00CC00(&d0, &d1_2, &d2, &d3_2, p_d4, p_a4);
				if (unk_105E09 == 0u)
				{
					unk_1040A4 = 0xFEDCu;
					io_write8(TILES_603E00, 0xDCu);
					io_write8(TILES_603B00, 0xFEu);
					func_00CC00(&d0, &d1_2, &d2, &d3_2, p_d4, p_a4);
				}
			}
		}
	}
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d1_2);
	d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 + d3_2);
	unk_105E04 = d0;
	unk_105E06 = d2;
	unk_1040A4 = 0u;
	io_write8(TILES_603E00, 0u);
	io_write8(TILES_603B00, 0u);
	unk_105E08 = 0u;
	func_001E9A();
	unk_1040A1 |= 4u;
	io_write8(TILES_603A00, unk_1040A1);
	*p_d0 = d0;
	*p_d2 = d2;
}

void func_00CB86(uint16_t d1, uint16_t d3, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d7 = 0;
	uint32_t d4 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	uint32_t t5 = 0;

	d4 = 0x7FFFFu;
	*p_a5 = 0x5A0010u;
	*p_a6 = 0x5A0014u;
	*p_a1 = 0x5A001Cu;
	*p_a2 = 0x5A001Du;
	*p_a3 = 0x5A0018u;
	*p_a4 = 0x5A0019u;
	d7 = 0u;
	unk_1040AC |= 0x10u;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	do
	{
		io_write16(*p_a5, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		io_write16(*p_a6, d4);
		d4 = (d4 << 16) | (d4 >> 16);
		t1 = io_read8(*p_a1);
		d7 = t1;
		(void)t1;
		d0 += d7;
		t2 = io_read8(*p_a2);
		d7 = t2;
		(void)t2;
		d1 += d7;
		t3 = io_read8(*p_a3);
		d7 = t3;
		(void)t3;
		d2 += d7;
		t4 = io_read8(*p_a4);
		d7 = t4;
		(void)t4;
		d3 += d7;
		if (unk_105E09 != 0u)
			break;
		t5 = d4;
		d4 = t5 - 1u;
	} while (t5 != 0u);
	unk_1040AC &= 0xEFu;
	io_write8(SPRITE_CONTROL_5A0009, unk_1040AC);
	d0 += d1;
	d2 += d3;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d4 = d4;
}

void func_00CC00(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a4)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a4 = 0, d4 = 0, ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d4 = 0u;
	d7 = 0u;
	do
	{
		io_write8(TILES_603C00, d4);
		count = 0x7FFu;
		a4 = TILE_RAM;
		unk_1040A0 |= 8u;
		io_write8(IO_1C0301, unk_1040A0);
		do
		{
			d7 = io_read8(a4);
			a4 += 2u;
			*p_d3 = (uint16_t)(*p_d3 + d7);
			d7 = io_read8(a4);
			a4 += 2u;
			*p_d2 = (uint16_t)(*p_d2 + d7);
			d7 = io_read8(a4);
			a4 += 2u;
			*p_d1 = (uint16_t)(*p_d1 + d7);
			d7 = io_read8(a4);
			a4 += 2u;
			*p_d0 = (uint16_t)(*p_d0 + d7);
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
		t2 = io_read8(IO_1C0401);
		func_001FF2(p_d0, p_d1, p_d2, p_d3, &d4, &ignored);
		func_00CA02();
		if (unk_105E09 != 0u)
			break;
		unk_1040A0 &= ~8u;
		io_write8(IO_1C0301, unk_1040A0);
		d4 = (uint8_t)(d4 + 1u);
	} while (d4 < 0x20u);
	unk_1040A0 &= ~8u;
	io_write8(IO_1C0301, unk_1040A0);
	*p_d4 = d4;
	*p_a4 = a4;
}

void func_00CCA0(uint32_t a6, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t count_2 = (uint16_t)*p_count_2;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0, extend = 0;
	uint16_t count = 0, d6_2 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a6_2 = 0, d6 = 0;
	uint16_t t1 = 0, t8 = 0, t9 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	d6 = func_00CDA6(d6);
	t1 = mem_read16(a6);
	count = t1;
	a6 += 2u;
	if (t1 != 0u)
	{
		carry = count == 0u;
		extend = carry;
		count--;
		d1 = mem_read16(a6);
		unk_105802 = m68k_shift(M68K_LSL, 1u, d1 & 0x3Fu, extend, 16);
		a3 = a6 + 2u;
		a4 = 0x105300u;
		do
		{
			func_00CD22(&a3, &a5);
			a6_2 = mem_read32(a3);
			mem_write32(a4, a5);
			count_2 = 0xFu;
			a3 += 4u;
			a4 += 4u;
			do
			{
				d4 = mem_read16(a6_2);
				d5 = mem_read16(a5);
				d7 = ((uint32_t)d5 << 8) & 0x1F00u;
				t2 = a4;
				a4 += 2u;
				mem_write16(t2, d7);
				d6_2 = ((uint32_t)d4 << 8) & 0x1F00u;
				carry = d6_2 < d7;
				extend = carry;
				t3 = a4;
				a4 += 2u;
				mem_write16(t3, m68k_shift(M68K_ASR, (uint16_t)(d6_2 - d7), d1 & 0x3Fu, extend, 16));
				d7 = ((uint32_t)d5 << 3) & 0x1F00u;
				t4 = a4;
				a4 += 2u;
				mem_write16(t4, d7);
				d6_2 = ((uint32_t)d4 << 3) & 0x1F00u;
				carry = d6_2 < d7;
				extend = carry;
				t5 = a4;
				a4 += 2u;
				mem_write16(t5, m68k_shift(M68K_ASR, (uint16_t)(d6_2 - d7), d1 & 0x3Fu, extend, 16));
				d7 = (d5 >> 2) & 0x1F00u;
				t6 = a4;
				a4 += 2u;
				mem_write16(t6, d7);
				d6 = (d4 >> 2) & 0x1F00u;
				carry = d6 < d7;
				extend = carry;
				d6 = m68k_shift(M68K_ASR, (uint16_t)(d6 - d7), d1 & 0x3Fu, extend, 16);
				t7 = a4;
				a4 += 2u;
				mem_write16(t7, d6);
				t8 = count_2 - 1u;
				count_2 = t8;
				a6_2 += 2u;
				a5 += 2u;
			} while (t8 != 0xFFFFu);
			t9 = count - 1u;
			count = t9;
		} while (t9 != 0xFFFFu);
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | count_2;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

void func_00CD22(uint32_t *p_a3, uint32_t *p_a5)
{
	uint32_t a3 = *p_a3;

	*p_a5 = TABLE32(palette_banks_00ce52, (mem_read16(a3) & 0x300u) >> 6) + (uint16_t)((mem_read16(a3) & 0xFFu) << 5);
	a3 += 2u;
	*p_a3 = a3;
}

void func_00CD40(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_carry)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a5 = *p_a5;
	uint32_t carry = *p_carry;
	uint16_t d7 = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (unk_105802 == 0u)
		carry = 1u;
	else
	{
		a4 = 0x105300u;
		do
		{
			a5 = mem_read32(a4);
			a4 += 4u;
			if (a5 == 0u)
				a4 += 0xC0u;
			else
			{
				count = 0xFu;
				do
				{
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					d6 = d7 >> 8;
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					d6 |= (d7 & 0x1F00u) >> 3;
					d7 = mem_read16(a4);
					a4 += 2u;
					d7 += mem_read16(a4);
					a4 += 2u;
					mem_write16(a4 - 4u, d7);
					d6 |= (d7 & 0x1F00u) << 2;
					mem_write16(a5, d6);
					t1 = count - 1u;
					count = t1;
					a5 += 2u;
				} while (t1 != 0xFFFFu);
			}
		} while (a4 < 0x105798u);
		t2 = unk_105802;
		carry = t2 == 0u;
		unk_105802 = t2 - 1u;
		if (t2 == 1u)
			carry = 1u;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a5 = a5;
	*p_carry = carry;
}

uint32_t func_00CDA6(uint32_t count)
{
	uint32_t a4 = 0, d7 = 0;
	uint16_t t1 = 0;

	unk_105802 = 0u;
	a4 = 0x105300u;
	count = (count & ~0xFFFFu) | 5u;
	d7 = 0u;
	do
	{
		mem_write32(a4, d7);
		a4 += 0xC4u;
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_00CDC4(void)
{
	uint32_t a6 = 0;

	a6 = palette_table_00d16a[unk_104300];
	if (mem_read16(a6) == 0u)
		return;
	func_00CDE0(a6);
}

void func_00CDE0(uint32_t a6)
{
	uint16_t count = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, a5 = 0, a6_2 = 0, d6 = 0;
	uint16_t t1 = 0, t2 = 0;

	t1 = mem_read16(a6);
	count = t1;
	a6 += 2u;
	if (t1 == 0u)
		return;
	count--;
	a4 = 0x104736u;
	a3 = a6;
	do
	{
		a6_2 = mem_read32(a3);
		a3 += 4u;
		do
		{
			a4 += 0xAu;
			if (a4 >= 0x1049C0u)
				return;
		} while (mem_read8(a4 + 1u) != 0u);
		func_00CE32(&d6, &a5, &a6_2);
		for (;;)
		{
			d7 = mem_read16(a6_2);
			a6_2 += 2u;
			if ((d7 & 0x4000u) == 0u)
				break;
			a6_2 = mem_read32(a6_2);
		}
		d7 &= 0xFFu;
		if ((uint8_t)d6 == 0u)
			d7 |= 0x2000u;
		mem_write16(a4, d7);
		mem_write16(a5, mem_read16(a6_2));
		mem_write32(a4 + 2u, a6_2 + 2u);
		mem_write32(a4 + 6u, a5);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

void func_00CE32(uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d6 = 0;
	uint16_t d7 = 0;

	d7 = mem_read8(a6) & 0x30u;
	d6 = (uint8_t)d7;
	*p_a5 = TABLE32(palette_banks_00ce52, d7 >> 2) + (uint16_t)((mem_read16(a6) & 0xFFFu) << 1);
	a6 += 2u;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a6 = a6;
}

uint32_t func_00CE6A(uint32_t a6)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a4 = 0, a5 = 0, a6_2 = 0, ignored = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read16(a6) - 1u);
	a4 = 0x104736u;
	a3 = a6 + 2u;
	do
	{
		a6_2 = mem_read32(a3);
		a3 += 4u;
		func_00CE32(&ignored, &a5, &a6_2);
		do
		{
			a4 += 0xAu;
			if (a4 >= 0x1049C0u)
				return a5;
		} while (mem_read8(a4 + 1u) == 0u || a5 != mem_read32(a4 + 6u));
		mem_write8(a4 + 1u, 0u);
		mem_write16(a4 + 8u, 0u);
		mem_write16(a4 + 6u, 0u);
		mem_write16(a4 + 4u, 0u);
		mem_write16(a4 + 2u, 0u);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	return a5;
}

void func_00CEA4(uint32_t *p_count, uint32_t *p_d4)
{
	uint8_t d4 = (uint8_t)*p_d4;
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419A = 0u;
	a4 = 0x104740u;
	count = 0x3Fu;
	do
	{
		if (mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				a6 = mem_read32(a4 + 2u);
				a5 = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(a6);
					unk_10419A |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						a6 = mem_read32(a6 + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(a6 + 1u));
					mem_write16(a5, mem_read16(a6 + 2u));
					if ((mem_read8(a4) & 0x10u) != 0u)
						a6 -= 4u;
					else
						a6 += 4u;
					mem_write32(a4 + 2u, a6);
					break;
				}
			}
		}
		a4 += 0xAu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
}

void func_00CF2E(void)
{
	uint8_t d4 = 0;
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_10419A = 0u;
	a4 = 0x104740u;
	count = 0x3Fu;
	do
	{
		if ((mem_read8(a4) & 0x20u) != 0u && mem_read8(a4 + 1u) != 0u)
		{
			t1 = mem_read8(a4 + 1u);
			mem_write8(a4 + 1u, t1 - 1u);
			if (t1 == 1u)
			{
				a6 = mem_read32(a4 + 2u);
				a5 = mem_read32(a4 + 6u);
				for (;;)
				{
					d4 = mem_read8(a6);
					unk_10419A |= d4 & 0xFu;
					if ((d4 & 0x80u) != 0u)
					{
						mem_write8(a4 + 1u, 0u);
						break;
					}
					if ((d4 & 0x40u) != 0u)
					{
						a6 = mem_read32(a6 + 2u);
						continue;
					}
					if ((d4 & 0x20u) != 0u)
						break;
					if ((d4 & 0x10u) != 0u)
						mem_write8(a4, mem_read8(a4) ^ 0x10u);
					mem_write8(a4 + 1u, mem_read8(a6 + 1u));
					mem_write16(a5, mem_read16(a6 + 2u));
					if ((mem_read8(a4) & 0x10u) != 0u)
						a6 -= 4u;
					else
						a6 += 4u;
					mem_write32(a4 + 2u, a6);
					break;
				}
			}
		}
		a4 += 0xAu;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

uint32_t func_00CFC2(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d7 = unk_104300;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6 = palette_table_00d3c2[d7 / 4u];
	d7 = unk_105800;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	unk_105800++;
	d4 = (uint8_t)palette_step_bits_00d000[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	a6 += d7;
	func_00D050(d4, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	carry = unk_105800 < 4u;
	return carry;
}

uint32_t func_00D008(void)
{
	uint32_t carry = 0;
	uint8_t d4 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d7 = unk_104300;
	d7 = (uint8_t)((uint32_t)d7 << 2);
	a6 = palette_table_00d18a[d7 / 4u];
	d7 = unk_105800;
	d7 = (uint8_t)((uint32_t)d7 << 1);
	unk_105800++;
	d4 = (uint8_t)palette_step_bits_00d046[d7 / 2u];
	d7 = (uint8_t)((uint32_t)d7 << 1);
	a6 += d7;
	func_00D050(d4, a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	carry = unk_105800 < 4u;
	return carry;
}

void func_00D04E(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint16_t d4 = 0;

	d4 = mem_read16(a6);
	a6 += 2u;
	func_00D050((uint8_t)d4, a6, p_d5, p_d7, p_a3, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

void func_00D050(uint8_t d4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t a4 = *p_a4;

	if ((d4 & 1u) != 0u)
	{
		a4 = 0x140000u;
		d5 = 7u;
		func_00D0AC(&d5, p_a3, &a4, p_a5, &a6);
	}
	if ((d4 & 2u) != 0u)
	{
		a4 = PALETTE_RAM + 0x800u;
		d5 = 7u;
		func_00D0AC(&d5, p_a3, &a4, p_a5, &a6);
	}
	if ((d4 & 4u) != 0u)
	{
		a4 = PALETTE_RAM + 0xA00u;
		d5 = 7u;
		func_00D0AC(&d5, p_a3, &a4, p_a5, &a6);
	}
	if ((d4 & 8u) != 0u)
	{
		a4 = PALETTE_RAM + 0x400u;
		d5 = 0x1Fu;
		func_00D0AC(&d5, p_a3, &a4, p_a5, &a6);
	}
	if ((d4 & 0x10u) != 0u)
	{
		a4 = PALETTE_RAM + 0xC00u;
		d5 = 0x1Fu;
		func_00D120(&d5, p_d7, &a4);
	}
	*p_d5 = d5;
	*p_a4 = a4;
}

void func_00D0AC(uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t count = *p_count;

	*p_a5 = mem_read32(*p_a6);
	*p_a6 += 4u;
	func_00D0AE(&count, p_a3, p_a4, p_a5);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_00D0AE(uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a3 = 0;
	uint16_t t17 = 0;
	uint32_t t15 = 0, t16 = 0;

	do
	{
		a3 = mem_read32(*p_a5);
		for (uint32_t repeat = 0; repeat < 8u; repeat++)
		{
			t15 = a3;
			a3 += 4u;
			t16 = *p_a4;
			*p_a4 += 4u;
			io_write32(t16, mem_read32(t15));
		}
		t17 = count - 1u;
		count = t17;
		*p_a5 += 4u;
	} while (t17 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a3 = a3;
}

void unreached_00d0c6(uint16_t count, uint32_t a4, uint32_t a6)
{
	uint32_t a3 = 0, a5 = 0;
	uint16_t t16 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0;

	a5 = mem_read32(a6);
	do
	{
		a3 = mem_read32(a5);
		t1 = a3;
		a3 += 4u;
		t2 = a4;
		a4 += 4u;
		mem_write32(t2, mem_read32(t1) + 0x42104210u);
		t3 = a3;
		a3 += 4u;
		t4 = a4;
		a4 += 4u;
		mem_write32(t4, mem_read32(t3) + 0x42104210u);
		t5 = a3;
		a3 += 4u;
		t6 = a4;
		a4 += 4u;
		mem_write32(t6, mem_read32(t5) + 0x42104210u);
		t7 = a3;
		a3 += 4u;
		t8 = a4;
		a4 += 4u;
		mem_write32(t8, mem_read32(t7) + 0x42104210u);
		t9 = a3;
		a3 += 4u;
		t10 = a4;
		a4 += 4u;
		mem_write32(t10, mem_read32(t9) + 0x42104210u);
		t11 = a3;
		a3 += 4u;
		t12 = a4;
		a4 += 4u;
		mem_write32(t12, mem_read32(t11) + 0x42104210u);
		t13 = a3;
		t14 = a4;
		a4 += 4u;
		mem_write32(t14, mem_read32(t13) + 0x42104210u);
		t15 = a4;
		a4 += 4u;
		mem_write32(t15, mem_read32(a3 + 4u) + 0x42104210u);
		t16 = count - 1u;
		count = t16;
		a5 += 4u;
	} while (t16 != 0xFFFFu);
}

void func_00D120(uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a4)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a4 = *p_a4;
	uint32_t d7 = 0;
	uint16_t t1 = 0;

	d7 = 0x1F001Fu;
	do
	{
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		a4 += 4u;
		io_write32(a4, d7);
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d7 = d7;
	*p_a4 = a4;
}

void unreached_00d13c(uint32_t a6)
{
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, count_2 = 0, ignored = 0;
	uint16_t t1 = 0;

	a5 = a6;
	count = (uint16_t)(mem_read16(a5) - 1u);
	a5 += 2u;
	do
	{
		a4 = palette_banks_00ce52[mem_read8(a5) & 3u];
		a5++;
		a4 += (uint16_t)((uint32_t)mem_read8(a5) << 5);
		count_2 = 0u;
		a5++;
		func_00D0AE(&count_2, &ignored, &a4, &a5);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
}

void func_011C88(void)
{
	func_01277C();
}

void func_011C90(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a5)
{
	uint32_t d7 = 0;

	func_0025C0();
	func_011E48();
	d0 = func_011CEC(d0);
	func_012908(d6, &d0, &d1, &d2, &d3, &d4, &d5, &d7, &a1, &a2, &a5);
	func_013BD2(d0, a1, &d1, &d2, &d3, &d4, &d5, &d7, &a2, &a5);
	func_04FA18(d1, d2, d3, d4, d5, d7, a2, a5);
	func_012FC4();
	func_011EB6();
}

void func_011CBE(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d6, uint32_t a1, uint32_t a2, uint32_t a5)
{
	uint32_t d7 = 0;

	func_0025C0();
	func_011E48();
	d0 = func_011CEC(d0);
	func_012908(d6, &d0, &d1, &d2, &d3, &d4, &d5, &d7, &a1, &a2, &a5);
	func_013BD2(d0, a1, &d1, &d2, &d3, &d4, &d5, &d7, &a2, &a5);
	func_04FA02(d1, d2, d3, d4, d5, d7, a2, a5);
	func_012FC4();
	func_011EB6();
}

uint32_t func_011CEC(uint32_t d0)
{
	uint32_t carry = 0;
	uint8_t d6 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d6 = unk_104170;
	d7 = 0u;
	if ((d6 & 1u) != 0u)
		d7++;
	if ((d6 & 2u) != 0u)
		d7++;
	if ((d6 & 4u) != 0u)
		d7++;
	if ((d6 & 8u) != 0u)
		d7++;
	unk_1041A1 = d7;
	d7_2 = unk_104393;
	d0 = (d0 & ~0xFFu) | rank_bases[d7_2];
	d7_2 = unk_10430C;
	t1 = unk_10430D;
	carry = (uint8_t)(d7_2 + t1) < d7_2;
	d7_2 = (uint8_t)(d7_2 + t1);
	if (carry)
		d7_2 = 8u;
	else
	{
		t2 = unk_10430E;
		carry = (uint8_t)(d7_2 + t2) < d7_2;
		d7_2 = (uint8_t)(d7_2 + t2);
		if (carry)
		{
			d7_2 = 8u;
			a6 = rank_steps[d7_2 & 0x3FFFu];
			d7_2 = unk_104300;
			d7_2 = (uint8_t)(d7_2 + unk_10430B);
			t3 = mem_read8(a6 + d7_2);
			carry = (uint8_t)(d0 + t3) < (uint8_t)d0;
			d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + t3);
			if (carry)
				d0 = (d0 & ~0xFFu) | 0xF0u;
			if (unk_10418C == 0u)
				d0 = 0u;
			d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 4);
			unk_104310 = d0;
			return d0;
		}
		t4 = unk_10430F;
		carry = (uint8_t)(d7_2 + t4) < d7_2;
		d7_2 = (uint8_t)(d7_2 + t4);
		if (carry || d7_2 > 8u)
		{
			d7_2 = 8u;
			a6 = rank_steps[d7_2 & 0x3FFFu];
			d7_2 = unk_104300;
			d7_2 = (uint8_t)(d7_2 + unk_10430B);
			t3 = mem_read8(a6 + d7_2);
			carry = (uint8_t)(d0 + t3) < (uint8_t)d0;
			d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + t3);
			if (carry)
				d0 = (d0 & ~0xFFu) | 0xF0u;
			if (unk_10418C == 0u)
				d0 = 0u;
			d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 4);
			unk_104310 = d0;
			return d0;
		}
	}
	a6 = rank_steps[d7_2 & 0x3FFFu];
	d7_2 = unk_104300;
	d7_2 = (uint8_t)(d7_2 + unk_10430B);
	t3 = mem_read8(a6 + d7_2);
	carry = (uint8_t)(d0 + t3) < (uint8_t)d0;
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + t3);
	if (carry)
		d0 = (d0 & ~0xFFu) | 0xF0u;
	if (unk_10418C == 0u)
		d0 = 0u;
	d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 4);
	unk_104310 = d0;
	return d0;
}

void func_011E48(void)
{
	unk_104110 = (((uint32_t)unk_1040C8 << 8u) | unk_1040C9) - (uint16_t)(unk_1040E0 >> 16u);
	unk_104112 = (uint16_t)(unk_1040CC >> 16u) - (uint16_t)(unk_1040E4 >> 16u);
	unk_104114 = (uint16_t)(unk_1040D0 >> 16u) - (uint16_t)(unk_1040E8 >> 16u);
	unk_104116 = (uint16_t)(unk_1040D4 >> 16u) - (uint16_t)(unk_1040EC >> 16u);
	unk_104118 = (uint16_t)(unk_1040D8 >> 16u) - (uint16_t)(unk_1040F0 >> 16u);
	unk_10411A = (uint16_t)(unk_1040DC >> 16u) - (uint16_t)(unk_1040F4 >> 16u);
}

void func_011EB6(void)
{
	func_011ED8();
	if (unk_104162 == 0u)
	{
		func_0120C4();
		func_012248();
	}
	func_012394();
	func_01244A();
	func_01250C();
}

void func_011ED8(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			if ((io_read8(SPRITES_181C82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						func_012010(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x1F80u;
			if ((io_read8(SPRITES_181F82) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t3 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t3 - d0);
				if (t3 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t4 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t4 - d1);
					if (t4 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						func_012010(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2280u;
			if ((io_read8(SPRITES_182282) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t5 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t5 - d0);
				if (t5 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t6 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t6 - d1);
					if (t6 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						func_012010(a4, a5);
				}
			}
			a5 = SPRITE_RAM + 0x2580u;
			if ((io_read8(SPRITES_182582) & 1u) != 0u)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t7 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t7 - d0);
				if (t7 < d0)
					d4 = (uint16_t)(0u - d4);
				if (d4 <= d6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t8 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t8 - d1);
					if (t8 < d1)
						d5 = (uint16_t)(0u - d5);
					if (d5 <= d7 && io_read8(a5 + 0x31u) != 4u)
						func_012010(a4, a5);
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

void func_012010(uint32_t a4, uint32_t a5)
{
	uint8_t d5 = 0, d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a4 + 0x6Eu) & 0xFu;
	d7 = t1;
	if (t1 == 0u)
	{
		d5 = 0u;
		if ((io_read8(a4 + 0x60u) & 1u) == 0u)
		{
			func_01208A(d5, a4, a5);
			return;
		}
		return;
	}
	if ((io_read8(a5 + 0x60u) & 1u) != 0u || io_read8(a4 + 0x6Fu) == 0xAu)
		return;
	if (d7 != 0xEu)
	{
		if (d7 == 0xFu && (io_read8(a5 + 0x27u) & 2u) != 0u)
		{
			d5 = 0xBu;
			func_01208A(d5, a4, a5);
			io_write8(a5 + 0x6Fu, ((io_read8(a4 + 0x26u) + 8u) & 0xF0u) | (io_read8(a4 + 0x6Eu) & 0xFu));
			io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) | 1u);
			return;
		}
		d5 = 0xAu;
		func_01208A(d5, a4, a5);
		io_write8(a5 + 0x6Fu, ((io_read8(a4 + 0x26u) + 8u) & 0xF0u) | (io_read8(a4 + 0x6Eu) & 0xFu));
		io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) | 1u);
		return;
	}
	if ((io_read8(a5 + 0x27u) & 1u) == 0u)
	{
		d5 = 0xAu;
		func_01208A(d5, a4, a5);
	}
	else
	{
		d5 = 0xBu;
		func_01208A(d5, a4, a5);
	}
	io_write8(a5 + 0x6Fu, ((io_read8(a4 + 0x26u) + 8u) & 0xF0u) | (io_read8(a4 + 0x6Eu) & 0xFu));
	io_write8(a5 + 0x60u, io_read8(a5 + 0x60u) | 1u);
}

void func_01208A(uint8_t d5, uint32_t a4, uint32_t a5)
{
	uint8_t d6 = 0;

	d6 = 1u;
	if (a5 >= SPRITE_RAM + 0x1F80u)
	{
		d6 = 2u;
		if (a5 >= SPRITE_RAM + 0x2280u)
		{
			d6 = 4u;
			if (a5 >= SPRITE_RAM + 0x2580u)
				d6 = 8u;
		}
	}
	io_write8(a4 + 0x61u, (io_read8(a4 + 0x61u) & ~0xFu) | d6);
	io_write8(a4 + 0x60u, 1u);
	io_write8(a4 + 0x6Fu, d5);
}

void func_0120C4(void)
{
	bool L_012134 = false, L_012180 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	a4 = SPRITE_RAM + 0x200u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			t1 = io_read16(a4 + 0x64u);
			d2 = t1;
			if (t1 != 0u)
			{
				d3 = io_read16(a4 + 0x66u);
				a5 = SPRITE_RAM + 0x1C80u;
				L_012134 = (io_read8(SPRITES_181CE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
				if (!L_012134)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t2 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t2 - d0);
					if (t2 < d0)
						d4 = (uint16_t)(0u - d4);
					L_012134 = d6 < d4;
					if (!L_012134)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t3 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t3 - d1);
						if (t3 < d1)
							d5 = (uint16_t)(0u - d5);
						L_012134 = d7 < d5;
						if (!L_012134)
							func_012222(a4, a5);
					}
				}
				if (L_012134)
				{
					a5 = SPRITE_RAM + 0x1F80u;
					L_012180 = (io_read8(SPRITES_181FE0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u;
					if (!L_012180)
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t4 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t4 - d0);
						if (t4 < d0)
							d4 = (uint16_t)(0u - d4);
						L_012180 = d6 < d4;
						if (!L_012180)
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t5 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t5 - d1);
							if (t5 < d1)
								d5 = (uint16_t)(0u - d5);
							L_012180 = d7 < d5;
							if (!L_012180)
								func_012222(a4, a5);
						}
					}
					if (L_012180)
					{
						a5 = SPRITE_RAM + 0x2280u;
						if ((io_read8(SPRITES_1822E0) & 0x80u) == 0u || (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) == 0u)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t6 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t6 - d0);
								if (t6 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t7 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t7 - d1);
									if (t7 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										func_012222(a4, a5);
								}
							}
						}
						else
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t8 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t8 - d0);
							if (t8 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d6 < d4)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t6 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t6 - d0);
									if (t6 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t7 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t7 - d1);
										if (t7 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											func_012222(a4, a5);
									}
								}
							}
							else
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t9 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t9 - d1);
								if (t9 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d7 < d5)
								{
									a5 = SPRITE_RAM + 0x2580u;
									if ((io_read8(SPRITES_1825E0) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
									{
										d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
										t6 = io_read16(a5 + 0x3Cu);
										d4 = (uint16_t)(t6 - d0);
										if (t6 < d0)
											d4 = (uint16_t)(0u - d4);
										if (d4 <= d6)
										{
											d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
											t7 = io_read16(a5 + 0x3Eu);
											d5 = (uint16_t)(t7 - d1);
											if (t7 < d1)
												d5 = (uint16_t)(0u - d5);
											if (d5 <= d7)
												func_012222(a4, a5);
										}
									}
								}
								else
									func_012222(a4, a5);
							}
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

void func_012222(uint32_t a4, uint32_t a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(a5 + 0x60u);
	io_write8(a5 + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		d7 = io_read16(a5 + 0x3Cu);
		t2 = io_read16(a4 + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(a5 + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(a4 + 0x6Eu) & 0xFu));
	}
}

void func_012248(void)
{
	bool L_0122A6 = false, L_0122E4 = false;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	a4 = SPRITE_RAM + 0x3880u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x80u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x1C80u;
			L_0122A6 = (io_read8(SPRITES_181CE0) & 0x40u) == 0u;
			if (!L_0122A6)
			{
				d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
				t1 = io_read16(a5 + 0x3Cu);
				d4 = (uint16_t)(t1 - d0);
				if (t1 < d0)
					d4 = (uint16_t)(0u - d4);
				L_0122A6 = d6 < d4;
				if (!L_0122A6)
				{
					d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
					t2 = io_read16(a5 + 0x3Eu);
					d5 = (uint16_t)(t2 - d1);
					if (t2 < d1)
						d5 = (uint16_t)(0u - d5);
					L_0122A6 = d7 < d5;
					if (!L_0122A6)
						func_01236A(a4, a5);
				}
			}
			if (L_0122A6)
			{
				a5 = SPRITE_RAM + 0x1F80u;
				L_0122E4 = (io_read8(SPRITES_181FE0) & 0x40u) == 0u;
				if (!L_0122E4)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t3 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t3 - d0);
					if (t3 < d0)
						d4 = (uint16_t)(0u - d4);
					L_0122E4 = d6 < d4;
					if (!L_0122E4)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t4 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t4 - d1);
						if (t4 < d1)
							d5 = (uint16_t)(0u - d5);
						L_0122E4 = d7 < d5;
						if (!L_0122E4)
							func_01236A(a4, a5);
					}
				}
				if (L_0122E4)
				{
					a5 = SPRITE_RAM + 0x2280u;
					if ((io_read8(SPRITES_1822E0) & 0x40u) == 0u)
					{
						a5 = SPRITE_RAM + 0x2580u;
						if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
						{
							d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
							t5 = io_read16(a5 + 0x3Cu);
							d4 = (uint16_t)(t5 - d0);
							if (t5 < d0)
								d4 = (uint16_t)(0u - d4);
							if (d4 <= d6)
							{
								d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
								t6 = io_read16(a5 + 0x3Eu);
								d5 = (uint16_t)(t6 - d1);
								if (t6 < d1)
									d5 = (uint16_t)(0u - d5);
								if (d5 <= d7)
									func_01236A(a4, a5);
							}
						}
					}
					else
					{
						d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
						t7 = io_read16(a5 + 0x3Cu);
						d4 = (uint16_t)(t7 - d0);
						if (t7 < d0)
							d4 = (uint16_t)(0u - d4);
						if (d6 < d4)
						{
							a5 = SPRITE_RAM + 0x2580u;
							if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
							{
								d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
								t5 = io_read16(a5 + 0x3Cu);
								d4 = (uint16_t)(t5 - d0);
								if (t5 < d0)
									d4 = (uint16_t)(0u - d4);
								if (d4 <= d6)
								{
									d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
									t6 = io_read16(a5 + 0x3Eu);
									d5 = (uint16_t)(t6 - d1);
									if (t6 < d1)
										d5 = (uint16_t)(0u - d5);
									if (d5 <= d7)
										func_01236A(a4, a5);
								}
							}
						}
						else
						{
							d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
							t8 = io_read16(a5 + 0x3Eu);
							d5 = (uint16_t)(t8 - d1);
							if (t8 < d1)
								d5 = (uint16_t)(0u - d5);
							if (d7 < d5)
							{
								a5 = SPRITE_RAM + 0x2580u;
								if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u)
								{
									d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
									t5 = io_read16(a5 + 0x3Cu);
									d4 = (uint16_t)(t5 - d0);
									if (t5 < d0)
										d4 = (uint16_t)(0u - d4);
									if (d4 <= d6)
									{
										d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
										t6 = io_read16(a5 + 0x3Eu);
										d5 = (uint16_t)(t6 - d1);
										if (t6 < d1)
											d5 = (uint16_t)(0u - d5);
										if (d5 <= d7)
											func_01236A(a4, a5);
									}
								}
							}
							else
								func_01236A(a4, a5);
						}
					}
				}
			}
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x3F80u);
}

void func_01236A(uint32_t a4, uint32_t a5)
{
	uint8_t t1 = 0;

	t1 = io_read8(a5 + 0x60u);
	io_write8(a5 + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(a5 + 0x6Fu, ((io_read8(a4 + 0x26u) + 8u) & 0xF0u) | (io_read8(a4 + 0x6Eu) & 0xFu));
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 1u);
	}
}

void func_012394(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x900u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							func_012416(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x200u);
}

void func_012416(uint32_t a4, uint32_t a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(a5 + 0x60u);
	io_write8(a5 + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 1u);
		io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) & ~0xFu);
		d7 = io_read16(a4 + 0x3Cu);
		t2 = io_read16(a5 + 0x3Cu);
		carry = d7 < t2;
		extend = carry;
		io_write8(a4 + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7 - t2), 1u, extend, 8) & 0x80u) | (io_read8(a5 + 0x6Eu) & 0xFu));
	}
}

void func_01244A(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0xC00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
			a5 = SPRITE_RAM + 0x200u;
			do
			{
				if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
				{
					d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
					t1 = io_read16(a5 + 0x3Cu);
					d4 = (uint16_t)(t1 - d0);
					if (t1 < d0)
						d4 = (uint16_t)(0u - d4);
					if (d4 <= d6)
					{
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x3Eu);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							func_0124CC(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0xC00u);
		}
		a4 += 0x80u;
	} while (a4 != SPRITE_RAM + 0x1C80u);
}

void func_0124CC(uint32_t a4, uint32_t a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(a5 + 0x60u);
	io_write8(a5 + 0x60u, t1 | 1u);
	if ((t1 & 1u) == 0u)
	{
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 1u);
		d7 = io_read8(a5 + 0x61u) & 0xFu;
		io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) & ~0xFu);
		io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) | d7);
		d7_2 = io_read16(a4 + 0x3Cu);
		t2 = io_read16(a5 + 0x3Cu);
		carry = d7_2 < t2;
		extend = carry;
		io_write8(a4 + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t2), 1u, extend, 8) & 0x80u) | (io_read8(a5 + 0x6Eu) & 0xFu));
	}
}

void func_01250C(void)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0, a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = SPRITE_RAM + 0x1C00u;
	do
	{
		if ((io_read8(a4 + 0x60u) & 0x40u) != 0u)
		{
			d0 = io_read16(a4 + 0x3Cu);
			d1 = io_read16(a4 + 0x3Eu);
			d2 = io_read16(a4 + 0x64u);
			d3 = io_read16(a4 + 0x66u);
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
						d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
						t2 = io_read16(a5 + 0x54u);
						d5 = (uint16_t)(t2 - d1);
						if (t2 < d1)
							d5 = (uint16_t)(0u - d5);
						if (d5 <= d7)
						{
							func_012580(a4, a5);
							break;
						}
					}
				}
				a5 += 0x80u;
			} while (a5 != SPRITE_RAM + 0x3880u);
		}
		a4 -= 0x80u;
	} while (a4 != 0x17FF80u);
}

void func_012580(uint32_t a4, uint32_t a5)
{
	uint8_t d6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a5 + 0x60u);
	io_write8(a5 + 0x60u, t1 | 1u);
	if ((t1 & 1u) != 0u)
		return;
	d6 = 1u;
	if (a5 >= SPRITE_RAM + 0x2C80u)
	{
		d6 = 2u;
		if (a5 >= SPRITE_RAM + 0x3080u)
		{
			d6 = 4u;
			if (a5 >= SPRITE_RAM + 0x3480u)
				d6 = 8u;
		}
	}
	if (io_read16(a4 + 0xAu) == 0xFFFFu || (io_read8(a4 + 0x60u) & 1u) == 0u)
	{
		io_write8(a4 + 0x61u, (io_read8(a4 + 0x61u) & ~0xFu) | d6);
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 1u);
		io_write8(a4 + 0x6Fu, ((io_read8(a5 + 0x26u) + 8u) & 0xF0u) | (io_read8(a5 + 0x6Eu) & 0xFu));
	}
}

void func_0125E8(uint16_t d6, uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d3 = *p_d3;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(d6 + io_read16(a0 + 0x50u));
	d1 = (uint16_t)(d7 + io_read16(a0 + 0x54u));
	a5 = SPRITE_RAM + 0x200u;
	for (;;)
	{
		if ((io_read8(a5 + 0x60u) & 0x20u) != 0u)
		{
			d5 = (uint16_t)d1;
			t1 = io_read16(a5 + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			if (t2 < t1)
				d4 = (uint16_t)(0u - d4);
			if (d4 <= io_read16(a5 + 0x64u))
			{
				t3 = io_read16(a5 + 0x3Eu);
				t4 = d5;
				d5 = (uint16_t)(t4 - t3);
				if (t4 < t3)
					d5 = (uint16_t)(0u - d5);
				if (d5 <= io_read16(a5 + 0x66u))
				{
					d3 = io_read8(a5 + 0x6Eu);
					d3 = d3 >> 4;
					if (io_read16(a5 + 0x3Eu) <= d1)
						d5 = (uint16_t)(0u - (d5 - io_read16(a5 + 0x66u)));
					else
						d5 += io_read16(a5 + 0x66u);
					extend = 1u;
					negative = 0u;
					zero = 0u;
					overflow = 0u;
					carry = 1u;
					break;
				}
			}
		}
		a5 += 0x80u;
		if (a5 == SPRITE_RAM + 0xC00u)
		{
			extend = 0u;
			negative = 0u;
			zero = 0u;
			overflow = 0u;
			carry = 0u;
			break;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_a5 = a5;
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

void func_012660(uint16_t d6, uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a5 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	d0 = (uint16_t)(d6 + io_read16(a0 + 0x50u));
	d1 = (uint16_t)(d7 + io_read16(a0 + 0x54u));
	a5 = SPRITE_RAM + 0xB80u;
	for (;;)
	{
		if ((io_read8(a5 + 0x60u) & 0x10u) != 0u)
		{
			d5 = (uint16_t)d1;
			t1 = io_read16(a5 + 0x3Cu);
			t2 = d0;
			d4 = (uint16_t)(t2 - t1);
			if (t2 < t1)
				d4 = (uint16_t)(0u - d4);
			if (d4 <= io_read16(a5 + 0x64u))
			{
				t3 = io_read16(a5 + 0x3Eu);
				t4 = d5;
				d5 = (uint16_t)(t4 - t3);
				if (t4 < t3)
					d5 = (uint16_t)(0u - d5);
				if (d5 <= io_read16(a5 + 0x66u))
				{
					d3 = io_read8(a5 + 0x6Eu);
					d3 = d3 >> 4;
					if (io_read16(a5 + 0x3Eu) <= d1)
						d5 = (uint16_t)(0u - (d5 - io_read16(a5 + 0x66u)));
					else
						d5 += io_read16(a5 + 0x66u);
					carry = 1u;
					break;
				}
			}
		}
		a5 -= 0x80u;
		if (a5 == SPRITE_RAM + 0x180u)
		{
			carry = 0u;
			break;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_a5 = a5;
	*p_carry = carry;
}

void func_0126D8(uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d7 = 0;
	uint32_t a5 = 0;
	uint16_t t1 = 0, t2 = 0;

	d0 = io_read16(a4 + 0x3Cu);
	d1 = io_read16(a4 + 0x3Eu);
	d2 = io_read16(a4 + 0x64u);
	d3 = io_read16(a4 + 0x66u);
	a5 = SPRITE_RAM + 0x900u;
	do
	{
		if ((io_read8(a5 + 0x60u) & 0x80u) != 0u && (io_read8(a5 + 3u) & 0x30u & io_read8(a4 + 3u)) != 0u)
		{
			d6 = (uint16_t)(io_read16(a5 + 0x64u) + d2);
			t1 = io_read16(a5 + 0x3Cu);
			d4 = (uint16_t)(t1 - d0);
			if (t1 < d0)
				d4 = (uint16_t)(0u - d4);
			if (d4 <= d6)
			{
				d7 = (uint16_t)(io_read16(a5 + 0x66u) + d3);
				t2 = io_read16(a5 + 0x3Eu);
				d5 = (uint16_t)(t2 - d1);
				if (t2 < d1)
					d5 = (uint16_t)(0u - d5);
				if (d5 <= d7)
				{
					d6 = func_012740(d6, a4, a5);
					break;
				}
			}
		}
		a5 += 0x80u;
	} while (a5 != SPRITE_RAM + 0xC00u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a5 = a5;
}

uint32_t func_012740(uint32_t d6, uint32_t a4, uint32_t a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint16_t t1 = 0;

	io_write8(a5 + 0x33u, 0xFFu);
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 1u);
	d7 = io_read8(a5 + 0x61u) & 0xFu;
	io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) & ~0xFu);
	io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) | d7);
	d7_2 = io_read16(a4 + 0x3Cu);
	t1 = io_read16(a5 + 0x3Cu);
	carry = d7_2 < t1;
	extend = carry;
	d6 = (d6 & ~0xFFu) | io_read8(a5 + 0x6Eu);
	d6 = d6 & ~0xF0u;
	io_write8(a4 + 0x6Fu, (m68k_shift(M68K_ROXR, (uint8_t)(d7_2 - t1), 1u, extend, 8) & 0x80u) | d6);
	return d6;
}

void func_01277C(void)
{
	uint16_t d7 = 0;

	func_012EE2();
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 3);
	unk_105A00 = TABLE32(spawn_lists, (uint32_t)(int16_t)d7);
	unk_105A04 = TABLE32(spawn_lists, 0x4u + (uint32_t)(int16_t)d7);
	d7 = (uint16_t)((uint32_t)(int8_t)unk_104300 << 1);
	unk_105A08 = TABLE8(spawn_list_shifts, (uint32_t)(int16_t)d7);
	unk_105A09 = TABLE8(spawn_list_shifts, 0x1u + (uint32_t)(int16_t)d7);
}

void func_0127C2(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint8_t d3 = (uint8_t)*p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d7 = *p_d7;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0;

	d7 = (d7 & ~0xFFFFu) | 0x75Cu;
	unk_105A0A = d7;
	unk_1058FC = 0x100Bu;
	d7 = (d7 & ~0xFFFFu) | io_read16(PROTECTION_1C0800);
	if (io_read16(PROTECTION_1C0800) == 0x64u)
	{
		a4 = 0x105A10u;
		d4 = 0xFu;
		a5 = unk_105A00;
		d5 = AT32(unk_106032, -2);
		carry = d5 + 0x100000u < d5;
		extend = carry;
		d3 = unk_105A08;
		d2 = 0u;
		d5 += 0x100000u;
		func_01283E((uint8_t)d2, d3, d5, extend, &d4, p_d6, &d7, &a4, &a5);
		unk_105A00 = a5;
		if ((int16_t)d4 >= 0)
		{
			a5 = unk_105A04;
			d5 = unk_106036;
			carry = d5 + 0x100000u < d5;
			extend = carry;
			d3 = unk_105A09;
			d2 = 0x40u;
			d5 += 0x100000u;
			func_01283E((uint8_t)d2, d3, d5, extend, &d4, p_d6, &d7, &a4, &a5);
			unk_105A04 = a5;
		}
	}
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = d5;
	*p_d7 = d7;
	*p_a5 = a5;
}

void func_01283E(uint8_t d2, uint8_t d3, uint32_t d5, uint32_t extend, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a5)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a4 = *p_a4;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0;
	uint16_t t2 = 0, t3 = 0;
	uint32_t t1 = 0;

	for (;;)
	{
		d7 = mem_read16(a5) & 0xFFC0u;
		d7 = m68k_shift(M68K_LSR, d7, d3 & 0x3Fu, extend, 16);
		d7 = (d7 << 16) | (d7 >> 16);
		t1 = d5 & ~0xFFFFu;
		carry = t1 < d7;
		extend = carry;
		d6 = t1 - d7;
		if (t1 < d7)
			break;
		d7 |= mem_read8(a5 + 3u);
		if (((d7 & 1u) == 0u || unk_1041A1 >= 2u) && ((d7 & 2u) == 0u || unk_1041A1 >= 3u) && ((d7 & 4u) == 0u || unk_1041A1 >= 4u) && ((d7 & 8u) == 0u || unk_10430B != 0u))
		{
			while (mem_read8(a4) != 0u)
			{
				a4 += 0x20u;
				t2 = count - 1u;
				count = t2;
				if (t2 != 0xFFFFu)
					continue;
				*p_count = (*p_count & 0xFFFF0000u) | count;
				*p_d6 = d6;
				*p_d7 = d7;
				*p_a4 = a4;
				*p_a5 = a5;
				return;
			}
			mem_write8(a4, 3u);
			mem_write8(a4 + 1u, d2);
			d6 = 0u - d6;
			mem_write32(a4 + 0x12u, d6);
			mem_write32(a4 + 4u, d6 + 0x1B00000u);
			d6 = mem_read16(a5) & 0x3Fu;
			d6 = (uint16_t)(d6 << 3);
			a5 += 2u;
			if (d6 >= 0x180u)
				d6 = (uint16_t)(int8_t)d6;
			d6 = (d6 << 16) | (d6 >> 16);
			mem_write32(a4 + 8u, d6);
			d7 = (d7 & ~0xFFFFu) | mem_read16(a5);
			d6 |= (uint8_t)d7;
			carry = ((uint16_t)d7 >> 5) & 1u;
			extend = carry;
			d7 = (d7 & ~0xFFFFu) | (uint16_t)((int16_t)d7 >> 6);
			mem_write16(a4 + 0x16u, d7);
			d6 = d6 & ~0xC0u;
			mem_write8(a4 + 0x10u, d6);
			mem_write8(a4 + 2u, 0u);
			mem_write8(a4 + 3u, 0u);
			a4 += 0x20u;
			t3 = count - 1u;
			count = t3;
			a5 += 2u;
			if (t3 != 0xFFFFu)
				continue;
			break;
		}
		a5 += 4u;
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a4 = a4;
	*p_a5 = a5;
}

void func_012908(uint32_t d6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t a2 = *p_a2;
	uint32_t a0 = 0, d0_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t jump_target = 0;

	func_012EF4(p_d1, p_d2, &d3, p_d5, &d6, &a2, p_a5);
	func_0127C2(p_d2, &d3, &d4, p_d5, &d6, p_d7, p_a5);
	func_012918(&d0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_d7, &a2, p_a5);
	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) == 0u)
			a0 += 0x80u;
		else
		{
			func_014346(*p_d7, a0);
			func_013FDC(a0, &d0, p_d1, p_d2, &d6);
			d7_2 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x31u) << 2);
			*p_a1 = a0 + 0x80u;
			jump_target = TABLE32(data_014f98, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 2));
			switch (jump_target)
			{
			case func_020930_ADDRESS:
				d4 = func_020930(d4, (uint16_t)d7_2, a0);
				break;
			case func_02097E_ADDRESS:
				d4 = func_02097E(d4, (uint16_t)d7_2, a0);
				break;
			case func_0209AE_ADDRESS:
				d4 = func_0209AE(d4, (uint16_t)d7_2, a0);
				break;
			case func_0209E0_ADDRESS:
				d4 = func_0209E0(d4, (uint16_t)d7_2, a0);
				break;
			case func_020A12_ADDRESS:
				func_020A12((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_020ABE_ADDRESS:
				func_020ABE((uint16_t)d7_2, a0, a2, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a5);
				break;
			case func_020E76_ADDRESS:
				d4 = func_020E76(d4, (uint16_t)d7_2, a0);
				break;
			case func_02153E_ADDRESS:
				func_02153E(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_02164A_ADDRESS:
				func_02164A(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_021704_ADDRESS:
				d4 = func_021704(d4, (uint16_t)d7_2, a0);
				break;
			case func_021742_ADDRESS:
				d4 = func_021742(d4, (uint16_t)d7_2, a0);
				break;
			case func_021776_ADDRESS:
				d4 = func_021776(d4, (uint16_t)d7_2, a0);
				break;
			case func_0217FA_ADDRESS:
				d4 = func_0217FA(d4, (uint16_t)d7_2, a0);
				break;
			case func_021826_ADDRESS:
				d4 = func_021826(d4, (uint16_t)d7_2, a0);
				break;
			case func_02189A_ADDRESS:
				d4 = func_02189A(d4, (uint16_t)d7_2, a0);
				break;
			case func_0218E4_ADDRESS:
				d4 = func_0218E4(d4, (uint16_t)d7_2, a0);
				break;
			case func_02192E_ADDRESS:
				func_02192E((uint16_t)d7_2, a0);
				break;
			case func_02194A_ADDRESS:
				d4 = func_02194A(d4, (uint16_t)d7_2, a0);
				break;
			case func_02215C_ADDRESS:
				func_02215C((uint16_t)d7_2, a0, &d4, &a2);
				break;
			case func_0221C2_ADDRESS:
				d4 = func_0221C2(d4, (uint16_t)d7_2, a0);
				break;
			case func_022D3E_ADDRESS:
				d4 = func_022D3E(d4, (uint16_t)d7_2, a0);
				break;
			case func_022DE0_ADDRESS:
				d4 = func_022DE0(d4, (uint16_t)d7_2, a0);
				break;
			case func_022E88_ADDRESS:
				func_022E88((uint16_t)d7_2, a0, &d4, p_d5, &d6);
				break;
			case func_022F22_ADDRESS:
				d4 = func_022F22(d4, (uint16_t)d7_2, a0);
				break;
			case func_022F78_ADDRESS:
				d4 = func_022F78(d4, (uint16_t)d7_2, a0);
				break;
			case func_022FA8_ADDRESS:
				d4 = func_022FA8(d4, (uint16_t)d7_2, a0);
				break;
			case func_023580_ADDRESS:
				func_023580(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0235AC_ADDRESS:
				func_0235AC(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0235D8_ADDRESS:
				func_0235D8(d3, d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_023620_ADDRESS:
				func_023620(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_02364C_ADDRESS:
				func_02364C(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_023678_ADDRESS:
				func_023678(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0236A4_ADDRESS:
				func_0236A4(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0236D0_ADDRESS:
				func_0236D0(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0236FC_ADDRESS:
				func_0236FC(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_023728_ADDRESS:
				func_023728(d3, a0, a2, &d4, p_d5, &d6, &d7_2, p_a1, p_a5);
				break;
			case func_023B80_ADDRESS:
				func_023B80((uint16_t)d7_2, a0, &d4, p_d5, &d6);
				break;
			case func_023BB2_ADDRESS:
				func_023BB2((uint16_t)d7_2, a0, &d4, p_d5, &d6);
				break;
			case func_023DDA_ADDRESS:
				func_023DDA((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_023DFA_ADDRESS:
				func_023DFA((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_023E16_ADDRESS:
				func_023E16((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_023E32_ADDRESS:
				func_023E32((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_023E62_ADDRESS:
				func_023E62((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_023FEC_ADDRESS:
				func_023FEC((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024008_ADDRESS:
				func_024008((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_0240AC_ADDRESS:
				d4 = func_0240AC(d4, (uint16_t)d7_2, a0);
				break;
			case func_0240C0_ADDRESS:
				d4 = func_0240C0(d4, (uint16_t)d7_2, a0);
				break;
			case func_0240D4_ADDRESS:
				d4 = func_0240D4(d4, (uint16_t)d7_2, a0);
				break;
			case func_024150_ADDRESS:
				d4 = func_024150(d4, (uint16_t)d7_2, a0);
				break;
			case func_024164_ADDRESS:
				d4 = func_024164(d4, (uint16_t)d7_2, a0);
				break;
			case func_0243E2_ADDRESS:
				func_0243E2((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024402_ADDRESS:
				func_024402((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_0244F6_ADDRESS:
				func_0244F6((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_02459C_ADDRESS:
				func_02459C((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024818_ADDRESS:
				func_024818(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_02497E_ADDRESS:
				d4 = func_02497E(d4, (uint16_t)d7_2, a0);
				break;
			case func_0249EE_ADDRESS:
				func_0249EE(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_024A0E_ADDRESS:
				func_024A0E(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_024A2E_ADDRESS:
				func_024A2E((uint16_t)d7_2, a0, a2, p_d1, &d3, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_024B84_ADDRESS:
				d4 = func_024B84(d4, (uint16_t)d7_2, a0);
				break;
			case func_024BCC_ADDRESS:
				d4 = func_024BCC(d4, (uint16_t)d7_2, a0);
				break;
			case func_024C44_ADDRESS:
				d4 = func_024C44(d4, (uint16_t)d7_2, a0);
				break;
			case func_024CA0_ADDRESS:
				d4 = func_024CA0(d4, (uint16_t)d7_2, a0);
				break;
			case func_024CEA_ADDRESS:
				func_024CEA((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024D16_ADDRESS:
				func_024D16((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024D42_ADDRESS:
				func_024D42((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_024F80_ADDRESS:
				func_024F80((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_0250D6_ADDRESS:
				func_0250D6((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_025248_ADDRESS:
				func_025248((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_025260_ADDRESS:
				func_025260((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_025458_ADDRESS:
				d4 = func_025458(d4, (uint16_t)d7_2, a0);
				break;
			case func_0254D0_ADDRESS:
				d4 = func_0254D0(d4, (uint16_t)d7_2, a0);
				break;
			case func_025530_ADDRESS:
				d4 = func_025530(d4, (uint16_t)d7_2, a0);
				break;
			case func_025590_ADDRESS:
				d4 = func_025590(d4, (uint16_t)d7_2, a0);
				break;
			case func_0255F0_ADDRESS:
				d4 = func_0255F0(d4, (uint16_t)d7_2, a0);
				break;
			case func_025650_ADDRESS:
				func_025650((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_025668_ADDRESS:
				func_025668((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_02583E_ADDRESS:
				d4 = func_02583E(d4, (uint16_t)d7_2, a0);
				break;
			case func_02585E_ADDRESS:
				d4 = func_02585E(d4, (uint16_t)d7_2, a0);
				break;
			case func_025910_ADDRESS:
				d4 = func_025910(d4, (uint16_t)d7_2, a0);
				break;
			case func_02592C_ADDRESS:
				d4 = func_02592C(d4, (uint16_t)d7_2, a0);
				break;
			case func_02595C_ADDRESS:
				d4 = func_02595C(d4, (uint16_t)d7_2, a0);
				break;
			case func_025978_ADDRESS:
				d4 = func_025978(d4, (uint16_t)d7_2, a0);
				break;
			case func_025A60_ADDRESS:
				func_025A60(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_025A7C_ADDRESS:
				func_025A7C(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_025A98_ADDRESS:
				func_025A98(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_025BBC_ADDRESS:
				func_025BBC(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025BD4_ADDRESS:
				func_025BD4(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025BEC_ADDRESS:
				func_025BEC(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025C04_ADDRESS:
				func_025C04(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025C1C_ADDRESS:
				func_025C1C(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025C34_ADDRESS:
				func_025C34(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025C4C_ADDRESS:
				func_025C4C(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025E14_ADDRESS:
				func_025E14(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_025E48_ADDRESS:
				func_025E48(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_026062_ADDRESS:
				func_026062(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_0260E4_ADDRESS:
				func_0260E4((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_026268_ADDRESS:
				func_026268((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_026322_ADDRESS:
				d4 = func_026322(d4, (uint16_t)d7_2, a0);
				break;
			case func_0263A0_ADDRESS:
				d4 = func_0263A0(d4, (uint16_t)d7_2, a0);
				break;
			case func_0263B4_ADDRESS:
				d4 = func_0263B4(d4, (uint16_t)d7_2, a0);
				break;
			case func_0263F6_ADDRESS:
				d4 = func_0263F6(d4, (uint16_t)d7_2, a0);
				break;
			case func_026430_ADDRESS:
				func_026430((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_0265AE_ADDRESS:
				func_0265AE((uint16_t)d7_2, a0, &d4, &d6, p_a1);
				break;
			case func_0267A2_ADDRESS:
				func_0267A2(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a5);
				break;
			case func_0269BE_ADDRESS:
				func_0269BE((uint16_t)d7_2, a0, p_d1, &d4, p_a1, &a2);
				break;
			case func_026B46_ADDRESS:
				func_026B46((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_026C62_ADDRESS:
				func_026C62((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_026D3E_ADDRESS:
				d4 = func_026D3E(d4, (uint16_t)d7_2, a0);
				break;
			case func_026DFA_ADDRESS:
				func_026DFA((uint16_t)d7_2, a0, &d4, p_a1);
				break;
			case func_026E82_ADDRESS:
				func_026E82((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a1, &a2, p_a5);
				break;
			case func_02730A_ADDRESS:
				func_02730A((uint16_t)d7_2, a0, &d4, p_d5, &d6, p_a1);
				break;
			case func_02739C_ADDRESS:
				func_02739C((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_d5, &d6, p_a1);
				break;
			case func_0273B4_ADDRESS:
				func_0273B4((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_0273C8_ADDRESS:
				func_0273C8((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_0273DC_ADDRESS:
				func_0273DC((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_0273F0_ADDRESS:
				func_0273F0((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_027404_ADDRESS:
				func_027404((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_027418_ADDRESS:
				func_027418((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_02742C_ADDRESS:
				func_02742C((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_027440_ADDRESS:
				func_027440((uint16_t)d7_2, a0, p_d1, p_d2, &d4, p_a1);
				break;
			case func_02756C_ADDRESS:
				func_02756C((uint16_t)d7_2, a0, p_d1, &d4, p_d5, &d6, p_a1);
				break;
			case func_027584_ADDRESS:
				func_027584((uint16_t)d7_2, a0, p_d1, &d4, p_d5, &d6, p_a1);
				break;
			case func_0277E2_ADDRESS:
				func_0277E2((uint16_t)d7_2, a0, &d4, p_a1);
				break;
			case func_027852_ADDRESS:
				d4 = func_027852(d4, (uint16_t)d7_2, a0);
				break;
			case func_028624_ADDRESS:
				d4 = func_028624(d4, (uint16_t)d7_2, a0);
				break;
			case func_028676_ADDRESS:
				d4 = func_028676(d4, (uint16_t)d7_2, a0);
				break;
			case func_028692_ADDRESS:
				d4 = func_028692(d4, (uint16_t)d7_2, a0);
				break;
			case func_028C0C_ADDRESS:
				d4 = func_028C0C(d4, (uint16_t)d7_2, a0);
				break;
			case func_028C3C_ADDRESS:
				func_028C3C(d3, (uint16_t)d7_2, a0, a2, p_d1, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_028D7C_ADDRESS:
				func_028D7C(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a1, p_a5);
				break;
			case func_028EE4_ADDRESS:
				func_028EE4((uint16_t)d7_2, a0, &d4, p_a1);
				break;
			case func_028F8C_ADDRESS:
				d4 = func_028F8C(d4, (uint16_t)d7_2, a0);
				break;
			case func_028FF8_ADDRESS:
				d4 = func_028FF8(d4, (uint16_t)d7_2, a0);
				break;
			case func_029028_ADDRESS:
				func_029028((uint16_t)d0, (uint16_t)*p_d1, d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_029040_ADDRESS:
				func_029040((uint16_t)d0, (uint16_t)*p_d1, d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_0291B8_ADDRESS:
				d4 = func_0291B8(d4, (uint16_t)d7_2, a0);
				break;
			case func_0299C2_ADDRESS:
				d4 = func_0299C2(d4, (uint16_t)d7_2, a0);
				break;
			case func_02B17C_ADDRESS:
				func_02B17C((uint16_t)d7_2, a0, &d4, p_a1);
				break;
			case func_02B332_ADDRESS:
				func_02B332(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_040FE2_ADDRESS:
				d4 = func_040FE2(d4, (uint16_t)d7_2, a0);
				break;
			case func_041038_ADDRESS:
				d4 = func_041038(d4, (uint16_t)d7_2, a0);
				break;
			case func_04106E_ADDRESS:
				d4 = func_04106E(d4, (uint16_t)d7_2, a0);
				break;
			case func_0410A6_ADDRESS:
				d4 = func_0410A6(d4, (uint16_t)d7_2, a0);
				break;
			case func_0410DE_ADDRESS:
				d4 = func_0410DE(d4, (uint16_t)d7_2, a0);
				break;
			case func_041144_ADDRESS:
				d4 = func_041144(d4, (uint16_t)d7_2, a0);
				break;
			case func_041168_ADDRESS:
				d4 = func_041168(d4, (uint16_t)d7_2, a0);
				break;
			case func_04120A_ADDRESS:
				d4 = func_04120A(d4, (uint16_t)d7_2, a0);
				break;
			case func_041256_ADDRESS:
				func_041256((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_0413A8_ADDRESS:
				func_0413A8((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_0413C6_ADDRESS:
				func_0413C6((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_0413E4_ADDRESS:
				func_0413E4((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6);
				break;
			case func_0414E8_ADDRESS:
				func_0414E8((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_04157E_ADDRESS:
				func_04157E((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_041618_ADDRESS:
				d4 = func_041618(d4, (uint16_t)d7_2, a0);
				break;
			case func_0419F8_ADDRESS:
				func_0419F8((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_041A5A_ADDRESS:
				d4 = func_041A5A(d4, (uint16_t)d7_2, a0);
				break;
			case func_041AE2_ADDRESS:
				func_041AE2((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_041BB2_ADDRESS:
				func_041BB2((uint16_t)d7_2, a0, &d4, &d6);
				break;
			case func_041BF6_ADDRESS:
				d4 = func_041BF6(d4, (uint16_t)d7_2, a0);
				break;
			case func_041C62_ADDRESS:
				d4 = func_041C62(d4, (uint16_t)d7_2, a0);
				break;
			case func_041CBE_ADDRESS:
				d4 = func_041CBE(d4, (uint16_t)d7_2, a0);
				break;
			case func_041D66_ADDRESS:
				func_041D66((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_041E1A_ADDRESS:
				d4 = func_041E1A(d4, (uint16_t)d7_2, a0);
				break;
			case func_041E74_ADDRESS:
				func_041E74(d0, (uint16_t)d7_2, p_d1, p_d2, &d3, &d4, p_d5, &d6, &a0, p_a1, &a2, p_a5);
				break;
			case func_041FFA_ADDRESS:
				func_041FFA((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_042134_ADDRESS:
				func_042134(d3, (uint16_t)d7_2, a0, a2, &d4, p_d5, &d6, p_a5);
				break;
			case func_04222E_ADDRESS:
				d4 = func_04222E(d4, (uint16_t)d7_2, a0);
				break;
			case func_042294_ADDRESS:
				d4 = func_042294(d4, (uint16_t)d7_2, a0);
				break;
			case func_0422B0_ADDRESS:
				d4 = func_0422B0(d4, (uint16_t)d7_2, a0);
				break;
			case func_04233C_ADDRESS:
				d4 = func_04233C(d4, (uint16_t)d7_2, a0);
				break;
			case func_04238C_ADDRESS:
				d4 = func_04238C(d4, (uint16_t)d7_2, a0);
				break;
			case func_0423B0_ADDRESS:
				d4 = func_0423B0(d4, (uint16_t)d7_2, a0);
				break;
			case func_042400_ADDRESS:
				func_042400((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_042570_ADDRESS:
				d4 = func_042570(d4, (uint16_t)d7_2, a0);
				break;
			case func_0425C4_ADDRESS:
				d4 = func_0425C4(d4, (uint16_t)d7_2, a0);
				break;
			case func_0426C8_ADDRESS:
				d4 = func_0426C8(d4, (uint16_t)d7_2, a0);
				break;
			case func_04278C_ADDRESS:
				func_04278C((uint16_t)d7_2, a0, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_042968_ADDRESS:
				func_042968((uint16_t)d7_2, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, &a2, p_a5);
				break;
			case func_042A62_ADDRESS:
				d4 = func_042A62(d4, (uint16_t)d7_2, a0);
				break;
			case func_042AAA_ADDRESS:
				func_042AAA((uint16_t)d7_2, a0, &d4, p_d5, &d6);
				break;
			}
			func_013858(a0, &d0_2, p_d1, p_d2, &d3, &d4, p_d5, &d6, p_a5);
			func_012FE6(&d0_2, p_d1, p_d2, &d3, &d4, p_d5, &d6, &a0, p_a1, &a2, p_a5);
			func_013032(&d0_2, p_d1, p_d2, &d3, &d4, p_d5, &d6, &a0, p_a1, &a2, &ignored, &ignored_2, p_a5, &ignored_3);
			*p_d7 = func_01431C(a0);
			if ((io_read8(a0 + 2u) & 2u) == 0u)
				func_01444C(a0);
			func_014386(&d0, &d6, p_d7, &a0);
		}
	} while (a0 < SPRITE_RAM + 0x1C80u);
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d4 = d4;
	*p_a2 = a2;
}

void func_012918(uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a5 = *p_a5;
	bool L_012A88 = false, L_012A92 = false, L_012ACC = false;
	uint8_t d4 = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, d7_2 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	a3 = 0x105A10u;
	count = 0xFu;
	do
	{
		d4 = mem_read8(a3);
		d2 = (d2 & ~0xFFu) | mem_read8(a3 + 1u);
		if ((d4 & 1u) != 0u)
		{
			do
			{
				if (L_012ACC || (d4 & 2u) == 0u)
				{
					if (L_012ACC || (d2 & 8u) == 0u || unk_104317 == 0u)
					{
						if (!L_012ACC)
						{
							d6 = (d6 & ~0xFFFFu) | unk_104112;
							if ((d4 & 0x20u) != 0u)
								d6 = (d6 & ~0xFFFFu) | unk_104116;
							if ((d4 & 0x80u) == 0u)
								mem_write16(a3 + 8u, mem_read16(a3 + 8u) + d6);
							d7 = LINKED(d7, unk_104110);
							if ((d4 & 0x20u) != 0u)
								d7 = LINKED(d7, unk_104114);
							if ((d4 & 0x40u) == 0u)
							{
								d7 = LINKED(d7, (uint16_t)(0u - d7));
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) + d7);
							}
						}
						do
						{
							if (L_012A88 || L_012ACC || (d4 & 4u) != 0u)
							{
								if (L_012A88 || L_012ACC || (d2 & 0x20u) == 0u || unk_104318 == 0u)
								{
									do
									{
										if (L_012A88 || L_012A88 || L_012ACC || (d2 & 0x10u) == 0u)
										{
											if (L_012A88 || L_012A88 || !L_012ACC)
											{
												L_012A88 = false;
												t1 = mem_read8(a3 + 3u);
												mem_write8(a3 + 3u, t1 - 1u);
											}
											if (L_012ACC || t1 == 1u)
											{
												do
												{
													if (L_012A92 || !L_012ACC)
													{
														if (!L_012A92)
															a5 = mem_read32(a3 + 0xCu);
														L_012A92 = false;
														d4 = mem_read8(a5);
														a5++;
														t2 = mem_read8(a5);
														*p_d1 = (*p_d1 & ~0xFFu) | t2;
														a5++;
														if (t2 == 0u)
														{
															d7 = IN_PAGE(d7, mem_read8(a5));
															d7 = LINKED(d7, (uint16_t)(int8_t)d7);
															d7 = LINKED(d7, (uint16_t)(d7 << 2));
															a5++;
															switch ((uint32_t)(int16_t)d7)
															{
															case 0:
																func_012B0C();
																break;
															case 4:
																func_012B1C();
																break;
															case 8:
																func_012B2C();
																break;
															case 12:
																func_012B36();
																break;
															case 16:
																func_012B3E();
																break;
															case 20:
																func_012B48();
																break;
															case 24:
																func_012B58();
																break;
															}
														}
														else
														{
															d2 = (d2 & ~0xFFu) | mem_read8(a5);
															a5++;
															d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 8) | mem_read8(a5);
															d2 = (d2 & ~0xFFFFu) | (uint16_t)((int16_t)d2 >> 6);
															unk_105841 = mem_read8(a3 + 1u);
															unk_105844 = mem_read32(a3 + 4u);
															unk_105848 = mem_read32(a3 + 8u);
															func_012B68(d4, p_d1, &d2, &d3, &d5, &d6, &d7, p_a2, &a5);
														}
														t3 = mem_read8(a3 + 2u);
														mem_write8(a3 + 2u, t3 - 1u);
													}
													if (!L_012ACC && t3 == 1u)
														mem_write16(a3, 0u);
													else
													{
														if (!L_012ACC)
														{
															mem_write8(a3 + 3u, mem_read8(a5));
															a5++;
															mem_write32(a3 + 0xCu, a5);
														}
														L_012ACC = false;
														L_012A92 = mem_read8(a3 + 3u) == 0u;
													}
												} while (L_012A92);
											}
										}
										else
										{
											a5 = mem_read32(a3 + 0xCu);
											d7 = IN_PAGE(d7, mem_read8(a5));
											d7 = (d7 & ~0xFFu) | ((uint8_t)d7 >> 4);
											t4 = d7 & 7u;
											d7 = LINKED(d7, t4);
											L_012A88 = t4 == 0u || unk_105CA0((uint16_t)d7) == 0u;
										}
									} while (L_012A88);
								}
							}
							else
							{
								t5 = d7 | d6;
								d7 = LINKED(d7, t5);
								L_012A88 = t5 != 0u;
							}
						} while (L_012A88);
					}
					else
						mem_write16(a3, 0u);
				}
				else
				{
					d7 = mem_read16(a3 + 0x16u);
					d7 = (uint16_t)(d7 << 2);
					a5 = DATA32(0x15FECu + (int16_t)d7);
					d5 = (d5 & ~0xFFu) | mem_read8(a5);
					a5++;
					d3 = (d3 & ~0xFFu) | mem_read8(a5);
					a5++;
					if ((mem_read16(a3 + 0x12u) == 0u || (d5 & 0x10u) != 0u) && ((d3 & 8u) == 0u || unk_104317 == 0u))
					{
						d7 = IN_PAGE(d7, (uint8_t)d3);
						t6 = d7 & 7u;
						d7 = t6;
						if (t6 == 0u || unk_105CA0(d7) == 0u)
						{
							if ((d5 & 8u) != 0u)
							{
								d4 |= 8u;
								mem_write16(a3 + 4u, mem_read16(a3 + 4u) - 0x160u);
							}
							if ((d5 & 0x80u) != 0u)
								d4 |= 0x80u;
							if ((d5 & 0x40u) != 0u)
								d4 |= 0x40u;
							if ((d5 & 0x20u) != 0u)
								d4 |= 0x20u;
							if ((d5 & 4u) != 0u)
								d4 |= 4u;
							d7_2 = (uint8_t)d3;
							d7_2 = d7_2 & 7u;
							d2 = d2 | d7_2;
							if ((d3 & 0x20u) != 0u)
								d2 |= 0x20u;
							if ((d3 & 0x10u) != 0u)
								d2 |= 0x10u;
							if ((d3 & 8u) != 0u)
								d2 |= 8u;
							d4 &= ~2u;
							mem_write8(a3, d4);
							mem_write8(a3 + 1u, d2);
							d7 = mem_read16(a5);
							mem_write8(a3 + 2u, d7);
							a5 += 2u;
							mem_write8(a3 + 3u, mem_read8(a5));
							a5++;
							mem_write32(a3 + 0xCu, a5);
							L_012ACC = true;
						}
						if (!L_012ACC)
							mem_write16(a3, 0u);
					}
					else
						mem_write16(a3, 0u);
				}
			} while (L_012ACC);
		}
		t7 = count - 1u;
		count = t7;
		a3 += 0x20u;
	} while (t7 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_d5 = d5;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a5 = a5;
}

void func_012B0C(void)
{
	func_04F5AE();
}

void func_012B1C(void)
{
	func_04F5B8();
}

void func_012B2C(void)
{
	unk_104318 = 1u;
}

void func_012B36(void)
{
	unk_104318 = 0u;
}

void func_012B3E(void)
{
	unk_10432B = 1u;
}

void func_012B48(void)
{
	func_04E3EC();
}

void func_012B58(void)
{
	func_04E422();
}

void func_012B68(uint8_t d4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint16_t count = (uint16_t)*p_count;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a2 = *p_a2;
	uint32_t a5 = *p_a5;
	uint8_t d7_2 = 0;
	uint16_t d7_4 = 0;
	uint32_t a2_2 = 0, a4 = 0, a6 = 0, d2_2 = 0, d5_2 = 0, d6_2 = 0, d7_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t36 = 0;
	uint16_t t35 = 0, t70 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0, t65 = 0, t66 = 0, t67 = 0, t68 = 0, t69 = 0;

	if ((d4 & 0x80u) != 0u)
	{
		d7 = IN_PAGE(d7, d4);
		d7 = LINKED(d7, d7 & 0xFu);
		d7 = LINKED(d7, (uint16_t)(d7 << 3));
		a4 = rom_013FB8[(uint16_t)d7 / 4u] - 0x80u;
		stack = object_slots[(uint16_t)d7 / 4u] - 0x80u;
		if (unk_104308 != 0u)
		{
			a5 += 2u;
			*p_d7 = d7;
			*p_a5 = a5;
			return;
		}
		d1 = (uint16_t)(int8_t)d1;
		a6 = 0x15128u + (int16_t)d1;
		d1 = (d1 << 16) | (d1 >> 16) | (uint16_t)d2;
		d2_2 = DATA8(a6);
		d7_2 = (uint8_t)d2_2;
		for (;;)
		{
			if ((mem_read8(a4 + 2u) & 1u) != 0u)
				d7_2 = (uint8_t)d2_2;
			else
			{
				t1 = d7_2;
				d7_2 = (uint8_t)(t1 - 1u);
				if (t1 == 1u)
					break;
			}
			a4 -= 0x80u;
			if (stack < a4)
				continue;
			d7_3 = (d1 << 16) | (d1 >> 16);
			if ((uint16_t)d7_3 != 0x1Du && (uint16_t)d7_3 != 0x2Cu && (uint16_t)d7_3 != 0xFFBFu && (uint16_t)d7_3 != 0xFFB5u)
			{
				a5 += 2u;
				*p_d1 = d1;
				*p_d2 = d2_2;
				*p_d7 = d7_3;
				*p_a5 = a5;
				return;
			}
			a4 = rom_013FB8[(d4 & 0xFu) * 2u] - 0x80u;
			a6 = a4;
			do
			{
				mem_write16(a6 + 2u, 0u);
				mem_write16(a6, 0u);
				mem_write16(a6 + 6u, 0u);
				mem_write16(a6 + 4u, 0u);
				mem_write16(a6 + 0x62u, 0u);
				mem_write16(a6 + 0x60u, 0u);
				a6 -= 0x80u;
			} while (stack < a6);
			d7_2 = (uint8_t)d2_2;
			continue;
		}
		count = (uint16_t)d2_2;
		d6_2 = 0u;
		d5_2 = 0u;
		a2_2 = 0u;
		do
		{
			d7_3 = a2_2;
			t2 = a4 + 0x80u - 4u;
			mem_write16(t2 + 2u, a2_2);
			mem_write16(t2, a2_2 >> 16);
			t3 = t2 - 4u;
			mem_write16(t3 + 2u, d7_3);
			mem_write16(t3, d7_3 >> 16);
			t4 = t3 - 4u;
			mem_write16(t4 + 2u, d6_2);
			mem_write16(t4, d6_2 >> 16);
			t5 = t4 - 4u;
			mem_write16(t5 + 2u, d5_2);
			mem_write16(t5, d5_2 >> 16);
			t6 = t5 - 4u;
			mem_write16(t6 + 2u, a2_2);
			mem_write16(t6, a2_2 >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, d7_3);
			mem_write16(t7, d7_3 >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, d6_2);
			mem_write16(t8, d6_2 >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, d5_2);
			mem_write16(t9, d5_2 >> 16);
			t10 = t9 - 4u;
			mem_write16(t10 + 2u, a2_2);
			mem_write16(t10, a2_2 >> 16);
			t11 = t10 - 4u;
			mem_write16(t11 + 2u, d7_3);
			mem_write16(t11, d7_3 >> 16);
			t12 = t11 - 4u;
			mem_write16(t12 + 2u, d6_2);
			mem_write16(t12, d6_2 >> 16);
			t13 = t12 - 4u;
			mem_write16(t13 + 2u, d5_2);
			mem_write16(t13, d5_2 >> 16);
			t14 = t13 - 4u;
			mem_write16(t14 + 2u, a2_2);
			mem_write16(t14, a2_2 >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, d7_3);
			mem_write16(t15, d7_3 >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, d6_2);
			mem_write16(t16, d6_2 >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, d5_2);
			mem_write16(t17, d5_2 >> 16);
			t18 = t17 - 4u;
			mem_write16(t18 + 2u, a2_2);
			mem_write16(t18, a2_2 >> 16);
			t19 = t18 - 4u;
			mem_write16(t19 + 2u, d7_3);
			mem_write16(t19, d7_3 >> 16);
			t20 = t19 - 4u;
			mem_write16(t20 + 2u, d6_2);
			mem_write16(t20, d6_2 >> 16);
			t21 = t20 - 4u;
			mem_write16(t21 + 2u, d5_2);
			mem_write16(t21, d5_2 >> 16);
			t22 = t21 - 4u;
			mem_write16(t22 + 2u, a2_2);
			mem_write16(t22, a2_2 >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, d7_3);
			mem_write16(t23, d7_3 >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, d6_2);
			mem_write16(t24, d6_2 >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, d5_2);
			mem_write16(t25, d5_2 >> 16);
			t26 = t25 - 4u;
			mem_write16(t26 + 2u, a2_2);
			mem_write16(t26, a2_2 >> 16);
			t27 = t26 - 4u;
			mem_write16(t27 + 2u, d7_3);
			mem_write16(t27, d7_3 >> 16);
			t28 = t27 - 4u;
			mem_write16(t28 + 2u, d6_2);
			mem_write16(t28, d6_2 >> 16);
			t29 = t28 - 4u;
			mem_write16(t29 + 2u, d5_2);
			mem_write16(t29, d5_2 >> 16);
			t30 = t29 - 4u;
			mem_write16(t30 + 2u, a2_2);
			mem_write16(t30, a2_2 >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, d7_3);
			mem_write16(t31, d7_3 >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, d6_2);
			mem_write16(t32, d6_2 >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, d5_2);
			mem_write16(t33, d5_2 >> 16);
			mem_write8(a4 + 2u, 1u);
			mem_write16(a4 + 0x22u, d1);
			d1 = (d1 << 16) | (d1 >> 16);
			mem_write8(a4 + 0x20u, d1);
			d1 = (d1 << 16) | (d1 >> 16);
			mem_write8(a4 + 0x21u, d2_2);
			if ((uint8_t)count == d2_2)
			{
				a6 = unk_105CA0_ADDRESS;
				d7_4 = d4 & 0x70u;
				d7_4 = d7_4 >> 4;
				mem_write8(a4 + 0x2Cu, (uint8_t)d7_4);
				if (unk_105CA0(d7_4) != 0xFFu)
				{
					t34 = a6 + d7_4;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
				mem_write8(a4 + 3u, unk_105841 & 0x40u);
				d7_3 = (uint16_t)((uint32_t)mem_read8(a5) << 8);
				a5++;
				d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(a5)) >> 6) << 1) & 0xFFFCu;
				mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
				d7_3 = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(a5) << 1) << 1);
				d7_3 = ((d7_3 << 16) | (d7_3 >> 16)) + unk_105848;
				mem_write32(a4 + 0x54u, d7_3);
				a5++;
			}
			t35 = count;
			count = (uint16_t)(t35 - 1u);
			a4 += 0x80u;
		} while (t35 != 1u);
		*p_d1 = d1;
		*p_d2 = d2_2;
		*p_count = (*p_count & 0xFFFF0000u) | count;
		*p_d5 = d5_2;
		*p_d6 = d6_2;
		*p_d7 = d7_3;
		*p_a2 = a2_2;
		*p_a5 = a5;
		return;
	}
	d7 = IN_PAGE(d7, d4);
	d7 = LINKED(d7, d7 & 0xFu);
	d7 = LINKED(d7, (uint16_t)(d7 << 3));
	a4 = object_slots[(uint16_t)d7 / 4u];
	stack = rom_013FB8[(uint16_t)d7 / 4u];
	if (unk_104308 != 0u)
	{
		a5 += 2u;
		*p_d7 = d7;
		*p_a5 = a5;
		return;
	}
	d1 = (uint16_t)(int8_t)d1;
	a6 = 0x15128u + (int16_t)d1;
	d1 = (d1 << 16) | (d1 >> 16) | (uint16_t)d2;
	d2_2 = DATA8(a6);
	d7_2 = (uint8_t)d2_2;
	for (;;)
	{
		if ((mem_read8(a4 + 2u) & 1u) != 0u)
			d7_2 = (uint8_t)d2_2;
		else
		{
			t36 = d7_2;
			d7_2 = (uint8_t)(t36 - 1u);
			if (t36 == 1u)
				break;
		}
		a4 += 0x80u;
		if (a4 < stack)
			continue;
		d7_3 = (d1 << 16) | (d1 >> 16);
		if ((uint16_t)d7_3 != 0x1Du && (uint16_t)d7_3 != 0x2Cu && (uint16_t)d7_3 != 0xFFBFu && (uint16_t)d7_3 != 0xFFB5u)
		{
			a5 += 2u;
			*p_d1 = d1;
			*p_d2 = d2_2;
			*p_d7 = d7_3;
			*p_a5 = a5;
			return;
		}
		a4 = object_slots[(d4 & 0xFu) * 2u];
		a6 = a4;
		do
		{
			mem_write16(a6 + 2u, 0u);
			mem_write16(a6, 0u);
			mem_write16(a6 + 6u, 0u);
			mem_write16(a6 + 4u, 0u);
			mem_write16(a6 + 0x62u, 0u);
			mem_write16(a6 + 0x60u, 0u);
			a6 += 0x80u;
		} while (a6 < stack);
		d7_2 = (uint8_t)d2_2;
		continue;
	}
	count = (uint16_t)(d2_2 - 1u);
	d6_2 = 0u;
	d5_2 = 0u;
	a2_2 = 0u;
	do
	{
		d7_3 = a2_2;
		t37 = a4 + 0x80u - 4u;
		mem_write16(t37 + 2u, a2_2);
		mem_write16(t37, a2_2 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, d7_3);
		mem_write16(t38, d7_3 >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, d6_2);
		mem_write16(t39, d6_2 >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, d5_2);
		mem_write16(t40, d5_2 >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, a2_2);
		mem_write16(t41, a2_2 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, d7_3);
		mem_write16(t42, d7_3 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, d6_2);
		mem_write16(t43, d6_2 >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, d5_2);
		mem_write16(t44, d5_2 >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, a2_2);
		mem_write16(t45, a2_2 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, d7_3);
		mem_write16(t46, d7_3 >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, d6_2);
		mem_write16(t47, d6_2 >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, d5_2);
		mem_write16(t48, d5_2 >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, a2_2);
		mem_write16(t49, a2_2 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, d7_3);
		mem_write16(t50, d7_3 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, d6_2);
		mem_write16(t51, d6_2 >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, d5_2);
		mem_write16(t52, d5_2 >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, a2_2);
		mem_write16(t53, a2_2 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, d7_3);
		mem_write16(t54, d7_3 >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, d6_2);
		mem_write16(t55, d6_2 >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, d5_2);
		mem_write16(t56, d5_2 >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, a2_2);
		mem_write16(t57, a2_2 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, d7_3);
		mem_write16(t58, d7_3 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, d6_2);
		mem_write16(t59, d6_2 >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, d5_2);
		mem_write16(t60, d5_2 >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, a2_2);
		mem_write16(t61, a2_2 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, d7_3);
		mem_write16(t62, d7_3 >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, d6_2);
		mem_write16(t63, d6_2 >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, d5_2);
		mem_write16(t64, d5_2 >> 16);
		t65 = t64 - 4u;
		mem_write16(t65 + 2u, a2_2);
		mem_write16(t65, a2_2 >> 16);
		t66 = t65 - 4u;
		mem_write16(t66 + 2u, d7_3);
		mem_write16(t66, d7_3 >> 16);
		t67 = t66 - 4u;
		mem_write16(t67 + 2u, d6_2);
		mem_write16(t67, d6_2 >> 16);
		t68 = t67 - 4u;
		mem_write16(t68 + 2u, d5_2);
		mem_write16(t68, d5_2 >> 16);
		mem_write8(a4 + 2u, 1u);
		mem_write16(a4 + 0x22u, d1);
		d1 = (d1 << 16) | (d1 >> 16);
		mem_write8(a4 + 0x20u, d1);
		d1 = (d1 << 16) | (d1 >> 16);
		mem_write8(a4 + 0x21u, d2_2);
		if ((uint8_t)count == 0u)
		{
			a6 = unk_105CA0_ADDRESS;
			d7_4 = d4 & 0x70u;
			d7_4 = d7_4 >> 4;
			mem_write8(a4 + 0x2Cu, (uint8_t)d7_4);
			if (unk_105CA0(d7_4) != 0xFFu)
			{
				t69 = a6 + d7_4;
				mem_write8(t69, mem_read8(t69) + 1u);
			}
			mem_write8(a4 + 3u, unk_105841 & 0x40u);
			d7_3 = (uint16_t)((uint32_t)mem_read8(a5) << 8);
			a5++;
			d7_3 = (uint16_t)((uint32_t)(int8_t)((d7_3 | mem_read8(a5)) >> 6) << 1) & 0xFFFCu;
			mem_write32(a4 + 0x50u, ((d7_3 << 16) | (d7_3 >> 16)) + unk_105844);
			d7_3 = (uint16_t)((uint32_t)(int8_t)((uint32_t)mem_read8(a5) << 1) << 1);
			d7_3 = ((d7_3 << 16) | (d7_3 >> 16)) + unk_105848;
			mem_write32(a4 + 0x54u, d7_3);
			a5++;
		}
		t70 = count - 1u;
		count = t70;
		a4 -= 0x80u;
	} while (t70 != 0xFFFFu);
	*p_d1 = d1;
	*p_d2 = d2_2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d5 = d5_2;
	*p_d6 = d6_2;
	*p_d7 = d7_3;
	*p_a2 = a2_2;
	*p_a5 = a5;
}

void func_012E42(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t count = *p_count;
	uint32_t a5 = *p_a5;
	uint8_t d4 = 0;
	uint32_t ignored = 0;

	unk_105844 = (unk_105844 & 0xFFFFu) | ((mem_read16(a5) & 0xFFFFu) << 16u);
	unk_105844 &= 0xFFFF0000u;
	a5 += 2u;
	unk_105848 = (unk_105848 & 0xFFFFu) | ((mem_read16(a5) & 0xFFFFu) << 16u);
	unk_105848 &= 0xFFFF0000u;
	a5 += 2u;
	unk_105841 = mem_read8(a5);
	a5++;
	d4 = mem_read8(a5);
	a5++;
	*p_d1 = (*p_d1 & ~0xFFu) | mem_read8(a5);
	a5++;
	d2 = (d2 & ~0xFFu) | mem_read8(a5);
	a5++;
	d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 8) | mem_read8(a5);
	d2 = (d2 & ~0xFFFFu) | (uint16_t)((int16_t)d2 >> 6);
	func_012B68(d4, p_d1, &d2, &count, p_d5, p_d6, &ignored, p_a2, &a5);
	*p_d2 = d2;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_a5 = a5;
}

void func_012EE2(void)
{
	unk_104314 = 0u;
	unk_104326 = unk_106032;
}

void func_012EF4(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t count = *p_count;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a5 = *p_a5;
	uint16_t d7 = 0;

	d7 = unk_106032;
	d6 = (d6 & ~0xFFFFu) | unk_104326;
	d5 = (d5 & ~0xFFFFu) | unk_104314;
	unk_104326 = d7;
	unk_104314 = 0u;
	if (d7 == (uint16_t)d6 && area_bytes_012fbc[unk_104300] != 0u && unk_104007 == 0u && unk_104318 == 0u)
	{
		d5 = (d5 & ~0xFFFFu) | (uint16_t)(d5 + 1u);
		unk_104314 = d5;
		if (unk_10432B != 0u || unk_1060AD != 0u)
		{
			if ((uint16_t)d5 >= 0x3840u)
			{
				a5 = timed_spawn_016214_ADDRESS;
				func_012E42(p_d1, p_d2, &count, &d5, &d6, p_a2, &a5);
				unk_104314 = 0u;
			}
		}
		else if ((uint16_t)d5 == 0x384u)
		{
			a5 = timed_spawn_0161ec_ADDRESS;
			func_012E42(p_d1, p_d2, &count, &d5, &d6, p_a2, &a5);
		}
		else if ((uint16_t)d5 == 0x708u)
		{
			a5 = timed_spawn_0161f6_ADDRESS;
			func_012E42(p_d1, p_d2, &count, &d5, &d6, p_a2, &a5);
		}
		else if ((uint16_t)d5 == 0xA8Cu)
		{
			a5 = timed_spawn_016200_ADDRESS;
			func_012E42(p_d1, p_d2, &count, &d5, &d6, p_a2, &a5);
		}
		else if ((uint16_t)d5 >= 0xE10u)
		{
			a5 = timed_spawn_01620a_ADDRESS;
			func_012E42(p_d1, p_d2, &count, &d5, &d6, p_a2, &a5);
			unk_104314 = 0u;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_d5 = d5;
	*p_d6 = d6;
	*p_a5 = a5;
}

void func_012FC4(void)
{
	io_write32(PROTECTION_1C0800, 0xC6012FDEu);
}

void func_012FE6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t a0 = *p_a0;
	uint32_t a2 = *p_a2;
	uint32_t a6 = 0, d7 = 0;

	io_write8(a0 + 0x1Bu, io_read8(a0 + 0x1Bu) & 0xFu);
	do
	{
		unk_105804 = 0u;
		if (io_read16(a0 + 2u) == 0u || io_read16(a0 + 0x22u) == 0u)
			break;
		a6 = DATA32(0x1B826u + (int16_t)((uint32_t)io_read16(a0 + 0x22u) << 2));
		d7 = mem_read16(a6 + 4u + (int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x71u) << 1));
		if ((int16_t)d7 < 0)
			break;
		a2 = mem_read32(a6) + (int16_t)d7;
		a6 = mem_read32(a2);
		a2 += 4u;
		switch (a6)
		{
		case func_01BDBE_ADDRESS:
			func_01BDBE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_01CAF8_ADDRESS:
			func_01CAF8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_01E9C6_ADDRESS:
			func_01E9C6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_0205C6_ADDRESS:
			func_0205C6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_020F3E_ADDRESS:
			func_020F3E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a2, p_a5);
			break;
		case func_021A72_ADDRESS:
			func_021A72(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a0, p_a1, &a2, p_a5);
			break;
		case func_0222AA_ADDRESS:
			func_0222AA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a2, p_a5);
			break;
		case func_02306C_ADDRESS:
			func_02306C(*p_d3, a0, a2, p_d4, p_d5, &d6, p_a5);
			break;
		case func_02394C_ADDRESS:
			d6 = func_02394C(d6, a0);
			break;
		case func_023992_ADDRESS:
			func_023992(a0);
			break;
		case func_0239FE_ADDRESS:
			func_0239FE(a0, &d7, p_a1);
			break;
		case func_023A26_ADDRESS:
			d6 = func_023A26(d6, a0);
			break;
		case func_023A2E_ADDRESS:
			d6 = func_023A2E(d6, a0);
			break;
		case func_023A72_ADDRESS:
			func_023A72(a0);
			break;
		case func_023A98_ADDRESS:
			*p_a1 = func_023A98(a0);
			break;
		case func_023AE4_ADDRESS:
			func_023AE4(a0);
			break;
		case func_023AF0_ADDRESS:
			func_023AF0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_023B32_ADDRESS:
			func_023B32(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_023B6C_ADDRESS:
			func_023B6C(a0);
			break;
		case func_023CD4_ADDRESS:
			func_023CD4(a0);
			break;
		case func_023D20_ADDRESS:
			func_023D20(a0, a2);
			break;
		case func_023DC0_ADDRESS:
			*p_d0 = func_023DC0(*p_d0, a0);
			break;
		case func_0241BA_ADDRESS:
			func_0241BA(a0);
			break;
		case func_0241C6_ADDRESS:
			func_0241C6(a0, p_d0, p_d1, p_d2, p_d3, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_0242B4_ADDRESS:
			func_0242B4(a0, p_d0, p_d1, p_d2, p_d3, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_0242CA_ADDRESS:
			func_0242CA(a0, p_d0, p_d1, p_d2, p_d3, p_d5, &d6, p_a1, p_a5);
			break;
		case func_02430A_ADDRESS:
			func_02430A(a0);
			break;
		case func_024320_ADDRESS:
			func_024320(a0, p_d0, p_d2, p_d3, p_d4, p_d5, &d6, &a2, p_a5);
			break;
		case func_024354_ADDRESS:
			a2 = func_024354(a0, a2);
			break;
		case func_02436E_ADDRESS:
			func_02436E(a0);
			break;
		case func_024398_ADDRESS:
			a2 = func_024398(a0, a2);
			break;
		case func_0243C2_ADDRESS:
			func_0243C2(a0, p_d1, &a2);
			break;
		case func_02465C_ADDRESS:
			a2 = func_02465C(a0, a2);
			break;
		case func_024676_ADDRESS:
			func_024676(a0, p_d5, &d6);
			break;
		case func_0246A0_ADDRESS:
			d6 = func_0246A0(d6, d7, a0);
			break;
		case func_0246E8_ADDRESS:
			func_0246E8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a2);
			break;
		case func_0249C2_ADDRESS:
			func_0249C2(a0);
			break;
		case func_0249D8_ADDRESS:
			func_0249D8(a0);
			break;
		case func_025DD8_ADDRESS:
			func_025DD8(a0);
			break;
		case func_025DE6_ADDRESS:
			func_025DE6(a0);
			break;
		case func_02792E_ADDRESS:
			func_02792E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2);
			break;
		case func_028788_ADDRESS:
			func_028788(a0, p_d0, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_029166_ADDRESS:
			func_029166(a0, p_d0, p_d1, &d6, &a2);
			break;
		case func_0292A6_ADDRESS:
			func_0292A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1);
			break;
		case func_029ADC_ADDRESS:
			func_029ADC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_0416A6_ADDRESS:
			func_0416A6(a0, p_d0, p_d2, p_d3, p_d4, p_d5, &d6, &a2, p_a5);
			break;
		case func_0456F6_ADDRESS:
			a2 = func_0456F6(a0, a2);
			break;
		case func_045702_ADDRESS:
			func_045702(a0, p_d1, &d6, &a2);
			break;
		case func_045736_ADDRESS:
			func_045736(a0, p_d1, &d6, &a2);
			break;
		case func_045786_ADDRESS:
			func_045786(d7, a0, p_d1, p_d2, p_d3, p_d4, &d6, &a2);
			break;
		case func_0457E4_ADDRESS:
			d6 = func_0457E4(d6, a0, a2);
			break;
		case func_045808_ADDRESS:
			d6 = func_045808(d6, a0, a2);
			break;
		case func_045830_ADDRESS:
			func_045830(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a2);
			break;
		case func_045842_ADDRESS:
			a2 = func_045842(a0, a2);
			break;
		case func_045858_ADDRESS:
			func_045858(a0, p_d5, &d6, &a2);
			break;
		case func_04588C_ADDRESS:
			func_04588C(a0);
			break;
		case func_0458AA_ADDRESS:
			a2 = func_0458AA(a0, a2);
			break;
		case func_0458BA_ADDRESS:
			func_0458BA(a0, a2);
			break;
		case func_0458CC_ADDRESS:
			a2 = func_0458CC(a0, a2);
			break;
		case func_0458DA_ADDRESS:
			a2 = func_0458DA(a0, a2);
			break;
		case func_045904_ADDRESS:
			a2 = func_045904(a0, a2);
			break;
		case func_045920_ADDRESS:
			func_045920(a0, p_d5, &d6, &a2);
			break;
		case func_045958_ADDRESS:
			a2 = func_045958(a0, a2);
			break;
		case func_04599A_ADDRESS:
			func_04599A(a0, p_d4, p_d5, &d6, &a2);
			break;
		case func_0459AA_ADDRESS:
			func_0459AA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, &a2, p_a5);
			break;
		case func_0490E6_ADDRESS:
			func_0490E6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, &a2, p_a5);
			break;
		case func_04AF92_ADDRESS:
			func_04AF92(a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a1, p_a5);
			break;
		case func_04B894_ADDRESS:
			func_04B894(a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a5);
			break;
		}
	} while ((unk_105804 & 1u) != 0u);
	*p_d6 = d6;
	*p_a0 = a0;
	*p_a2 = a2;
}

void func_013032(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t count = *p_count;
	uint32_t a0 = *p_a0;
	uint32_t d7 = 0, left_caller = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	memory_sp = memory_sp - 4u;
	if (io_read8(a0 + 2u) == 0u)
		memory_sp = memory_sp + 4u;
	else
	{
		t1 = io_read32(a0 + 0x4Cu);
		d7 = t1;
		if (t1 == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			*p_a3 = mem_read32(d7 + (uint16_t)((uint32_t)io_read8(a0 + 0x13u) << 2));
			*p_d0 = (*p_d0 & ~0xFFu) | io_read8(a0 + 0x16u);
			io_write8(a0 + 0x1Bu, io_read8(a0 + 0x1Bu) & ~0xFu);
			count = io_read8(a0 + 0x21u);
			count = (uint16_t)(count - 1u);
			*p_a4 = a0;
			for (;;)
			{
				left_caller = 0u;
				func_01306E(p_d0, &count, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6, &left_caller);
				if (left_caller != 0u)
					break;
				t2 = count - 1u;
				count = (count & ~0xFFFFu) | t2;
				*p_a4 += 0x80u;
				if (t2 == 0xFFFFu)
				{
					memory_sp = memory_sp + 4u;
					break;
				}
			}
		}
	}
	*p_count = count;
	*p_a0 = a0;
}

void func_01306E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a0 = *p_a0;
	uint32_t a3 = *p_a3;
	uint32_t a4 = *p_a4;
	uint32_t a6 = *p_a6;
	uint32_t left_caller = *p_left_caller;
	uint8_t t2 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	memory_sp = memory_sp - 4u;
	if ((d0 & 8u) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 8u);
		t1 = mem_read16(a3);
		a3 += 2u;
		if ((int16_t)t1 >= 0)
		{
			io_write8(a4 + 0x16u, 8u);
			a3 -= 2u;
			io_write32(a4 + 0x1Cu, mem_read32(a3) & 0xFFFFFFu);
			io_write8(a4 + 0x17u, 1u);
			a3 += 4u;
		}
	}
	if ((io_read8(a4 + 0x16u) & 4u) != 0u || io_read8(a4 + 0x17u) == 0u)
	{
		if ((io_read8(a4 + 0x16u) & 3u) == 0u)
			memory_sp = memory_sp + 4u;
		else
		{
			memory_sp = memory_sp + 4u;
			func_013184(a0, a4, &d2, &d3, p_d4, p_d5, p_d6, p_a5, &a6);
		}
	}
	else
	{
		t2 = io_read8(a4 + 0x17u);
		io_write8(a4 + 0x17u, t2 - 1u);
		if (t2 != 1u)
		{
			if ((io_read8(a4 + 0x16u) & 3u) == 0u)
				memory_sp = memory_sp + 4u;
			else
			{
				memory_sp = memory_sp + 4u;
				func_013184(a0, a4, &d2, &d3, p_d4, p_d5, p_d6, p_a5, &a6);
			}
		}
		else
		{
			a6 = io_read32(a4 + 0x1Cu);
			for (;;)
			{
				d3 = (d3 & ~0xFFu) | mem_read8(a6);
				a6++;
				d2 = (d2 & ~0xFFu) | mem_read8(a6);
				a6++;
				if ((uint8_t)d3 != 0u)
				{
					mem_write8(a4 + 0x1Au, d2);
					mem_write8(a4 + 0x17u, d3);
					mem_write32(a4 + 0x1Cu, a6);
					func_013184(a0, a4, &d2, &d3, p_d4, p_d5, p_d6, p_a5, &a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				mem_write8(a0 + 0x1Bu, mem_read8(a0 + 0x1Bu) | (d2 & 7u));
				if ((d2 & 8u) != 0u)
				{
					mem_write8(a0 + 0x13u, (uint8_t)mem_read16(a6));
					mem_write8(a0 + 0x16u, 0u);
					memory_sp = memory_sp + 8u;
					a6 += 2u;
					func_013032(&d0, p_d1, &d2, &d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, &a3, &a4, p_a5, &a6);
					left_caller = 1u;
					break;
				}
				if ((d2 & 0x10u) != 0u)
				{
					mem_write16(a4 + 2u, mem_read16(a6));
					a6 += 2u;
					mem_write8(a4 + 6u, mem_read8(a6));
					a6++;
					mem_write8(a4 + 7u, mem_read8(a6));
					a6++;
					mem_write8(a4 + 0xFu, (uint8_t)mem_read16(a6));
					a6 += 2u;
					if ((mem_read8(a4 + 3u) & 0x80u) != 0u)
					{
						mem_write8(a4 + 0x65u, mem_read8(a6));
						a6++;
						mem_write8(a4 + 0x67u, mem_read8(a6));
						a6++;
					}
					if ((mem_read8(a4 + 3u) & 0x40u) != 0u)
					{
						mem_write8(a4 + 0x69u, mem_read8(a6));
						a6++;
						mem_write8(a4 + 0x6Bu, mem_read8(a6));
						a6++;
					}
					if ((mem_read8(a4 + 3u) & 0xC0u) != 0u)
					{
						mem_write16(a4 + 0xAu, mem_read16(a6));
						a6 += 2u;
					}
					mem_write16(a4 + 0x14u, 0u);
					mem_write8(a4 + 0x18u, 0u);
				}
				if ((d2 & 0x20u) != 0u)
				{
					a6 += 4u;
					mem_write32(memory_sp - 0x2Cu, d0);
					mem_write32(memory_sp - 0x28u, *p_d1);
					mem_write32(memory_sp - 0x24u, d2);
					mem_write32(memory_sp - 0x20u, d3);
					mem_write32(memory_sp - 0x1Cu, *p_d4);
					mem_write32(memory_sp - 0x18u, a0);
					mem_write32(memory_sp - 0x14u, *p_a1);
					mem_write32(memory_sp - 0x10u, *p_a2);
					mem_write32(memory_sp - 0xCu, a3);
					mem_write32(memory_sp - 8u, a4);
					mem_write32(memory_sp - 4u, *p_a5);
					left_caller = 0u;
					memory_sp = memory_sp - 0x2Cu;
					jump_target = mem_read32(a6 - 4u);
					switch (jump_target)
					{
					case stream_handler_013652_ADDRESS:
						stream_handler_013652(a0);
						break;
					case stream_handler_013668_ADDRESS:
						stream_handler_013668(a4, p_a5, &a6);
						break;
					case stream_handler_013688_ADDRESS:
						a6 = stream_handler_013688(a4, a6);
						break;
					case stream_handler_013690_ADDRESS:
						a6 = stream_handler_013690(a4, a6);
						break;
					case stream_handler_01369a_ADDRESS:
						stream_handler_01369a(a4);
						break;
					case stream_handler_0136a2_ADDRESS:
						stream_handler_0136a2(a4);
						break;
					case stream_handler_0136aa_ADDRESS:
						stream_handler_0136aa(a4);
						break;
					case stream_handler_0136b2_ADDRESS:
						stream_handler_0136b2(a4);
						break;
					case stream_handler_0136ba_ADDRESS:
						stream_handler_0136ba(a4);
						break;
					case stream_handler_0136c2_ADDRESS:
						stream_handler_0136c2(a4);
						break;
					case stream_handler_0136ca_ADDRESS:
						stream_handler_0136ca(a4);
						break;
					case stream_handler_0136d2_ADDRESS:
						stream_handler_0136d2(a4);
						break;
					case stream_handler_0136da_ADDRESS:
						stream_handler_0136da(a4);
						break;
					case stream_handler_0136e2_ADDRESS:
						a6 = stream_handler_0136e2(a0, a6);
						break;
					case stream_handler_0136f4_ADDRESS:
						a6 = stream_handler_0136f4(a4, a6);
						break;
					case stream_handler_013706_ADDRESS:
						stream_handler_013706(p_a5, &a6);
						break;
					case stream_handler_013714_ADDRESS:
						stream_handler_013714(p_d5, p_a5, &a6);
						break;
					case stream_handler_01372a_ADDRESS:
						a6 = stream_handler_01372a(a4, a6);
						break;
					case stream_handler_013732_ADDRESS:
						a6 = stream_handler_013732(a4, a6);
						break;
					case stream_handler_01373a_ADDRESS:
						stream_handler_01373a(a4);
						break;
					case stream_handler_013742_ADDRESS:
						stream_handler_013742(a4);
						break;
					case stream_handler_01374a_ADDRESS:
						stream_handler_01374a(a0, p_d6, p_a5, &a6);
						break;
					case stream_handler_0137c4_ADDRESS:
						stream_handler_0137c4(a0, p_d6, p_a5, &a6);
						break;
					case stream_handler_013818_ADDRESS:
						stream_handler_013818(a0);
						break;
					case stream_handler_01382e_ADDRESS:
						stream_handler_01382e(&d0, p_d1, &d2, &d3, p_d4, p_d5, p_d6, &a0, p_a1, p_a2, &a3, &a4, p_a5, &a6, &left_caller);
						break;
					case stream_handler_023d3c_ADDRESS:
						stream_handler_023d3c(a0, p_d6, p_a5, &a6);
						break;
					case stream_handler_023db0_ADDRESS:
						stream_handler_023db0(a0, a4);
						break;
					case stream_handler_023db4_ADDRESS:
						stream_handler_023db4(a4);
						break;
					case stream_handler_023dba_ADDRESS:
						stream_handler_023dba(a4);
						break;
					case stream_handler_0247fa_ADDRESS:
						stream_handler_0247fa(a0, &d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &a3, &a4, p_a5);
						break;
					case stream_handler_025a44_ADDRESS:
						stream_handler_025a44(a0, a4);
						break;
					case stream_handler_025a4c_ADDRESS:
						stream_handler_025a4c(a4, p_a5, &a6);
						break;
					case stream_handler_025a5a_ADDRESS:
						stream_handler_025a5a(a4);
						break;
					case stream_handler_0260dc_ADDRESS:
						stream_handler_0260dc(a4);
						break;
					case stream_handler_026908_ADDRESS:
						d0 = stream_handler_026908(d0, a0);
						break;
					case stream_handler_028506_ADDRESS:
						d0 = stream_handler_028506(d0, a0, a4);
						break;
					case stream_handler_028580_ADDRESS:
						stream_handler_028580(a0, a4);
						break;
					case stream_handler_02859a_ADDRESS:
						stream_handler_02859a(a0, a4);
						break;
					case stream_handler_028bd0_ADDRESS:
						d0 = stream_handler_028bd0(d0, a0);
						break;
					case stream_handler_028bd6_ADDRESS:
						d0 = stream_handler_028bd6(d0, a0);
						break;
					case stream_handler_02b314_ADDRESS:
						stream_handler_02b314(a0, &d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &a3, &a4, p_a5);
						break;
					}
					if (left_caller != 0u)
					{
						left_caller = 0u;
						break;
					}
					d0 = mem_read32(memory_sp);
					*p_d1 = mem_read32(memory_sp + 4u);
					d2 = mem_read32(memory_sp + 8u);
					d3 = mem_read32(memory_sp + 0xCu);
					*p_d4 = mem_read32(memory_sp + 0x10u);
					a0 = mem_read32(memory_sp + 0x14u);
					*p_a1 = mem_read32(memory_sp + 0x18u);
					*p_a2 = mem_read32(memory_sp + 0x1Cu);
					a3 = mem_read32(memory_sp + 0x20u);
					a4 = mem_read32(memory_sp + 0x24u);
					*p_a5 = mem_read32(memory_sp + 0x28u);
					memory_sp = memory_sp + 0x2Cu;
				}
				if ((d2 & 0x40u) == 0u)
				{
					if ((d2 & 0x80u) != 0u)
						mem_write8(a4 + 0x16u, mem_read8(a4 + 0x16u) | 4u);
					d3 = mem_read8(a6);
					a6++;
					d2 = (d2 & ~0xFFu) | mem_read8(a6);
					a6++;
					mem_write8(a4 + 0x1Au, d2);
					mem_write8(a4 + 0x17u, d3);
					mem_write32(a4 + 0x1Cu, a6);
					func_013184(a0, a4, &d2, &d3, p_d4, p_d5, p_d6, p_a5, &a6);
					memory_sp = memory_sp + 4u;
					break;
				}
				a6 = mem_read32(a6);
			}
		}
	}
	*p_d0 = d0;
	*p_d2 = d2;
	*p_d3 = d3;
	*p_a0 = a0;
	*p_a3 = a3;
	*p_a4 = a4;
	*p_a6 = a6;
	*p_left_caller = left_caller;
}

void func_013184(uint32_t a0, uint32_t a4, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d0 = 0, d1 = 0, d4 = 0, d5 = 0, d7_2 = 0;
	uint32_t a5 = 0, a6 = 0, d3 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t6 = 0;
	uint32_t t5 = 0, t7 = 0;

	io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) & ~1u);
	a5 = mem_read32(mem_read32(io_read32(a0 + 0x4Cu) - 4u + (int16_t)(0u - ((io_read8(a4 + 0x16u) & 0x10u) >> 2))) + (uint16_t)((uint32_t)io_read8(a4 + 0x1Au) << 2));
	t1 = mem_read8(a5);
	d7 = t1;
	a5++;
	if ((int8_t)t1 < 0)
		d7 = (uint8_t)(0u - d7);
	io_write8(a4 + 0x24u, d7);
	io_write8(a4 + 0x2Eu, mem_read8(a5));
	t2 = io_read8(a4 + 0x24u);
	d7 = t2;
	a5++;
	if (t2 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = io_read8(a4 + 0x26u);
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7 = (uint8_t)(0u - d7);
		d7 -= io_read8(a4 + 0x2Eu);
		t3 = DATA8(a6);
		carry = (uint8_t)(d7 + t3) < d7;
		extend = carry;
		d6 = (d6 & ~0xFFu) | DATA8(a6 + 1u);
		io_write8(a4 + 0x25u, m68k_shift(M68K_LSR, (uint8_t)(d7 + t3), d6 & 0x3Fu, extend, 8));
	}
	d3 = io_read8(a4 + 0x25u);
	d4 = (uint16_t)(d3 << 1);
	d5 = (uint16_t)((uint32_t)d4 << 1);
	if ((int8_t)mem_read8(a5 - 2u) < 0)
	{
		d0 = io_read8(a4 + 0x24u);
		d1 = (uint16_t)((uint32_t)d0 << 1);
		d2 = (uint16_t)((uint32_t)d1 << 1);
		d7 = mem_read8(a5 + d3);
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(a4, d7);
		a5 += d0;
		a6 = a5;
		d7_2 = 0x19u;
		d6 = (d6 & ~0xFFu) | io_read8(a4 + 0x61u);
		if ((d6 & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u && (io_read8(a4 + 0x2Fu) != 0u || io_read8(a0 + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(a4 + 0x16u) & 0x20u) != 0u)
			d6 = (d6 & ~0xFFu) | mem_read8(a6 + d3);
		else
		{
			t4 = io_read8(a4 + 0x6Cu);
			d6 = (d6 & ~0xFFu) | t4;
			if (t4 == 0u)
				d6 = (d6 & ~0xFFu) | mem_read8(a6 + d3);
		}
		if ((io_read8(a0 + 2u) & 4u) != 0u)
		{
			t5 = a4 + d7_2;
			io_write8(t5, io_read8(t5) & 0x60u);
			d6 = d6 & ~0x60u;
			d6 = d6 | io_read8(a4 + d7_2);
		}
		io_write8(a4 + d7_2, d6);
		a5 += d0;
		io_write16(a4 + 4u, mem_read16(a5 + d4));
		a5 += d1;
		a6 = a5;
		if ((io_read8(a4 + 0x16u) & 0x40u) == 0u)
			io_write8(a4 + 0xFu, mem_read8(a6 + d3));
		a5 += d0;
		io_write8(a4 + 7u, mem_read8(a5 + d3));
		a5 += d0;
		a6 = a5;
		if ((io_read8(a4 + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(a0 + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(a4 + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(a4 + 0x5Au, d7_2);
			if (io_read8(a4 + 0xFu) != 0x20u)
			{
				d6 = io_read8(a4 + 0xFu);
				io_write16(a4 + 0x5Au, ((int16_t)d7_2 * d6) >> 5);
				io_write16(a4 + 0x58u, ((int16_t)io_read16(a4 + 0x58u) * d6) >> 5);
			}
		}
		a5 += d1;
		if ((io_read8(a4) & 0x40u) != 0u)
			io_write16(a4 + 0x10u, scale_table[io_read8(a4 + 0xFu)]);
		a6 = a5;
		d7_2 = mem_read8(a6 + d5);
		io_write16(a4 + 0x64u, d7_2);
		d7_2 = mem_read8(a6 + 1u + d5);
		io_write16(a4 + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 2u + d5);
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(a4 + 0x68u, d7_2);
		io_write16(a4 + 0x6Au, (int8_t)mem_read8(a6 + 3u + d5));
		a5 += d2;
	}
	else
	{
		d7 = mem_read8(mem_read32(a5) + d3);
		a5 += 4u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7 ^= 0x10u;
		io_write8(a4, d7);
		a6 = mem_read32(a5);
		d7_2 = 0x19u;
		d6 = (d6 & ~0xFFu) | io_read8(a4 + 0x61u);
		a5 += 4u;
		if ((d6 & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u && (io_read8(a4 + 0x2Fu) != 0u || io_read8(a0 + 0x2Fu) != 0u))
			d7_2 = 0xEu;
		if ((io_read8(a4 + 0x16u) & 0x20u) != 0u)
			d6 = (d6 & ~0xFFu) | mem_read8(a6 + d3);
		else
		{
			t6 = io_read8(a4 + 0x6Cu);
			d6 = (d6 & ~0xFFu) | t6;
			if (t6 == 0u)
				d6 = (d6 & ~0xFFu) | mem_read8(a6 + d3);
		}
		if ((io_read8(a0 + 2u) & 4u) != 0u)
		{
			t7 = a4 + d7_2;
			io_write8(t7, io_read8(t7) & 0x60u);
			d6 = d6 & ~0x60u;
			d6 = d6 | io_read8(a4 + d7_2);
		}
		io_write8(a4 + d7_2, d6);
		io_write16(a4 + 4u, mem_read16(mem_read32(a5) + d4));
		a5 += 4u;
		a6 = mem_read32(a5);
		a5 += 4u;
		if ((io_read8(a4 + 0x16u) & 0x40u) == 0u)
			io_write8(a4 + 0xFu, mem_read8(a6 + d3));
		a6 = mem_read32(a5);
		a5 += 4u;
		if ((io_read8(a4 + 0x16u) & 0x80u) == 0u)
		{
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + d4);
			if (io_read8(a0 + 0x2Bu) != 0u)
				d7_2 = (uint16_t)(0u - d7_2);
			io_write16(a4 + 0x58u, d7_2);
			d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d4);
			io_write16(a4 + 0x5Au, d7_2);
			if (io_read8(a4 + 0xFu) != 0x20u)
			{
				d6 = io_read8(a4 + 0xFu);
				io_write16(a4 + 0x5Au, ((int16_t)d7_2 * d6) >> 5);
				io_write16(a4 + 0x58u, ((int16_t)io_read16(a4 + 0x58u) * d6) >> 5);
			}
		}
		if ((io_read8(a4) & 0x40u) != 0u)
			io_write16(a4 + 0x10u, scale_table[io_read8(a4 + 0xFu)]);
		io_write8(a4 + 7u, mem_read8(mem_read32(a5) + d3));
		a5 += 4u;
		a6 = mem_read32(a5);
		d7_2 = mem_read8(a6 + d5);
		io_write16(a4 + 0x64u, d7_2);
		d7_2 = mem_read8(a6 + 1u + d5);
		io_write16(a4 + 0x66u, d7_2);
		d7_2 = (uint16_t)(int8_t)mem_read8(a6 + 2u + d5);
		a5 += 4u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(a4 + 0x68u, d7_2);
		io_write16(a4 + 0x6Au, (int8_t)mem_read8(a6 + 3u + d5));
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = d6;
	*p_a5 = a5;
	*p_a6 = a6;
}

void unreached_0135d0(uint8_t d0, uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		mem_write8(a6 + 0x25u, d0);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void unreached_0135e8(uint32_t a0)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0;
	uint8_t t1 = 0, t2 = 0;

	a4 = a0;
	t1 = mem_read8(a4 + 0x24u);
	d7 = t1;
	if (t1 != 0u)
	{
		a6 = direction_steps_ADDRESS + (uint16_t)((uint32_t)d7 << 1);
		d7 = (uint8_t)(mem_read8(a4 + 0x26u) - mem_read8(a4 + 0x2Eu));
		t2 = DATA8(a6);
		carry = (uint8_t)(d7 + t2) < d7;
		extend = carry;
		d7 = m68k_shift(M68K_LSR, (uint8_t)(d7 + t2), DATA8(a6 + 1u) & 0x3Fu, extend, 8);
		if (d7 != mem_read8(a4 + 0x25u))
		{
			mem_write8(a4 + 0x16u, mem_read8(a4 + 0x16u) | 1u);
			mem_write8(a4 + 0x25u, d7);
		}
	}
}

void unreached_01361e(uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		mem_write8(a6 + 0x16u, mem_read8(a6 + 0x16u) | 1u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void func_013638(uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = a0;
	count = (uint16_t)(io_read8(a0 + 0x21u) - 1u);
	do
	{
		io_write8(a6 + 0x16u, io_read8(a6 + 0x16u) & ~4u);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void stream_handler_013652(uint32_t a0)
{
	io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x60u, 0u);
	io_write16(a0, 0u);
	io_write8(a0 + 7u, 0u);
	io_write8(a0 + 6u, 0u);
}

void stream_handler_013668(uint32_t a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;

	*p_a5 = scale_table_ADDRESS;
	io_write16(a4 + 0x14u, scale_table[mem_read8(a6)]);
	a6++;
	io_write16(a4 + 0x10u, scale_table[mem_read8(a6)]);
	a6++;
	*p_a6 = a6;
}

uint32_t stream_handler_013688(uint32_t a4, uint32_t a6)
{
	io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) | mem_read16(a6));
	a6 += 2u;
	return a6;
}

uint32_t stream_handler_013690(uint32_t a4, uint32_t a6)
{
	io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) & ~mem_read16(a6));
	a6 += 2u;
	return a6;
}

void stream_handler_01369a(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 0xC0u);
}

void stream_handler_0136a2(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & 0x3Fu);
}

void stream_handler_0136aa(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 0x80u);
}

void stream_handler_0136b2(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & 0x7Fu);
}

void stream_handler_0136ba(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 0x40u);
}

void stream_handler_0136c2(uint32_t a4)
{
	io_write8(a4 + 2u, io_read8(a4 + 2u) | 0x40u);
}

void stream_handler_0136ca(uint32_t a4)
{
	io_write8(a4 + 2u, io_read8(a4 + 2u) & 0xBFu);
}

void stream_handler_0136d2(uint32_t a4)
{
	io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) | 0x80u);
}

void stream_handler_0136da(uint32_t a4)
{
	io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) | 0x40u);
}

uint32_t stream_handler_0136e2(uint32_t a0, uint32_t a6)
{
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + (int8_t)mem_read8(a6));
	a6++;
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + (int8_t)mem_read8(a6));
	a6++;
	return a6;
}

uint32_t stream_handler_0136f4(uint32_t a4, uint32_t a6)
{
	io_write16(a4 + 0xCu, io_read16(a4 + 0xCu) + (int8_t)mem_read8(a6));
	a6++;
	io_write16(a4 + 8u, io_read16(a4 + 8u) + (int8_t)mem_read8(a6));
	a6++;
	return a6;
}

void stream_handler_013706(uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d7 = 0;
	uint32_t a6_2 = 0;

	d7 = (uint8_t)mem_read16(a6);
	*p_a5 = a6 + 2u;
	func_00B18C(d7, a6);
	a6_2 = *p_a5;
	*p_a6 = a6_2;
}

void stream_handler_013714(uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d7 = 0;
	uint32_t a5 = 0, a6_2 = 0;

	d7 = (uint8_t)mem_read16(a6);
	a5 = a6 + 2u;
	func_00B18C(d7, a6);
	a5 += 4u;
	*p_d5 = func_009724();
	a6_2 = a5;
	*p_a5 = a5;
	*p_a6 = a6_2;
}

uint32_t stream_handler_01372a(uint32_t a4, uint32_t a6)
{
	io_write8(a4 + 0x18u, (uint8_t)mem_read16(a6));
	a6 += 2u;
	return a6;
}

uint32_t stream_handler_013732(uint32_t a4, uint32_t a6)
{
	io_write8(a4 + 6u, (uint8_t)mem_read16(a6));
	a6 += 2u;
	return a6;
}

void stream_handler_01373a(uint32_t a4)
{
	io_write8(a4 + 3u, io_read8(a4 + 3u) | 0x80u);
}

void stream_handler_013742(uint32_t a4)
{
	io_write8(a4 + 3u, io_read8(a4 + 3u) & 0x7Fu);
}

void stream_handler_01374a(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d6 = 0;

	*p_a5 = data_013792_ADDRESS;
	d6 = (uint16_t)((uint32_t)mem_read16(*p_a6) << 2);
	*p_a6 += 2u;
	if (io_read8(a0 + 0x13u) == 0xBu)
	{
		io_write16(a0 + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x1DCu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x25Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
	}
	else
	{
		io_write16(a0 + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x15Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x1DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x25Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)d6));
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void stream_handler_0137c4(uint32_t a0, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d6 = 0;

	*p_a5 = data_013792_ADDRESS;
	d6 = (uint16_t)((uint32_t)mem_read16(*p_a6) << 2);
	*p_a6 += 2u;
	if (io_read8(a0 + 0x13u) == 0xAu)
	{
		io_write16(a0 + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x3DCu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x45Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x4DCu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
	}
	else
	{
		io_write16(a0 + 0x5Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x35Cu, TABLE16(data_013792, (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x3DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x45Cu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)d6));
		io_write16(a0 + 0x4DCu, TABLE16(data_013792, 0x2u + (uint32_t)(int16_t)d6));
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void stream_handler_013818(uint32_t a0)
{
	io_write16(a0 + 0x5Cu, 0u);
	io_write16(a0 + 0x35Cu, 0u);
	io_write16(a0 + 0x3DCu, 0u);
	io_write16(a0 + 0x45Cu, 0u);
	io_write16(a0 + 0x4DCu, 0u);
}

void stream_handler_01382e(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t a0 = *p_a0;
	uint32_t a6 = *p_a6;
	uint8_t d3 = 0;
	uint32_t a0_2 = 0, a4 = 0, a6_2 = 0, d5 = 0;

	a6_2 = mem_read32(a6) + (int16_t)((io_read8(a0 + 0x9Au) - 8u) << 1);
	*p_d0 = mem_read32(memory_sp);
	*p_d1 = mem_read32(memory_sp + 4u);
	*p_d4 = mem_read32(memory_sp + 0x10u);
	a0_2 = mem_read32(memory_sp + 0x14u);
	*p_a1 = mem_read32(memory_sp + 0x18u);
	*p_a2 = mem_read32(memory_sp + 0x1Cu);
	*p_a3 = mem_read32(memory_sp + 0x20u);
	a4 = mem_read32(memory_sp + 0x24u);
	a6_2++;
	*p_d2 = (mem_read32(memory_sp + 8u) & ~0xFFu) | mem_read8(a6_2);
	d3 = mem_read8(a0_2 + 0x97u);
	memory_sp = memory_sp + 0x2Cu;
	a6_2++;
	mem_write8(a4 + 0x1Au, *p_d2);
	mem_write8(a4 + 0x17u, d3);
	mem_write32(a4 + 0x1Cu, a6_2);
	func_013184(a0_2, a4, p_d2, p_d3, p_d4, &d5, p_d6, p_a5, &a6_2);
	*p_left_caller = 1u;
	memory_sp = memory_sp + 4u;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a0 = a0_2;
	*p_a4 = a4;
	*p_a6 = a6_2;
}

void unreached_013852(uint32_t a0)
{
	mem_write8(a0 + 0x36u, 0u);
}

void func_013858(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a4 = 0, count = 0, d0 = 0;
	uint16_t stack = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	do
	{
		stack = count;
		if (io_read32(a4 + 0x48u) != 0u)
		{
			*p_a5 = io_read32(a4 + 0x48u);
			jump_target = mem_read32(*p_a5 - 4u);
			switch (jump_target)
			{
			case func_013882_ADDRESS:
				func_013882(a0, a4, &d1, &d2, &d3, p_d4, p_d5, p_d6, p_a5);
				break;
			case func_0139B8_ADDRESS:
				func_0139B8(a0, a4, &d1, &d2, &d3, p_d4, p_d5, p_d6, p_a5);
				break;
			}
		}
		d0 = stack;
		t1 = d0 - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_013882(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	if ((int8_t)io_read8(a0 + 0x31u) >= 0)
	{
		switch ((uint32_t)(int8_t)io_read8(a4 + 0x36u))
		{
		case 0:
			func_0138A6(a4, *p_a5);
			break;
		case 1:
			func_0138CC(a0, a4, &d1, &d2, &d3, p_d4, p_d5, p_d6, p_a5);
			break;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0138A6(uint32_t a4, uint32_t a5)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
	io_write8(a4 + 0x37u, mem_read8(mem_read32(a5) + (int16_t)d7));
	io_write8(a4 + 0x38u, mem_read8(mem_read32(a5 + 4u) + (int16_t)((int16_t)d7 >> 1)));
	io_write8(a4 + 0x36u, io_read8(a4 + 0x36u) + 1u);
}

void func_0138CC(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t d6 = *p_d6;
	uint32_t a5 = *p_a5;
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, d7_2 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a4 + 0x39u) & 0x10u) != 0u && io_read8(a4 + 0x37u) != 0xFFu)
	{
		t1 = io_read8(a4 + 0x37u);
		io_write8(a4 + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			d1 = mem_read16(mem_read32(a5 + 8u) + (int16_t)d7);
			d6 = (d6 & ~0xFFFFu) | mem_read16(mem_read32(a5 + 0xCu) + (int16_t)d7);
			if (io_read16(a4 + 0x5Eu) < (uint16_t)d6)
				func_0139A0(a4);
			else
			{
				a6 = mem_read32(a5 + 0x10u);
				d6 = io_read8(a4 + 0x28u);
				if (io_read8(a0 + 0x2Bu) != 0u)
					d6 = (uint8_t)(0u - d6);
				d6 = (uint8_t)(d6 + 8u);
				d6 = d6 >> 4;
				d6 = (uint16_t)(d6 << 1);
				d2 = (uint16_t)(int8_t)mem_read8(a6 + d6);
				d3 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d6);
				if (io_read8(a0 + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				d2 += io_read16(a0 + 0x50u);
				d3 += io_read16(a0 + 0x54u);
				d0 = io_read8(a4 + 0x28u);
				a6 = mem_read32(a5 + 0x14u);
				func_013A52(d0, d2, d3, a4, a6, &d1, p_d4, p_d5, &d6, &d7_2, &a5);
				switch ((uint16_t)(d7_2 << 2))
				{
				case 0:
					a5 = func_013966(a4, a5);
					break;
				case 4:
					func_013998(a4);
					break;
				case 8:
					func_0139A0(a4);
					break;
				case 12:
					func_0139AC(a4);
					break;
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d6 = d6;
	*p_a5 = a5;
}

uint32_t func_013966(uint32_t a4, uint32_t a5)
{
	uint32_t a5_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a4 + 0x38u);
	io_write8(a4 + 0x38u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(a4 + 0x39u, io_read8(a4 + 0x39u) | 1u);
		a5_2 = io_read32(a4 + 0x48u);
		io_write8(a4 + 0x37u, mem_read8(mem_read32(a5_2) + 1u + (int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		return a5_2;
	}
	io_write8(a4 + 0x39u, 1u);
	io_write8(a4 + 0x36u, io_read8(a4 + 0x36u) - 1u);
	return a5;
}

void func_013998(uint32_t a4)
{
	io_write8(a4 + 0x37u, 1u);
}

void func_0139A0(uint32_t a4)
{
	io_write8(a4 + 0x39u, 2u);
	io_write8(a4 + 0x36u, io_read8(a4 + 0x36u) - 1u);
}

void func_0139AC(uint32_t a4)
{
	io_write8(a4 + 0x39u, 2u);
	io_write8(a4 + 0x36u, io_read8(a4 + 0x36u) - 1u);
}

void func_0139B8(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a4 + 0x36u))
	{
	case 0:
		func_0138A6(a4, *p_a5);
		break;
	case 1:
		func_0139D4(a0, a4, &d1, &d2, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0139D4(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t d6 = *p_d6;
	uint32_t a5 = *p_a5;
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, d7_2 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a4 + 0x39u) & 0x10u) != 0u && io_read8(a4 + 0x37u) != 0xFFu)
	{
		t1 = io_read8(a4 + 0x37u);
		io_write8(a4 + 0x37u, t1 - 1u);
		if (t1 == 1u)
		{
			d7 = (uint16_t)((uint32_t)(int8_t)unk_104310 << 1);
			d1 = mem_read16(mem_read32(a5 + 8u) + (int16_t)d7);
			d6 = (d6 & ~0xFFFFu) | mem_read16(mem_read32(a5 + 0xCu) + (int16_t)d7);
			if (io_read16(a4 + 0x5Eu) < (uint16_t)d6)
				func_0139A0(a4);
			else
			{
				a6 = mem_read32(a5 + 0x10u);
				d6 = io_read8(a4 + 0x28u);
				if (io_read8(a0 + 0x2Bu) != 0u)
					d6 = (uint8_t)(0u - d6);
				d6 = (uint8_t)(d6 + 8u);
				d6 = d6 >> 4;
				d6 = (uint16_t)(d6 << 1);
				d2 = (uint16_t)(int8_t)mem_read8(a6 + d6);
				d3 = (uint16_t)(int8_t)mem_read8(a6 + 1u + d6);
				if (io_read8(a0 + 0x2Bu) != 0u)
					d2 = (uint16_t)(0u - d2);
				d2 += io_read16(a0 + 0x50u);
				d3 += io_read16(a0 + 0x54u);
				d0 = io_read8(a4 + 0x28u);
				a6 = mem_read32(a5 + 0x14u);
				func_013A70(d0, d2, d3, a4, a6, &d1, p_d4, p_d5, &d6, &d7_2, &a5);
				switch ((uint16_t)(d7_2 << 2))
				{
				case 0:
					a5 = func_013966(a4, a5);
					break;
				case 4:
					func_013998(a4);
					break;
				case 8:
					func_0139A0(a4);
					break;
				case 12:
					func_0139AC(a4);
					break;
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d6 = d6;
	*p_a5 = a5;
}

void func_013A52(uint8_t d0, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t count = *p_count;

	if (unk_105C10 != 0u)
		*p_d7 = 1u;
	else if (unk_104308 != 0u || unk_104318 != 0u)
		*p_d7 = 2u;
	else
		func_013A70(d0, d2, d3, a4, a6, &count, p_d4, p_d5, p_d6, p_d7, p_a5);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_013A70(uint8_t d0, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t carry = 0;
	uint32_t a3 = 0, a5 = 0;
	uint16_t t1 = 0;

	func_013A76(d0, count, d2, d3, a4, a6, p_d4, p_d6);
	a3 = SPRITE_RAM + 0x3880u;
	a5 = 0x105C20u;
	count = unk_105C12;
	for (;;)
	{
		func_013AFA(a5, p_d4, p_d5, p_d6, &a3, &carry);
		if (carry)
		{
			*p_d7 = 3u;
			break;
		}
		a5 += 8u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			*p_d7 = 0u;
			break;
		}
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a5 = a5;
}

void func_013A76(uint8_t d0, uint16_t count, uint16_t d2, uint16_t d3, uint32_t a4, uint32_t a6, uint32_t *p_count_2, uint32_t *p_d6)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a5 = 0, count_2 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	unk_105C10 |= 1u;
	count_2 = mem_read8(a6);
	count_2 = (uint16_t)(count_2 - 1u);
	unk_105C12 = count_2;
	a5 = 0x105C20u;
	a6++;
	do
	{
		mem_write8(a5, mem_read8(a6));
		mem_write16(a5 + 6u, count);
		a6++;
		mem_write16(a5 + 2u, (int8_t)mem_read8(a6) + d2);
		a6++;
		mem_write16(a5 + 4u, (int8_t)mem_read8(a6) + d3);
		d6 = (uint8_t)d0;
		a6++;
		t1 = mem_read8(a6);
		a6++;
		if (t1 != 0u)
			d6 = io_read8(a4 + 0x26u);
		d7 = mem_read8(a6) & d6;
		a6++;
		mem_write8(a5 + 1u, d7 + mem_read8(a6));
		t2 = count_2 - 1u;
		count_2 = t2;
		a6++;
		a5 += 8u;
	} while (t2 != 0xFFFFu);
	*p_count_2 = count_2;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
}

void func_013AFA(uint32_t a5, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t a3 = *p_a3;
	uint32_t carry = *p_carry;
	uint32_t d7 = 0, ignored = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0;

	for (;;)
	{
		if ((io_read8(a3 + 2u) & 1u) != 0u)
		{
			a3 += 0x80u;
			if (a3 < SPRITE_RAM + 0x3F80u)
				continue;
			carry = 1u;
			break;
		}
		t1 = a3 + 0x80u - 4u;
		io_write16(t1 + 2u, 0u);
		io_write16(t1, 0u);
		t2 = t1 - 4u;
		io_write16(t2 + 2u, 0u);
		io_write16(t2, 0u);
		t3 = t2 - 4u;
		io_write16(t3 + 2u, 0u);
		io_write16(t3, 0u);
		t4 = t3 - 4u;
		io_write16(t4 + 2u, 0u);
		io_write16(t4, 0u);
		t5 = t4 - 4u;
		io_write16(t5 + 2u, 0u);
		io_write16(t5, 0u);
		t6 = t5 - 4u;
		io_write16(t6 + 2u, 0u);
		io_write16(t6, 0u);
		t7 = t6 - 4u;
		io_write16(t7 + 2u, 0u);
		io_write16(t7, 0u);
		t8 = t7 - 4u;
		io_write16(t8 + 2u, 0u);
		io_write16(t8, 0u);
		t9 = t8 - 4u;
		io_write16(t9 + 2u, 0u);
		io_write16(t9, 0u);
		t10 = t9 - 4u;
		io_write16(t10 + 2u, 0u);
		io_write16(t10, 0u);
		t11 = t10 - 4u;
		io_write16(t11 + 2u, 0u);
		io_write16(t11, 0u);
		t12 = t11 - 4u;
		io_write16(t12 + 2u, 0u);
		io_write16(t12, 0u);
		t13 = t12 - 4u;
		io_write16(t13 + 2u, 0u);
		io_write16(t13, 0u);
		t14 = t13 - 4u;
		io_write16(t14 + 2u, 0u);
		io_write16(t14, 0u);
		t15 = t14 - 4u;
		io_write16(t15 + 2u, 0u);
		io_write16(t15, 0u);
		t16 = t15 - 4u;
		io_write16(t16 + 2u, 0u);
		io_write16(t16, 0u);
		t17 = t16 - 4u;
		io_write16(t17 + 2u, 0u);
		io_write16(t17, 0u);
		t18 = t17 - 4u;
		io_write16(t18 + 2u, 0u);
		io_write16(t18, 0u);
		t19 = t18 - 4u;
		io_write16(t19 + 2u, 0u);
		io_write16(t19, 0u);
		t20 = t19 - 4u;
		io_write16(t20 + 2u, 0u);
		io_write16(t20, 0u);
		t21 = t20 - 4u;
		io_write16(t21 + 2u, 0u);
		io_write16(t21, 0u);
		t22 = t21 - 4u;
		io_write16(t22 + 2u, 0u);
		io_write16(t22, 0u);
		t23 = t22 - 4u;
		io_write16(t23 + 2u, 0u);
		io_write16(t23, 0u);
		t24 = t23 - 4u;
		io_write16(t24 + 2u, 0u);
		io_write16(t24, 0u);
		t25 = t24 - 4u;
		io_write16(t25 + 2u, 0u);
		io_write16(t25, 0u);
		t26 = t25 - 4u;
		io_write16(t26 + 2u, 0u);
		io_write16(t26, 0u);
		t27 = t26 - 4u;
		io_write16(t27 + 2u, 0u);
		io_write16(t27, 0u);
		t28 = t27 - 4u;
		io_write16(t28 + 2u, 0u);
		io_write16(t28, 0u);
		t29 = t28 - 4u;
		io_write16(t29 + 2u, 0u);
		io_write16(t29, 0u);
		t30 = t29 - 4u;
		io_write16(t30 + 2u, 0u);
		io_write16(t30, 0u);
		t31 = t30 - 4u;
		io_write16(t31 + 2u, 0u);
		io_write16(t31, 0u);
		t32 = t31 - 4u;
		io_write16(t32 + 2u, 0u);
		io_write16(t32, 0u);
		io_write8(a3 + 2u, 1u);
		io_write8(a3 + 0x20u, mem_read8(a5));
		io_write8(a3 + 0x21u, 1u);
		d5 = mem_read16(a5 + 6u);
		io_write16(a3 + 0x76u, d5);
		*p_d4 = mem_read8(a5 + 1u);
		io_write8(a3 + 0x26u, *p_d4);
		func_014912((uint16_t)d5, p_d4, p_d6, &d7, &ignored);
		io_write16(a3 + 0x78u, *p_d6);
		io_write16(a3 + 0x7Cu, d7);
		io_write16(a3 + 0x50u, mem_read16(a5 + 2u));
		io_write16(a3 + 0x54u, mem_read16(a5 + 4u));
		carry = 0u;
		break;
	}
	*p_d5 = d5;
	*p_a3 = a3;
	*p_carry = carry;
}

void func_013B84(void)
{
	uint32_t a6 = 0;

	func_013B8A();
	a6 = SPRITE_RAM + 0x2880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3880u);
}

void func_013B8A(void)
{
	uint32_t a6 = 0;

	a6 = SPRITE_RAM + 0x3880u;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6 + 0x60u, 0u);
		io_write16(a6, 0u);
		io_write16(a6 + 6u, 0u);
		a6 += 0x80u;
	} while (a6 < SPRITE_RAM + 0x3F80u);
}

void func_013BD2(uint32_t d0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	func_013BDE(d0, a1, p_d1, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	unk_105C10 = 0u;
}

void func_013BDE(uint32_t d0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d7 = *p_d7;
	uint32_t a0 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a0 = SPRITE_RAM + 0x3880u;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			d7 = func_014346(d7, a0);
			func_013C36(a0);
			d7 = IN_PAGE(d7, io_read8(a0 + 0x20u));
			d7 = LINKED(d7, (uint16_t)(int8_t)d7);
			d7 = LINKED(d7, (uint16_t)(d7 << 2));
			a6 = TABLE32(code_table_015608, (uint32_t)(int16_t)d7);
			d7 = IN_PAGE(d7, io_read8(a0 + 0x31u));
			d7 = LINKED(d7, (uint16_t)(int8_t)d7);
			d7 = LINKED(d7, (uint16_t)(d7 << 2));
			switch (a6)
			{
			case func_029948_ADDRESS:
				func_029948((uint16_t)d7, a0);
				break;
			case func_0449EC_ADDRESS:
				func_0449EC((uint16_t)d7, a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_a2, p_a5);
				break;
			case func_044AB4_ADDRESS:
				func_044AB4((uint16_t)d7, a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_a2, p_a5);
				break;
			case func_044AFC_ADDRESS:
				func_044AFC((uint16_t)d7, a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_a2, p_a5);
				break;
			case func_044B6A_ADDRESS:
				func_044B6A((uint16_t)d7, a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_a2, p_a5);
				break;
			case func_044CD6_ADDRESS:
				func_044CD6((uint16_t)d7, a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_a2, p_a5);
				break;
			}
			func_013032(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, &ignored, &a0, &a1, p_a2, &ignored_2, &ignored_3, p_a5, &a6);
			func_013C7E(a0);
			func_013CB0(a0);
			d7 = func_013C4C(d7, a0);
		}
		a0 += 0x80u;
	} while (a0 < SPRITE_RAM + 0x3F80u);
	*p_d7 = d7;
}

void func_013C36(uint32_t a0)
{
	if ((io_read8(a0 + 0x60u) & 1u) != 0u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Eu);
		io_write8(a0 + 0x31u, 0xFFu);
	}
}

uint32_t func_013C4C(uint32_t d7, uint32_t a0)
{
	io_write16(a0 + 0xCu, io_read16(a0 + 0x50u) + io_read16(a0 + 0x58u));
	d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + io_read16(a0 + 0x5Au));
	io_write16(a0 + 8u, d7);
	io_write16(a0 + 0x3Cu, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
	d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + io_read16(a0 + 0x6Au));
	io_write16(a0 + 0x3Eu, d7);
	return d7;
}

void func_013C7E(uint32_t a0)
{
	uint32_t t1 = 0, t2 = 0;

	if (io_read8(a0 + 0x13u) == 1u)
	{
		io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + io_read16(a0 + 0x7Au));
		t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a0 + 0x78u) << 8);
		io_write16(a0 + 0x52u, t1);
		io_write16(a0 + 0x50u, t1 >> 16);
		io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + io_read16(a0 + 0x7Eu));
		t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8);
		io_write16(a0 + 0x56u, t2);
		io_write16(a0 + 0x54u, t2 >> 16);
	}
}
