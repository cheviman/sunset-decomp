/**
 *    Name:        game_03.c
 *    Description: the game's functions, part 03 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_008CCC(uint8_t d4, uint16_t d7, uint32_t a4, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint8_t d6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = (uint16_t)d7;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, p_a5, &ignored_2);
	mem_write8(a4 + 1u, 0x10u);
	mem_write8(a4 + 3u, 0x10u);
	d6 = (uint8_t)((uint32_t)d4 << 5);
	mem_write8(a4, d6);
	mem_write8(a4 + 2u, d6);
	count = 1u;
	*p_left_caller = 1u;
	memory_sp = memory_sp + 8u;
	func_008C2E(d6, &count, &ignored_3, &a4);
}

void func_008CF4(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t extend = 0;
	uint32_t d6 = 0;

	d7 = (uint16_t)((uint32_t)d7 << 2);
	if ((d7 & 0x200u) != 0u)
	{
		*p_a6 = TABLE32(rom_test_texts, d7 & 0x1FFu);
		func_008D40(&d6, p_a4, p_a6);
	}
	else
	{
		*p_a6 = TABLE32(rom_test_texts, (uint32_t)(int16_t)d7);
		func_008D06(&d6, p_a4, p_a6, &extend);
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
}

void func_008D06(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_extend)
{
	uint32_t a6 = *p_a6;
	uint32_t extend = *p_extend;
	uint32_t d6 = 0;

	*p_a4 = mem_read32(a6);
	a6 += 4u;
	d6 = mem_read8(a6);
	a6++;
	func_008D0A(&d6, p_a4, &a6, &extend);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a6 = a6;
	*p_extend = extend;
}

void func_008D0A(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_extend)
{
	uint32_t d6 = *p_d6;
	uint32_t a4 = *p_a4;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint8_t d7 = 0;

	for (;;)
	{
		d7 = mem_read8(*p_a6);
		(*p_a6)++;
		if (d7 == 0x3Fu)
			break;
		if (d7 == 0x2Fu)
		{
			func_008D06(&d6, &a4, p_a6, &extend);
			break;
		}
		if (d7 == 0x5Bu)
		{
			mem_write8(a4, d6 | 1u);
			a4++;
			mem_write8(a4, 0xEDu);
			a4++;
			continue;
		}
		carry = d7 < 0x30u;
		extend = carry;
		mem_write8(a4, d6);
		a4++;
		mem_write8(a4, d7 - 0x30u);
		a4++;
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a4 = a4;
	*p_extend = extend;
}

void func_008D40(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d6 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d7 = mem_read8(a6);
			a6++;
			if (d7 == 0x3Fu)
			{
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
				*p_a4 = a4;
				*p_a6 = a6;
				return;
			}
			if (d7 == 0x2Fu)
				break;
			mem_write8(a4, d6);
			a4++;
			mem_write8(a4, 0x10u);
			a4++;
		}
	}
}

void func_008D5A(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t a6 = *p_a6;
	uint32_t a3 = 0, a6_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	unk_104138 = d7;
	if (d7 != 0u)
	{
		a3 = unk_104132;
		if ((d7 & 1u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C2E4(d0, *p_a5, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, &a6);
		}
		if ((unk_104138 & 2u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C2F0(d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		}
		if ((unk_104138 & 4u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C310(d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		}
		if ((unk_104138 & 8u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C330(d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		}
		if ((unk_104138 & 0x10u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C350(d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		}
		if ((unk_104138 & 0x20u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C3D2(&d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		}
		if ((unk_104138 & 0x40u) != 0u)
		{
			a6 = mem_read32(a3);
			a3 += 4u;
			func_00C506(&d0, p_d2, p_d3, &d4, &d5, p_d6, p_a1, p_a4, &a6);
		}
	}
	else
	{
		a3 = 0x8DFEu + (uint16_t)((uint32_t)unk_104301 << 3);
		a6_2 = DATA32(a3);
		a3 += 4u;
		func_00C330(d0, &ignored, p_d3, &ignored_2, &ignored_3, &ignored_4, p_a2, &ignored_5, &ignored_6, &a6_2);
		a6 = DATA32(a3);
		func_00C350(d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
	}
	unk_104136--;
	*p_d0 = d0;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a3 = a3;
	*p_a6 = a6;
}

void func_008DFE(uint8_t d7, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t count = *p_count;
	uint32_t count_2 = *p_count_2;
	uint32_t d4 = *p_d4;

	unk_104138 = d7;
	if ((d7 & 1u) == 0u)
		func_00C6D0(&count_2, &d4, p_d6, p_a2, p_a4, p_a5, p_a6);
	else
		func_00C616(&count, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, p_a6);
	unk_104136--;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | (count_2 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
}

void func_008E1C(uint16_t d7, uint32_t *p_count, uint32_t *p_count_2, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d6 = 0, d7_2 = 0;
	uint16_t count = 0;
	uint32_t a4 = 0, a5 = 0, a6 = 0, count_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = stage_texts[d7 & 0x3FFFu];
	count = mem_read16(a6);
	a6 += 2u;
	a5 = a6 + (int16_t)(count * 6u);
	count = (uint16_t)((count & ~0xFFu) | (uint8_t)(count - 1u));
	do
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		count_2 = mem_read8(a6);
		count_2 = (uint8_t)(count_2 - 1u);
		a6++;
		d7_2 = mem_read8(a6);
		a6++;
		do
		{
			d6 = mem_read8(a5);
			mem_write8(a4, d7_2);
			a4++;
			mem_write8(a4, d6);
			t1 = count_2 - 1u;
			count_2 = t1;
			a5++;
			a4++;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_count_2 = count_2;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a4 = a4;
	*p_a5 = a5;
	*p_a6 = a6;
}

void func_008E50(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint8_t d4 = (uint8_t)*p_d4;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = 4u;
	memory_sp = memory_sp - 4u;
	if (unk_104380 != 0u)
	{
		memory_sp = memory_sp + 4u;
		func_008CF4(d7, p_d6, p_a4, p_a6);
	}
	else if (unk_104044 == 0u)
	{
		d7 = 3u;
		memory_sp = memory_sp + 4u;
		func_008CF4(d7, p_d6, p_a4, p_a6);
	}
	else
	{
		d7 = 0u;
		func_008CF4(d7, &ignored, &ignored_2, &ignored_3);
		d7_2 = unk_104044;
		*p_a4 = rom_test_texts_0 + 0xEu;
		d4 = 6u;
		memory_sp = memory_sp + 4u;
		func_008C86(d4, d7_2, p_d5, p_d6, p_a3, p_a4, p_a5, p_a6, p_left_caller);
	}
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
}

void func_008E90(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d7 = 0;
	uint32_t a4 = 0, d5 = 0;
	uint8_t saved_unk = 0;
	uint8_t t1 = 0;

	a4 = TILE_RAM + 0x208u;
	func_008EEE(&d5, p_d6, &a4);
	d5 = (d5 & ~0xFFu) | mem_read8(0u);
	if ((uint8_t)d5 > 1u)
	{
		d5 = (d5 & ~0xFFu) | (uint8_t)(d5 - 1u);
		if ((uint8_t)d5 > 4u)
		{
			a4 = TILE_RAM + 0x208u;
			a4 = func_008EE4(a4);
			saved_unk = unk_104131;
			unk_104131 = 0u;
			d7 = mem_read8(0u);
			d7 = (uint8_t)(d7 - 1u);
			func_008BEE(d7, &d5, p_d6, p_a3, &a4, p_a5, p_a6);
			unk_104131 = saved_unk;
		}
		else
		{
			a4 = TILE_RAM + 0x208u;
			do
			{
				a4 = func_008EE4(a4);
				t1 = d5;
				d5 = (d5 & ~0xFFu) | (uint8_t)(t1 - 1u);
			} while (t1 != 1u);
		}
	}
	*p_d5 = d5;
	*p_a4 = a4;
}

uint32_t func_008EE4(uint32_t a4)
{
	io_write8(a4, 0u);
	a4++;
	io_write8(a4, 0x78u);
	a4++;
	return a4;
}

void func_008EEE(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a4)
{
	uint32_t a4 = *p_a4;
	uint8_t d6 = 0, d7 = 0;
	uint32_t count = 0;
	uint16_t t1 = 0;

	count = 3u;
	d7 = 0x10u;
	d6 = 0u;
	do
	{
		io_write8(a4, d6);
		a4++;
		io_write8(a4, d7);
		t1 = count - 1u;
		count = t1;
		a4++;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a4 = a4;
}

void func_008F02(uint8_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint16_t d7_2 = 0;
	uint32_t d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((int8_t)d7 < 0)
	{
		d7_2 = 0x8Au;
		func_008FF4(d7_2, &d4, &ignored_2, &d6, &ignored_4, &ignored_5, &ignored_6);
		d7_2 = 0x82u;
		func_008FF4(d7_2, &d4, &d5, &d6, p_a4, p_a5, p_a6);
	}
	else
	{
		unk_104138 = d7;
		if (unk_10430B != 0u)
		{
			d7_2 = 0xAu;
			func_008FF4(d7_2, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		}
		d7_2 = 2u;
		func_008FF4(d7_2, &ignored, &d5, &ignored_3, &ignored_4, &ignored_5, p_a6);
		*p_a4 = stage_texts_2 + 0xCu;
		d6 = (uint8_t)(unk_104300 + 1u + unk_104138);
		*p_a5 = font_0090ec_ADDRESS;
		d4 = (uint8_t)((uint32_t)rom_009E26 << 5);
		func_009046((uint8_t)d4, *p_a5, &d6, p_a4);
	}
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008F5E(void)
{
}

void func_008F60(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint16_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d6 = 0;

	if (unk_104395 != 0u)
	{
		a4 = rom_008FD4 + 0xFu;
		a6 = unk_10439A_ADDRESS;
		func_0087C6(a4, a6);
		a4 = rom_test_texts_7 + 0xFu;
		a6 = unk_104396_ADDRESS;
		func_0087C6(a4, a6);
		d7 = 7u;
		func_008CF4(d7, &d6, &a4, &a6);
	}
	else
	{
		a4 = rom_008FD4 + 0xFu;
		a6 = unk_10439A_ADDRESS;
		func_0087C6(a4, a6);
		d7 = 6u;
		func_008CF4(d7, &d6, &a4, &a6);
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a4 = a4;
	*p_a6 = a6;
}

void func_008FF4(uint16_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint16_t d5 = 0;

	d5 = (d7 >> 4) & 4u;
	*p_a5 = font_table_0090e4[d5 / 4u];
	if ((d7 & 0x80u) != 0u)
	{
		*p_a6 = stage_texts[d7 & 0x3Fu];
		func_00934A((uint8_t)d5, &d6, p_a4, p_a6);
	}
	else
	{
		*p_a6 = stage_texts[d7 & 0x3Fu];
		func_00901E((uint8_t)d5, *p_a5, &d4, &d6, p_a4, p_a6);
	}
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_00901E(uint8_t d5, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d6 = *p_d6;
	uint32_t a6 = *p_a6;
	uint8_t d4 = 0;

	for (;;)
	{
		*p_a4 = mem_read32(a6);
		a6 += 4u;
		d4 = (uint8_t)((uint32_t)mem_read8(a6) << 5);
		a6++;
		for (;;)
		{
			d6 = (d6 & ~0xFFu) | mem_read8(a6);
			a6++;
			if ((uint8_t)d6 == 0x3Fu)
			{
				*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
				*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_a6 = a6;
				return;
			}
			if ((uint8_t)d6 == 0x2Fu)
				break;
			d6 = (uint8_t)(d6 - 0x30u);
			func_009042(d4, d5, a5, &d6, p_a4);
		}
	}
}

void func_009042(uint8_t d4, uint8_t d5, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4)
{
	uint32_t d6 = *p_d6;

	if ((uint8_t)d5 != 0u)
		func_009072(d4, a5, &d6, p_a4);
	else
		func_009046(d4, a5, &d6, p_a4);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_009046(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a4 = *p_a4;

	d6 = (uint16_t)d6;
	if (d6 != 0xFEu)
	{
		d6 = (uint16_t)((uint32_t)d6 << 2);
		io_write8(a4 + 0x80u, mem_read8(a5 + 2u + d6) | d4);
		io_write8(a4 + 0x81u, mem_read8(a5 + 3u + d6));
		io_write8(a4, mem_read8(a5 + d6) | d4);
		a4++;
		io_write8(a4, mem_read8(a5 + 1u + d6));
		a4++;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a4 = a4;
}

void func_009072(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a4 = *p_a4;

	d6 = (uint16_t)d6;
	if (d6 != 0xFEu)
	{
		if (d6 == 0xFCu)
		{
			d6 = 0x178u;
			io_write8(a4 + 0x80u, mem_read8(a5 + 0x17Au) | d4);
			io_write8(a4 + 0x81u, mem_read8(a5 + 0x17Bu));
			io_write8(a4, mem_read8(a5 + 0x178u) | d4);
			a4++;
			io_write8(a4, mem_read8(a5 + 0x179u));
			a4++;
		}
		else
		{
			d6 = (uint16_t)((uint32_t)d6 << 3);
			io_write8(a4 + 0x80u, mem_read8(a5 + 2u + d6) | d4);
			io_write8(a4 + 0x81u, mem_read8(a5 + 3u + d6));
			io_write8(a4, mem_read8(a5 + d6) | d4);
			a4++;
			io_write8(a4, mem_read8(a5 + 1u + d6));
			a4++;
			io_write8(a4 + 0x80u, mem_read8(a5 + 6u + d6) | d4);
			io_write8(a4 + 0x81u, mem_read8(a5 + 7u + d6));
			io_write8(a4, mem_read8(a5 + 4u + d6) | d4);
			a4++;
			io_write8(a4, mem_read8(a5 + 5u + d6));
			a4++;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a4 = a4;
}

void func_00934A(uint8_t d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint8_t d6 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 5u;
		for (;;)
		{
			d6 = mem_read8(a6);
			a6++;
			if (d6 == 0x3Fu)
			{
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
				*p_a4 = a4;
				*p_a6 = a6;
				return;
			}
			if (d6 == 0x2Fu)
				break;
			a4 = func_009364(d5, a4);
		}
	}
}

uint32_t func_009364(uint8_t d5, uint32_t a4)
{
	if ((uint8_t)d5 != 0u)
	{
		mem_write8(a4 + 0x80u, 0u);
		mem_write8(a4 + 0x81u, 0x10u);
		mem_write8(a4, 0u);
		a4++;
		mem_write8(a4, 0x10u);
		a4++;
		mem_write8(a4 + 0x80u, 0u);
		mem_write8(a4 + 0x81u, 0x10u);
		mem_write8(a4, 0u);
		a4++;
		mem_write8(a4, 0x10u);
		a4++;
		return a4;
	}
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4, 0u);
	a4++;
	mem_write8(a4, 0x10u);
	a4++;
	return a4;
}

void func_0093A8(uint32_t a6, uint32_t *p_a4, uint32_t *p_a5)
{
	*p_a4 = mem_read32(a6);
	a6 += 4u;
	func_0093AA(a6, p_a4, p_a5);
}

void func_0093AA(uint32_t a6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint8_t d4 = 0, d5 = 0;

	d4 = mem_read8(a6);
	a6++;
	d5 = mem_read8(a6);
	a6++;
	func_0093B8(d4, d5, a6, p_a4, p_a5);
}

void func_0093B0(uint32_t a6)
{
	uint8_t d5 = 0;
	uint32_t a4 = 0;

	a4 = mem_read32(a6);
	a6 += 5u;
	d5 = mem_read8(a6);
	a6++;
	func_0093CE(d5, a4, a6);
}

void func_0093B8(uint8_t d4, uint16_t d5, uint32_t a6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d5 = (uint16_t)((d5 & 1u) << 2);
	*p_a5 = font_table_0090e4[d5 / 4u];
	d4 = (uint8_t)((uint32_t)d4 << 5);
	for (;;)
	{
		d6 = mem_read8(a6);
		a6++;
		if (d6 == 0x3Fu)
		{
			return;
		}
		if (d6 == 0x2Fu)
			break;
		d6 = (uint8_t)(d6 - 0x30u);
		func_009042(d4, (uint8_t)d5, *p_a5, &d6, p_a4);
	}
	func_00901E((uint8_t)d5, *p_a5, &ignored, &ignored_2, p_a4, &a6);
}

uint32_t func_0093CE(uint8_t d5, uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;
	uint32_t a4_2 = 0, ignored = 0;

	for (;;)
	{
		d6 = mem_read8(a6);
		a6++;
		if (d6 == 0x3Fu)
			return a4;
		if (d6 == 0x2Fu)
			break;
		a4 = func_009364(d5, a4);
	}
	func_00934A(d5, &ignored, &a4_2, &a6);
	return a4_2;
}

void func_0093F6(uint8_t d7, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d4 = (uint8_t)*p_d4;
	uint32_t d6 = *p_d6;
	uint8_t d4_2 = 0;
	uint32_t a6 = 0;

	*p_a5 = func_009522_ADDRESS;
	if ((d7 & 0x80u) != 0u)
	{
		a6 = stage_texts_33[d7 & 0x7Fu];
		for (;;)
		{
			*p_a4 = mem_read32(a6);
			a6 += 5u;
			for (;;)
			{
				d6 = (d6 & ~0xFFu) | mem_read8(a6);
				a6++;
				if ((uint8_t)d6 == 0x3Fu)
				{
					*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
					*p_a6 = a6;
					return;
				}
				if ((uint8_t)d6 == 0x2Fu)
					break;
				*p_a4 = func_0094C8(*p_a4);
			}
		}
	}
	a6 = stage_texts_33[d7 & 0x7Fu];
	for (;;)
	{
		*p_a4 = mem_read32(a6);
		a6 += 4u;
		d4_2 = (uint8_t)((uint32_t)mem_read8(a6) << 5);
		a6++;
		for (;;)
		{
			d6 = (d6 & ~0xFFu) | mem_read8(a6);
			a6++;
			if ((uint8_t)d6 == 0x3Fu)
			{
				*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4_2;
				*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
				*p_a6 = a6;
				return;
			}
			if ((uint8_t)d6 == 0x2Fu)
				break;
			d6 = (uint8_t)(d6 - 0x30u);
			func_009438(d4_2, *p_a5, &d6, p_a4);
		}
	}
}

void func_009438(uint8_t d4, uint32_t a5, uint32_t *p_d6, uint32_t *p_a4)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a4 = *p_a4;
	uint8_t d7 = 0;

	if (d6 == 0xFEu)
		a4 += 4u;
	else
	{
		d7 = (uint8_t)d4;
		if (d6 != 0x10u)
		{
			d7 += 0x1Eu;
			if (d6 <= 9u)
				d7++;
		}
		d6 = (uint16_t)((uint32_t)d6 << 3);
		mem_write8(a4 + 0x180u, d7);
		mem_write8(a4 + 0x181u, mem_read8(a5 + 3u + d6));
		mem_write8(a4 + 0x100u, d7);
		mem_write8(a4 + 0x101u, mem_read8(a5 + 2u + d6));
		mem_write8(a4 + 0x80u, d7);
		mem_write8(a4 + 0x81u, mem_read8(a5 + 1u + d6));
		mem_write8(a4, d7);
		a4++;
		mem_write8(a4, mem_read8(a5 + d6));
		a4++;
		mem_write8(a4 + 0x180u, d7);
		mem_write8(a4 + 0x181u, mem_read8(a5 + 7u + d6));
		mem_write8(a4 + 0x100u, d7);
		mem_write8(a4 + 0x101u, mem_read8(a5 + 6u + d6));
		mem_write8(a4 + 0x80u, d7);
		mem_write8(a4 + 0x81u, mem_read8(a5 + 5u + d6));
		mem_write8(a4, d7);
		a4++;
		mem_write8(a4, mem_read8(a5 + 4u + d6));
		a4++;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_a4 = a4;
}

uint32_t func_0094C8(uint32_t a4)
{
	mem_write8(a4 + 0x180u, 0u);
	mem_write8(a4 + 0x181u, 0x10u);
	mem_write8(a4 + 0x100u, 0u);
	mem_write8(a4 + 0x101u, 0x10u);
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4, 0u);
	a4++;
	mem_write8(a4, 0x10u);
	a4++;
	mem_write8(a4 + 0x180u, 0u);
	mem_write8(a4 + 0x181u, 0x10u);
	mem_write8(a4 + 0x100u, 0u);
	mem_write8(a4 + 0x101u, 0x10u);
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4, 0u);
	a4++;
	mem_write8(a4, 0x10u);
	a4++;
	return a4;
}

void unreached_009512(uint8_t d4, uint32_t a4, uint32_t a6)
{
	uint32_t a5 = 0, d6 = 0;

	a5 = func_009522_ADDRESS;
	d4 = (uint8_t)((uint32_t)d4 << 5);
	for (;;)
	{
		d6 = mem_read8(a6);
		a6++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			d4 = (uint8_t)((uint32_t)mem_read8(a6) << 5);
			a6++;
			continue;
		}
		d6 = (uint8_t)(d6 - 0x30u);
		func_009438(d4, a5, &d6, &a4);
	}
}

void unreached_00951e(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	for (;;)
	{
		d6 = mem_read8(a6);
		a6++;
		if (d6 == 0x3Fu)
			break;
		if (d6 == 0x2Fu)
		{
			a4 = mem_read32(a6);
			a6 += 5u;
			continue;
		}
		a4 = func_0094C8(a4);
	}
}

void func_009522(uint16_t d7, uint32_t a4, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint32_t ignored = 0, ignored_2 = 0;

	d7 &= 0xFFu;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, p_d6, &ignored, &ignored_2);
	memory_sp = memory_sp + 4u;
	d4 = func_00955E(d4, a4);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
}

void unreached_00952e(uint32_t d4, uint16_t d7, uint32_t a4)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 &= 0xFFu;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, &ignored_2, &ignored_3);
	mem_write8(a4, 0u);
	mem_write8(a4 + 1u, 0x10u);
	mem_write8(a4 + 2u, 0u);
	mem_write8(a4 + 3u, 0x10u);
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4 + 0x82u, 0u);
	mem_write8(a4 + 0x83u, 0x10u);
	memory_sp = memory_sp + 4u;
	func_00955E(d4, a4);
}

uint32_t func_00955E(uint32_t d4, uint32_t a4)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	d4 = (d4 & ~0xFFu) | (uint8_t)(d4 << 5);
	count = 1u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		d6 = t1;
		if (t1 != 0u)
		{
			do
			{
				d6 = mem_read8(a3);
				a5 = font_0090ec_ADDRESS;
				a3++;
				func_009046((uint8_t)d4, a5, &d6, &a4);
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			a5 = font_0090ec_ADDRESS;
			func_009046((uint8_t)d4, a5, &d6, &a4);
			break;
		}
	}
	memory_sp = a3 + 4u;
	return d4;
}

void unreached_009592(uint8_t d4, uint16_t d7, uint32_t a4)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 &= 0xFFu;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, &ignored_2, &ignored_3);
	memory_sp = memory_sp + 4u;
	func_0095EE(d4, a4);
}

void func_00959E(uint8_t d4, uint16_t d7, uint32_t a4)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = (uint16_t)d7;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, &ignored_2, &ignored_3);
	mem_write8(a4, 0u);
	mem_write8(a4 + 1u, 0x10u);
	mem_write8(a4 + 2u, 0u);
	mem_write8(a4 + 3u, 0x10u);
	mem_write8(a4 + 4u, 0u);
	mem_write8(a4 + 5u, 0x10u);
	mem_write8(a4 + 6u, 0u);
	mem_write8(a4 + 7u, 0x10u);
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4 + 0x82u, 0u);
	mem_write8(a4 + 0x83u, 0x10u);
	mem_write8(a4 + 0x84u, 0u);
	mem_write8(a4 + 0x85u, 0x10u);
	mem_write8(a4 + 0x86u, 0u);
	mem_write8(a4 + 0x87u, 0x10u);
	memory_sp = memory_sp + 4u;
	func_0095EE(d4, a4);
}

void func_0095EE(uint8_t d4, uint32_t a4)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, d6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	d4 = (uint8_t)((uint32_t)d4 << 5);
	count = 1u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		d6 = t1;
		if (t1 != 0u)
		{
			do
			{
				d6 = mem_read8(a3);
				a5 = font_0091b0_ADDRESS;
				a3++;
				func_009072(d4, a5, &d6, &a4);
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			a5 = font_0091b0_ADDRESS;
			func_009072(d4, a5, &d6, &a4);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

void func_009622(uint8_t d4, uint16_t d7, uint32_t a4)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, &ignored_2, &ignored_3);
	mem_write8(a4, 0u);
	mem_write8(a4 + 1u, 0x10u);
	mem_write8(a4 + 2u, 0u);
	mem_write8(a4 + 3u, 0x10u);
	mem_write8(a4 + 4u, 0u);
	mem_write8(a4 + 5u, 0x10u);
	mem_write8(a4 + 6u, 0u);
	mem_write8(a4 + 7u, 0x10u);
	mem_write8(a4 + 8u, 0u);
	mem_write8(a4 + 9u, 0x10u);
	mem_write8(a4 + 0xAu, 0u);
	mem_write8(a4 + 0xBu, 0x10u);
	mem_write8(a4 + 0xCu, 0u);
	mem_write8(a4 + 0xDu, 0x10u);
	mem_write8(a4 + 0xEu, 0u);
	mem_write8(a4 + 0xFu, 0x10u);
	mem_write8(a4 + 0x10u, 0u);
	mem_write8(a4 + 0x11u, 0x10u);
	mem_write8(a4 + 0x12u, 0u);
	mem_write8(a4 + 0x13u, 0x10u);
	mem_write8(a4 + 0x14u, 0u);
	mem_write8(a4 + 0x15u, 0x10u);
	mem_write8(a4 + 0x80u, 0u);
	mem_write8(a4 + 0x81u, 0x10u);
	mem_write8(a4 + 0x82u, 0u);
	mem_write8(a4 + 0x83u, 0x10u);
	mem_write8(a4 + 0x84u, 0u);
	mem_write8(a4 + 0x85u, 0x10u);
	mem_write8(a4 + 0x86u, 0u);
	mem_write8(a4 + 0x87u, 0x10u);
	mem_write8(a4 + 0x88u, 0u);
	mem_write8(a4 + 0x89u, 0x10u);
	mem_write8(a4 + 0x8Au, 0u);
	mem_write8(a4 + 0x8Bu, 0x10u);
	mem_write8(a4 + 0x8Cu, 0u);
	mem_write8(a4 + 0x8Du, 0x10u);
	mem_write8(a4 + 0x8Eu, 0u);
	mem_write8(a4 + 0x8Fu, 0x10u);
	mem_write8(a4 + 0x90u, 0u);
	mem_write8(a4 + 0x91u, 0x10u);
	mem_write8(a4 + 0x92u, 0u);
	mem_write8(a4 + 0x93u, 0x10u);
	mem_write8(a4 + 0x94u, 0u);
	mem_write8(a4 + 0x95u, 0x10u);
	d4 = (uint8_t)((uint32_t)d4 << 5);
	count = 5u;
	a3 = memory_sp;
	for (;;)
	{
		t1 = mem_read8(a3);
		d6 = t1;
		if (t1 != 0u)
		{
			do
			{
				d6 = mem_read8(a3);
				a5 = font_0091b0_ADDRESS;
				a3++;
				func_009072(d4, a5, &d6, &a4);
				if (count == 3u)
				{
					d6 = 0xFCu;
					a5 = font_0091b0_ADDRESS;
					func_009072(d4, a5, &d6, &a4);
				}
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
			break;
		}
		t3 = count - 1u;
		count = t3;
		a3++;
		if (t3 == 0xFFFFu)
		{
			a5 = font_0091b0_ADDRESS;
			func_009072(d4, a5, &d6, &a4);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

uint32_t func_009724(void)
{
	uint32_t d5 = 0;

	d5 = 0u;
	return d5;
}

uint32_t func_009728(void)
{
	uint32_t d5 = 0;

	d5 = 0xFFFFFFFFu;
	return d5;
}

void unreached_00972c(uint8_t d5, uint32_t a6)
{
	uint8_t d4 = 0, d6_2 = 0, d7 = 0;
	uint16_t d6 = 0;
	uint32_t a4 = 0;

	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d4 = (uint8_t)((uint32_t)mem_read16(a6) << 5);
		a6 += 2u;
		for (;;)
		{
			d6 = mem_read16(a6);
			a6 += 2u;
			if (d6 == 0xFFFFu)
				return;
			if (d6 == 0u)
				break;
			d6_2 = mem_read8(a6 - 2u) | d4;
			d7 = mem_read8(a6 - 1u);
			a4 = func_009752(d5, d6_2, d7, a4);
		}
	}
}

uint32_t func_009752(uint8_t d5, uint8_t d6, uint8_t d7, uint32_t a4)
{
	if ((uint8_t)d5 != 0u)
	{
		mem_write8(a4, 0u);
		mem_write8(a4 + 1u, 0x10u);
		mem_write8(a4 + 2u, 0u);
		mem_write8(a4 + 3u, 0x10u);
		mem_write8(a4 + 0x80u, 0u);
		mem_write8(a4 + 0x81u, 0x10u);
		mem_write8(a4 + 0x82u, 0u);
		mem_write8(a4 + 0x83u, 0x10u);
		a4 += 4u;
		return a4;
	}
	mem_write8(a4, d6);
	mem_write8(a4 + 1u, d7);
	d7++;
	mem_write8(a4 + 2u, d6);
	mem_write8(a4 + 3u, d7);
	d7 += 0xFu;
	mem_write8(a4 + 0x80u, d6);
	mem_write8(a4 + 0x81u, d7);
	mem_write8(a4 + 0x82u, d6);
	mem_write8(a4 + 0x83u, d7 + 1u);
	a4 += 4u;
	return a4;
}

void func_0097AC(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t a6 = 0, d1 = 0, d2 = 0, d6 = 0;

	func_0097E8(d7, &d1, &d2, &d6, &a6);
	if ((d7 & 1u) != 0u)
	{
		a6 = TILE_RAM + 0x1000u;
		func_009824(d1, d2, &d0, &a6);
	}
	if ((d7 & 2u) != 0u)
	{
		a6 = TILE_RAM + 0x2000u;
		func_00982A(d1, d2, &d0, &a6);
	}
	if ((d7 & 4u) != 0u)
	{
		a6 = TILE_RAM + 0x3000u;
		func_00982A(d1, d2, &d0, &a6);
	}
	unk_104136--;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d2 = d2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a6 = a6;
}

void func_0097E8(uint8_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6, uint32_t *p_a6)
{
	uint16_t d6 = 0;
	uint32_t d1 = 0, d2 = 0;

	*p_a6 = data_009858_ADDRESS;
	d6 = (d7 & 0xF0u) >> 3;
	d1 = (uint16_t)((uint32_t)data_009858[d6] << 8) | data_009858[d6];
	d1 = (d1 << 16) | (d1 >> 16) | data_009858[d6];
	d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 << 8) | data_009858[d6];
	d2 = (uint16_t)((uint32_t)rom_009859[d6] << 8) | rom_009859[d6];
	d2 = (d2 << 16) | (d2 >> 16) | rom_009859[d6];
	d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 << 8) | rom_009859[d6];
	*p_d1 = d1;
	*p_d2 = d2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_009824(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6)
{
	uint32_t count = 0;

	count = 0x7Fu;
	func_00982E(d1, d2, &count, p_a6);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_00982A(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6)
{
	uint32_t count = 0;

	count = 0x7Fu;
	func_00982E(d1, d2, &count, p_a6);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_00982E(uint32_t d1, uint32_t d2, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a6 = *p_a6;
	uint16_t t1 = 0;

	do
	{
		io_write8(a6 - 8u, d1 >> 24);
		io_write8(a6 - 6u, d1 >> 16);
		io_write8(a6 - 4u, d1 >> 8);
		io_write8(a6 - 2u, d1);
		io_write8(a6 - 7u, d2 >> 24);
		io_write8(a6 - 5u, d2 >> 16);
		io_write8(a6 - 3u, d2 >> 8);
		io_write8(a6 - 1u, d2);
		io_write8(a6 - 0x10u, d1 >> 24);
		io_write8(a6 - 0xEu, d1 >> 16);
		io_write8(a6 - 0xCu, d1 >> 8);
		io_write8(a6 - 0xAu, d1);
		io_write8(a6 - 0xFu, d2 >> 24);
		io_write8(a6 - 0xDu, d2 >> 16);
		io_write8(a6 - 0xBu, d2 >> 8);
		io_write8(a6 - 9u, d2);
		io_write8(a6 - 0x18u, d1 >> 24);
		io_write8(a6 - 0x16u, d1 >> 16);
		io_write8(a6 - 0x14u, d1 >> 8);
		io_write8(a6 - 0x12u, d1);
		io_write8(a6 - 0x17u, d2 >> 24);
		io_write8(a6 - 0x15u, d2 >> 16);
		io_write8(a6 - 0x13u, d2 >> 8);
		io_write8(a6 - 0x11u, d2);
		io_write8(a6 - 0x20u, d1 >> 24);
		io_write8(a6 - 0x1Eu, d1 >> 16);
		io_write8(a6 - 0x1Cu, d1 >> 8);
		io_write8(a6 - 0x1Au, d1);
		io_write8(a6 - 0x1Fu, d2 >> 24);
		io_write8(a6 - 0x1Du, d2 >> 16);
		io_write8(a6 - 0x1Bu, d2 >> 8);
		io_write8(a6 - 0x19u, d2);
		a6 -= 0x20u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a6 = a6;
}

void func_009860(void)
{
	uint8_t d6 = 0, d7 = 0;
	uint16_t count = 0, count_2 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = 0xC1u;
	d7 = 0xFDu;
	count = 2u;
	do
	{
		a6 = TABLE32(data_009892, (uint32_t)(int16_t)((uint32_t)count << 2));
		count_2 = 0x11u;
		do
		{
			mem_write8(a6, d6);
			mem_write8(a6 + 1u, d7);
			t1 = count_2 - 1u;
			count_2 = t1;
			a6 += 0x80u;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

void func_00989E(uint8_t d7, uint32_t *p_d4, uint32_t *p_d6)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint8_t d4 = 0, d5 = 0, d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d6_2 = 0, ignored = 0;
	uint16_t stack = 0, stack_4 = 0;

	d6 = (uint16_t)d6;
	stack_4 = d6;
	stack = d7;
	a4 = data_009940[d6 & 0x3FFFu];
	d4 = 4u;
	d5 = 0u;
	a6 = data_009950_ADDRESS;
	func_0093B8(d4, d5, a6, &a4, &ignored);
	d6_2 = stack_4;
	d7_2 = (uint8_t)stack;
	*p_d4 = func_0098C6(d6_2, d7_2, a4);
	*p_d6 = d6_2;
}

uint32_t func_0098C6(uint32_t d6, uint8_t d7, uint32_t a4)
{
	uint8_t d7_2 = 0;
	uint16_t count_2 = 0;
	uint32_t a5 = 0, count = 0;
	uint16_t t1 = 0, t2 = 0;

	a5 = data_00a058_ADDRESS + (uint16_t)((d7 & 0x1Fu) * 0x24u);
	count = 8u;
	a4 += 0x1F0u;
	do
	{
		count_2 = 3u;
		d7_2 = 0x40u;
		do
		{
			d6 = DATA8(a5) >> 4;
			mem_write8(a4, d7_2);
			a4++;
			mem_write8(a4, data_00995a[d6]);
			d6 = DATA8(a5) & 0xFu;
			a4++;
			mem_write8(a4, d7_2);
			a4++;
			mem_write8(a4, data_00995a[d6]);
			t1 = count_2 - 1u;
			count_2 = t1;
			a4++;
			a5++;
		} while (t1 != 0xFFFFu);
		t2 = count - 1u;
		count = t2;
		a4 += 0x70u;
	} while (t2 != 0xFFFFu);
	return count;
}

void func_009912(uint32_t *p_d4, uint32_t *p_d6)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint8_t d5 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0, d6_2 = 0;
	uint16_t stack = 0;

	d6 = (uint16_t)d6;
	stack = d6;
	a4 = data_009940[d6 & 0x3FFFu];
	d5 = 0u;
	a6 = data_009950_ADDRESS;
	a4 = func_0093CE(d5, a4, a6);
	d6_2 = stack;
	d7 = 0x14u;
	*p_d4 = func_0098C6(d6_2, d7, a4);
	*p_d6 = d6_2;
}

void func_009960(uint16_t d0, uint32_t a4, uint32_t extend)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)m68k_shift(M68K_ROL, d0, 4u, extend, 16);
	func_009984(d7, &a4, &extend);
	func_009968(d0, a4);
}

void func_009968(uint16_t d0, uint32_t a4)
{
	uint32_t extend = 0;
	uint8_t d7 = 0;

	d7 = (uint8_t)(d0 >> 8);
	func_009984(d7, &a4, &extend);
	extend = func_009970(d0, a4);
}

uint32_t func_009970(uint16_t d0, uint32_t a4)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;

	d7 = (uint16_t)d0;
	carry = (d7 >> 3) & 1u;
	extend = carry;
	d7 = d7 >> 4;
	func_009984(d7, &a4, &extend);
	return func_009978((uint8_t)d0, a4, extend);
}

uint32_t func_009978(uint8_t d0, uint32_t a4, uint32_t extend)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)d0;
	func_009984(d7, &a4, &extend);
	return extend;
}

void func_009984(uint16_t d7, uint32_t *p_a4, uint32_t *p_extend)
{
	uint32_t a4 = *p_a4;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;

	d7 &= 0xFu;
	if (d7 > 9u)
	{
		carry = (uint16_t)(d7 + 7u) < d7;
		extend = carry;
		d7 += 7u;
	}
	mem_write8(a4, 0u);
	a4++;
	mem_write8(a4, (uint8_t)d7);
	a4++;
	*p_a4 = a4;
	*p_extend = extend;
}

void func_00A34C(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d2 = 0, d7 = 0, ignored = 0;

	d7 = unk_104206;
	func_00A4C6(d7, &ignored, &d2, p_d3, p_d4);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_00A356(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d2 = 0, d7 = 0, ignored = 0;

	d7 = unk_104246;
	func_00A4C6(d7, &ignored, &d2, p_d3, p_d4);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_00A360(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d2 = 0, d7 = 0, ignored = 0;

	d7 = unk_104286;
	func_00A4C6(d7, &ignored, &d2, p_d3, p_d4);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_00A36A(uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d2 = 0, d7 = 0, ignored = 0;

	d7 = unk_1042C6;
	func_00A4C6(d7, &ignored, &d2, p_d3, p_d4);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_00A398(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_00A3BA();
		return;
	case 1:
		func_00A50C();
		return;
	case 2:
		func_00A586();
		return;
	}
}

void func_00A3BA(void)
{
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t d1 = 0, d2 = 0, d7_2 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0;

	d7 = 0u;
	func_00B18C(d7, 0u);
	func_0062E8();
	d1 = 0u;
	d7_2 = unk_104206;
	func_00A4C6(d7_2, &d1, &d2, &ignored_3, &ignored_4);
	unk_105880 = d2;
	d7_2 = unk_104246;
	func_00A4C6(d7_2, &d1, &d2, &ignored_3, &ignored_4);
	unk_105881 = d2;
	if ((uint8_t)d2 <= unk_105880)
		unk_105880++;
	d7_2 = unk_104286;
	func_00A4C6(d7_2, &d1, &d2, &ignored_3, &ignored_4);
	unk_105882 = d2;
	if ((uint8_t)d2 <= unk_105880)
		unk_105880++;
	if ((uint8_t)d2 <= unk_105881)
		unk_105881++;
	d7_2 = unk_1042C6;
	func_00A4C6(d7_2, &d1, &d2, &ignored_3, &ignored_4);
	unk_105883 = d2;
	if ((uint8_t)d2 <= unk_105880)
		unk_105880++;
	if ((uint8_t)d2 <= unk_105881)
		unk_105881++;
	if ((uint8_t)d2 <= unk_105882)
		unk_105882++;
	if (d1 == 0u)
	{
		d7_3 = 0x501u;
		func_002666(d7_3);
		d7_3 = 0x502u;
		func_002666(d7_3);
		d7_3 = 0x504u;
		func_002666(d7_3);
		d7_3 = 0x508u;
		func_002666(d7_3);
		unk_104007++;
		unk_104006 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		return;
	}
	unk_104136++;
	d7_3 = 7u;
	func_002666(d7_3);
	unk_10400B++;
	d7 = 0x96u;
	func_00B18C(d7, ignored);
}

void func_00A4C6(uint32_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4)
{
	uint16_t d2 = 0;
	uint32_t a6 = 0, d3 = 0, d5 = 0, d6 = 0;

	a6 = 0x104400u;
	d3 = 0u;
	for (;;)
	{
		if (mem_read32(a6 + 4u) < d7)
		{
			*p_d1 = 1u;
			d2 = (uint16_t)d3;
			d6 = 0x4141413Fu;
			do
			{
				*p_d4 = mem_read32(a6);
				d5 = mem_read32(a6 + 4u);
				mem_write32(a6, d6);
				mem_write32(a6 + 4u, d7);
				d6 = *p_d4;
				d7 = d5;
				a6 += 8u;
				d3 = (uint16_t)(d3 + 1u);
			} while (d3 < 0xAu);
			break;
		}
		a6 += 8u;
		d3 = (uint16_t)(d3 + 1u);
		if (d3 >= 0xAu)
		{
			d2 = (uint16_t)d3;
			break;
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = d3;
}

void func_00A50C(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	d7 = unk_1040A0 & 0xFu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	func_0024BA(&ignored, &ignored_2, &ignored_3);
	unk_10400B++;
	a6 = palette_record_00da40_ADDRESS;
	func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
	a6 = colour_cycles_010da4_ADDRESS;
	func_00CDE0(a6);
	a6 = colour_cycles_011098_ADDRESS;
	func_00CDE0(a6);
	d7_2 = 0u;
	d7_2 += 0x1B00u;
	func_002666(d7_2);
	unk_1060AC = 1u;
}

void func_00A586(void)
{
	if (unk_1060AC == 0u)
	{
		unk_104009++;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

void func_00A59C(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_00CEA4(&ignored, &ignored_2);
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_00A5C4();
		return;
	case 1:
		func_00A7EC();
		return;
	case 2:
		func_00AA9C();
		return;
	}
}

void func_00A5C4(void)
{
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	a6 = enter_initials_text_ADDRESS;
	func_0093A8(a6, &ignored, &ignored_2);
	if (unk_105880 < 0xAu)
	{
		unk_1058A8 |= 1u;
		a6 = initials_1up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a4 = data_00a768;
		a6 = ranking_texts[unk_105880];
		func_0093AA(a6, &a4, &ignored_2);
		a6 = unk_104206_ADDRESS;
		a4 = data_00a7dc;
		func_008864(a6, &ignored_3, &ignored_4, &ignored_5, &a4, &ignored_2);
	}
	if (unk_105881 < 0xAu)
	{
		unk_1058A8 |= 2u;
		a6 = initials_2up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a4 = data_00a76c;
		a6 = ranking_texts[unk_105881];
		func_0093AA(a6, &a4, &ignored_2);
		a6 = unk_104246_ADDRESS;
		a4 = data_00a7e0;
		func_008864(a6, &ignored_3, &ignored_4, &ignored_5, &a4, &ignored_2);
	}
	if (unk_105882 < 0xAu)
	{
		unk_1058A8 |= 4u;
		a6 = initials_3up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a4 = data_00a770;
		a6 = ranking_texts[unk_105882];
		func_0093AA(a6, &a4, &ignored_2);
		a6 = unk_104286_ADDRESS;
		a4 = data_00a7e4;
		func_008864(a6, &ignored_3, &ignored_4, &ignored_5, &a4, &ignored_2);
	}
	if (unk_105883 < 0xAu)
	{
		unk_1058A8 |= 8u;
		a6 = initials_4up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a4 = data_00a774;
		a6 = ranking_texts[unk_105883];
		func_0093AA(a6, &a4, &ignored_2);
		a6 = unk_1042C6_ADDRESS;
		a4 = data_00a7e8;
		func_008864(a6, &ignored_3, &ignored_4, &ignored_5, &a4, &ignored_2);
	}
	unk_10400B++;
	unk_10400C = 0u;
	unk_10400D = 0x14u;
	unk_10400E = 0u;
}

void func_00A7EC(void)
{
	uint8_t d2 = 0, d4 = 0, d5 = 0, d7 = 0;
	uint32_t a0 = 0, a4 = 0, a6 = 0, d4_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;
	uint32_t unk_10400C_halfword = 0;

	if (unk_105880 < 0xAu)
	{
		a0 = unk_105888_ADDRESS;
		d2 = unk_1041A4;
		d4 = unk_104068;
		d5 = unk_10406C;
		func_00A946(d2, d4, d5, a0);
		if ((int8_t)unk_105888 < 0)
			unk_1058A8 &= ~1u;
		a4 = data_00aa6c;
		func_00A9F6(a0, a4);
	}
	if (unk_105881 < 0xAu)
	{
		a0 = unk_105890_ADDRESS;
		d2 = unk_1041A5;
		d4 = unk_104069;
		d5 = unk_10406D;
		func_00A946(d2, d4, d5, a0);
		if ((int8_t)unk_105890 < 0)
			unk_1058A8 &= ~2u;
		a4 = data_00aa70;
		func_00A9F6(a0, a4);
	}
	if (unk_105882 < 0xAu)
	{
		a0 = unk_105898_ADDRESS;
		d2 = unk_1041A6;
		d4 = unk_10406A;
		d5 = unk_10406E;
		func_00A946(d2, d4, d5, a0);
		if ((int8_t)unk_105898 < 0)
			unk_1058A8 &= ~4u;
		a4 = data_00aa74;
		func_00A9F6(a0, a4);
	}
	if (unk_105883 < 0xAu)
	{
		a0 = unk_1058A0_ADDRESS;
		d2 = unk_1041A7;
		d4 = unk_10406B;
		d5 = unk_10406F;
		func_00A946(d2, d4, d5, a0);
		if ((int8_t)unk_1058A0 < 0)
			unk_1058A8 &= ~8u;
		a4 = data_00aa78;
		func_00A9F6(a0, a4);
	}
	if (unk_1058A8 == 0u)
	{
		unk_10400B++;
		unk_10400C = 0u;
		unk_10400D = 0x40u;
		d7 = 0xFDu;
		func_00B18C(d7, 0u);
		return;
	}
	t1 = unk_10400E;
	unk_10400E = t1 - 1u;
	if (t1 <= 1u)
	{
		unk_10400E = 0x3Bu;
		t2 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
		unk_10400C_halfword = t2 - 1u;
		unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
		unk_10400D = (uint8_t)unk_10400C_halfword;
		if (t2 == 0u)
		{
			unk_10400B++;
			unk_10400C = 0u;
			unk_10400D = 0x40u;
			d7 = 0xFDu;
			func_00B18C(d7, 0u);
			return;
		}
	}
	a6 = text_00aa5a_ADDRESS;
	func_0093A8(a6, &ignored, &ignored_2);
	a4 = data_00aa68;
	d7 = (uint8_t)(((uint32_t)unk_10400C << 8u) | unk_10400D);
	d4_2 = 4u;
	func_009522(d7, a4, &d4_2, &ignored_3);
}

void func_00A946(uint8_t d2, uint8_t d4, uint8_t d5, uint32_t a0)
{
	uint8_t d6 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint8_t t3 = 0, t4 = 0, t5 = 0;
	uint32_t t1 = 0, t2 = 0;

	if ((int8_t)mem_read8(a0) < 0)
		return;
	d7 = (d4 ^ d5) & d4;
	d6 = (uint8_t)d7;
	if ((d7 & 0x30u) != 0u)
	{
		mem_write8(a0, mem_read8(a0) + 1u);
		if (mem_read8(a0) >= 3u)
			mem_write8(a0, 0xFFu);
		d7 = (uint8_t)data_00aa52[d2 & 3u];
		func_00B18C(d7, 0u);
		return;
	}
	if ((d6 & 4u) != 0u)
	{
		mem_write8(a0 + 4u, 0xCu);
		d7_2 = mem_read8(a0);
		t1 = a0 + 1u + d7_2;
		mem_write8(t1, mem_read8(t1) + 1u);
		if (mem_read8(a0 + 1u + d7_2) > 0x1Fu)
			mem_write8(a0 + 1u + d7_2, 0u);
		d7 = 0x25u;
		func_00B18C(d7, 0u);
		return;
	}
	if ((d6 & 8u) != 0u)
	{
		mem_write8(a0 + 4u, 0xCu);
		d7_2 = mem_read8(a0);
		t2 = a0 + 1u + d7_2;
		t3 = mem_read8(t2);
		mem_write8(t2, t3 - 1u);
		if (t3 == 0u)
			mem_write8(a0 + 1u + d7_2, 0x1Fu);
		d7 = 0x25u;
		func_00B18C(d7, 0u);
		return;
	}
	if ((d4 & 4u) != 0u)
	{
		t4 = mem_read8(a0 + 4u);
		mem_write8(a0 + 4u, t4 - 1u);
		if (t4 > 1u)
			return;
		mem_write8(a0 + 4u, 0xCu);
		d7_2 = mem_read8(a0);
		t1 = a0 + 1u + d7_2;
		mem_write8(t1, mem_read8(t1) + 1u);
		if (mem_read8(a0 + 1u + d7_2) > 0x1Fu)
			mem_write8(a0 + 1u + d7_2, 0u);
		d7 = 0x25u;
		func_00B18C(d7, 0u);
		return;
	}
	if ((d4 & 8u) == 0u)
		return;
	t5 = mem_read8(a0 + 4u);
	mem_write8(a0 + 4u, t5 - 1u);
	if (t5 > 1u)
		return;
	mem_write8(a0 + 4u, 0xCu);
	d7_2 = mem_read8(a0);
	t2 = a0 + 1u + d7_2;
	t3 = mem_read8(t2);
	mem_write8(t2, t3 - 1u);
	if (t3 == 0u)
		mem_write8(a0 + 1u + d7_2, 0x1Fu);
	d7 = 0x25u;
	func_00B18C(d7, 0u);
}

void func_00A9F6(uint32_t a0, uint32_t a4)
{
	uint8_t d4 = 0, d5 = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, ignored = 0;
	uint16_t t1 = 0;

	a5 = a0 + 1u;
	a3 = unk_105884_ADDRESS;
	count = 2u;
	do
	{
		mem_write8(a3, data_00aa7c[mem_read8(a5)]);
		t1 = count - 1u;
		count = t1;
		a5++;
		a3++;
	} while (t1 != 0xFFFFu);
	mem_write8(a3, 0x3Fu);
	if ((int8_t)mem_read8(a0) >= 0 && (unk_104176 & 2u) != 0u)
		unk_105884(mem_read8(a0)) = 0x40u;
	a6 = unk_105884_ADDRESS;
	d4 = 3u;
	d5 = 1u;
	func_0093B8(d4, d5, a6, &a4, &ignored);
}

void func_00AA9C(void)
{
	uint8_t d0 = 0, d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a0 = 0, a4 = 0, a6 = 0, d4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400C_halfword = 0;

	a6 = text_00aa5a_ADDRESS;
	func_0093A8(a6, &ignored, &ignored_2);
	a4 = data_00aa68;
	d7 = 0u;
	d4 = 4u;
	func_009522(d7, a4, &d4, &ignored_3);
	if (unk_105880 < 0xAu)
	{
		a0 = unk_105888_ADDRESS;
		unk_105888 = 0xFFu;
		a4 = data_00aa6c;
		func_00A9F6(a0, a4);
	}
	if (unk_105881 < 0xAu)
	{
		a0 = unk_105890_ADDRESS;
		unk_105890 = 0xFFu;
		a4 = data_00aa70;
		func_00A9F6(a0, a4);
	}
	if (unk_105882 < 0xAu)
	{
		a0 = unk_105898_ADDRESS;
		unk_105898 = 0xFFu;
		a4 = data_00aa74;
		func_00A9F6(a0, a4);
	}
	if (unk_105883 < 0xAu)
	{
		a0 = unk_1058A0_ADDRESS;
		unk_1058A0 = 0xFFu;
		a4 = data_00aa78;
		func_00A9F6(a0, a4);
	}
	t1 = (((uint32_t)unk_10400C << 8u) | unk_10400D);
	unk_10400C_halfword = t1 - 1u;
	unk_10400C = (uint8_t)(unk_10400C_halfword >> 8u);
	unk_10400D = (uint8_t)unk_10400C_halfword;
	if (t1 > 1u)
		return;
	d0 = unk_105880;
	if (d0 < 0xAu)
	{
		a0 = unk_105888_ADDRESS;
		func_00ABEA(d0, a0);
	}
	d0 = unk_105881;
	if (d0 < 0xAu)
	{
		a0 = unk_105890_ADDRESS;
		func_00ABEA(d0, a0);
	}
	d0 = unk_105882;
	if (d0 < 0xAu)
	{
		a0 = unk_105898_ADDRESS;
		func_00ABEA(d0, a0);
	}
	d0 = unk_105883;
	if (d0 < 0xAu)
	{
		a0 = unk_1058A0_ADDRESS;
		func_00ABEA(d0, a0);
	}
	d7_2 = 0x501u;
	func_002666(d7_2);
	d7_2 = 0x502u;
	func_002666(d7_2);
	d7_2 = 0x504u;
	func_002666(d7_2);
	d7_2 = 0x508u;
	func_002666(d7_2);
	unk_104007++;
	unk_104006 = 0u;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

void func_00ABEA(uint8_t d0, uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0;
	uint16_t t1 = 0;

	a3 = 0x104400u + (uint16_t)(8u * d0);
	a5 = a0 + 1u;
	count = 2u;
	do
	{
		mem_write8(a3, data_00aa7c[mem_read8(a5)]);
		t1 = count - 1u;
		count = t1;
		a5++;
		a3++;
	} while (t1 != 0xFFFFu);
	mem_write8(a3, 0x3Fu);
}

void func_00AC1C(void)
{
	uint16_t count = 0;
	uint32_t a5 = 0, a6 = 0;
	uint16_t t1 = 0;

	a5 = 0x104400u;
	count = 9u;
	do
	{
		a6 = TABLE32(default_scores, (uint32_t)(int16_t)((uint32_t)count << 2));
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a6++;
		a5++;
		mem_write8(a5, mem_read8(a6));
		a5++;
		mem_write8(a5, mem_read8(a6 + 1u));
		t1 = count - 1u;
		count = t1;
		a5++;
	} while (t1 != 0xFFFFu);
	unk_104120 = rom_00AC80;
}

void func_00ACF0(void)
{
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_00AD12();
		return;
	case 1:
		func_00AD30();
		return;
	case 2:
		func_00ADAA();
		return;
	}
}

void func_00AD12(void)
{
	uint16_t d7 = 0;

	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
	unk_10400B++;
}

void func_00AD30(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 != 0u)
		return;
	io_write8(PRIORITY_5C0705, 0x24u);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(PRIORITY_5C070B, 0x26u);
	d7 = unk_1040A0 & 0xFu;
	unk_1040A0 = d7;
	io_write8(IO_1C0301, d7);
	func_0024BA(&ignored, &ignored_2, &ignored_3);
	unk_10400B++;
	a6 = palette_record_00da40_ADDRESS;
	func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
	a6 = colour_cycles_010da4_ADDRESS;
	func_00CDE0(a6);
	a6 = colour_cycles_011098_ADDRESS;
	func_00CDE0(a6);
	d7_2 = 0u;
	d7_2 += 0x1B00u;
	func_002666(d7_2);
	unk_1060AC = 1u;
}

void func_00ADAA(void)
{
	if (unk_1060AC == 0u)
	{
		unk_104009++;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

void func_00ADC0(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_00CEA4(&ignored, &ignored_2);
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		break;
	}
	func_00ADE0();
}

void func_00ADE0(void)
{
	func_00AE0C();
	func_00B180();
	if (unk_10400A > 0x14u)
	{
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

void func_00AE0C(void)
{
	uint8_t d4 = 0, d5 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint16_t t1 = 0;

	if ((unk_1040D4 & 0x1FFFFFu) != 0u)
		return;
	a6 = high_score_texts[unk_10400A];
	func_0093A8(a6, &a4, &ignored);
	t1 = unk_10400A - 3u;
	d7 = (uint8_t)t1;
	if ((int16_t)t1 >= 0 && (uint8_t)d7 <= 9u)
	{
		a6 = 0x104400u + (int16_t)((unk_10400A - 3u) << 3);
		d4 = 6u;
		d5 = 1u;
		a4 -= 0x38u;
		func_0093B8(d4, d5, a6, &a4, &ignored);
		a6 = 0x104408u + (int16_t)((unk_10400A - 3u) << 3);
		d4 = 3u;
		a4 += 4u;
		func_00AE96(d4, a4, a6);
	}
	unk_10400A++;
}

void func_00AE96(uint8_t d4, uint32_t a4, uint32_t a6)
{
	uint16_t count = 0, count_2 = 0;
	uint32_t a3 = 0, a5 = 0, d6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	a3 = memory_sp - 4u;
	count = 3u;
	do
	{
		a6--;
		a3--;
		mem_write8(a3, mem_read8(a6) & 0xFu);
		a3--;
		mem_write8(a3, mem_read8(a6) >> 4);
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d4 = (uint8_t)((uint32_t)d4 << 5);
	d6 = 0x2Eu;
	a5 = font_0091b0_ADDRESS;
	func_009072(d4, a5, &d6, &a4);
	count_2 = 7u;
	for (;;)
	{
		t2 = mem_read8(a3);
		d6 = t2;
		if (t2 != 0u)
		{
			do
			{
				d6 = mem_read8(a3);
				a5 = font_0091b0_ADDRESS;
				a3++;
				func_009072(d4, a5, &d6, &a4);
				if (count_2 == 6u || count_2 == 3u)
				{
					d6 = 0xFCu;
					a5 = font_0091b0_ADDRESS;
					func_009072(d4, a5, &d6, &a4);
				}
				t3 = count_2 - 1u;
				count_2 = t3;
			} while (t3 != 0xFFFFu);
			break;
		}
		a3++;
		t4 = count_2 - 1u;
		count_2 = t4;
		if (t4 == 0xFFFFu)
		{
			a5 = font_0091b0_ADDRESS;
			func_009072(d4, a5, &d6, &a4);
			break;
		}
	}
	memory_sp = a3 + 4u;
}

void func_00B180(void)
{
	unk_1040D4 += 0x10000u;
}

uint32_t func_00B18C(uint8_t d7, uint32_t a6)
{
	if (unk_104001 == 3u || unk_10418C != 0u)
		return func_00B1B2(d7);
	if ((uint8_t)d7 < 0x80u || (uint8_t)d7 > 0xFFu)
		return func_00B1AA(d7, a6);
	return a6;
}

uint32_t func_00B1AA(uint8_t d7, uint32_t a6)
{
	if (unk_104391 == 0u)
		return a6;
	return func_00B1B2(d7);
}

uint32_t func_00B1B2(uint8_t d7)
{
	uint32_t a6 = 0;

	a6 = unk_104018;
	mem_write8(a6, d7);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_104018 = a6;
	return a6;
}

void func_00B1D0(uint8_t d6)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0;

	a6 = unk_10401C;
	if (a6 == unk_104018)
		return;
	d7 = mem_read8(a6);
	a6++;
	if (a6 > 0x10453Fu)
		a6 = 0x1044C0u;
	unk_10401C = a6;
	io_write8(SOUND_5C0601, d7);
	io_write8(SOUND_5C0605, d6);
}

void unused_dispatch_105d02(void)
{
	switch ((uint32_t)(int16_t)((uint32_t)unk_105D02 << 2))
	{
	case 0:
		func_00B230();
		return;
	case 4:
		func_00B2E0();
		return;
	case 8:
		func_00B38A();
		return;
	case 12:
		func_00B40E();
		return;
	case 16:
		func_00B492();
		return;
	case 20:
		func_00B516();
		return;
	}
}

void func_00B230(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b23c_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B260_ADDRESS:
		func_00B260();
		return;
	case func_00B29E_ADDRESS:
		func_00B29E();
		return;
	case func_00B2BA_ADDRESS:
		func_00B2BA();
		return;
	case func_00B2C4_ADDRESS:
		func_00B2C4();
		return;
	case func_00B2D0_ADDRESS:
		func_00B2D0();
		return;
	case func_00B2D8_ADDRESS:
		func_00B2D8();
		return;
	}
}

void func_00B258(void)
{
	unreached_00b680();
	unreached_00b720();
}

void func_00B260(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D06 + 1u);
	if (d7 > 3u)
		d7 = 0u;
	unk_105D06 = d7;
	func_00B282(d7);
	unreached_00b680();
	unreached_00b720();
}

void func_00B282(uint16_t d7)
{
	uint16_t d7_2 = 0;

	d7_2 = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)d7 << 1));
	if (d7_2 < unk_105D08)
		unk_105D08 = d7_2;
}

void func_00B29E(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D06;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 3u;
	unk_105D06 = d7;
	func_00B282(d7);
	unreached_00b680();
	unreached_00b720();
}

void func_00B2BA(void)
{
	unk_105D02++;
	unreached_00b720();
}

void func_00B2C4(void)
{
	unk_105D02 = 5u;
	unreached_00b720();
}

void func_00B2D0(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B2D8(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B2E0(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b2ec_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B308_ADDRESS:
		func_00B308();
		return;
	case func_00B33C_ADDRESS:
		func_00B33C();
		return;
	case func_00B366_ADDRESS:
		func_00B366();
		return;
	case func_00B370_ADDRESS:
		func_00B370();
		return;
	case func_00B37A_ADDRESS:
		func_00B37A();
		return;
	case func_00B382_ADDRESS:
		func_00B382();
		return;
	}
}

void func_00B308(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D08 + 1u);
	if (TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 1)) < d7)
		d7 = 0u;
	unk_105D08 = d7;
	unreached_00b680();
	unreached_00b720();
}

void func_00B33C(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D08;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = TABLE16(data_00b334, (uint32_t)(int16_t)((uint32_t)unk_105D06 << 1));
	unk_105D08 = d7;
	unreached_00b680();
	unreached_00b720();
}

void func_00B366(void)
{
	unk_105D02++;
	unreached_00b720();
}

void func_00B370(void)
{
	unk_105D02--;
	unreached_00b720();
}

void func_00B37A(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B382(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B38A(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b396_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B3B2_ADDRESS:
		func_00B3B2();
		return;
	case func_00B3D0_ADDRESS:
		func_00B3D0();
		return;
	case func_00B3EA_ADDRESS:
		func_00B3EA();
		return;
	case func_00B3F4_ADDRESS:
		func_00B3F4();
		return;
	case func_00B3FE_ADDRESS:
		func_00B3FE();
		return;
	case func_00B406_ADDRESS:
		func_00B406();
		return;
	}
}

void func_00B3B2(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0A + 1u);
	if (d7 > 0xFu)
		d7 = 0u;
	unk_105D0A = d7;
	unreached_00b680();
	unreached_00b720();
}

void func_00B3D0(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0A;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0xFu;
	unk_105D0A = d7;
	unreached_00b680();
	unreached_00b720();
}

void func_00B3EA(void)
{
	unk_105D02++;
	unreached_00b720();
}

void func_00B3F4(void)
{
	unk_105D02--;
	unreached_00b720();
}

void func_00B3FE(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B406(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B40E(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b41a_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B436_ADDRESS:
		func_00B436();
		return;
	case func_00B454_ADDRESS:
		func_00B454();
		return;
	case func_00B46E_ADDRESS:
		func_00B46E();
		return;
	case func_00B478_ADDRESS:
		func_00B478();
		return;
	case func_00B482_ADDRESS:
		func_00B482();
		return;
	case func_00B48A_ADDRESS:
		func_00B48A();
		return;
	}
}

void func_00B436(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0C + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D0C = d7;
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B454(void)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = unk_105D0C;
	d7 = (uint16_t)(t1 - 1u);
	if (t1 == 0u)
		d7 = 0x1Fu;
	unk_105D0C = d7;
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B46E(void)
{
	unk_105D02++;
	unreached_00b720();
}

void func_00B478(void)
{
	unk_105D02--;
	unreached_00b720();
}

void func_00B482(void)
{
	unreached_00b6d0();
	unreached_00b720();
}

void func_00B48A(void)
{
	unreached_00b6b0();
	unreached_00b720();
}

void func_00B492(void)
{
	uint32_t a6 = 0;

	a6 = colour_editor_keys_00b49e_ADDRESS;
	a6 = func_00B59A(a6);
	switch (a6)
	{
	case func_00B258_ADDRESS:
		func_00B258();
		return;
	case func_00B4BA_ADDRESS:
		func_00B4BA();
		return;
	case func_00B4D8_ADDRESS:
		func_00B4D8();
		return;
	case func_00B4F2_ADDRESS:
		func_00B4F2();
		return;
	case func_00B4FC_ADDRESS:
		func_00B4FC();
		return;
	case func_00B506_ADDRESS:
		func_00B506();
		return;
	case func_00B50E_ADDRESS:
		func_00B50E();
		return;
	}
}

void func_00B4BA(void)
{
	uint16_t d7 = 0;

	d7 = (uint16_t)(unk_105D0E + 1u);
	if (d7 > 0x1Fu)
		d7 = 0u;
	unk_105D0E = d7;
	unreached_00b6b0();
	unreached_00b720();
}
