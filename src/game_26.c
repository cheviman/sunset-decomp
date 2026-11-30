/**
 *    Name:        game_26.c
 *    Description: the game's functions, part 26 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_04ED6A(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint8_t d7 = 0;
	uint32_t a2 = 0, a3 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0;

	d7 = unk_106009 >> 2;
	a2 = TILE_RAM + 0x2000u;
	d1 = (uint16_t)(unk_10601A >> 16u);
	d2 = (uint16_t)(unk_10618A >> 16u);
	func_04EDAC(d7, &d1, &d2, &d3, &d4, &a2, &a3);
	if ((unk_106008 & 0x20u) != 0u)
		unk_10606A = a3;
	unk_106062 = a2;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
}

void func_04EDAC(uint8_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a2, uint32_t *p_a3)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d1_2 = 0, d3 = 0, d4 = 0;
	uint16_t t1 = 0;

	*p_a3 = 0x106800u;
	d1 += 0x60u;
	if ((d7 & 2u) != 0u)
		d2 -= 0xF0u;
	d2 = (uint16_t)((uint32_t)((uint8_t)~d2 >> 3) << 6);
	d3 = (uint16_t)d2;
	d4 = 0x160u;
	if ((d7 & 1u) != 0u)
		d4 = 0x180u;
	t1 = d1;
	d1_2 = (uint16_t)(t1 - d4);
	if (t1 < d4)
		d1_2 += 0x20u;
	d1_2 = (d1_2 & 0x1E0u) >> 3;
	d2 += d1_2;
	d3 = (uint16_t)((uint32_t)(d3 + d1_2) << 1);
	*p_a2 += d3;
	*p_a3 += d2;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

void func_04EDF4(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d1 = 0, d5 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, d2 = 0;

	a0 = unk_10603A;
	a1 = unk_106056;
	a2 = unk_10606E;
	*p_a3 = unk_106082;
	*p_a4 = TILE_RAM + 0x2000u;
	*p_a5 = unk_1060BA_ADDRESS;
	d1 = unk_10607E;
	d5 = unk_106008;
	d2 = unk_1060B6;
	*p_d6 = (*p_d6 & ~0xFFu) | unk_1060F6;
	func_04EE70(d1, d5, a0, a1, a2, *p_a3, *p_a4, &d2, p_count, p_count_2, p_d6, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
}

void func_04EE32(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d1 = 0, d5 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, d2 = 0;

	a0 = unk_10603E;
	a1 = unk_10605A;
	a2 = unk_106072;
	*p_a3 = unk_106086;
	*p_a4 = TILE_RAM + 0x3000u;
	*p_a5 = 0x1060BBu;
	d5 = unk_106008 >> 4;
	d2 = unk_1060B7;
	d1 = unk_10607F;
	*p_d6 = (*p_d6 & ~0xFFu) | unk_1060F7;
	func_04EE70(d1, d5, a0, a1, a2, *p_a3, *p_a4, &d2, p_count, p_count_2, p_d6, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
}

void func_04EE70(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d2 = (uint8_t)*p_d2;
	uint8_t t4 = 0;
	uint16_t t3 = 0, t5 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((d5 & 8u) == 0u)
	{
		if ((mem_read8(*p_a5) & 1u) == 0u)
		{
			*p_d6 = (*p_d6 & ~0xFFu) | 0x1Eu;
			func_04EEE4(a4, p_count, p_d6, &a1, p_a6);
			*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
			return;
		}
		if ((uint8_t)*p_d6 != 0u)
			func_04EEE4(a4, p_count, p_d6, &a1, p_a6);
		*p_count_2 = func_04EEFE(d1, *p_count_2);
		while (a2 <= a3)
		{
			func_04EF0A(d1, d5, a0, a2, p_d6, p_a5);
			do
			{
				*p_count = 3u;
				do
				{
					t1 = a1;
					a1++;
					mem_write8(t1, mem_read8(*p_a5));
					(*p_a5)++;
					t2 = a1;
					a1++;
					mem_write8(t2, mem_read8(*p_a5));
					t3 = *p_count - 1u;
					*p_count = t3;
					(*p_a5)++;
				} while (t3 != 0xFFFFu);
				func_04EEC0(a4, &a1, p_a6);
				t4 = d2;
				d2 = (uint8_t)(t4 - 1u);
				if (t4 == 1u)
				{
					*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
					return;
				}
				t5 = *p_count_2 - 1u;
				*p_count_2 = (*p_count_2 & ~0xFFFFu) | t5;
			} while (t5 != 0xFFFFu);
			a2 += 8u;
			if ((d5 & 2u) != 0u)
				a2 += 8u;
			d1 = 0u;
			*p_count_2 = 3u;
		}
		*p_d6 = (*p_d6 & ~0xFFu) | d2;
		if (d2 != 0u)
			func_04EEE4(a4, p_count, p_d6, &a1, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
}

void func_04EEC0(uint32_t a4, uint32_t *p_a1, uint32_t *p_a6)
{
	*p_a1 += 0x78u;
	if (*p_a1 < a4)
	{
		return;
	}
	*p_a6 = *p_a1 - a4;
	*p_a1 = a4 - 0x1000u + *p_a6;
}

void func_04EEE4(uint32_t a4, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a6)
{
	uint8_t d6 = (uint8_t)*p_d6;
	uint32_t a1 = *p_a1;
	uint32_t count = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	do
	{
		count = 3u;
		do
		{
			mem_write8(a1, 0u);
			a1++;
			mem_write8(a1, 0x10u);
			t1 = count - 1u;
			count = t1;
			a1++;
		} while (t1 != 0xFFFFu);
		func_04EEC0(a4, &a1, p_a6);
		t2 = d6;
		d6 = (uint8_t)(t2 - 1u);
	} while (t2 != 1u);
	*p_count = count;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a1 = a1;
}

uint32_t func_04EEFE(uint8_t d1, uint32_t count_2)
{
	count_2 = (count_2 & ~0xFFFFu) | d1;
	count_2 = (count_2 & ~0xFFu) | (uint8_t)(count_2 - 3u);
	count_2 = (count_2 & ~0xFFu) | (uint8_t)(0u - count_2);
	return count_2;
}

void func_04EF0A(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a2, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = 0;

	if ((d5 & 2u) == 0u)
		d6 = mem_read8(a2);
	else
	{
		d6 = (d6 & ~0xFFFFu) | mem_read16(a2);
		d6 = d6 & ~0xFE00u;
	}
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 << 5);
	d7 = d1;
	d7 = (uint16_t)(d7 << 3);
	d7 = (uint16_t)(d7 + d6);
	*p_a5 = a0 + d7;
	*p_d6 = d6;
}

void func_04EF2C(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint8_t d1 = 0, d5 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, d2 = 0;

	a0 = unk_10603A;
	a1 = unk_10605E;
	a2 = unk_106076;
	*p_a3 = unk_106082;
	*p_a5 = unk_1060BC_ADDRESS;
	d1 = unk_106080;
	d5 = unk_106008;
	d2 = unk_1060B8;
	*p_d3 = unk_10600C;
	func_04EFA0(d1, d5, a0, a1, a2, *p_a3, &d2, p_d3, p_d4, p_d6, p_a4, p_a5);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | d5;
}

void func_04EF66(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint8_t d1 = 0, d5 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, d2 = 0;

	a0 = unk_10603E;
	a1 = unk_106062;
	a2 = unk_10607A;
	*p_a3 = unk_106086;
	*p_a5 = 0x1060BDu;
	d5 = unk_106008 >> 4;
	d2 = unk_1060B9;
	*p_d3 = (uint8_t)(unk_106010 >> 8u);
	d1 = unk_106081;
	func_04EFA0(d1, d5, a0, a1, a2, *p_a3, &d2, p_d3, p_d4, p_d6, p_a4, p_a5);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | d5;
}

void func_04EFA0(uint8_t d1, uint8_t d5, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint8_t d2 = (uint8_t)*p_d2;
	uint32_t count = *p_count;
	uint32_t a5 = *p_a5;
	uint16_t d4 = 0;
	uint32_t a4 = 0, count_2 = 0;
	uint8_t t6 = 0;
	uint16_t t1 = 0, t2 = 0, t5 = 0, t7 = 0;
	uint32_t t3 = 0, t4 = 0;

	a4 = (a1 & ~0x7Fu) + 0x80u;
	if ((mem_read8(a5) & 1u) == 0u)
	{
		count_2 = 0xFu;
		if ((int32_t)count_2 >= 0)
		{
			do
			{
				count = 3u;
				do
				{
					a1 = func_04F052(a1);
					t1 = count - 1u;
					count = t1;
				} while (t1 != 0xFFFFu);
				a1 = func_04F028(a1, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
		}
	}
	else
	{
		count = (uint16_t)(count << 6);
		d4 = (uint16_t)(count << 1);
		count = (uint16_t)(count - 8u);
		if ((d5 & 4u) != 0u && (d1 & 0x80u) != 0u)
			count = (uint16_t)(count - d4);
		d1 &= 0x7Fu;
		if ((d5 & 2u) != 0u)
			count = (uint16_t)(count << 1);
		count = (int16_t)count;
		unk_1060BE = count;
		count_2 = 0xFu;
		do
		{
			if (a3 < a2)
			{
				if ((int32_t)count_2 < 0)
					break;
				do
				{
					count = 3u;
					do
					{
						a1 = func_04F052(a1);
						t1 = count - 1u;
						count = t1;
					} while (t1 != 0xFFFFu);
					a1 = func_04F028(a1, a4);
					t2 = count_2 - 1u;
					count_2 = t2;
				} while (t2 != 0xFFFFu);
				break;
			}
			func_04EF0A(d1, d5, a0, a2, p_d6, &a5);
			count = 3u;
			do
			{
				t3 = a1;
				a1++;
				mem_write8(t3, mem_read8(a5));
				a5++;
				t4 = a1;
				a1++;
				mem_write8(t4, mem_read8(a5));
				t5 = count - 1u;
				count = t5;
				a5++;
			} while (t5 != 0xFFFFu);
			a1 = func_04F028(a1, a4);
			a2++;
			if ((d5 & 2u) != 0u)
				a2++;
			t6 = d2;
			d2 = (uint8_t)(t6 - 1u);
			if (t6 == 1u)
			{
				count = unk_1060BE;
				a2 += count;
				d2 = 8u;
			}
			t7 = count_2 - 1u;
			count_2 = t7;
		} while (t7 != 0xFFFFu);
	}
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
	*p_count = count;
	*p_count_2 = count_2;
	*p_a4 = a4;
	*p_a5 = a5;
}

uint32_t func_04F028(uint32_t a1, uint32_t a4)
{
	if (a4 <= a1)
		a1 -= 0x80u;
	return a1;
}

uint32_t func_04F052(uint32_t a1)
{
	if (unk_104300 != 5u || a1 < TILE_RAM + 0x2000u)
	{
		mem_write8(a1, 0u);
		a1++;
		mem_write8(a1, 0x10u);
		a1++;
		return a1;
	}
	mem_write8(a1, 5u);
	a1++;
	mem_write8(a1, 0x61u);
	a1++;
	return a1;
}

void func_04F078(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t count = *p_count_2;
	uint32_t d6 = *p_d6;
	uint8_t d1 = 0, d2 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, a4 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0;

	a2 = unk_10606E;
	*p_a3 = unk_106082;
	d1 = unk_10607E;
	d2 = unk_1060B6;
	*p_a5 = unk_1060BA_ADDRESS;
	d6 = (d6 & ~0xFFu) | unk_1060F6;
	a1 = unk_106066;
	a4 = unk_107000_ADDRESS;
	if ((unk_1060BA & 1u) == 0u)
	{
		d6 = (d6 & ~0xFFu) | 0x1Eu;
		func_04F110(a4, p_count, &d6, &a1, p_a6);
	}
	else
	{
		if ((uint8_t)d6 != 0u)
			func_04F110(a4, p_count, &d6, &a1, p_a6);
		a0 = metatile_attributes_05e1da_ADDRESS;
		count = func_04EEFE(d1, count);
		for (;;)
		{
			if (*p_a3 < a2)
			{
				d6 = (d6 & ~0xFFu) | d2;
				if (d2 == 0u)
					break;
				func_04F110(a4, p_count, &d6, &a1, p_a6);
				break;
			}
			func_04F204(d1, a0, a2, p_d5, &d6, p_a5);
			do
			{
				*p_count = 3u;
				do
				{
					d6 = (d6 & ~0xFFu) | mem_read8(*p_a5);
					mem_write8(a1, d6);
					t1 = *p_count - 1u;
					*p_count = t1;
					(*p_a5)++;
					a1++;
				} while (t1 != 0xFFFFu);
				func_04F0EC(a4, &a1, p_a6);
				t2 = d2;
				d2 = (uint8_t)(t2 - 1u);
				if (t2 == 1u)
				{
					*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
					*p_count_2 = count;
					*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
					*p_a4 = a4;
					return;
				}
				t3 = count - 1u;
				count = (count & ~0xFFFFu) | t3;
			} while (t3 != 0xFFFFu);
			d1 = 0u;
			count = 3u;
			a2 += 0x10u;
		}
	}
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
	*p_count_2 = count;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a4 = a4;
}

void func_04F0EC(uint32_t a4, uint32_t *p_a1, uint32_t *p_a6)
{
	*p_a1 += 0x3Cu;
	if (*p_a1 < a4)
	{
		return;
	}
	*p_a6 = *p_a1 - a4;
	*p_a1 = a4 - 0x800u + *p_a6;
}

void func_04F110(uint32_t a4, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a6)
{
	uint8_t d6 = (uint8_t)*p_d6;
	uint32_t count = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	do
	{
		count = 3u;
		do
		{
			mem_write8(*p_a1, 0u);
			t1 = count - 1u;
			count = t1;
			(*p_a1)++;
		} while (t1 != 0xFFFFu);
		func_04F0EC(a4, p_a1, p_a6);
		t2 = d6;
		d6 = (uint8_t)(t2 - 1u);
	} while (t2 != 1u);
	*p_count = count;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
}

void func_04F124(uint32_t *p_d2, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint8_t d1 = 0, d2 = 0;
	uint16_t d4_2 = 0;
	uint32_t a0 = 0, a1 = 0, a2 = 0, a4 = 0, count = 0, count_2 = 0, d4 = 0;
	uint8_t t4 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	a2 = unk_106076;
	*p_a3 = unk_106082;
	d1 = unk_106080;
	d2 = unk_1060B8;
	d5 = (d5 & ~0xFFu) | unk_106008;
	count = unk_10600C;
	*p_a6 = unk_1060BC_ADDRESS;
	a1 = unk_10606A;
	d4 = (a1 & ~0x3Fu) + 0x40u;
	a4 = d4;
	unk_1060E2 = d4;
	if ((unk_1060BC & 1u) == 0u)
	{
		count_2 = 0xFu;
		if ((int32_t)count_2 >= 0)
		{
			do
			{
				count = 3u;
				do
				{
					mem_write8(a1, 0u);
					t1 = count - 1u;
					count = t1;
					a1++;
				} while (t1 != 0xFFFFu);
				a1 = func_04F1DA(a1, a4);
				t2 = count_2 - 1u;
				count_2 = t2;
			} while (t2 != 0xFFFFu);
		}
	}
	else
	{
		count = (uint16_t)(count << 6);
		d4_2 = (uint16_t)(count << 1);
		count = (uint16_t)(count - 8u);
		if ((d5 & 4u) != 0u && (d1 & 0x80u) != 0u)
			count = (uint16_t)(count - d4_2);
		d1 &= 0x7Fu;
		count = (int16_t)(count << 1);
		unk_1060BE = count;
		a0 = metatile_attributes_05e1da_ADDRESS;
		count_2 = 0xFu;
		do
		{
			if (*p_a3 < a2)
			{
				if ((int32_t)count_2 < 0)
					break;
				do
				{
					count = 3u;
					do
					{
						mem_write8(a1, 0u);
						t1 = count - 1u;
						count = t1;
						a1++;
					} while (t1 != 0xFFFFu);
					a1 = func_04F1DA(a1, a4);
					t2 = count_2 - 1u;
					count_2 = t2;
				} while (t2 != 0xFFFFu);
				break;
			}
			func_04F204(d1, a0, a2, &d5, &d6, p_a5);
			count = 3u;
			do
			{
				d6 = (d6 & ~0xFFu) | mem_read8(*p_a5);
				mem_write8(a1, d6);
				t3 = count - 1u;
				count = t3;
				(*p_a5)++;
				a1++;
			} while (t3 != 0xFFFFu);
			a1 = func_04F1DA(a1, a4);
			t4 = d2;
			d2 = (uint8_t)(t4 - 1u);
			a2 += 2u;
			if (t4 == 1u)
			{
				count = unk_1060BE;
				a2 += count;
				d2 = 8u;
			}
			t5 = count_2 - 1u;
			count_2 = t5;
		} while (t5 != 0xFFFFu);
	}
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
	*p_count = count;
	*p_count_2 = count_2;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a4 = a4;
}

uint32_t func_04F1DA(uint32_t a1, uint32_t a4)
{
	if (a4 <= a1)
		a1 -= 0x40u;
	return a1;
}

void func_04F204(uint8_t d1, uint32_t a0, uint32_t a2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = 0;
	uint32_t d5 = 0;

	d5 = d1;
	d5 = (uint8_t)(d5 << 2);
	d6 = (uint16_t)(((mem_read16(a2) >> 5) & 0x7F0u) + d5);
	*p_a5 = a0 + d6;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_04F21A(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_04F250(p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
	func_04F48A(&ignored, &ignored_2, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
}

void func_04F222(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_04F272(p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
	func_04F49E(&ignored, &ignored_2, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
}

void func_04F22A(uint32_t *p_d6, uint32_t *p_a4)
{
	uint32_t a1 = 0, d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	a1 = handler_records_04f352_ADDRESS;
	d5 = unk_106008 & 0x7Fu;
	func_04F2AC(&ignored, &ignored_2, &ignored_3, &d5, p_d6, &a1, &ignored_4, &ignored_5, p_a4, &ignored_6, &ignored_7);
}

void func_04F23C(uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0, ignored = 0, ignored_2 = 0;

	*p_a1 = 0x4F38Au;
	d5 = (unk_106008 >> 4) | 0x80u;
	func_04F2AC(p_d2, &ignored, &ignored_2, &d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_04F250(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a1 = 0;

	a1 = handler_records_04f352_ADDRESS;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = d5 & ~0xF0u;
	d6 |= unk_106009;
	d6 = d6 & ~0xFCu;
	d6 = (d6 & ~0xFFu) | (uint8_t)(d6 << 4);
	d5 = d5 | (uint8_t)d6;
	*p_d5 = d5;
	*p_d6 = d6;
	func_04F292(a1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
}

void unreached_04f270(void)
{
}

void func_04F272(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a1 = 0;

	a1 = 0x4F38Au;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = (d5 & ~0xFFu) | ((uint8_t)d5 >> 4);
	d5 = d5 | 0x80u;
	d6 = (d6 & ~0xFFu) | unk_106009;
	d6 = d6 & ~0xF3u;
	d6 = (d6 & ~0xFFu) | (uint8_t)(d6 << 2);
	d5 = d5 | (uint8_t)d6;
	*p_d5 = d5;
	*p_d6 = d6;
	func_04F292(a1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
}

void func_04F292(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d0_2 = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t ignored = 0;

	d0 = mem_read16(mem_read32(a1 + 8u));
	d1 = mem_read16(mem_read32(a1 + 4u));
	*p_d2 = (*p_d2 & ~0xFFFFu) | d1;
	if (d1 != d0 && d1 >> 5 != d0 >> 5)
	{
		func_04F2AC(p_d2, p_d3, p_d4, p_d5, p_d6, &a1, &ignored, p_a3, p_a4, p_a5, p_a6);
		return;
	}
	if ((*p_d5 & 0x10u) != 0u)
		*p_d2 = (*p_d2 & ~0xFFFFu) | (uint16_t)~*p_d2;
	*p_d2 = (*p_d2 & ~0xFFFFu) | ((uint16_t)*p_d2 >> 3);
	*p_d2 = *p_d2 & ~0xFFFCu;
	d0_2 = mem_read8(mem_read32(a1 + 0xCu));
	if ((uint8_t)*p_d2 != d0_2)
	{
		func_04F346();
		return;
	}
	*p_a3 = TABLE32(code_table_04f2fe, (uint32_t)(int16_t)((uint32_t)(int8_t)d0_2 << 2));
	switch (*p_a3)
	{
	case func_04F30E_ADDRESS:
		func_04F30E((uint8_t)*p_d5, a1, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
		return;
	case func_04F316_ADDRESS:
		func_04F316((uint8_t)*p_d5, a1, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
		return;
	case func_04F32C_ADDRESS:
		func_04F32C(a1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
		return;
	case func_04F346_ADDRESS:
		func_04F346();
		return;
	}
}

void func_04F2AC(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d5 = (uint8_t)*p_d5;
	uint32_t a1 = *p_a1;
	uint32_t a1_2 = 0, a5 = 0, d5_2 = 0;
	uint32_t stack = 0;

	mem_write8(mem_read32(a1 + 0xCu), 0u);
	if ((d5 & 4u) != 0u)
		func_04F3C2(d5, a1, p_d3, p_d4, p_d6, p_a4);
	stack = a1;
	a5 = mem_read32(a1 + 0x10u);
	*p_a6 = mem_read32(a1 + 0x24u);
	a1_2 = mem_read32(*p_a6);
	switch (a5)
	{
	case func_04EA60_ADDRESS:
		func_04EA60(a1_2, p_d2, p_d4, &d5_2, p_d6);
		break;
	case func_04EAA2_ADDRESS:
		func_04EAA2(a1_2, p_d2, p_d4, &d5_2, p_d6);
		break;
	}
	a5 = mem_read32(stack + 0x14u);
	switch (a5)
	{
	case func_04EC98_ADDRESS:
		func_04EC98(p_d2, p_d3, &a1_2, p_a2, p_a3);
		break;
	case func_04ECD0_ADDRESS:
		func_04ECD0(p_d2, p_d3, &a1_2, p_a2, p_a3);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_a1 = a1_2;
	*p_a5 = a5;
}

void func_04F30E(uint8_t d5, uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((d5 & 0x80u) == 0u)
	{
		stack = a1;
		jump_target = mem_read32(a1 + 0x18u);
		switch (jump_target)
		{
		case func_04EDF4_ADDRESS:
			func_04EDF4(&d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
			break;
		case func_04EE32_ADDRESS:
			func_04EE32(&d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
			break;
		}
		a1 = stack;
	}
	a2 = mem_read32(a1 + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	func_04F346();
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
}

void func_04F316(uint8_t d5, uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((d5 & 0x80u) != 0u)
	{
		stack = a1;
		jump_target = mem_read32(a1 + 0x18u);
		switch (jump_target)
		{
		case func_04EDF4_ADDRESS:
			func_04EDF4(&d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
			break;
		case func_04EE32_ADDRESS:
			func_04EE32(&d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
			break;
		}
		a1 = stack;
	}
	a2 = mem_read32(a1 + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	func_04F346();
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
}

void func_04F32C(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((*p_d5 & 0x80u) != 0u)
	{
		mem_write8(mem_read32(a1 + 0xCu), 2u);
		return;
	}
	stack = a1;
	jump_target = mem_read32(a1 + 0x1Cu);
	switch (jump_target)
	{
	case func_04F078_ADDRESS:
		func_04F078(&d2, p_d3, p_d4, p_d5, &d6, p_a3, p_a4, p_a5, p_a6);
		break;
	case func_04F462_ADDRESS:
		func_04F462();
		break;
	}
	a2 = mem_read32(stack + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	func_04F346();
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_04F346(void)
{
}

void func_04F3C2(uint8_t d5, uint32_t a1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a4)
{
	uint32_t negative = 0;
	uint16_t count_2 = 0, d2 = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, count = 0, d0 = 0, d3 = 0, d4 = 0, d6 = 0, d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	for (;;)
	{
		d3 = mem_read8(mem_read32(a1 + 0x28u));
		d2 = mem_read16(mem_read32(a1 + 4u)) >> 5;
		d4 = d2;
		d2 = d2 >> 3;
		d6 = (d2 & 1u) * d3;
		a5 = mem_read32(mem_read32(a1 + 0x2Cu)) + d2 * d3;
		a6 = mem_read32(a1 + 0x30u);
		*p_a4 = 0x106046u + d6;
		d6 = d6 << 6;
		d4 &= 7u;
		if ((d5 & 2u) != 0u)
		{
			d6 = d6 << 1;
			d4 = d4 << 1;
		}
		a6 = a6 + d4 + d6;
		count = (uint16_t)(d3 - 1u);
		for (;;)
		{
			t1 = mem_read8(a5);
			negative = t1 >> 7;
			d7 = t1;
			a5++;
			if (t1 != 0u)
			{
				if (negative)
					break;
				d0 = 8u;
				d7 = (d7 - 1u) << 6;
				if ((d5 & 2u) != 0u)
				{
					d7 = d7 << 1;
					d0 = d0 << 1;
				}
				count_2 = 7u;
				a3 = mem_read32(mem_read32(a1 + 0x34u)) + d4 + d7;
				do
				{
					if ((d5 & 2u) != 0u)
						mem_write16(a6, mem_read16(a3));
					else
						mem_write8(a6, mem_read8(a3));
					a3 += d0;
					a6 += d0;
					t2 = count_2 - 1u;
					count_2 = t2;
				} while (t2 != 0xFFFFu);
			}
			t3 = count - 1u;
			count = t3;
			(*p_a4)++;
			if (t3 == 0xFFFFu)
			{
				func_04F462();
				*p_d3 = d3;
				*p_d4 = d4;
				*p_count = count;
				return;
			}
		}
		mem_write16(mem_read32(a1 + 4u), 0u);
	}
}

void func_04F462(void)
{
}

void func_04F464(uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4)
{
	uint32_t d5 = *p_d5;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	a1 = handler_records_04f55e_ADDRESS;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = d5 & ~0x80u;
	*p_d5 = d5;
	func_04F4DE(a1, &ignored, &ignored_2, &ignored_3, p_d3, p_d4, p_d5, p_d6, &ignored_4, &ignored_5, p_a4, &ignored_6, &ignored_7);
}

void func_04F476(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t a1 = 0, d1 = 0, ignored = 0;

	a1 = 0x4F586u;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = (d5 & ~0xFFu) | ((uint8_t)d5 >> 4);
	d5 = d5 | 0x80u;
	func_04F4DE(a1, p_d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, &ignored, p_a3, p_a4, p_a5, p_a6);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = d5;
}

void func_04F48A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;

	*p_a1 = handler_records_04f55e_ADDRESS;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = d5 & ~0x80u;
	func_04F4B0(*p_a1, p_d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = d5;
}

void unreached_04f49c(void)
{
}

void func_04F49E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;

	*p_a1 = 0x4F586u;
	d5 = (d5 & ~0xFFu) | unk_106008;
	d5 = (d5 & ~0xFFu) | ((uint8_t)d5 >> 4);
	d5 = d5 | 0x80u;
	func_04F4B0(*p_a1, p_d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = d5;
}

void func_04F4B0(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t a3 = *p_a3;
	uint32_t a2 = 0;

	a2 = mem_read32(a1 + 0xCu);
	d0 = IN_PAGE(d0, mem_read8(a2));
	if ((uint8_t)d0 == 1u)
	{
		d0 = (uint16_t)(int8_t)d0;
		d0 = (uint16_t)(d0 << 2);
		a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)d0);
		switch (a3)
		{
		case func_04F528_ADDRESS:
			func_04F528(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5);
			break;
		case func_04F538_ADDRESS:
			func_04F538(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5, p_a6);
			break;
		case func_04F552_ADDRESS:
			func_04F552();
			break;
		}
	}
	else if (mem_read32(mem_read32(a1)) == 0u)
	{
		a2 = mem_read32(a1 + 0xCu);
		mem_write8(a2, 2u);
	}
	else
	{
		d0 = mem_read16(mem_read32(a1 + 8u));
		d1 = mem_read16(mem_read32(a1 + 4u));
		if (d1 == d0)
		{
			a2 = mem_read32(a1 + 0xCu);
			d0 = IN_PAGE(d0, mem_read8(a2));
			d0 = (uint16_t)(int8_t)d0;
			d0 = (uint16_t)(d0 << 2);
			a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)d0);
			switch (a3)
			{
			case func_04F528_ADDRESS:
				func_04F528(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5);
				break;
			case func_04F538_ADDRESS:
				func_04F538(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5, p_a6);
				break;
			case func_04F552_ADDRESS:
				func_04F552();
				break;
			}
		}
		else
		{
			d0 = d0 >> 3;
			d1 = d1 >> 3;
			if (d1 == d0)
			{
				a2 = mem_read32(a1 + 0xCu);
				d0 = IN_PAGE(d0, mem_read8(a2));
				d0 = (uint16_t)(int8_t)d0;
				d0 = (uint16_t)(d0 << 2);
				a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)d0);
				switch (a3)
				{
				case func_04F528_ADDRESS:
					func_04F528(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5);
					break;
				case func_04F538_ADDRESS:
					func_04F538(a1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5, p_a6);
					break;
				case func_04F552_ADDRESS:
					func_04F552();
					break;
				}
			}
			else
				func_04F4DE(a1, &d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, &a3, p_a4, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_a2 = a2;
	*p_a3 = a3;
}

void func_04F4DE(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a1_2 = 0, a5 = 0, d0 = 0, d1 = 0;
	uint32_t stack = 0, stack_8 = 0;

	mem_write8(mem_read32(a1 + 0xCu), 0u);
	stack_8 = *p_d5;
	stack = a1;
	a5 = mem_read32(a1 + 0x10u);
	*p_a6 = mem_read32(a1 + 0x24u);
	a1_2 = mem_read32(*p_a6);
	switch (a5)
	{
	case func_04EB8E_ADDRESS:
		func_04EB8E(a1_2, &d0, p_d2, p_d6);
		break;
	case func_04EBCA_ADDRESS:
		func_04EBCA(a1_2, &d0, p_d2, p_d6);
		break;
	}
	a1_2 = stack;
	a5 = mem_read32(a1_2 + 0x14u);
	stack = a1_2;
	switch (a5)
	{
	case func_04ED2C_ADDRESS:
		func_04ED2C(&d1, p_d2, p_d3, p_d4);
		break;
	case func_04ED6A_ADDRESS:
		func_04ED6A(&d1, p_d2, p_d3, p_d4);
		break;
	}
	*p_d5 = stack_8;
	a1_2 = stack;
	*p_a2 = mem_read32(a1_2 + 0xCu);
	d0 = IN_PAGE(d0, mem_read8(*p_a2));
	d0 = (uint16_t)(int8_t)d0;
	d0 = (uint16_t)(d0 << 2);
	*p_a3 = TABLE32(code_table_04f51c, (uint32_t)(int16_t)d0);
	switch (*p_a3)
	{
	case func_04F528_ADDRESS:
		func_04F528(a1_2, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, &a5);
		break;
	case func_04F538_ADDRESS:
		func_04F538(a1_2, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, &a5, p_a6);
		break;
	case func_04F552_ADDRESS:
		func_04F552();
		break;
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_a5 = a5;
}

void func_04F528(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t a1_2 = 0, a2 = 0, d2 = 0, d5 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	stack = a1;
	jump_target = mem_read32(a1 + 0x18u);
	switch (jump_target)
	{
	case func_04EF2C_ADDRESS:
		func_04EF2C(&d2, p_d3, p_d4, &d5, p_d6, p_a3, p_a4, p_a5);
		break;
	case func_04EF66_ADDRESS:
		func_04EF66(&d2, p_d3, p_d4, &d5, p_d6, p_a3, p_a4, p_a5);
		break;
	}
	a1_2 = stack;
	a2 = mem_read32(a1_2 + 0xCu);
	mem_write8(a2, mem_read8(a2) + 1u);
	func_04F552();
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
	*p_a2 = a2;
}

void func_04F538(uint32_t a1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;
	uint32_t a2 = 0;
	uint32_t stack = 0;
	uint32_t jump_target = 0;

	if ((*p_d5 & 0x80u) != 0u)
	{
		a2 = mem_read32(a1 + 0xCu);
		mem_write8(a2, 2u);
	}
	else
	{
		stack = a1;
		jump_target = mem_read32(a1 + 0x1Cu);
		switch (jump_target)
		{
		case func_04F124_ADDRESS:
			func_04F124(&d2, p_d3, p_d4, p_d5, &d6, p_a3, p_a4, p_a5, p_a6);
			break;
		case func_04F462_ADDRESS:
			func_04F462();
			break;
		}
		a2 = mem_read32(stack + 0xCu);
		mem_write8(a2, mem_read8(a2) + 1u);
		func_04F552();
	}
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a2 = a2;
}

void func_04F552(void)
{
}

void func_04F5AE(void)
{
	unk_10619C = 0x80u;
}

void func_04F5B8(void)
{
	unk_10619C = 0u;
}

void func_04F82C(uint8_t d0, uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;

	if (d0 == 0u)
		func_04F850(d5, a0, a1, &d1, p_d2, &d3, p_d4, p_d7, p_a2);
	else
	{
		io_write8(a0 + 0x25u, 6u);
		io_write8(a0 + 0x26u, 0xC0u);
		io_write8(a0 + 0xCCu, 0xC0u);
		io_write8(a0 + 0x12u, 7u);
		io_write8(a0 + 0xBu, 0x10u);
		func_04F868(d5, a0, a1, &d1, p_d2, &d3, p_d4, p_d7, p_a2);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_04F850(uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;

	io_write8(a0 + 0x25u, 2u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x40u);
	io_write8(a0 + 0x12u, 3u);
	func_04F868(d5, a0, a1, &d1, p_d2, &d3, p_d4, p_d7, p_a2);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_04F868(uint16_t d5, uint32_t a0, uint32_t a1, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;

	io_write16(a0 + 0x22u, d5);
	io_write32(a0 + 0x1Cu, mem_read32(a1));
	a1 += 4u;
	io_write32(a0 + 0x28u, mem_read32(a1));
	a1 += 4u;
	io_write32(a0 + 0xA0u, mem_read32(a1));
	io_write32(a0 + 0xE6u, *p_a2);
	a1 += 4u;
	io_write32(a0 + 0x4Cu, mem_read32(a1));
	io_write32(a0 + 0xA4u, mem_read32(a1 + 4u));
	mem_write8(*p_a2 + 0x10u, 0x81u);
	io_write16(a0 + 0x10u, 0x40u);
	io_write16(a0 + 0x14u, 0x40u);
	io_write8(a0 + 0x38u, 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x11u);
	io_write8(a0 + 0x3Bu, 5u);
	io_write16(a0 + 0xAEu, 0xFFDFu);
	io_write16(a0 + 0xB0u, 8u);
	func_04F8BE(a0);
	func_059EC6(a0, &d1, p_d2, &d3, p_d4, p_d7, p_a2);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_04F8BE(uint32_t a0)
{
	io_write8(a0 + 0x39u, 0xB4u);
	func_04F8C4(a0);
}

void func_04F8C4(uint32_t a0)
{
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x80u);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) | 0x80u);
	io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) | 0x80u);
	io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) | 0x80u);
	io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) | 0x80u);
	io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) | 0x80u);
	io_write8(a0 + 0x60u, 0u);
}

void func_04F9EA(uint32_t a0, uint32_t *p_d1, uint32_t *p_count)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	a6 = a0;
	d1 = io_read8(a0 + 0x16u);
	count = 0xBFu;
	do
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6, 0u);
		t1 = count - 1u;
		count = t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x16u, d1);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_count = count;
}

void func_04FA02(uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5)
{
	uint32_t d0 = 0;

	a5 = func_04FB9C(a5);
	func_04FDF0(&d0, &d1, &d2, &d3, &d4, &d5, &d7, &a2, &a5);
	func_058A18(d0, d1, d2, d3, d4, d5, d7, a2, a5);
	func_058A16();
}

void func_04FA18(uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5)
{
	uint32_t d0 = 0;

	a5 = func_04FB9C(a5);
	func_04FC2A(&d0, &d1, &d2, &d3, &d4, &d5, &d7, &a2, &a5);
	func_04FA2E(&d0, &d1, &d2, &d3, &d4, &d5, &d7, &a2, &a5);
	func_050ED6(&d0, &d1, &d2, &d3, &d4, &d5, &d7);
	func_058A18(d0, d1, d2, d3, d4, d5, d7, a2, a5);
}

void func_04FA2E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t a0 = 0;

	if ((unk_106118 & 0x20u) != 0u)
	{
		a0 = SPRITE_RAM + 0x1C80u;
		func_04FB26(a0, p_d1, p_d3, p_d4, &d5, p_d7, p_a5, &carry);
		if (carry == 0u)
		{
			a0 = SPRITE_RAM + 0x1F80u;
			func_04FB26(a0, p_d1, p_d3, p_d4, &d5, p_d7, p_a5, &carry);
			if (carry == 0u)
			{
				a0 = SPRITE_RAM + 0x2280u;
				func_04FB26(a0, p_d1, p_d3, p_d4, &d5, p_d7, p_a5, &carry);
				if (carry == 0u)
				{
					a0 = SPRITE_RAM + 0x2580u;
					func_04FB26(a0, p_d1, p_d3, p_d4, &d5, p_d7, p_a5, &carry);
					if (carry == 0u)
					{
						io_write8(SPRITES_181CB5, io_read8(SPRITES_181CB5) + 1u);
						io_write8(SPRITES_181FB5, io_read8(SPRITES_181FB5) + 1u);
						io_write8(SPRITES_1822B5, io_read8(SPRITES_1822B5) + 1u);
						io_write8(SPRITES_1825B5, io_read8(SPRITES_1825B5) + 1u);
					}
				}
			}
		}
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		a0 = SPRITE_RAM + 0x1C80u;
		carry = func_04FB76(a0);
		if (carry == 0u)
		{
			a0 = SPRITE_RAM + 0x1F80u;
			carry = func_04FB76(a0);
			if (carry == 0u)
			{
				a0 = SPRITE_RAM + 0x2280u;
				carry = func_04FB76(a0);
				if (carry == 0u)
				{
					a0 = SPRITE_RAM + 0x2580u;
					carry = func_04FB76(a0);
					if (carry == 0u)
					{
						a0 = SPRITE_RAM + 0x1C80u;
						func_04FB00(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d7, p_a2, p_a5);
						a0 = SPRITE_RAM + 0x1F80u;
						func_04FB00(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d7, p_a2, p_a5);
						a0 = SPRITE_RAM + 0x2280u;
						func_04FB00(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d7, p_a2, p_a5);
						a0 = SPRITE_RAM + 0x2580u;
						func_04FB00(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d7, p_a2, p_a5);
						unk_1060AE = 0x10000u;
						unk_1060B2 = 0x10000u;
					}
				}
			}
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_04FB00(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (io_read8(a0 + 2u) == 0u)
		return;
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0xBu, 0u);
	io_write16(a0 + 0x78u, 0x200u);
	*p_d0 = 0xAu;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	*p_d0 = 9u;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, &ignored_2, p_d7, p_a2, &ignored_5, p_a5, &ignored_7, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_04FB26(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d6 = 0;
	uint8_t t1 = 0, t2 = 0;

	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		t1 = io_read8(a0 + 0x31u);
		carry = t1 < 5u;
		if (t1 != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			t2 = io_read8(a0 + 0x35u);
			carry = t2 < 0x44u;
			if (t2 != 0x44u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				carry = 0u;
				if (unk_1040F8 != 0u)
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				else
				{
					d6 = 0xFFF0u;
					d7 = 8u;
					func_012660(d6, d7, a0, &d1, &d3, &d4, &d5, p_a5, &carry);
					if (carry == 0u)
						carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					else
					{
						d3 = d3 & ~0xF0u;
						carry = (uint8_t)d3 < 0xAu;
						if ((uint8_t)d3 != 0xAu)
							carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
						else
						{
							d0 = (uint16_t)(io_read16(*p_a5 + 0xCu) - 0x12Cu);
							carry = d0 < 3u;
							if (d0 >= 3u)
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
							else
							{
								io_write32(a0 + 0xDCu, *p_a5);
								carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
							}
						}
					}
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_carry = carry;
}

uint32_t func_04FB76(uint32_t a0)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0;

	t1 = unk_106032;
	carry = t1 < 0xC20u;
	if (t1 >= 0xC20u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		return carry;
	}
	if (io_read8(a0 + 2u) == 0u)
	{
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		return carry;
	}
	t2 = io_read8(a0 + 0x31u);
	carry = t2 < 5u;
	if (t2 == 5u)
	{
		t3 = io_read8(a0 + 0x35u);
		carry = t3 < 0x54u;
		if (t3 == 0x54u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			return carry;
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	return carry;
}

uint32_t func_04FB9C(uint32_t a5)
{
	uint32_t a0 = 0;

	a0 = SPRITE_RAM + 0x1C80u;
	a5 = func_04FBBA(a0, a5);
	a0 = SPRITE_RAM + 0x1F80u;
	a5 = func_04FBBA(a0, a5);
	a0 = SPRITE_RAM + 0x2280u;
	a5 = func_04FBBA(a0, a5);
	a0 = SPRITE_RAM + 0x2580u;
	return func_04FBBA(a0, a5);
}

uint32_t func_04FBBA(uint32_t a0, uint32_t a5)
{
	uint32_t zero = 0, negative = 0;
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	if (io_read8(a0 + 2u) == 0u || ((unk_104300 != 3u || (io_read8(a0 + 0x23u) & 0x10u) == 0u) && (io_read8(a0 + 0x36u) & 0x10u) == 0u))
		return a5;
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xEFFFu);
	a5 = io_read32(a0 + 0xDCu);
	t1 = (uint32_t)(int16_t)mem_read16(a5 + 0x40u) << 8;
	negative = t1 >> 31;
	d0 = t1;
	zero = func_04FC18(a0, negative);
	if (zero == 0u)
	{
		t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
		io_write16(a0 + 0x56u, t2);
		io_write16(a0 + 0x54u, t2 >> 16);
		return a5;
	}
	if (unk_105852 != 0u)
	{
		d0 = unk_104110;
		d0 = (d0 << 16) | (d0 >> 16);
	}
	t3 = io_read32(a0 + 0x50u) + d0;
	io_write16(a0 + 0x52u, t3);
	io_write16(a0 + 0x50u, t3 >> 16);
	t2 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a5 + 0x42u) << 8);
	io_write16(a0 + 0x56u, t2);
	io_write16(a0 + 0x54u, t2 >> 16);
	return a5;
}

uint32_t func_04FC18(uint32_t a0, uint32_t negative)
{
	uint32_t zero = 0;

	if (negative)
	{
		zero = (io_read8(a0 + 0x36u) & 0x80u) == 0u;
		return zero;
	}
	zero = (io_read8(a0 + 0x36u) & 0x40u) == 0u;
	return zero;
}

void func_04FC2A(uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = 0, d0 = 0;

	a0 = SPRITE_RAM + 0x1C80u;
	d0 = 0u;
	func_04FC50(a0, &d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x1F80u;
	d0 = 1u;
	func_04FC50(a0, &d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x2280u;
	d0 = 2u;
	func_04FC50(a0, &d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x2580u;
	d0 = 3u;
	*p_d0 = d0;
	func_04FC50(a0, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
}

void func_04FC50(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint16_t count_3 = 0, d1_2 = 0, d6 = 0, d7_2 = 0;
	uint32_t a1 = 0, a6 = 0, count = 0, d0_2 = 0, d6_2 = 0, ignored = 0, ignored_10 = 0, ignored_11 = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0, t5 = 0;

	if (io_read8(a0 + 2u) != 0u)
	{
		if ((io_read8(a0 + 0x83u) & 1u) != 0u)
		{
			io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
			io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
			io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
			io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
			io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
			io_write8(a0 + 6u, io_read8(a0 + 0x86u));
		}
		func_0519BA(a0);
		if (unk_105852 != 0u && (io_read16(a0 + 0x78u) == 0u || (unk_104302 & 0x80u) == 0u))
		{
			d0 = io_read16(a0 + 0x22u);
			if ((d0 & 0x4000u) != 0u && (unk_104302 & 0x80u) != 0u)
			{
				*p_d7 = func_04FD9C(*p_d7, a0);
				d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
				a1 = code_table_04fd84_ADDRESS;
				*p_d0 = d0;
				func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
				return;
			}
			if ((d0 & 0x2000u) != 0u)
			{
				*p_d7 = func_04FD9C(*p_d7, a0);
				d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
				a1 = code_table_04fd84_ADDRESS;
				*p_d0 = d0;
				func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
				return;
			}
			if ((d0 & 0x402u) != 0u)
			{
				d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
				a1 = code_table_04fd84_ADDRESS;
				*p_d0 = d0;
				func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
				return;
			}
			if ((io_read8(a0 + 0x23u) & 0x80u) == 0u)
			{
				*p_d7 = func_04FD9C(*p_d7, a0);
				*p_d7 = func_04FDC8(*p_d7, a0);
				d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
				a1 = code_table_04fd84_ADDRESS;
				*p_d0 = d0;
				func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
				return;
			}
		}
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		{
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
			a1 = code_table_04fd84_ADDRESS;
			*p_d0 = d0;
			func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
			return;
		}
		if ((io_read8(a0 + 2u) & 2u) != 0u)
		{
			*p_d7 = func_04FD9C(*p_d7, a0);
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
			a1 = code_table_04fd84_ADDRESS;
			*p_d0 = d0;
			func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
			return;
		}
		if ((int16_t)unk_104110 < 0)
		{
			if ((io_read8(a0 + 0x36u) & 0x80u) != 0u)
			{
				*p_d7 = func_04FDC8(*p_d7, a0);
				d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
				a1 = code_table_04fd84_ADDRESS;
				*p_d0 = d0;
				func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
				return;
			}
			*p_d7 = func_04FD9C(*p_d7, a0);
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
			a1 = code_table_04fd84_ADDRESS;
			*p_d0 = d0;
			func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
			return;
		}
		if ((io_read8(a0 + 0x36u) & 0x40u) != 0u)
		{
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
			a1 = code_table_04fd84_ADDRESS;
			*p_d0 = d0;
			func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) != 0u)
		{
			*p_d7 = func_04FD9C(*p_d7, a0);
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
			a1 = code_table_04fd84_ADDRESS;
			*p_d0 = d0;
			func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
			return;
		}
		if ((io_read8(a0 + 0x36u) & 0x80u) == 0u)
			*p_d7 = func_04FD9C(*p_d7, a0);
		*p_d7 = func_04FDC8(*p_d7, a0);
		d0 = IN_PAGE(d0, io_read8(a0 + 0x31u));
		a1 = code_table_04fd84_ADDRESS;
		*p_d0 = d0;
		func_054B5A(a1, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_5, &ignored_11, p_a5, &ignored_6, &carry);
		return;
	}
	if ((unk_104173 & shl32(1u, (int)(d0))) == 0u || unk_1061A2 != 0u)
		return;
	if ((unk_106118 & 0x10u) != 0u)
	{
		*p_a2 = SPRITE_RAM + 0x1C80u;
		*p_count = 3u;
		do
		{
			if (a0 != *p_a2 && io_read8(*p_a2 + 2u) != 0u)
			{
				return;
			}
			t1 = *p_count - 1u;
			*p_count = t1;
			*p_a2 += 0x300u;
		} while (t1 != 0xFFFFu);
	}
	if ((unk_104300 == 1u || unk_104300 == 6u) && unk_1060AD == 0u && (unk_104302 & 0x80u) != 0u && (int8_t)unk_10611E < 0)
	{
		return;
	}
	func_04F9EA(a0, p_count, p_d5);
	unk_104173 &= ~shl32(1u, (int)(d0));
	io_write8(a0 + 0xFFu, d0);
	d0 = (uint16_t)(d0 << 2);
	a1 = player_records[d0 / 4u];
	*p_a2 = mem_read32(a1);
	a1 += 4u;
	d7_2 = mem_read16(a1);
	a1 += 2u;
	d6 = mem_read16(a1);
	a1 += 2u;
	d0_2 = mem_read8(a1);
	a1++;
	*p_d5 = IN_PAGE(*p_d5, mem_read8(a1));
	io_write8(a0 + 0x20u, d0_2);
	io_write8(a0 + 0x2Du, *p_d5);
	*p_d5 = IN_PAGE(*p_d5, unk_104300);
	*p_d5 = (uint16_t)(int8_t)*p_d5;
	*p_d5 = (uint16_t)(*p_d5 << 1);
	*p_d5 = TABLE16(area_words_06796e, (uint32_t)(int16_t)*p_d5);
	t2 = mem_read8(*p_a2 + 0x10u);
	d0_2 = t2;
	a1++;
	if ((int8_t)t2 >= 0)
		mem_write8(*p_a2 + 0x14u, 4u);
	io_write8(a0 + 0x1Bu, mem_read8(*p_a2 + 0x14u));
	io_write8(a0 + 0x27u, mem_read8(*p_a2 + 0x11u));
	if (unk_106157 != 0u)
	{
		io_write8(a0 + 0x31u, 5u);
		*p_d5 = *p_d5 & ~8u;
		func_04F850((uint16_t)*p_d5, a0, a1, p_count, p_d2, &ignored_2, p_d4, &ignored_3, p_a2);
		func_04FEE0(a0);
		io_write8(a0 + 6u, 0x20u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8100u);
		d0_2 = unk_104300;
		if (d0_2 == 2u)
		{
			io_write8(a0 + 0xBu, 0u);
			if (io_read16(a0 + 0x50u) >= 0x100u)
				io_write8(a0 + 0xBu, 0x10u);
			func_0501E6(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
			d0_2 = IN_PAGE(d0_2, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(a0 + 0x35u, d0_2);
				*p_d0 = d0_2;
				return;
			}
			d0_2 = IN_PAGE(d0_2, 0x23u);
			io_write8(a0 + 0x35u, d0_2);
			*p_d0 = d0_2;
			return;
		}
		if (d0_2 == 3u)
		{
			d0_2 = io_read8(a0 + 0x20u);
			d0_2 = d0_2 & 3u;
			d0_2 = (uint16_t)(d0_2 << 2);
			io_write16(a0 + 0x50u, data_067a06[d0_2 / 2u]);
			io_write16(a0 + 0x54u, rom_067A08[d0_2 / 2u]);
			if (unk_106158 == 0u || mem_read8(unk_106158 + 0x31u) < 4u)
			{
				io_write8(a0 + 0x35u, 0x5Cu);
				*p_d0 = d0_2;
				func_0583EA(a0, p_d0, p_count, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, p_a2, p_a5, &ignored_6);
				return;
			}
			io_write8(a0 + 0x35u, 0x1Bu);
			d0_2 = 0x45u;
			func_0554D4(a0, &d0_2, &ignored, p_d2, &ignored_2, p_d4, &ignored_4, &ignored_3, &ignored_5, &ignored_9, &ignored_6);
			d0_2 = LINKED(d0_2, 0x172u);
			*p_d0 = d0_2;
			func_05552E(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
			return;
		}
		if (d0_2 != 6u)
		{
			io_write8(a0 + 0xBu, 0u);
			if (io_read16(a0 + 0x50u) >= 0x100u)
				io_write8(a0 + 0xBu, 0x10u);
			func_0501E6(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
			d0_2 = IN_PAGE(d0_2, 0x1Bu);
			if (unk_10400B < 6u)
			{
				io_write8(a0 + 0x35u, d0_2);
				*p_d0 = d0_2;
				return;
			}
			d0_2 = IN_PAGE(d0_2, 0x23u);
			io_write8(a0 + 0x35u, d0_2);
			*p_d0 = d0_2;
			return;
		}
		io_write16(a0 + 0x50u, data_057d6a[io_read8(a0 + 0x20u) & 3u]);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x14u);
		io_write16(a0 + 0xAEu, 0xFFF3u);
		count = 0x21u;
		func_0554D4(a0, &count, p_count, p_d2, &ignored_2, p_d4, &ignored_4, &ignored_3, &ignored_5, &ignored_9, &ignored_6);
		func_055526(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_5, p_a5, &ignored_6, &carry);
		io_write8(a0 + 0x35u, 0x41u);
		*p_d0 = d0_2;
		return;
	}
	t3 = *p_d5 & 8u;
	*p_d5 = t3;
	if (t3 != 0u)
	{
		io_write8(a0 + 6u, 8u);
		io_write16(a0 + 0x50u, 0x38u);
		d7_2 = (uint16_t)(0u - (d7_2 - 0x3Cu));
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d7_2);
		io_write16(a0 + 0xF0u, d7_2);
		io_write16(a0 + 0x78u, 0x400u);
		io_write16(a0 + 0xEEu, d6);
		io_write16(a0 + 0x54u, d6 + 0x58u);
		*p_d5 = *p_d5 | 0x8000u;
		if ((unk_1060AD & 1u) != 0u)
		{
			io_write8(a0 + 0x35u, 0x19u);
			io_write8(a0 + 0x31u, 5u);
			io_write8(a0 + 0x6Cu, 0u);
			stack_C = *p_d5;
			stack_8 = a1;
			stack = *p_a2;
			func_057342(a0, p_d4, &ignored_7, &ignored_8);
			a1 = stack_8;
			*p_a2 = stack;
			*p_d5 = stack_C & ~8u;
			*p_d5 = *p_d5 | 0x8000u;
			func_04F850((uint16_t)*p_d5, a0, a1, &ignored, p_d2, &ignored_2, p_d4, &ignored_3, p_a2);
			count = 0x153u;
			func_0554D4(a0, &count, p_count, p_d2, &ignored_2, p_d4, &ignored_4, &ignored_3, &ignored_5, &ignored_9, &ignored_6);
			*p_d0 = d0_2;
			func_055526(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_5, p_a5, &ignored_6, &carry);
			return;
		}
		if ((unk_104302 & 0x80u) == 0u)
		{
			io_write8(a0 + 0x6Cu, 0u);
			if (unk_1040F8 != 0u)
			{
				func_04F850((uint16_t)*p_d5, a0, a1, p_count, p_d2, p_d3, p_d4, p_d7, p_a2);
				*p_d0 = d0_2;
				return;
			}
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			io_write16(a0 + 0x50u, 0xB8u);
			io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0xF0u));
			func_04F850((uint16_t)*p_d5, a0, a1, p_count, p_d2, p_d3, p_d4, p_d7, p_a2);
			*p_d0 = d0_2;
			return;
		}
		if ((int8_t)unk_10611E >= 0)
		{
			io_write8(a0 + 0x6Cu, 0u);
			io_write8(a0 + 0x31u, 5u);
			io_write8(a0 + 0x35u, 0xDu);
			func_056F28(a0);
			*p_d5 = *p_d5 | 0x8000u;
			func_04F850((uint16_t)*p_d5, a0, a1, p_count, p_d2, &ignored_2, p_d4, &ignored_3, p_a2);
			*p_count = func_056FF6(*p_count, a0);
			d0_2 = 0x513Eu;
			func_0551F2(a0, &d0_2, p_count, p_d2, p_d4, &ignored_4, p_a2, &ignored_6);
			d0_2 = 0x1120101u;
			func_055532(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6, &carry);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x50u, io_read16(a0 + 0xE0u));
			*p_d0 = d0_2;
			return;
		}
		io_write8(a0 + 0x6Cu, 0u);
		io_write8(a0 + 0x31u, 5u);
		io_write8(a0 + 0x35u, 0x2Du);
		func_056F28(a0);
		*p_d5 = *p_d5 | 0x8000u;
		*p_d5 = *p_d5 & ~8u;
		func_04F850((uint16_t)*p_d5, a0, a1, &ignored, p_d2, &ignored_2, p_d4, &ignored_3, p_a2);
		func_0501E6(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &a1, &ignored_5, p_a5, &ignored_6);
		io_write16(a0 + 0xB0u, 8u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x54u, 0x38u);
		stack = a1;
		d0_2 = IN_PAGE(d0_2, io_read8(a0 + 0x20u));
		d0_2 = LINKED(d0_2, d0_2 & 3u);
		d0_2 = LINKED(d0_2, (uint16_t)(d0_2 << 1));
		d0_2 = LINKED(d0_2, io_read16(stack + (uint16_t)d0_2));
		io_write16(a0 + 0x50u, d0_2);
		*p_d0 = d0_2;
		return;
	}
	if (unk_104300 == 3u)
	{
		io_write8(a0 + 6u, 8u);
		*p_d5 = *p_d5 | 0x8000u;
		io_write8(a0 + 0x35u, 0x19u);
		io_write8(a0 + 0x31u, 5u);
		io_write8(a0 + 0x6Cu, 0u);
		stack_C = *p_d5;
		stack_8 = a1;
		stack = *p_a2;
		func_057342(a0, p_d4, &ignored_7, &ignored_8);
		a1 = stack_8;
		*p_a2 = stack;
		*p_d5 = stack_C & ~8u;
		*p_d5 = *p_d5 | 0x8000u;
		func_04F850((uint16_t)*p_d5, a0, a1, &ignored, p_d2, &ignored_2, p_d4, &ignored_3, p_a2);
		count = 0x153u;
		func_0554D4(a0, &count, p_count, p_d2, &ignored_2, p_d4, &ignored_4, &ignored_3, &ignored_5, &ignored_9, &ignored_6);
		*p_d0 = d0_2;
		func_055526(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_5, p_a5, &ignored_6, &carry);
		return;
	}
	d6 = 0xE0u;
	io_write8(a0 + 0x6Cu, 1u);
	io_write8(a0 + 6u, 0x10u);
	if (unk_1060AD != 0u || unk_105852 == 0u)
	{
		d7_2 += 0x38u;
		d0_2 = 0u;
		if ((unk_106009 & 1u) != 0u)
		{
			d7_2 = (uint16_t)(0u - (d7_2 - 0x138u));
			d0_2 = (uint8_t)(d0_2 + 1u);
		}
		d7_2 += 0x60u;
	}
	else
	{
		a6 = unk_105852;
		*p_a5 = data_04f8ee_ADDRESS;
		d7_2 = (uint16_t)((int8_t)TABLE8(data_04f8ee, (uint32_t)(int16_t)IN_PAGE(d7_2, io_read8(a0 + 0x20u))) + mem_read16(a6 + 0x50u));
		t4 = mem_read16(a6 + 0x54u) + 0x20u;
		d6 = t4;
		if ((int16_t)t4 < 0 || d6 < 0x20u)
			d6 = 0xE0u;
	}
	io_write16(a0 + 0x50u, d7_2);
	io_write16(a0 + 0x54u, d6);
	io_write8(a0 + 0x31u, 2u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x32u, 0x28u);
	io_write8(a0 + 0x24u, 1u);
	io_write16(a0 + 0xD6u, 0x78u);
	func_04F82C((uint8_t)d0_2, (uint16_t)*p_d5, a0, a1, p_count, p_d2, p_d3, p_d4, p_d7, p_a2);
	if ((unk_1060AD & 1u) != 0u)
	{
		if (unk_104318 == 0u)
		{
			*p_d0 = d0_2;
			return;
		}
		io_write8(a0 + 0x13u, 0u);
		func_051BF0(a0, &ignored_10, p_count, p_d2, &ignored_2, p_d4, &ignored_4, &ignored_3, p_a2, &ignored_9, &ignored_6);
		func_057976(a0, &ignored_10, &d6_2);
		io_write16(a0 + 0x50u, d6_2);
		func_051E42(a0);
		func_057490(a0, &d0_2, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, p_a5, &ignored_6);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0xAEu, 0xFFDFu);
		io_write16(a0 + 0xB0u, 8u);
		io_write8(a0 + 0x35u, 0x18u);
		*p_d0 = d0_2;
		return;
	}
	if ((unk_106118 & 0x10u) != 0u)
	{
		a1 = unk_10615C;
		io_write16(a0 + 0x50u, ((io_read8(a0 + 0x20u) & 3u) << 3) + mem_read16(a1 + 0x50u) - 0x20u);
		io_write16(a0 + 0x54u, mem_read16(a1 + 0x54u) - 0x28u);
		io_write8(a0 + 0xFAu, 2u);
		io_write8(a0 + 0x31u, 5u);
		io_write8(a0 + 0x35u, 0x54u);
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
		io_write8(a0 + 0x12u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x9379u);
		*p_d0 = d0_2;
		func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
		return;
	}
	if ((unk_106118 & 0x20u) == 0u)
	{
		*p_d0 = d0_2;
		return;
	}
	if (unk_1040F8 != 0u)
	{
		io_write16(a0 + 0x50u, ((io_read8(a0 + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
		io_write16(a0 + 0x54u, 0x58u);
		io_write8(a0 + 0xFAu, 1u);
		*p_d0 = d0_2;
		func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
		return;
	}
	a1 = SPRITE_RAM + 0x1C80u;
	count_3 = 3u;
	while (a1 == a0 || io_read8(a1 + 2u) == 0u || io_read8(a1 + 0x31u) != 5u || io_read8(a1 + 0x35u) < 0x44u)
	{
		t5 = count_3 - 1u;
		count_3 = t5;
		a1 += 0x300u;
		if (t5 == 0xFFFFu)
		{
			io_write16(a0 + 0x50u, ((io_read8(a0 + 0x20u) & 3u) << 4) + 0x5C0u - unk_106032 + 0x1A0u);
			io_write16(a0 + 0x54u, 0x58u);
			io_write8(a0 + 0xFAu, 1u);
			*p_d0 = d0_2;
			func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
			return;
		}
	}
	io_write8(a0 + 0xFAu, 1u);
	io_write8(a0 + 0x31u, 5u);
	if (io_read8(a1 + 0x35u) >= 0x46u)
	{
		if (io_read8(a1 + 0x35u) >= 0x48u)
		{
			io_write16(a0 + 0x50u, ((uint32_t)(int8_t)(io_read8(a0 + 0x20u) - io_read8(a1 + 0x20u)) << 4) + io_read16(a1 + 0x50u));
			io_write16(a0 + 0x54u, io_read16(a1 + 0x54u));
			*p_a2 = io_read32(a1 + 0xDCu);
			io_write8(a0 + 0xC2u, io_read16(a0 + 0x50u) - mem_read16(*p_a2 + 0xCu));
			io_write8(a0 + 0xC3u, io_read16(a0 + 0x54u) - mem_read16(*p_a2 + 8u));
			io_write32(a0 + 0xDCu, *p_a2);
			io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
			io_write8(a0 + 0x35u, 0x49u);
			*p_d0 = d0_2;
			func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
			return;
		}
		*p_a2 = io_read32(a1 + 0xDCu);
		io_write16(a0 + 0x54u, mem_read16(*p_a2 + 8u) + 0x21u);
		io_write8(a0 + 0xC3u, 0x21u);
		d1_2 = (uint16_t)(((io_read8(a0 + 0x20u) & 3u) << 4) - 0x10u);
		io_write16(a0 + 0x50u, mem_read16(*p_a2 + 0xCu) + d1_2);
		io_write8(a0 + 0xC2u, (uint8_t)d1_2);
		io_write32(a0 + 0xDCu, *p_a2);
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
		io_write8(a0 + 0x35u, 0x49u);
		*p_d0 = d0_2;
		func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
		return;
	}
	io_write8(a0 + 0x35u, io_read8(a1 + 0x35u));
	io_write16(a0 + 0x50u, ((io_read8(a0 + 0x20u) & 3u) << 4) + 0x668u - unk_106032 + 0x1A0u);
	io_write16(a0 + 0x54u, 0x58u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	*p_d0 = d0_2;
	func_0501E6(a0, p_d0, p_count, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_8, &ignored_5, p_a5, &ignored_6);
}

uint32_t func_04FD9C(uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 2u) & 0x10u) == 0u)
		return d7;
	if ((io_read8(a0 + 2u) & 0x20u) == 0u)
	{
		d7 = (d7 & ~0xFFFFu) | unk_104110;
		d7 = (d7 & ~0xFFFFu) | (uint16_t)(0u - d7);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d7);
		return d7;
	}
	d7 = (d7 & ~0xFFFFu) | unk_104114;
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(0u - d7);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d7);
	return d7;
}

uint32_t func_04FDC8(uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 2u) & 0x10u) == 0u)
		return d7;
	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
	{
		d7 = (d7 & ~0xFFFFu) | unk_104116;
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
		return d7;
	}
	d7 = (d7 & ~0xFFFFu) | unk_104112;
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	return d7;
}

void func_04FDF0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = 0, d0 = 0;

	a0 = SPRITE_RAM + 0x1C80u;
	d0 = 0u;
	func_04FE16(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x1F80u;
	d0 = 1u;
	func_04FE16(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x2280u;
	d0 = 2u;
	func_04FE16(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
	a0 = SPRITE_RAM + 0x2580u;
	d0 = 3u;
	*p_d0 = d0;
	func_04FE16(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d7, p_a2, p_a5);
}

void func_04FE16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t a2 = *p_a2;
	uint32_t carry = 0;
	uint8_t d0_2 = 0;
	uint32_t a1 = 0, a2_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	if ((io_read8(a0 + 3u) & 1u) == 0u)
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			func_0519BA(a0);
			*p_d7 = func_04FD9C(*p_d7, a0);
			*p_d7 = func_04FDC8(*p_d7, a0);
			d0 = io_read8(a0 + 0x31u);
			a1 = code_table_04ff40_ADDRESS;
			*p_d0 = d0;
			*p_d5 = d5;
			*p_a2 = a2;
			func_054B5A(a1, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &ignored_4, p_d7, &a0, p_a2, &ignored_6, &ignored_8, p_a5, &ignored_7, &carry);
			return;
		}
		func_04F9EA(a0, p_d1, &d5);
		if ((unk_104173 & shl32(1u, (int)(d0))) != 0u && unk_1061A2 == 0u)
		{
			io_write8(a0 + 0xFFu, d0);
			a2_2 = data_04ff14[d0 & 0x3FFFu];
			if (mem_read8(a2_2 + 0x10u) == 0u)
			{
				mem_write8(a2_2 + 0x10u, 0x81u);
				mem_write8(a2_2 + 0x14u, 4u);
			}
			unk_104173 &= ~shl32(1u, (int)(d0));
			a1 = player_records[d0 & 0x3FFFu];
			a2 = mem_read32(a1);
			a1 += 8u;
			d0_2 = mem_read8(a1);
			a1++;
			d5 = IN_PAGE(d5, mem_read8(a1));
			io_write8(a0 + 0x20u, d0_2);
			io_write8(a0 + 0x2Du, d5);
			d5 = IN_PAGE(d5, unk_104300);
			d5 = (uint16_t)(int8_t)d5;
			d5 = (uint16_t)(d5 << 1);
			d5 = TABLE16(area_words_06796e, (uint32_t)(int16_t)d5);
			a1++;
			if ((int8_t)mem_read8(a2 + 0x10u) >= 0)
				mem_write8(a2 + 0x14u, 4u);
			io_write8(a0 + 0x1Bu, mem_read8(a2 + 0x14u));
			io_write8(a0 + 0x27u, mem_read8(a2 + 0x11u));
			io_write8(a0 + 0x31u, 3u);
			func_04F850((uint16_t)d5, a0, a1, &ignored, p_d2, &ignored_2, p_d4, &ignored_3, &a2);
			func_04FEE0(a0);
			func_0501E6(a0, &d0, p_d1, p_d2, p_d3, p_d4, &ignored_4, p_d7, &ignored_5, &ignored_6, p_a5, &ignored_7);
			io_write8(a0 + 6u, 0x20u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8100u);
			d0 = func_0586D2(d0, a0);
			func_0519C6(a0);
		}
	}
	*p_d0 = d0;
	*p_d5 = d5;
	*p_a2 = a2;
}

void func_04FEE0(uint32_t a0)
{
	uint32_t d6 = 0;

	d6 = mem_read16(data_05866c[unk_104300] + (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 1));
	d6 = func_058648(d6);
	io_write16(a0 + 0x50u, d6);
	func_051E42(a0);
}

void func_04FF58(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;

	if (unk_10611E != 0u)
		func_050B8E(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = IN_PAGE(d0, io_read8(a0 + 0x35u));
		d0 = LINKED(d0, (uint16_t)(d0 << 2));
		switch ((uint16_t)d0)
		{
		case 4:
			func_04FF90(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case 8:
			func_04FF9A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case 12:
			func_04FFD0(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case 16:
			func_05000E(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case 20:
			func_0500B6(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case 0:
			func_0500C2(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		}
	}
	*p_d0 = d0;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_04FF90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	func_04FFD8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_04FF9A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_055278(d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		*p_d0 = d0_2;
		func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
		*p_carry = carry;
		return;
	}
	func_0519C6(a0);
	d0 = (d0 & ~0xFFFFu) | 0x5B5Du;
	func_0551F2(a0, &d0, p_d1, p_d2, p_d4, p_d6, &ignored, &ignored_2);
	d0 = (d0 & ~0xFFFFu) | 0x5C48u;
	if (unk_104300 == 6u)
		d0 = (d0 & ~0xFFFFu) | 0x7473u;
	func_055234(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_055278(d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = d0_2;
	func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	*p_carry = carry;
}

void func_04FFD0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if (io_read8(a0 + 0xAu) != 0u)
	{
		func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	}
	else
		func_04FFD8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_04FFD8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x34u, 0x18u);
	d0 = 0x12C00CAu;
	func_0554D8(a0, &d0, &ignored, p_d2, p_d4, p_d6, p_a6);
	d0 = 0x1120101u;
	if (unk_104300 == 6u)
		d0 = 0x190018Fu;
	func_055532(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_055278(d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = d0;
	func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	*p_carry = carry;
}

void func_05000E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if (io_read8(a0 + 0x34u) != 0u)
	{
		t1 = io_read8(a0 + 0x34u);
		io_write8(a0 + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored_6, p_a4, &ignored_7, p_a6, &carry);
			func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
			func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
			*p_a0 = a0;
			*p_carry = carry;
			return;
		}
	}
	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	do
	{
		if (a1 != a0 && io_read8(a1 + 2u) != 0u && io_read8(a1 + 0x31u) == 0u && (io_read8(a1 + 0x35u) < 4u || (io_read8(a1 + 0x35u) == 4u && io_read8(a1 + 0x34u) != 0u)))
		{
			func_0510DA(&count, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored_6, p_a4, &ignored_7, p_a6, &carry);
			func_055278(count, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
			func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
			*p_a0 = a0;
			*p_carry = carry;
			return;
		}
		a1 += 0x300u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	func_04F8BE(a0);
	*p_d0 = 0x4B3Du;
	func_0551F2(a0, p_d0, p_d1, p_d2, p_d4, p_d6, &ignored, p_a6);
	*p_d0 = 0x1120101u;
	func_055532(a0, p_d0, &ignored_2, &ignored_3, p_d3, p_d4, p_d6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_a6, &carry);
	func_0599C0(a0, p_d0, &ignored_2, p_d3, p_d4, p_d5, p_d6, &ignored_4, p_a6);
	*p_a3 = unk_106118_ADDRESS;
	*p_d1 = 0u;
	func_04E2B4(*p_a3, p_d0, p_d1, p_d2, p_a2);
	if (unk_104300 == 6u)
	{
		*p_a3 = unk_106119_ADDRESS;
		*p_d1 = 1u;
		func_04E2B4(*p_a3, p_d0, p_d1, p_d2, p_a2);
	}
	io_write8(a0 + 0x34u, 0x30u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write16(a0 + 0xAEu, 0xFFDFu);
	io_write16(a0 + 0xB0u, 0x18u);
	io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored_6, p_a4, &ignored_7, p_a6, &carry);
	func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	*p_a0 = a0;
	*p_carry = carry;
}

void func_0500B6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored, p_a4, &ignored_2, p_a6, &carry);
		func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	}
	else
	{
		io_write8(a0 + 0x35u, 0u);
		func_050110(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_a0 = a0;
	*p_carry = carry;
}

void func_0500C2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_d6 = 0u;
	*p_d7 = (*p_d7 & ~0xFFFFu) | io_read16(a0 + 0xAEu);
	func_05A3CE(a0, p_d3, p_d4, p_d5, p_d6, p_d7, &carry);
	io_write16(a0 + 0x36u, *p_d3);
	func_050140(a0, p_d0, &carry);
	if (carry == 0u)
	{
		*p_d0 = 0x513Eu;
		func_0551F2(a0, p_d0, p_d1, p_d2, p_d4, p_d6, p_a2, p_a6);
		*p_d0 = 0x1120101u;
		func_055532(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		func_0599C0(a0, p_d0, p_d1, p_d3, p_d4, p_d5, p_d6, &ignored, p_a6);
		io_write16(a0 + 0xAEu, 0xFFDFu);
		io_write16(a0 + 0xB0u, 0x18u);
		io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
		unk_1040F8 = 0x40000u;
		func_050110(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050110(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	io_write16(a0 + 0x64u, 8u);
	io_write16(a0 + 0x66u, 6u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0x2Cu);
	io_write16(a0 + 0xE0u, io_read16(a0 + 0x54u));
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored, p_a4, &ignored_2, p_a6, &carry);
	func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050140(uint32_t a0, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	count = 3u;
	for (;;)
	{
		if (a1 != a0 && io_read8(a0 + 0x31u) == 0u)
		{
			carry = 0u;
			if (io_read8(a0 + 0x35u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		a1 += 0x300u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
	}
	*p_count = count;
	*p_carry = carry;
}

void func_05016C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t d7 = 0, ignored = 0;
	uint16_t t1 = 0;

	if (unk_10611E != 0u)
		func_050B8E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a0, p_a2, &ignored, p_a4, p_a5, p_a6, &carry);
		func_0558DE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a5, p_a6);
		func_055278(*p_d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a4, p_a5, &carry);
		carry = 0u;
		if ((int16_t)io_read16(a0 + 0x50u) >= 0)
		{
			if ((io_read8(a0 + 0x36u) & 0x20u) != 0u)
			{
				io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xDFFFu);
				io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
				io_write16(a0 + 0x78u, 0u);
				io_write8(a0 + 0x31u, 3u);
				carry = 0u;
				io_write8(a0 + 0x6Cu, 1u);
			}
			else
			{
				d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0xF0u);
				d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 0xB8u);
				t1 = io_read16(a0 + 0x50u);
				carry = (uint16_t)d7 < t1;
				if ((uint16_t)d7 <= t1)
				{
					io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xDFFFu);
					io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
					io_write16(a0 + 0x78u, 0u);
					io_write8(a0 + 0x31u, 3u);
					carry = 0u;
					io_write8(a0 + 0x6Cu, 1u);
				}
			}
		}
	}
	*p_d7 = d7;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_0501C4(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0xB0u, 8u);
	func_0501E6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
	{
		io_write8(a0 + 0x13u, 0u);
		carry = 0u;
		io_write8(a0 + 0x24u, 0u);
	}
	*p_a0 = a0;
	*p_carry = carry;
}

void func_0501E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	io_write16(a0 + 0xAEu, 0xFFDFu);
	func_0501EC(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0501EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_d0 = 1u;
	func_0554D4(a0, p_d0, &ignored, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	if (io_read8(a0 + 0x2Cu) == 0u)
		func_05022E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6);
	else
	{
		*p_d0 = 0x6E0000u;
		func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6, &carry);
	}
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x15u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	io_write8(a0 + 0x12u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05022E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;

	if (io_read8(a0 + 0x20u) == 2u)
	{
		d0 = 0x890097u;
		func_055532(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6, &carry);
	}
	else if (io_read8(a0 + 0x20u) >= 2u)
	{
		d0 = (d0 & ~0xFFFFu) | 0x97u;
		if (unk_104300 == 4u && io_read8(a0 + 0xCDu) != 0u)
			d0 = (d0 & ~0xFFFFu) | 0x6Cu;
		func_05552E(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6);
	}
	else
	{
		d0 = 3u;
		func_05552E(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05026A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint8_t d7_2 = 0;
	uint32_t a1 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0, t4 = 0, t5 = 0;
	uint16_t t2 = 0, t3 = 0;

	if (unk_104300 == 5u || (unk_104302 & 0x80u) == 0u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		if ((uint16_t)d0 >= 0x120u)
		{
			*p_d0 = d0;
			func_0502C0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
			*p_a0 = a0;
			*p_carry = carry;
			return;
		}
		if ((unk_104302 & 0x80u) == 0u && (io_read8(a0 + 0x22u) & 0x80u) == 0u && io_read8(a0 + 0x31u) != 5u && io_read8(a0 + 0xFAu) == 0u)
		{
			d0 = io_read32(a0 + 0x50u) - 0x630000u;
			if (d0 >= 0x1350000u)
			{
				*p_d0 = d0;
				func_0502C0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
				*p_a0 = a0;
				*p_carry = carry;
				return;
			}
		}
	}
	if (unk_10611E != 0u)
	{
		*p_d0 = d0;
		*p_a0 = a0;
		func_050B8E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		*p_carry = carry;
		return;
	}
	if (io_read8(a0 + 0x2Eu) != 0u && mem_read8(io_read32(a0 + 0xC4u) + 0x31u) >= 4u)
	{
		io_write16(a0 + 0xC6u, 0u);
		io_write16(a0 + 0xC4u, 0u);
		io_write8(a0 + 0x2Cu, 0u);
		io_write8(a0 + 0x2Eu, 0u);
		io_write8(a0 + 0x75u, 0u);
		io_write8(a0 + 0x13u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xECFFu);
		if (unk_104162 == 0u && io_read8(a0 + 0x6Cu) != 0u && (io_read8(a0 + 0x60u) & 0x80u) != 0u)
		{
			io_write8(a0 + 0x60u, 0xC0u);
			io_write8(a0 + 0x35u, 0u);
			func_01CCD6(a0);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			if (io_read8(a0 + 0x17u) != 0xFFu)
				io_write8(a0 + 0x17u, 0u);
			t1 = io_read8(a0 + 0xAu);
			carry = t1 < 0xFFu;
			if (t1 == 0xFFu)
			{
				*p_d0 = d0;
				*p_a0 = a0;
				*p_carry = carry;
				return;
			}
			carry = 0u;
			io_write8(a0 + 0xAu, 0u);
			*p_d0 = d0;
			*p_a0 = a0;
			*p_carry = carry;
			return;
		}
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		*p_d1 = (*p_d1 & ~0xFFFFu) | (uint16_t)d0;
		t2 = *p_d1 & 0xE804u;
		*p_d1 = (*p_d1 & ~0xFFFFu) | t2;
		if (t2 == 0u)
		{
			if ((d0 & 1u) == 0u)
			{
				t3 = d0 & 0x402u;
				d0 = (d0 & ~0xFFFFu) | t3;
				if (t3 != 0u)
					func_055A2E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			}
			else
			{
				func_0554CC(a0, p_d2, p_d4, p_d6, p_a6);
				d0 = 0x7D007Au;
				func_055532(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
				io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 8u);
				io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
			}
			io_write8(a0 + 0x12u, 0u);
		}
	}
	if (io_read8(a0 + 0xFu) == 0u && (io_read8(a0 + 0x60u) & 1u) == 0u)
	{
		func_0510DA(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xDFFFu);
		t4 = io_read8(a0 + 0x31u);
		carry = t4 < 4u;
		if (t4 == 4u)
		{
			*p_d0 = d0;
			*p_a0 = a0;
			*p_carry = carry;
			return;
		}
		func_051A0E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		func_051B7E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		if (io_read8(a0 + 0x31u) == 5u)
		{
			*p_d0 = d0;
			*p_a0 = a0;
			func_050DCC(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			*p_carry = carry;
			return;
		}
		*p_d1 = func_0556A2(*p_d1, a0);
		func_051F54(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a5, p_a6);
		func_054AD2(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a5, p_a6);
		func_053E62(d0, *p_a5, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a6);
		func_0558DE(a0, &d0_2, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		func_055278(d0_2, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		*p_d0 = d0;
		func_0503A6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
		*p_a0 = a0;
		*p_carry = carry;
		return;
	}
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & ~1u);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x6Fu);
	d0 = d0 & ~0xF0u;
	t5 = d0;
	d0 = (d0 & ~0xFFu) | (uint8_t)(t5 - 0xBu);
	if (t5 >= 0xBu)
	{
		func_051E68(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
		func_0510DA(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xDFFFu);
		t4 = io_read8(a0 + 0x31u);
		carry = t4 < 4u;
		if (t4 != 4u)
		{
			func_051A0E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
			func_051B7E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
			if (io_read8(a0 + 0x31u) == 5u)
				func_050DCC(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			else
			{
				*p_d1 = func_0556A2(*p_d1, a0);
				func_051F54(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a5, p_a6);
				func_054AD2(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a5, p_a6);
				func_053E62(d0, *p_a5, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a6);
				func_0558DE(a0, &d0_2, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
				func_055278(d0_2, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
				func_0503A6(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, &carry);
			}
		}
		*p_d0 = d0;
		*p_a0 = a0;
		*p_carry = carry;
		return;
	}
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x6Fu);
	d0 = d0 & ~0xF0u;
	if ((uint8_t)d0 == 0xAu)
	{
		carry = 0u;
		io_write8(a0 + 0x6Fu, 0u);
		*p_d0 = d0;
		*p_a0 = a0;
		*p_carry = carry;
		return;
	}
	if (io_read8(a0 + 0x2Cu) == 4u)
	{
		io_write8(a0 + 6u, io_read8(a0 + 0xE4u));
		io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & ~8u);
		io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) & ~8u);
		io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) & ~8u);
		io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) & ~8u);
		io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) & ~8u);
	}
	io_write8(a0 + 0x2Cu, 0u);
	mem_write16(io_read32(a0 + 0xE6u) + 0x12u, io_read16(a0 + 0x22u));
	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
	{
		a1 = code_table_05077c_ADDRESS;
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x6Cu, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x6Fu);
		*p_d1 = (*p_d1 & ~0xFFu) | (uint8_t)d0;
		*p_d0 = d0;
		*p_a0 = a0;
		func_054B5A(a1, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		*p_carry = carry;
		return;
	}
	func_053D2A(a0, &d0, &carry);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x2Eu);
	if ((d0 & 0x7Fu) != 0u)
	{
		a1 = io_read32(a0 + 0xC4u);
		mem_write8(a1 + 0x31u, 3u);
		d0 = (d0 & ~0xFFu) | 0x40u;
		*p_d1 = (*p_d1 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		*p_d2 = (*p_d2 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		*p_d2 = (*p_d2 & ~0xFFFFu) | (uint16_t)(*p_d2 + 0x10u);
		mem_write16(a1 + 0x50u, *p_d1);
		mem_write16(a1 + 0x54u, *p_d2);
		mem_write8(a1 + 0x26u, d0);
		mem_write16(a1 + 0x7Eu, 0xFFC0u);
		mem_write16(a1 + 0x7Au, 0u);
		mem_write16(a1 + 0x78u, 0u);
		mem_write16(a1 + 0x7Cu, 0u);
		io_write8(a0 + 0x2Eu, 0u);
	}
	if (io_read8(a0 + 0xFu) == 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
		a1 = code_table_05073c_ADDRESS;
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x6Cu, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x6Fu);
		*p_d1 = (*p_d1 & ~0xFFu) | (uint8_t)d0;
		*p_d0 = d0;
		*p_a0 = a0;
		func_054B5A(a1, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		*p_carry = carry;
		return;
	}
	if (io_read8(a0 + 0xFu) == 1u)
	{
		d7_2 = 7u;
		func_00B18C(d7_2, *p_a6);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		func_050AD8(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored_3, &ignored_4, &ignored_5, p_a6);
		*p_d0 = d0;
		*p_a0 = a0;
		func_050D5E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
		*p_carry = carry;
		return;
	}
	io_write16(a0 + 0x78u, 0x600u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d0_2 = 0xAu;
	func_055216(a0, &d0_2, p_d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d0 = 9u;
	func_05524C(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_4, p_a5, p_a6, &carry);
	carry = func_054C78(a0);
	io_write8(a0 + 0x35u, 0x38u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 2u);
	io_write8(a0 + 0x6Cu, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0xFu, 0u);
	io_write8(a0 + 0xBu, 0u);
	io_write8(a0 + 6u, 0x40u);
	*p_d0 = d0;
	*p_a0 = a0;
	func_050DCC(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0502C0(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint8_t d7_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x31u) < 4u)
	{
		d7_2 = 7u;
		*p_a6 = func_00B18C(d7_2, *p_a6);
		*p_count = 0x153u;
		func_0554D4(a0, p_count, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
		func_055526(a0, &ignored_5, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
		io_write8(a0 + 0x31u, 4u);
		io_write8(a0 + 0x35u, 0x12u);
		io_write8(a0 + 0x34u, 0x3Cu);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		func_059EA2(a0, p_count, &carry);
	}
	else if (io_read8(a0 + 0x31u) != 4u)
		func_056698(a0, p_count, p_d7, p_a6, &carry);
	else
	{
		t1 = io_read8(a0 + 0x35u);
		carry = t1 < 0x12u;
		if (t1 != 0x12u)
			func_056698(a0, p_count, p_d7, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_0503A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;
	uint32_t d1 = 0, d6 = 0, d7 = 0, ignored = 0;
	uint32_t t1 = 0;

	io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) & 0x3Fu);
	io_write32(a0 + 0x5Cu, io_read32(a0 + 0x50u));
	io_write32(a0 + 0xD0u, io_read32(a0 + 0x54u));
	func_050532(a0, &ignored, p_a5);
	func_050508(a0, &ignored, &d1, p_d2);
	if (((io_read8(a0 + 0x23u) & 0x40u) != 0u && ((int16_t)io_read16(a0 + 0x78u) < 0 || io_read16(a0 + 0x78u) == 0u)) || io_read8(a0 + 0x31u) < 2u || io_read8(a0 + 0x2Cu) == 4u)
	{
		io_write32(a0 + 0x50u, d1);
		io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
		io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
		func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
		*p_d1 = d1;
		*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
		*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
		*p_carry = carry;
		return;
	}
	d0 = io_read16(a0 + 0x22u);
	if ((int32_t)d1 <= 0x1700000)
	{
		if ((unk_104302 & 0x80u) != 0u)
		{
			t1 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8);
			io_write16(a0 + 0x56u, t1);
			io_write16(a0 + 0x54u, t1 >> 16);
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x80u);
			io_write32(a0 + 0x50u, d1);
			io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
			io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
			func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
			*p_d1 = d1;
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((unk_105852 == 0u || (int16_t)io_read16(a0 + 0x78u) < 0) && (int32_t)d1 < 0x900000)
		{
			if ((d0 & 0x402u) == 0u)
			{
				func_0504B2(a0, p_d4, p_d5, &carry);
				if (carry == 0u)
				{
					d1 = *p_d2;
					io_write32(a0 + 0x50u, d1);
					io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
					io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
					func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
					*p_d1 = d1;
					*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
					*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
					*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
					*p_carry = carry;
					return;
				}
			}
			else
				func_0504B2(a0, p_d4, p_d5, &carry);
			if ((int16_t)io_read16(a0 + 0x78u) >= 0)
			{
				io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x80u);
				io_write32(a0 + 0x50u, d1);
				io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
				io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
				func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
				*p_d1 = d1;
				*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
				*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			if (*p_d2 < 0x900000u)
			{
				d1 = *p_d2;
				io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x80u);
				io_write32(a0 + 0x50u, d1);
				io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
				io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
				func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
				*p_d1 = d1;
				*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
				*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
				*p_carry = carry;
				return;
			}
			d1 = 0x900000u;
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x80u);
			io_write32(a0 + 0x50u, d1);
			io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
			io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
			func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
			*p_d1 = d1;
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		if ((d0 & 0x402u) == 0u)
		{
			func_0504B2(a0, p_d4, p_d5, &carry);
			if (carry == 0u)
				d1 = *p_d2;
		}
		else
			func_0504B2(a0, p_d4, p_d5, &carry);
	}
	else
	{
		if ((d0 & 0x402u) != 0u)
		{
			func_0504B2(a0, p_d4, p_d5, &carry);
			if ((int16_t)io_read16(a0 + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x40u);
			io_write32(a0 + 0x50u, d1);
			io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
			io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
			func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
			*p_d1 = d1;
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
			*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
			*p_carry = carry;
			return;
		}
		func_0504B2(a0, p_d4, p_d5, &carry);
		if (carry)
		{
			if ((int16_t)io_read16(a0 + 0x78u) >= 0)
				d1 = 0x1700000u;
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x40u);
		}
		else
			d1 = *p_d2;
	}
	io_write32(a0 + 0x50u, d1);
	io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
	io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
	func_050E2C(a0, p_d0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, &carry);
	*p_d1 = d1;
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_0504B2(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d5 = 0;

	*p_d4 = (uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8;
	d5 = io_read32(a0 + 0x54u) + *p_d4;
	if ((unk_106118 & 8u) == 0u || (int16_t)io_read16(a0 + 0x7Cu) < 0 || io_read16(a0 + 0x7Cu) == 0u || (io_read8(a0 + 0x22u) & 8u) != 0u)
	{
		carry = 0u;
		io_write32(a0 + 0x54u, d5);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else if ((io_read8(a0 + 0x23u) & 2u) != 0u)
	{
		if (d5 >= 0xD90000u)
		{
			io_write16(a0 + 0x7Cu, 0u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		}
		else
		{
			carry = 0u;
			io_write32(a0 + 0x54u, d5);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	else if (d5 >= 0xC90000u)
	{
		io_write16(a0 + 0x7Cu, 0u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		carry = 0u;
		io_write32(a0 + 0x54u, d5);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_d5 = d5;
	*p_carry = carry;
}

void func_050508(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2)
{
	uint8_t d1 = 0, d2 = 0;
	uint32_t d0 = 0, d1_2 = 0;

	d0 = 0u;
	d1 = io_read8(a0 + 0x37u);
	d2 = 0x10u;
	if ((int16_t)io_read16(a0 + 0x78u) < 0)
		d2 = 0x20u;
	if ((d1 & d2) == 0u)
		d0 = (uint32_t)(int16_t)io_read16(a0 + 0x78u) << 8;
	d1_2 = io_read32(a0 + 0x50u);
	*p_d2 = d1_2;
	d1_2 += d0;
	*p_d0 = d0;
	*p_d1 = d1_2;
}

void func_050532(uint32_t a0, uint32_t *p_d0, uint32_t *p_a5)
{
	uint32_t t1 = 0;

	if ((io_read8(a0 + 0x23u) & 0x40u) == 0u)
		return;
	*p_a5 = io_read32(a0 + 0xDCu);
	*p_d0 = (uint32_t)(int16_t)mem_read16(*p_a5 + 0x78u) << 8;
	t1 = io_read32(a0 + 0x50u) + *p_d0;
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
}

void func_05054C(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_a2)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d1 = *p_d1;
	uint16_t d4 = (uint16_t)*p_d4;
	uint32_t a2 = *p_a2;

	if (io_read8(a1 + 0x74u) != 0u)
	{
		d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0xECu);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 5u);
		if ((uint16_t)d1 < 6u)
		{
			a2 = offset_pairs_0505ca_ADDRESS;
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 2);
			a2 += (int16_t)d1;
			d0 = DATA16(a2);
			a2 += 2u;
			d4 = DATA16(a2);
			a2 += 2u;
			if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
				d0 = (uint16_t)(0u - d0);
			d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0xCu);
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d0);
			io_write16(a1 + 0xCu, d1);
			d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 8u);
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d4);
			io_write16(a1 + 8u, d1);
		}
		else
		{
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 0xC5u);
			if ((uint16_t)d1 < 0xBu)
			{
				a2 = 0x505E2u;
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 2);
				a2 += (int16_t)d1;
				d0 = DATA16(a2);
				a2 += 2u;
				d4 = DATA16(a2);
				a2 += 2u;
				if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
					d0 = (uint16_t)(0u - d0);
				d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0xCu);
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d0);
				io_write16(a1 + 0xCu, d1);
				d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 8u);
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d4);
				io_write16(a1 + 8u, d1);
			}
			else
			{
				d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 0x54u);
				if ((uint16_t)d1 >= 8u)
				{
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 0xEu);
					if ((uint16_t)d1 < 0xBu)
					{
						a2 = 0x505E2u;
						d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 2);
						a2 += (int16_t)d1;
						d0 = DATA16(a2);
						a2 += 2u;
						d4 = DATA16(a2);
						a2 += 2u;
						if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
							d0 = (uint16_t)(0u - d0);
						d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0xCu);
						d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d0);
						io_write16(a1 + 0xCu, d1);
						d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 8u);
						d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d4);
						io_write16(a1 + 8u, d1);
					}
					else
					{
						d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 0x32u);
						if ((uint16_t)d1 < 2u)
						{
							d1 = 0u;
							a2 = 0x505E2u;
							d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 2);
							a2 += (int16_t)d1;
							d0 = DATA16(a2);
							a2 += 2u;
							d4 = DATA16(a2);
							a2 += 2u;
							if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
								d0 = (uint16_t)(0u - d0);
							d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0xCu);
							d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d0);
							io_write16(a1 + 0xCu, d1);
							d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 8u);
							d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d4);
							io_write16(a1 + 8u, d1);
						}
					}
				}
				else
				{
					a2 = 0x505EEu;
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 2);
					a2 += (int16_t)d1;
					d0 = DATA16(a2);
					a2 += 2u;
					d4 = DATA16(a2);
					a2 += 2u;
					if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
						d0 = (uint16_t)(0u - d0);
					d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 0xCu);
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d0);
					io_write16(a1 + 0xCu, d1);
					d1 = (d1 & ~0xFFFFu) | io_read16(a1 + 8u);
					d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + d4);
					io_write16(a1 + 8u, d1);
				}
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = d1;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_a2 = a2;
}

void func_050852(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint16_t d0 = 0;
	uint32_t count = 0, d1_2 = 0, d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = 0x500u;
	d2 = 0x10u;
	if ((d1 & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0xBu, d2);
	io_write8(a0 + 0x35u, 8u);
	count = 0x41u;
	func_0554D4(a0, &count, &d1_2, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, &d1_2, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Cu, 0x600u);
	io_write16(a0 + 0x7Eu, 0xFF80u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x30u);
	d7 = 7u;
	*p_a6 = func_00B18C(d7, *p_a6);
	*p_d1 = d1_2;
	*p_d2 = d2;
	*p_a0 = a0;
	func_050D5E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0508A2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint16_t d0 = 0;
	uint32_t d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d0 = 0x100u;
	d2 = 0x10u;
	if ((*p_d1 & 0x80u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d2 = 0u;
	}
	io_write16(a0 + 0xB2u, d0);
	io_write8(a0 + 0xBu, d2);
	if ((io_read8(a0 + 0x36u) & 4u) == 0u)
	{
		io_write8(a0 + 0x35u, 0u);
		*p_d0 = 6u;
	}
	else
	{
		io_write8(a0 + 0x35u, 5u);
		*p_d0 = 7u;
	}
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
	d7 = 7u;
	*p_a6 = func_00B18C(d7, *p_a6);
	*p_d2 = d2;
	*p_a0 = a0;
	func_050974(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0508EE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x35u, 0x11u);
	func_01CCD6(a0);
	if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
	{
		func_056968(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
		func_050974(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	else
	{
		func_055A2E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB3FDu);
		io_write16(a0 + 0x7Eu, 0x40u);
		carry = func_054C78(a0);
		func_050974(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050924(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if ((io_read16(a0 + 0x22u) & 0x402u) != 0u)
		func_050852(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		io_write16(a0 + 0x32u, 0x168u);
		io_write8(a0 + 3u, io_read8(a0 + 3u) | 8u);
		io_write8(a0 + 6u, 2u);
		io_write8(a0 + 0x35u, 7u);
		func_053D2A(a0, &ignored, &carry);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x1Cu);
		io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x1Cu);
		count = 0x13u;
		func_0554D4(a0, &count, p_d1, p_d2, &ignored_2, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		*p_d0 = 0x23u;
		func_05524C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_3, &ignored_7, &ignored_4, &ignored_5, p_a6, &carry);
		d7 = 7u;
		*p_a6 = func_00B18C(d7, *p_a6);
		func_050974(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050974(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x30u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	*p_a0 = a0;
	func_050D5E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_050986(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (unk_104300 != 7u)
	{
		if (unk_104162 == 0u && io_read8(a0 + 0x31u) == 3u)
		{
			*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t1 = *p_d0 & 0x402u;
			*p_d0 = (*p_d0 & ~0xFFFFu) | t1;
			if (t1 == 0u && (io_read8(a0 + 0x60u) & 0x80u) != 0u)
			{
				mem_write16(io_read32(a0 + 0xE6u) + 0x12u, io_read16(a0 + 0x22u));
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
				io_write8(a0 + 0x60u, 0u);
				io_write8(a0 + 0x6Cu, 0u);
				io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
				io_write8(a0 + 0xD4u, 1u);
				*p_a0 = a0;
				func_0509DE(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored_4, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
				return;
			}
		}
		return;
	}
	if (io_read8(a0 + 0x31u) != 3u || io_read8(a0 + 0x24u) != 0u || io_read8(a0 + 0x2Cu) == 4u)
	{
		return;
	}
	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	t2 = *p_d0 & 0x8606u;
	*p_d0 = (*p_d0 & ~0xFFFFu) | t2;
	if (t2 != 0u)
	{
		return;
	}
	io_write32(a0 + 0xDCu, *p_a5);
	io_write8(*p_a5 + 0x60u, io_read8(*p_a5 + 0x60u) & 0xCFu);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xA67Au);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
	io_write8(a0 + 6u, 0x20u);
	io_write8(*p_a5 + 0x31u, 2u);
	io_write8(a0 + 0x35u, 0u);
	func_053D2A(a0, &ignored, &carry);
	io_write8(a0 + 0xE4u, io_read8(a0 + 6u));
	func_053D3E(a0, &ignored, &ignored_2, &ignored_3, &carry);
	func_053D78(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_4, p_a2, p_a3, p_a5, p_a6, &carry);
	io_write8(a0 + 0x2Cu, 4u);
	io_write8(a0 + 0x75u, 0xCu);
	io_write8(a0 + 0xF5u, 0u);
	io_write8(a0 + 0xF3u, io_read8(a0 + 0xCCu));
	func_01CCD6(a0);
}

void func_0509DE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint32_t a0_2 = 0, a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	func_05992E(a0);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	io_write8(a0 + 0x3Bu, 1u);
	io_write8(a0 + 0x35u, 0xCu);
	io_write16(a0 + 0x1ECu, io_read16(a0 + 0xECu));
	if ((io_read16(a0 + 0x22u) & 0x402u) != 0u)
	{
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		count = 0x126u;
		func_0554D4(a0, &count, p_d1, &ignored_7, &ignored, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, &ignored_6);
		func_055526(a0, p_d0, p_d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, &ignored_6, &carry);
	}
	else
		func_0567F6(a0, p_d0, p_d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	a1 = a0 + 0x100u;
	io_write8(a1 + 0x3Bu, 3u);
	io_write16(a1 + 0x22u, io_read16(a0 + 0x22u));
	io_write8(a1 + 0x35u, 0xEu);
	io_write16(a1 + 2u, io_read16(a0 + 2u));
	io_write8(a1 + 6u, io_read8(a0 + 6u));
	io_write16(a1 + 0x10u, io_read16(a0 + 0x10u));
	io_write16(a1 + 0x14u, io_read16(a0 + 0x14u));
	io_write8(a1 + 0x38u, io_read8(a0 + 0x38u));
	io_write32(a1 + 0x4Cu, io_read32(a0 + 0x4Cu));
	io_write32(a1 + 0xA4u, io_read32(a0 + 0xA4u));
	io_write32(a1 + 0x1Cu, io_read32(a0 + 0x1Cu));
	io_write8(a1 + 0x20u, io_read8(a0 + 0x20u));
	*p_d2 = func_050BDC(*p_d0, *p_d1, *p_d2, a0, a1);
	io_write16(a1 + 0xE0u, io_read16(a0 + 0xE0u) - 0x10u);
	io_write16(a1 + 0x78u, 0x180u);
	io_write16(a1 + 0x7Au, 0u);
	io_write16(a1 + 0x7Cu, 0x300u);
	io_write16(a1 + 0x7Eu, 0xFFC0u);
	stack = a0;
	a0_2 = a1;
	*p_d0 = 0x3Cu;
	func_055216(a0_2, p_d0, p_d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0_2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
	a0_2 = stack;
	d7 = 7u;
	*p_a6 = func_00B18C(d7, *p_a6);
	*p_a0 = a0_2;
	func_050D5E(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_050AD8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint16_t d0 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x30u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x6Cu, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 8u);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) | 8u);
	io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) | 8u);
	io_write8(a0 + 0x183u, io_read8(a0 + 0x183u) | 8u);
	io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) | 8u);
	io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) | 8u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	io_write8(a0 + 0x186u, 0x40u);
	io_write8(a0 + 0x206u, 0x40u);
	io_write8(a0 + 0x286u, 0x40u);
	d0 = 0x200u;
	d1 = (d1 & ~0xFFFFu) | 0xFFF0u;
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(0u - d1);
	}
	io_write16(a0 + 0x78u, d0);
	io_write16(a0 + 0x7Au, d1);
	io_write8(a0 + 0x35u, 0x10u);
	*p_d0 = 0x5Fu;
	func_056862(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, &ignored, p_a2, p_a3, p_a5, p_a6);
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

uint32_t func_050B5E(uint32_t a0)
{
	uint32_t a6 = 0, d1 = 0, ignored = 0;

	d1 = io_read16(a0 + 0x32u);
	func_050B68(a0, &ignored, &d1, &a6);
	return a6;
}

void func_050B64(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6)
{
	uint32_t d1 = 0;

	d1 = 0x40u;
	func_050B68(a0, p_d0, &d1, p_a6);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_050B68(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a6)
{
	uint16_t d1 = (uint16_t)*p_d1;
	uint16_t d1_2 = 0;
	uint32_t d0 = 0;

	*p_a6 = scale_table_ADDRESS;
	d1_2 = TABLE16(scale_table, (uint32_t)(int16_t)((uint32_t)d1 << 1));
	io_write16(a0 + 0x94u, d1_2);
	io_write16(a0 + 0x90u, d1_2);
	d0 = 0x800u;
	d0 = d1_2 == 0u ? d0 : m68k_divs(d0, d1_2);
	if (d1_2 == 0u)
		func_001ED4();
	io_write16(a0 + 0xDAu, d0);
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1_2;
}

void func_050B8E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x6Cu, 0u);
	io_write8(a0 + 0x31u, 5u);
	io_write8(a0 + 0x35u, 0xDu);
	if ((io_read16(a0 + 0x22u) & 0x402u) != 0u)
	{
		d0 = 0x12D00CBu;
		if (io_read16(a0 + 0x7Cu) == 0u)
			d0 += 0x10001u;
		func_0554D8(a0, &d0, &ignored, p_d2, p_d4, p_d6, p_a6);
		d0 = 0x1120101u;
		func_055532(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_2, &ignored_3, p_a5, p_a6, &carry);
	}
	else
		func_056F7C(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
	*p_d0 = d0;
	*p_a0 = a0;
	func_050DCC(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

uint32_t func_050BDC(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t a1)
{
	uint32_t a2 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	a2 = data_050c40_ADDRESS;
	d2 = (d2 & ~0xFFFFu) | io_read16(a1 + 0xECu);
	d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 - 0xCAu);
	if ((uint16_t)d2 < 0xBu)
	{
		d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 2);
		a2 += (int16_t)d2;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + DATA16(a2));
		d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + DATA16(a2 + 2u));
		io_write16(a1 + 0x50u, d0);
		io_write16(a1 + 0x54u, d1);
		io_write32(a1 + 0x5Cu, d0);
		io_write32(a1 + 0xD0u, d1);
	}
	else
	{
		a2 = data_050c4c_ADDRESS;
		d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 - 0x54u);
		if ((uint16_t)d2 < 8u)
		{
			d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 2);
			a2 += (int16_t)d2;
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + DATA16(a2));
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + DATA16(a2 + 2u));
			io_write16(a1 + 0x50u, d0);
			io_write16(a1 + 0x54u, d1);
			io_write32(a1 + 0x5Cu, d0);
			io_write32(a1 + 0xD0u, d1);
			return d2;
		}
		a2 = data_050c40_ADDRESS;
		d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 - 0xEu);
		if ((uint16_t)d2 < 0xBu)
		{
			d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 2);
			a2 += (int16_t)d2;
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + DATA16(a2));
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + DATA16(a2 + 2u));
			io_write16(a1 + 0x50u, d0);
			io_write16(a1 + 0x54u, d1);
			io_write32(a1 + 0x5Cu, d0);
			io_write32(a1 + 0xD0u, d1);
			return d2;
		}
		d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 - 0x32u);
		if ((uint16_t)d2 < 2u)
		{
			d2 = 0u;
			d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 2);
			a2 += (int16_t)d2;
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + DATA16(a2));
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 + DATA16(a2 + 2u));
			io_write16(a1 + 0x50u, d0);
			io_write16(a1 + 0x54u, d1);
			io_write32(a1 + 0x5Cu, d0);
			io_write32(a1 + 0xD0u, d1);
			return d2;
		}
	}
	return d2;
}

void func_050C6C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	carry = 0u;
	if ((int8_t)io_read8(a0 + 0xCDu) >= 0)
	{
		func_0510DA(p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored, p_a4, p_a5, p_a6, &carry);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
		func_053EAE(*p_d0, a0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		func_0558DE(a0, &d0_2, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		func_05844A((uint16_t)*p_d7, *p_a2, *p_a5, &d0_2, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a6);
		func_055278(d0_2, d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
		io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) & 0x3Fu);
		io_write32(a0 + 0x5Cu, io_read32(a0 + 0x50u));
		io_write32(a0 + 0xD0u, io_read32(a0 + 0x54u));
		func_050532(a0, &ignored_2, p_a5);
		func_050508(a0, &ignored_2, &d1, &d2_2);
		if ((int32_t)d1 <= 0x1700000)
		{
			if ((int32_t)d1 < 0x900000)
			{
				if ((int16_t)io_read16(a0 + 0x78u) < 0)
					d1 = d2_2;
				io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x80u);
			}
		}
		else
		{
			if ((int16_t)io_read16(a0 + 0x78u) >= 0)
				d1 = d2_2;
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) | 0x40u);
		}
		io_write32(a0 + 0x50u, d1);
		t1 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8);
		io_write16(a0 + 0x56u, t1);
		io_write16(a0 + 0x54u, t1 >> 16);
		io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
		io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
		func_050E2C(a0, p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, &carry);
	}
	*p_d1 = d1;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050CFE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d7 = *p_d7;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;

	if (unk_104300 == 4u && io_read8(a0 + 0x35u) != 1u)
	{
		d7 = (d7 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 - 0x21u);
		if ((int16_t)d7 <= 8 && io_read8(a0 + 0x35u) != 0x10u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x2Bu);
			if ((uint16_t)d0 >= 3u)
				func_050AD8(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a5, p_a6);
		}
	}
	func_050D84(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x3Bu);
	carry = (uint8_t)d0 < 5u;
	if ((uint8_t)d0 < 5u)
	{
		d0 = (uint8_t)(d0 + 1u) * 0x80u;
		a0 += (int16_t)d0;
		carry = 0u;
		if (io_read8(a0 + 2u) != 0u)
			func_050D84(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d7 = d7;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050D5E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;

	func_050D96(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x3Bu);
	carry = (uint8_t)d0 < 5u;
	if ((uint8_t)d0 < 5u)
	{
		d0 = (uint8_t)(d0 + 1u) * 0x80u;
		a0 += (int16_t)d0;
		carry = 0u;
		if (io_read8(a0 + 2u) != 0u)
			func_050D96(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050D84(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	func_05654A(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a5, p_a6);
	carry = 0u;
	if (io_read8(*p_a0 + 2u) != 0u)
		func_050D96(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_050D96(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint8_t d2 = (uint8_t)*p_d2;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0;

	func_055278(d0, *p_d1, d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	if (io_read8(a0 + 0x35u) == 9u)
		func_050B64(a0, &ignored, &ignored_2, p_a6);
	else if (io_read8(a0 + 0x35u) == 0xAu)
		*p_a6 = func_050B5E(a0);
	func_050EB0(a0, &d0_2, p_d1, &d2_2, p_d7);
	func_050532(a0, &d0_2, p_a5);
	d0_2 = (d0_2 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	if ((uint16_t)d0_2 >= 0x120u)
		func_0502C0(a0, &d0_2, p_d1, &d2_2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	else
		func_050E20(a0, &d0_2, p_d1, &d2_2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, &carry);
	*p_d0 = d0_2;
	*p_d2 = d2_2;
	*p_carry = carry;
}

void func_050DCC(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;

	func_050DF0(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x3Bu);
	carry = (uint8_t)d0 < 5u;
	if ((uint8_t)d0 < 5u)
	{
		d0 = (uint8_t)(d0 + 1u) * 0x80u;
		a0 += (int16_t)d0;
		carry = 0u;
		if (io_read8(a0 + 2u) != 0u)
			func_050DF0(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050DF0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, d7_2 = 0, ignored = 0;
	uint8_t t1 = 0;

	func_0569DA(d7, *p_a2, *p_a5, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a6);
	func_055278(d0, *p_d1, *p_d2, a0, p_d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, p_a6);
	func_050EB0(a0, &d0_2, p_d1, &ignored, &d7_2);
	if ((io_read8(a0 + 0x60u) & 1u) == 0u)
		func_050E20(a0, &d0_2, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7_2, p_a2, p_a4, &carry);
	else
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & ~1u);
		d0_2 |= io_read8(a0 + 0x6Fu);
		d0_2 = d0_2 & ~0xF0u;
		t1 = d0_2;
		d0_2 = (d0_2 & ~0xFFu) | (uint8_t)(t1 - 0xBu);
		if (t1 < 0xBu)
			func_050E20(a0, &d0_2, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7_2, p_a2, p_a4, &carry);
		else
		{
			func_051E68(a0, &d0_2, p_d1, &ignored, p_d3, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6);
			func_050E20(a0, &d0_2, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7_2, p_a2, p_a4, &carry);
		}
	}
	*p_d0 = d0_2;
	*p_d7 = d7_2;
	*p_a0 = a0;
	*p_carry = carry;
}

void func_050E20(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint32_t d4 = 0, d5 = 0, d6 = 0, d7 = 0;

	io_write32(a0 + 0xB8u, io_read32(a0 + 0x50u));
	io_write32(a0 + 0xBCu, io_read32(a0 + 0x54u));
	func_050E2C(a0, p_d0, p_d1, p_d2, &d3, &d4, &d5, &d6, &d7, p_a2, p_a4, &carry);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_050E2C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint8_t d3 = (uint8_t)*p_d3;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0, d0 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	func_05583E(a0, &d0, &d4, &d5, &d6, &d7, p_a4);
	a1 = a0;
	count = io_read8(a0 + 0x3Bu);
	do
	{
		if (io_read8(a1 + 0x1Au) == 0u && io_read8(a1 + 2u) != 0u)
		{
			if ((io_read8(a1 + 3u) & 8u) == 0u)
				io_write8(a1 + 6u, io_read8(a0 + 6u));
			io_write8(a1, io_read8(a1) & 0xCFu);
			d1 = (d1 & ~0xFFu) | io_read8(a1 + 0xEu);
			d3 = (uint8_t)(io_read8(a0 + 0xBu) ^ d1);
			io_write8(a1, io_read8(a1) | d3);
			func_05054C(a0, a1, &d0, &d1, &d4, p_a2);
		}
		t1 = io_read8(a1 + 0x72u);
		d1 = (d1 & ~0xFFu) | t1;
		if (t1 == 0u)
			d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
		d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
		d0 = (d0 & ~0xFFu) | io_read8(a1 + 0x19u);
		d0 = d0 & ~0xE0u;
		d0 = d0 | (uint8_t)d1;
		io_write8(a1 + 0x19u, d0);
		t2 = count - 1u;
		count = t2;
		a1 += 0x80u;
	} while (t2 != 0xFFFFu);
	carry = 0u;
	if (io_read8(a0 + 0x2Eu) != 0u && (int8_t)io_read8(a0 + 0x2Eu) >= 0)
	{
		a1 = io_read32(a0 + 0xC4u);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		mem_write16(a1 + 0x50u, d0);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x20u);
		carry = 0u;
		mem_write16(a1 + 0x54u, d0);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_count = count;
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_050EB0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d7)
{
	uint32_t t1 = 0;

	io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + io_read16(a0 + 0x7Au));
	func_050508(a0, p_d0, p_d1, p_d2);
	io_write32(a0 + 0x50u, *p_d1);
	io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + io_read16(a0 + 0x7Eu));
	*p_d7 = (uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8;
	t1 = io_read32(a0 + 0x54u) + *p_d7;
	io_write16(a0 + 0x56u, t1);
	io_write16(a0 + 0x54u, t1 >> 16);
}

void func_050ED6(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t count = *p_count;
	bool L_051006 = false;
	uint32_t negative = 0;
	uint32_t a0 = 0, d2_2 = 0, d5_2 = 0, d6 = 0;
	uint16_t t1 = 0, t2 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	d6 = 0u;
	if (unk_1060AD != 0u)
		L_051006 = true;
	else
	{
		count = 3u;
		a0 = SPRITE_RAM + 0x1C80u;
		for (;;)
		{
			if (io_read8(a0 + 2u) == 0u || io_read8(a0 + 0x31u) == 4u)
			{
				a0 += 0x300u;
				t1 = count - 1u;
				count = t1;
				if (t1 == 0xFFFFu)
					break;
				continue;
			}
			d0 = io_read32(a0 + 0x50u);
			d1 = d0;
			d3 = io_read32(a0 + 0x54u);
			d4 = d3;
			d6 = func_051078(d6, a0);
			if (count != 0u)
			{
				count = (uint16_t)(count - 1u);
				a0 += 0x300u;
				do
				{
					if (io_read8(a0 + 2u) != 0u && io_read8(a0 + 0x31u) != 4u)
					{
						d2_2 = io_read32(a0 + 0x50u);
						if (d0 < d2_2)
							d0 = d2_2;
						if (d2_2 < d1)
							d1 = d2_2;
						d6 = func_051078(d6, a0);
						d5_2 = io_read32(a0 + 0x54u);
						if (d3 < d5_2)
							d3 = d5_2;
						if (d5_2 < d4)
							d4 = d5_2;
					}
					a0 += 0x300u;
					t2 = count - 1u;
					count = t2;
				} while (t2 != 0xFFFFu);
			}
			if ((int32_t)unk_1040F8 < 0)
			{
				d2_2 = 0u - (d0 - 0x1700000u);
				d0 = 0u - (d1 - 0xFC0000u);
				d1 = d2_2;
			}
			else
			{
				d0 -= 0x1040000u;
				d1 -= 0x900000u;
			}
			d5 = d1;
			*p_d2 = 0x18000u;
			func_0510B2(&d0, &d1, p_d2, &negative);
			if (negative == 0u)
				unk_106000 = d1;
			L_051006 = (uint8_t)d6 != 0u;
			if (L_051006)
				break;
			d0 = d3;
			d1 = d4;
			if ((int32_t)unk_1040FC < 0)
			{
				d0 = 0u - (d0 - 0x980000u);
				d1 = 0u - (d1 - 0x580000u);
			}
			else if (unk_1040F8 != 0u)
			{
				d1 -= 0x980000u;
				d0 = d1;
			}
			else if (unk_104300 == 5u)
			{
				d1 -= 0x580000u;
				d0 = d1;
			}
			else
			{
				d1 -= 0x380000u;
				d0 = d1;
			}
			*p_d2 = 0x20000u;
			func_0510B2(&d0, &d1, p_d2, &negative);
			L_051006 = negative;
			if (L_051006)
				break;
			unk_106002 = d1;
			L_051006 = true;
			break;
		}
	}
	if (L_051006)
	{
		if ((unk_106118 & 8u) != 0u)
		{
			d5 = d5 >> 8;
			d0 = (d0 & ~0xFFFFu) | unk_106000;
			d1 = (d1 & ~0xFFFFu) | unk_106002;
			if ((uint16_t)d1 < (uint16_t)d0)
				d1 = (d1 & ~0xFFFFu) | (uint16_t)d0;
			if ((uint16_t)d5 <= (uint16_t)d1)
				d1 = (d1 & ~0xFFFFu) | (uint16_t)d5;
			unk_106000 = d1;
			if (unk_1040FC != 0u && (unk_106118 & 0x80u) == 0u)
			{
				if (unk_104300 == 5u)
				{
					if ((int32_t)d4 > 0x580000)
						unk_106002 = d1;
				}
				else if ((int32_t)d4 > 0x380000)
					unk_106002 = d1;
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d3 = d3;
	*p_d4 = d4;
	*p_d5 = d5;
	*p_count = count;
}

void unreached_05106c(uint16_t d0, uint16_t d1)
{
	if ((uint16_t)d1 <= (uint16_t)d0)
		return;
	unk_106000 = d1;
}

uint32_t func_051078(uint32_t d6, uint32_t a0)
{
	uint16_t d5 = 0;

	d5 = io_read16(a0 + 0x22u);
	if ((d5 & 0x400u) != 0u)
		d6 = (d6 & ~0xFFu) | 1u;
	else if ((unk_106118 & 0x80u) != 0u && (io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		d5 &= 0x802u;
		if (d5 == 2u || (io_read8(a0 + 0x22u) & 0x40u) != 0u || (d5 & 0x800u) == 0u)
		{
			d6 = (d6 & ~0xFFu) | 1u;
			return d6;
		}
	}
	return d6;
}

void func_0510B2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_negative)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t negative = *p_negative;

	negative = d0 >> 31;
	if ((int32_t)d0 >= 0)
	{
		negative = d1 >> 31;
		if ((int32_t)d1 >= 0)
		{
			d0 = func_0510CA(d0, d2);
			d1 = func_0510D2(d1, d2);
			if (d0 < d1)
				d1 = d0;
			d1 = d1 >> 8;
			negative = 0u;
			d2 = 0u;
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_negative = negative;
}

uint32_t func_0510CA(uint32_t d0, uint32_t d2)
{
	uint32_t d0_2 = 0;

	if ((int32_t)d0 <= (int32_t)d2)
		return d0;
	d0_2 = d2;
	return d0_2;
}

uint32_t func_0510D2(uint32_t d1, uint32_t d2)
{
	uint32_t d1_2 = 0;

	if ((int32_t)d1 <= (int32_t)d2)
		return d1;
	d1_2 = d2;
	return d1_2;
}
