/**
 *    Name:        game_02.c
 *    Description: the game's functions, part 02 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0063AA(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_0063C6(&ignored, &ignored_2);
	func_0063DC(&ignored, &ignored_2);
	func_0063F2(&ignored, &ignored_2);
	func_006408(&ignored, &ignored_2);
	func_0063BA();
}

void func_0063BA(void)
{
	uint32_t a6 = 0, count = 0, ignored = 0;

	count = 0x7Fu;
	a6 = unk_104300_ADDRESS;
	func_00641C(a6, &count, &ignored);
}

void func_0063C6(uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t a6 = 0, ignored = 0;

	*p_d0 = 1u;
	a6 = unk_104200_ADDRESS;
	func_00641C(a6, p_d0, &ignored);
	*p_d0 = 0x34u;
	a6 = unk_10420B_ADDRESS;
	func_00641C(a6, p_d0, p_d1);
}

void func_0063DC(uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t a6 = 0, ignored = 0;

	*p_d0 = 1u;
	a6 = unk_104240_ADDRESS;
	func_00641C(a6, p_d0, &ignored);
	*p_d0 = 0x34u;
	a6 = unk_10424B_ADDRESS;
	func_00641C(a6, p_d0, p_d1);
}

void func_0063F2(uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t a6 = 0, ignored = 0;

	*p_d0 = 1u;
	a6 = unk_104280_ADDRESS;
	func_00641C(a6, p_d0, &ignored);
	*p_d0 = 0x34u;
	a6 = unk_10428B_ADDRESS;
	func_00641C(a6, p_d0, p_d1);
}

void func_006408(uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t a6 = 0, ignored = 0;

	*p_d0 = 1u;
	a6 = unk_1042C0_ADDRESS;
	func_00641C(a6, p_d0, &ignored);
	*p_d0 = 0x34u;
	a6 = unk_1042CB_ADDRESS;
	func_00641C(a6, p_d0, p_d1);
}

void func_00641C(uint32_t a6, uint32_t *p_count, uint32_t *p_d1)
{
	uint16_t count = (uint16_t)*p_count;
	uint16_t t1 = 0;

	*p_d1 = 0u;
	do
	{
		mem_write8(a6, *p_d1);
		t1 = count - 1u;
		count = t1;
		a6++;
	} while (t1 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

uint32_t func_006426(uint32_t d0)
{
	uint32_t a6 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	if (unk_104161 != 0u)
	{
		d0 = func_006578(d0);
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		unk_104068 = unk_104058;
		unk_104069 = unk_104059;
		unk_10406A = unk_10405A;
		unk_10406B = unk_10405B;
		return d0;
	}
	if (unk_10418C == 0u)
	{
		unk_10406C = unk_104068;
		unk_10406D = unk_104069;
		unk_10406E = unk_10406A;
		unk_10406F = unk_10406B;
		a6 = unk_10417C;
		t1 = unk_104178;
		unk_104178 = t1 - 1u;
		if (t1 == 1u)
		{
			d0 = (d0 & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104178 = mem_read8(a6);
			unk_1041E0 = d0;
			d0 = d0 & ~0xC0u;
			unk_104068 = d0;
			unk_10417C = a6 + 1u;
			d0 = func_006700(d0);
		}
		a6 = unk_104180;
		t2 = unk_104179;
		unk_104179 = t2 - 1u;
		if (t2 == 1u)
		{
			d0 = (d0 & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_104179 = mem_read8(a6);
			unk_1041E0 = d0;
			d0 = d0 & ~0xC0u;
			unk_104069 = d0;
			unk_104180 = a6 + 1u;
			d0 = func_006732(d0);
		}
		a6 = unk_104184;
		t3 = unk_10417A;
		unk_10417A = t3 - 1u;
		if (t3 == 1u)
		{
			d0 = (d0 & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417A = mem_read8(a6);
			unk_1041E0 = d0;
			d0 = d0 & ~0xC0u;
			unk_10406A = d0;
			unk_104184 = a6 + 1u;
			d0 = func_006764(d0);
		}
		a6 = unk_104188;
		t4 = unk_10417B;
		unk_10417B = t4 - 1u;
		if (t4 == 1u)
		{
			d0 = (d0 & ~0xFFu) | mem_read8(a6);
			a6++;
			unk_10417B = mem_read8(a6);
			unk_1041E0 = d0;
			d0 = d0 & ~0xC0u;
			unk_10406B = d0;
			unk_104188 = a6 + 1u;
			d0 = func_006796(d0);
		}
		return d0;
	}
	unk_10406C = unk_104068;
	unk_10406D = unk_104069;
	unk_10406E = unk_10406A;
	unk_10406F = unk_10406B;
	unk_104068 = unk_104058;
	unk_104069 = unk_104059;
	unk_10406A = unk_10405A;
	unk_10406B = unk_10405B;
	return d0;
}

uint32_t func_006578(uint32_t d0)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	d0 = func_006588(d0);
	d0 = func_0065E6(d0);
	d0 = func_006644(d0);
	a6 = unk_107C00;
	d0 = (d0 & ~0xFFu) | unk_10405B;
	d0 = d0 & ~0xBFu;
	d0 = d0 | (unk_10405B & 0x3Fu);
	if ((uint8_t)d0 == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, d0);
			mem_write8(a6 + 1u, 1u);
			unk_107C00 = a6;
			return d0;
		}
		mem_write8(a6 + 1u, d1);
		return d0;
	}
	a6 += 2u;
	mem_write8(a6, d0);
	unk_1041E0 = d0;
	mem_write8(a6 + 1u, 1u);
	unk_107C00 = a6;
	return func_006796(d0);
}

uint32_t func_006588(uint32_t d0)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107000;
	d0 = (d0 & ~0xFFu) | unk_104058;
	d0 = d0 & ~0xBFu;
	d0 = d0 | (unk_104058 & 0x3Fu);
	if ((uint8_t)d0 == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, d0);
			mem_write8(a6 + 1u, 1u);
			unk_107000 = a6;
			return d0;
		}
		mem_write8(a6 + 1u, d1);
		return d0;
	}
	a6 += 2u;
	mem_write8(a6, d0);
	unk_1041E0 = d0;
	mem_write8(a6 + 1u, 1u);
	unk_107000 = a6;
	return func_006700(d0);
}

uint32_t func_0065E6(uint32_t d0)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107400;
	d0 = (d0 & ~0xFFu) | unk_104059;
	d0 = d0 & ~0xBFu;
	d0 = d0 | (unk_104059 & 0x3Fu);
	if ((uint8_t)d0 == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, d0);
			mem_write8(a6 + 1u, 1u);
			unk_107400 = a6;
			return d0;
		}
		mem_write8(a6 + 1u, d1);
		return d0;
	}
	a6 += 2u;
	mem_write8(a6, d0);
	unk_1041E0 = d0;
	mem_write8(a6 + 1u, 1u);
	unk_107400 = a6;
	return func_006732(d0);
}

uint32_t func_006644(uint32_t d0)
{
	uint8_t d1 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	a6 = unk_107800;
	d0 = (d0 & ~0xFFu) | unk_10405A;
	d0 = d0 & ~0xBFu;
	d0 = d0 | (unk_10405A & 0x3Fu);
	if ((uint8_t)d0 == mem_read8(a6))
	{
		t1 = mem_read8(a6 + 1u) + 1u;
		d1 = t1;
		if (t1 == 0u)
		{
			a6 += 2u;
			mem_write8(a6, d0);
			mem_write8(a6 + 1u, 1u);
			unk_107800 = a6;
			return d0;
		}
		mem_write8(a6 + 1u, d1);
		return d0;
	}
	a6 += 2u;
	mem_write8(a6, d0);
	unk_1041E0 = d0;
	mem_write8(a6 + 1u, 1u);
	unk_107800 = a6;
	return func_006764(d0);
}

uint32_t func_006700(uint32_t d0)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 1u) == 0u)
	{
		unk_104170 |= 1u;
		unk_104172 |= 1u;
		func_0063C6(&d0, &ignored);
		unk_104200 = 1u;
	}
	return d0;
}

uint32_t func_006732(uint32_t d0)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 2u) == 0u)
	{
		unk_104170 |= 2u;
		unk_104172 |= 2u;
		func_0063DC(&d0, &ignored);
		unk_104240 = 1u;
	}
	return d0;
}

uint32_t func_006764(uint32_t d0)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 4u) == 0u)
	{
		unk_104170 |= 4u;
		unk_104172 |= 4u;
		func_0063F2(&d0, &ignored);
		unk_104280 = 1u;
	}
	return d0;
}

uint32_t func_006796(uint32_t d0)
{
	uint32_t ignored = 0;

	if ((unk_1041E0 & 0x40u) != 0u && (unk_104170 & 8u) == 0u)
	{
		unk_104170 |= 8u;
		unk_104172 |= 8u;
		func_006408(&d0, &ignored);
		unk_1042C0 = 1u;
	}
	return d0;
}

void func_0067C8(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	func_0025C0();
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_0067F4(d0, d2, d3, d4, a2);
		return;
	case 1:
		func_006940(d0, d2, d3, d4, a2);
		return;
	case 2:
		func_006A9E(d0, d2, d3, d4, a2);
		return;
	case 3:
		func_006B36();
		return;
	}
}

void func_0067F4(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		func_00681E();
		return;
	case 1:
		func_006842();
		return;
	case 2:
		func_0068B0();
		return;
	case 3:
		func_0068DA(d0, d2, d3, d4);
		return;
	case 4:
		func_006920(d0, d2, d3, d4, a2);
		return;
	}
}

void func_00681E(void)
{
	uint16_t d7 = 0;

	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
	unk_10432C++;
	unk_10400D++;
}

void func_006842(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C070B, 0x26u);
		d7 = (unk_1040A0 & 0xFu) | 0x70u;
		unk_1040A0 = d7;
		io_write8(IO_1C0301, d7);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		unk_10400D++;
		a6 = palette_record_00d1bc_ADDRESS;
		func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
		a6 = palette_record_06cff2_ADDRESS;
		func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
		a6 = colour_cycles_010da4_ADDRESS;
		func_00CDE0(a6);
		unk_10400C = 0x50u;
		d7_2 = 0xF5Fu;
		func_002666(d7_2);
	}
}

void func_0068B0(void)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	unk_10400D++;
	d7 = 0xFDFu;
	func_002666(d7);
	d7 = 0x601u;
	func_002666(d7);
	d7 = 0x1A00u;
	func_002666(d7);
	unk_1060AC = 1u;
}

void func_0068DA(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4)
{
	uint8_t d7 = 0;
	uint32_t a2 = 0, a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	func_00465C(&ignored, &d3, &d4, &ignored_2, &ignored_3, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	if (unk_1060AC == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		func_0074B4();
		func_007566();
		a2 = func_0073CC();
		d0 = func_00747E(d0);
		func_007366(d0, d2, d3, d4, a2, a5);
		d7 = 0x8Cu;
		func_00B18C(d7, 0u);
	}
}

void func_006920(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00465C(&ignored, &d3, &d4, &ignored_2, &ignored_3, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006940(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	func_00465C(&ignored, &d3, &d4, &ignored_2, &ignored_3, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		func_006970(d0, d2, d3, d4, a2, a5);
		return;
	case 1:
		func_00698E(d0, d2, d3, d4, a2, a5);
		return;
	case 2:
		func_006A12(d0, d2, d3, d4, a2, a5);
		return;
	case 3:
		func_006A34(d0, d2, d3, d4, a2, a5);
		return;
	case 4:
		func_006A58(d0, d2, d3, d4, a2, a5);
		return;
	}
}

void func_006970(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint16_t d7 = 0;

	d7 = 0xF60u;
	func_002666(d7);
	unk_10400D++;
	unk_10400C = 0x80u;
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_00698E(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 != 1u)
		return;
	io_write8(SPRITES_180031, 1u);
	io_write8(SPRITES_180027, 0u);
	io_write8(SPRITES_180131, 1u);
	io_write8(SPRITES_180127, 1u);
	io_write8(SPRITES_180231, 1u);
	io_write8(SPRITES_180227, 2u);
	io_write8(SPRITES_180331, 1u);
	io_write8(SPRITES_180327, 0u);
	io_write8(SPRITES_180431, 1u);
	io_write8(SPRITES_180427, 1u);
	io_write8(SPRITES_180531, 1u);
	io_write8(SPRITES_180527, 2u);
	io_write8(SPRITES_180631, 1u);
	io_write8(SPRITES_180627, 0u);
	io_write8(SPRITES_180731, 1u);
	io_write8(SPRITES_180727, 2u);
	unk_10400D++;
	unk_10400C = 1u;
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006A12(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		func_0075A4();
		unk_10400D++;
		unk_10400C = 0xF8u;
	}
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006A34(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		d7 = 0xFE0u;
		func_002666(d7);
		func_0075C6();
		unk_10400D++;
	}
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006A58(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
	{
		func_007366(d0, d2, d3, d4, a2, a5);
		return;
	}
	if (unk_1040A0 <= 0xFu)
	{
		func_00712A();
		unk_10400B++;
		unk_10400D = 0u;
	}
	else
	{
		unk_1040A0 -= 0x10u;
		io_write8(IO_1C0301, unk_1040A0);
		unk_10400C = 8u;
	}
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006A9E(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	uint16_t d7 = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	func_00465C(&ignored, &d3, &d4, &ignored_2, &ignored_3, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	d7 = (uint16_t)((uint32_t)(int8_t)unk_10400D << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_006AC6(d0, d2, d3, d4, d7, a2, a5);
		return;
	case 4:
		func_006AE0(d0, d2, d3, d4, d7, a2, a5);
		return;
	case 8:
		func_006B1A(d0, d2, d3, d4, a2, a5);
		return;
	}
}

void func_006AC6(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint16_t d7, uint32_t a2, uint32_t a5)
{
	d0 = func_006426(d0);
	d0 = func_0070CA(d0);
	func_00714E(d7);
	func_007366(d0, d2, d3, d4, a2, a5);
}

void func_006AE0(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint16_t d7, uint32_t a2, uint32_t a5)
{
	uint8_t d7_2 = 0;
	uint8_t t1 = 0;

	d0 = func_006426(d0);
	d0 = func_0070CA(d0);
	func_00714E(d7);
	func_007366(d0, d2, d3, d4, a2, a5);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		unk_10400C = 0x40u;
		d7_2 = 0xFEu;
		func_00B18C(d7_2, 0u);
	}
}

void func_006B1A(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint8_t t1 = 0;

	func_007366(d0, d2, d3, d4, a2, a5);
	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400B++;
		unk_10400D = 0u;
	}
}

void func_006B36(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	switch ((uint32_t)(int8_t)unk_10400D)
	{
	case 0:
		func_006B6A();
		return;
	case 1:
		func_006BA8();
		return;
	case 2:
		func_006C34();
		return;
	case 3:
		func_006E4C();
		return;
	case 4:
		func_006FCE();
		return;
	case 5:
		func_0070AE();
		return;
	}
}

void func_006B6A(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if (unk_1040A0 >= 0x70u)
	{
		unk_10400D++;
		unk_10400C = 8u;
		return;
	}
	unk_1040A0 += 0x10u;
	io_write8(IO_1C0301, unk_1040A0);
	unk_10400C = 4u;
}

void func_006BA8(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		a6 = bonus_total_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a6 = bonus_1up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a6 = bonus_2up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a6 = bonus_3up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		a6 = bonus_4up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		unk_10400D++;
		unk_10400C = 0xA0u;
	}
}

void func_006C34(void)
{
	uint8_t d4 = 0, d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_10400D++;
		return;
	}
	if ((unk_10400C & 0xFu) < 4u)
	{
		if ((unk_104170 & 1u) != 0u)
		{
			a6 = bonus_hits_1up_text_ADDRESS;
			func_0093B0(a6);
		}
		if ((unk_104170 & 2u) != 0u)
		{
			a6 = bonus_hits_2up_text_ADDRESS;
			func_0093B0(a6);
		}
		if ((unk_104170 & 4u) != 0u)
		{
			a6 = bonus_hits_3up_text_ADDRESS;
			func_0093B0(a6);
		}
		if ((unk_104170 & 8u) != 0u)
		{
			a6 = bonus_hits_4up_text_ADDRESS;
			func_0093B0(a6);
		}
		return;
	}
	if ((unk_104170 & 1u) != 0u)
	{
		if (unk_105820 != 0x32u)
		{
			a6 = bonus_hits_1up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
			d4 = rom_006DE0;
			d7 = unk_105820;
			a4 = bonus_hits_1up_text + 0x10u;
			func_00959E(d4, d7, a4);
		}
		else
		{
			a6 = bonus_perfect_1up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 2u) != 0u)
	{
		if (unk_105821 != 0x32u)
		{
			a6 = bonus_hits_2up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
			d4 = rom_006DEE;
			d7 = unk_105821;
			a4 = bonus_hits_2up_text + 0x10u;
			func_00959E(d4, d7, a4);
		}
		else
		{
			a6 = bonus_perfect_2up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 4u) != 0u)
	{
		if (unk_105822 != 0x32u)
		{
			a6 = bonus_hits_3up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
			d4 = rom_006DFC;
			d7 = unk_105822;
			a4 = bonus_hits_3up_text + 0x10u;
			func_00959E(d4, d7, a4);
		}
		else
		{
			a6 = bonus_perfect_3up_text_ADDRESS;
			func_0093A8(a6, &ignored, &ignored_2);
		}
	}
	if ((unk_104170 & 8u) == 0u)
		return;
	if (unk_105823 != 0x32u)
	{
		a6 = bonus_hits_4up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
		d4 = rom_006E0A;
		d7 = unk_105823;
		a4 = bonus_hits_4up_text + 0x10u;
		func_00959E(d4, d7, a4);
	}
	else
	{
		a6 = bonus_perfect_4up_text_ADDRESS;
		func_0093A8(a6, &ignored, &ignored_2);
	}
}

void func_006E4C(void)
{
	uint8_t d4 = 0;
	uint16_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;

	a6 = bonus_reward_text_ADDRESS;
	func_0093A8(a6, &ignored, &ignored_2);
	if ((unk_104170 & 1u) != 0u)
	{
		a6 = text_006fae_ADDRESS;
		func_0093A8(a6, &a4, &ignored_2);
		d7 = unk_105820;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105820 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		d4 = 3u;
		func_009622(d4, d7, a4);
		unk_105824 = unk_105820 * 3u;
	}
	if ((unk_104170 & 2u) != 0u)
	{
		a6 = text_006fb6_ADDRESS;
		func_0093A8(a6, &a4, &ignored_2);
		d7 = unk_105821;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105821 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		d4 = 3u;
		func_009622(d4, d7, a4);
		unk_105826 = unk_105821 * 3u;
	}
	if ((unk_104170 & 4u) != 0u)
	{
		a6 = text_006fbe_ADDRESS;
		func_0093A8(a6, &a4, &ignored_2);
		d7 = unk_105822;
		if (d7 == 0x32u)
		{
			d7 = (uint8_t)((uint32_t)d7 << 1);
			unk_105822 = (uint8_t)d7;
		}
		d7 = (uint16_t)(d7 * 0x12Cu);
		d4 = 3u;
		func_009622(d4, d7, a4);
		unk_105828 = unk_105822 * 3u;
	}
	if ((unk_104170 & 8u) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x20u;
		unk_10400E = 0u;
		return;
	}
	a6 = text_006fc6_ADDRESS;
	func_0093A8(a6, &a4, &ignored_2);
	d7 = unk_105823;
	if (d7 == 0x32u)
	{
		d7 = (uint8_t)((uint32_t)d7 << 1);
		unk_105823 = (uint8_t)d7;
	}
	d7 = (uint16_t)(d7 * 0x12Cu);
	d4 = 3u;
	func_009622(d4, d7, a4);
	unk_10582A = unk_105823 * 3u;
	unk_10400D++;
	unk_10400C = 0x20u;
	unk_10400E = 0u;
}

void func_006FCE(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 > 1u)
		return;
	if ((unk_104170 & 1u) != 0u && unk_105824 != 0u)
	{
		d7 = 0x412u;
		func_002666(d7);
		unk_105824--;
	}
	if ((unk_104170 & 2u) != 0u && unk_105826 != 0u)
	{
		d7 = 0x422u;
		func_002666(d7);
		unk_105826--;
	}
	if ((unk_104170 & 4u) != 0u && unk_105828 != 0u)
	{
		d7 = 0x442u;
		func_002666(d7);
		unk_105828--;
	}
	if ((unk_104170 & 8u) != 0u && unk_10582A != 0u)
	{
		d7 = 0x482u;
		func_002666(d7);
		unk_10582A--;
	}
	if ((unk_10400E & 1u) == 0u)
	{
		d7_2 = 0x25u;
		func_00B18C(d7_2, 0u);
	}
	unk_10400C = 2u;
	unk_10400E--;
	if ((uint16_t)(unk_105824 + unk_105826 + unk_105828 + unk_10582A) == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x10u;
	}
}

void func_0070AE(void)
{
	uint8_t t1 = 0;

	t1 = unk_10400C;
	unk_10400C = t1 - 1u;
	if (t1 == 1u)
	{
		unk_104009++;
		unk_10400B = 0u;
		unk_10400D = 0u;
	}
}

uint32_t func_0070CA(uint32_t d0)
{
	uint32_t a0 = 0, a1 = 0;

	a0 = SPRITE_RAM + 0xE00u;
	a1 = unk_104068_ADDRESS;
	d0 &= ~0xFFFFu;
	func_007116((uint8_t)d0, a0, a1);
	a0 = SPRITE_RAM + 0xF00u;
	a1 = unk_104069_ADDRESS;
	d0 |= 1u;
	func_007116((uint8_t)d0, a0, a1);
	a0 = SPRITE_RAM + 0x1000u;
	a1 = unk_10406A_ADDRESS;
	d0 = (d0 & ~0xFFFFu) | 2u;
	func_007116((uint8_t)d0, a0, a1);
	a0 = SPRITE_RAM + 0x1100u;
	a1 = unk_10406B_ADDRESS;
	d0 = (d0 & ~0xFFFFu) | 3u;
	func_007116((uint8_t)d0, a0, a1);
	return d0;
}

void func_007116(uint8_t d0, uint32_t a0, uint32_t a1)
{
	if ((unk_104170 & shl32(1u, (int)((uint8_t)d0))) != 0u)
	{
		io_write8(a0 + 0x40u, mem_read8(a1));
		io_write8(a0 + 0x41u, mem_read8(a1 + 4u));
	}
}

void func_00712A(void)
{
	uint32_t a3 = 0;

	a3 = TABLE32(data_0071ca, (uint32_t)(int16_t)((unk_10432C - 1u) << 2));
	unk_10581B = mem_read8(a3);
	unk_10581C = a3 + 1u;
}

void func_00714E(uint32_t d7)
{
	uint32_t a3 = 0, a4 = 0;
	uint8_t t1 = 0;

	if (unk_10581B == 0u)
		return;
	t1 = unk_10581B;
	unk_10581B = t1 - 1u;
	if (t1 != 1u)
		return;
	a3 = unk_10581C;
	d7 = (d7 & ~0xFFu) | mem_read8(a3);
	a3++;
	if ((uint8_t)d7 > 7u)
	{
		d7 = func_014526(d7);
		d7 = d7 & 7u;
	}
	for (;;)
	{
		a4 = 0x180000u + (int16_t)((uint32_t)(uint8_t)d7 << 8);
		if (io_read8(a4 + 0x31u) == 0u)
			break;
		d7 = (d7 + 1u) & 7u;
	}
	io_write8(a4 + 0x31u, 1u);
	io_write8(a4 + 0x27u, mem_read8(a3));
	a3 += 2u;
	unk_10581B = mem_read8(a3);
	unk_10581C = a3 + 1u;
	unk_10581A++;
	if (unk_10581B == 0u)
	{
		unk_10400D++;
		unk_10400C = 0x60u;
		return;
	}
}

void func_007366(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2, uint32_t a5)
{
	uint16_t d7 = 0;
	uint32_t a0 = 0, a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	a0 = SPRITE_RAM;
	do
	{
		if (io_read8(a0 + 2u) == 0u)
			a0 += 0x80u;
		else
		{
			d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x31u) << 2);
			a1 = a0 + 0x80u;
			switch ((uint32_t)(int8_t)io_read8(a0 + 0x20u))
			{
			case 0:
				d4 = func_007A68(d4, d7, a0);
				break;
			case 1:
				func_007C80(d7, a0, &d4, &a5);
				break;
			case 2:
				func_007DA8(d7, a0);
				break;
			case 3:
				func_0075D2(d7, a0, &d0, &d2, &d4, &a5);
				break;
			case 4:
				func_007E08(d7, a0);
				break;
			}
			func_013032(&d0, &ignored, &d2, &d3, &d4, &ignored_2, &ignored_3, &a0, &a1, &a2, &ignored_4, &ignored_5, &a5, &ignored_6, &ignored_7);
			func_01431C(a0);
			func_014386(&d0, &ignored_3, &ignored_8, &a0);
		}
	} while (a0 < SPRITE_RAM + 0x1300u);
	func_012FC4();
}

uint32_t func_0073CC(void)
{
	uint32_t a2 = 0;

	a2 = SPRITE_RAM + 0x1000u;
	io_write8(SPRITES_180E20, 3u);
	io_write8(SPRITES_180E21, 2u);
	io_write16(SPRITES_180E22, 0u);
	io_write8(SPRITES_180E76, 0u);
	io_write8(SPRITES_180E77, unk_1041A4);
	io_write16(SPRITES_180E02, 0x4100u);
	io_write16(SPRITES_180E82, 0x4100u);
	io_write8(SPRITES_180F20, 3u);
	io_write8(SPRITES_180F21, 2u);
	io_write16(SPRITES_180F22, 1u);
	io_write8(SPRITES_180F76, 0u);
	io_write8(SPRITES_180F77, unk_1041A5);
	io_write16(SPRITES_180F02, 0x4100u);
	io_write16(SPRITES_180F82, 0x4100u);
	io_write8(SPRITES_181020, 3u);
	io_write8(SPRITES_181021, 2u);
	io_write16(SPRITES_181022, 2u);
	io_write8(SPRITES_181076, 0u);
	io_write8(SPRITES_181077, unk_1041A6);
	io_write16(SPRITES_181002, 0x4100u);
	io_write16(SPRITES_181082, 0x4100u);
	io_write8(SPRITES_181120, 3u);
	io_write8(SPRITES_181121, 2u);
	io_write16(SPRITES_181122, 3u);
	io_write8(SPRITES_181176, 0u);
	io_write8(SPRITES_181177, unk_1041A7);
	io_write16(SPRITES_181102, 0x4100u);
	io_write16(SPRITES_181182, 0x4100u);
	return a2;
}

uint32_t func_00747E(uint32_t count)
{
	uint32_t a0 = 0;
	uint16_t t1 = 0;

	a0 = SPRITE_RAM;
	count = (count & ~0xFFFFu) | 7u;
	do
	{
		io_write16(a0 + 2u, 0x4100u);
		io_write16(a0 + 0x82u, 0x4100u);
		io_write8(a0 + 0x20u, 0u);
		io_write8(a0 + 0x21u, 2u);
		io_write8(a0 + 0x26u, 7u - count);
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
		a0 += 0x100u;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_0074B4(void)
{
	io_write8(SPRITES_180820, 1u);
	io_write8(SPRITES_180821, 2u);
	io_write16(SPRITES_180822, 0u);
	io_write8(SPRITES_180876, 0u);
	io_write8(SPRITES_180877, unk_1041A4);
	io_write16(SPRITES_180802, 0xC100u);
	io_write16(SPRITES_180882, 0xC100u);
	io_write8(SPRITES_180920, 1u);
	io_write8(SPRITES_180921, 2u);
	io_write16(SPRITES_180922, 1u);
	io_write8(SPRITES_180976, 0u);
	io_write8(SPRITES_180977, unk_1041A5);
	io_write16(SPRITES_180902, 0xC100u);
	io_write16(SPRITES_180982, 0xC100u);
	io_write8(SPRITES_180A20, 1u);
	io_write8(SPRITES_180A21, 2u);
	io_write16(SPRITES_180A22, 2u);
	io_write8(SPRITES_180A76, 0u);
	io_write8(SPRITES_180A77, unk_1041A6);
	io_write16(SPRITES_180A02, 0xC100u);
	io_write16(SPRITES_180A82, 0xC100u);
	io_write8(SPRITES_180B20, 1u);
	io_write8(SPRITES_180B21, 2u);
	io_write16(SPRITES_180B22, 3u);
	io_write8(SPRITES_180B76, 0u);
	io_write8(SPRITES_180B77, unk_1041A7);
	io_write16(SPRITES_180B02, 0xC100u);
	io_write16(SPRITES_180B82, 0xC100u);
}

void func_007566(void)
{
	io_write8(SPRITES_180C20, 2u);
	io_write8(SPRITES_180C21, 1u);
	io_write16(SPRITES_180C22, 0u);
	io_write16(SPRITES_180C02, 0xC100u);
	io_write8(SPRITES_180CA0, 2u);
	io_write8(SPRITES_180CA1, 1u);
	io_write16(SPRITES_180CA2, 1u);
	io_write16(SPRITES_180C82, 0xC100u);
}

void func_0075A4(void)
{
	io_write8(SPRITES_181220, 4u);
	io_write8(SPRITES_181221, 2u);
	io_write16(SPRITES_181202, 0xC100u);
	io_write16(SPRITES_181282, 0xC100u);
}

void func_0075C6(void)
{
	io_write8(SPRITES_181231, io_read8(SPRITES_181231) + 1u);
}

void func_0075D2(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0075F8(a0, &d0, &d2, p_d4);
		break;
	case 4:
		*p_d4 = func_007784(*p_d4, a0);
		break;
	case 8:
		func_0077E6(a0, &d0, &d2, p_a5);
		break;
	case 12:
		func_007A38(a0);
		break;
	case 16:
		func_007A5C(a0);
		break;
	}
	io_write16(a0 + 0x40u, 0u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0075F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d4)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d4 = 0, d6 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(a0 + 0x40u) & 0xFu;
	io_write8(a0 + 0x26u, (uint8_t)d4);
	if (d4 == 0u)
	{
		io_write32(a0 + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)io_read16(a0 + 0x22u) << 2)));
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
	}
	else if (unk_10582C != 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x30u, 4u);
	}
	else
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
		io_write8(a0 + 6u, 0x40u);
		io_write8(a0 + 0x86u, 0x40u);
		d0 = io_read16(a0 + 0x22u);
		a6 = TABLE32(data_0076f4, (uint32_t)(int16_t)((uint32_t)d0 << 2));
		d6 = (uint16_t)((uint32_t)data_0077ce[d4] << 2);
		io_write16(a0 + 0x50u, mem_read16(a6 + d6));
		io_write16(a0 + 0x54u, mem_read16(a6 + 2u + d6));
		io_write8(a0 + 0xFu, 0x20u);
		io_write8(a0 + 0x8Fu, 0x20u);
		d2 = io_read16(a0 + 0x76u);
		io_write8(a0 + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write8(a0 + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write32(a0 + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		d4 = io_read8(a0 + 0x40u);
		d4 = d4 ^ io_read8(a0 + 0x41u);
		d4 = d4 & io_read8(a0 + 0x41u);
		t1 = d4 & 0x10u;
		d4 = t1;
		if (t1 != 0u)
		{
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			io_write8(a0 + 0x30u, 1u);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

uint32_t func_007784(uint32_t d4, uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t d4_2 = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 != 1u)
		return d4;
	d4_2 = io_read8(a0 + 0x40u);
	d4_2 = d4_2 & io_read8(a0 + 0x41u);
	t2 = d4_2 & 0xFu;
	d4 = t2;
	if (t2 == 0u)
		d4 = io_read8(a0 + 0x26u);
	io_write8(a0 + 0x26u, d4);
	io_write8(a0 + 0x26u, data_0077ce[d4]);
	d7 = (uint8_t)TABLE16(data_0077de, (uint32_t)(int16_t)((uint32_t)io_read16(a0 + 0x76u) << 1));
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0077E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_a5)
{
	uint16_t d0 = 0, d2 = 0, d6 = 0, d7 = 0;
	uint32_t a5 = 0, a6 = 0;

	a5 = 0x180000u + (int16_t)((uint32_t)io_read8(a0 + 0x26u) << 8);
	if (io_read8(a5 + 0x32u) == 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		d0 = io_read16(a0 + 0x22u);
		a6 = TABLE32(data_0079a8, (uint32_t)(int16_t)((uint32_t)d0 << 2));
		d6 = (uint16_t)((uint32_t)io_read8(a0 + 0x26u) << 2);
		io_write16(a0 + 0x50u, mem_read16(a6 + d6));
		io_write16(a0 + 0x54u, mem_read16(a6 + 2u + d6));
		d7 = data_007b56[io_read8(a0 + 0x26u)];
		io_write8(a0 + 0xFu, data_0078e6[d7]);
		io_write8(a0 + 0x8Fu, data_0078e6[d7]);
		d2 = io_read16(a0 + 0x76u);
		io_write8(a0 + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write8(a0 + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write32(a0 + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)((uint32_t)d0 << 2)));
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
	}
	else
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 6u, 0x40u);
		io_write8(a0 + 0x86u, 0x40u);
		d6 = (uint16_t)((uint32_t)io_read8(a0 + 0x26u) << 2);
		io_write16(a0 + 0x50u, data_0078ec[d6 / 2u]);
		io_write16(a0 + 0x54u, rom_0078EE[d6 / 2u]);
		d7 = data_007b56[io_read8(a0 + 0x26u)];
		io_write8(a0 + 0xFu, data_0078e6[d7]);
		io_write8(a0 + 0x8Fu, data_0078e6[d7]);
		d2 = io_read16(a0 + 0x76u);
		io_write8(a0 + 0x6Cu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		io_write8(a0 + 0xECu, TABLE8(data_00790c, (uint32_t)(int16_t)d2));
		d0 = io_read16(a0 + 0x22u);
		d7 = (uint16_t)((uint32_t)d0 << 2);
		io_write32(a0 + 0x4Cu, TABLE32(animation_bases_0078b6, (uint32_t)(int16_t)d7));
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x16u, 0u);
		a6 = TABLE32(data_0078c6, (uint32_t)(int16_t)d7);
		mem_write8(a6, mem_read8(a6) + 1u);
		mem_write8(TABLE32(data_0078d6, (uint32_t)(int16_t)d7) + 0x31u, 2u);
		io_write8(a5 + 0x31u, 0xFFu);
		io_write8(a5 + 0x32u, 0u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_a5 = a5;
}

void func_007A38(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write16(a0 + 0x4Eu, 0u);
		io_write16(a0 + 0x4Cu, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x30u, 1u);
	}
}

void func_007A5C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, 0u);
}

uint32_t func_007A68(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_007A90();
		return d4;
	case 4:
		return func_007A92(a0);
	case 8:
		return func_007B94(d4, a0);
	case 12:
		func_007BD8(a0);
		return d4;
	case 16:
		func_007C0E(a0);
		return d4;
	}
	unreachable();
}

void func_007A90(void)
{
}

uint32_t func_007A92(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t d4 = 0;

	io_write32(a0 + 0x4Cu, animation_table_008144_ADDRESS + 0x4u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	d4 = io_read8(a0 + 0x27u);
	d7 = data_007b42[d4];
	io_write8(a0 + 0x6Cu, d7);
	io_write8(a0 + 0xECu, d7);
	d4 = io_read8(a0 + 0x26u);
	d7 = data_007b46[d4];
	io_write8(a0 + 0x6Cu, io_read8(a0 + 0x6Cu) | d7);
	io_write8(a0 + 0xECu, io_read8(a0 + 0xECu) | d7);
	io_write8(a0 + 6u, data_007b4e[d4]);
	io_write8(a0 + 0x86u, data_007b4e[d4]);
	d7_2 = data_007b56[d4];
	io_write16(a0 + 0x22u, d7_2);
	io_write8(a0 + 0xFu, data_007b5e[d7_2]);
	io_write8(a0 + 0x8Fu, data_007b5e[d7_2]);
	d4 = (uint16_t)(d4 << 1);
	io_write16(a0 + 0x7Cu, data_007b64[d4 / 2u]);
	io_write8(a0 + 0x30u, 0x10u);
	d4 = (uint16_t)(d4 << 1);
	io_write16(a0 + 0x50u, data_007b74[d4 / 2u]);
	io_write16(a0 + 0x54u, rom_007B76[d4 / 2u]);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	io_write8(a0 + 0x32u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_007B94(uint32_t d4, uint32_t a0)
{
	uint32_t d4_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d4_2 = io_read8(a0 + 0x27u);
		if (unk_10400B == 1u)
			d4_2 = 3u;
		io_write8(a0 + 0x30u, data_007bd4[d4_2]);
		return d4_2;
	}
	if (io_read8(a0 + 0x30u) == 4u)
		io_write8(a0 + 0x32u, 1u);
	return d4;
}

void func_007BD8(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write16(a0 + 0x7Cu, 0u - data_007b64[io_read8(a0 + 0x26u)]);
		io_write8(a0 + 0x30u, 0x10u);
	}
}

void func_007C0E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 != 1u)
	{
		if (io_read8(a0 + 0x30u) == 4u)
			io_write8(a0 + 0x32u, 0u);
		return;
	}
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x31u, 0u);
	io_write16(a0 + 0x4Eu, 0u);
	io_write16(a0 + 0x4Cu, 0u);
}

void func_007C3C(uint32_t a0)
{
	uint8_t d7 = 0;

	mem_write8(a0 + 0x13u, 1u);
	mem_write8(a0 + 0x16u, 0x40u);
	mem_write16(a0 + 0x7Cu, 0u);
	mem_write8(a0 + 0x31u, mem_read8(a0 + 0x31u) - 1u);
	mem_write8(a0 + 0x30u, 0x10u);
	mem_write8(a0 + 0x32u, 0u);
	d7 = 0x6Fu;
	func_00B18C(d7, 0u);
}

void func_007C64(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = mem_read8(a0 + 0x30u);
	mem_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		mem_write8(a0 + 2u, mem_read8(a0 + 2u) & 0x7Fu);
		mem_write8(a0 + 0x82u, mem_read8(a0 + 0x82u) & 0x7Fu);
		mem_write8(a0 + 0x31u, 0u);
		mem_write16(a0 + 0x4Eu, 0u);
		mem_write16(a0 + 0x4Cu, 0u);
	}
}

void func_007C80(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_007C9C(a0, &d4, p_a5);
		break;
	case 4:
		func_007D32();
		break;
	case 8:
		func_007D34(a0, &d4, p_a5);
		break;
	case 12:
		func_007D86(a0);
		break;
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
}

void func_007C9C(uint32_t a0, uint32_t *p_d4, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint16_t d4 = 0;
	uint32_t a3 = 0, a4 = 0, left_caller = 0;

	io_write32(a0 + 0x4Cu, TABLE32(animation_bases_007d22, (uint32_t)(int16_t)((uint32_t)io_read16(a0 + 0x76u) << 2)));
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)((uint32_t)io_read16(a0 + 0x22u) << 2));
	io_write8(a0 + 0x21u, 2u);
	io_write16(a0 + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(a0 + 0x54u, mem_read16(a3));
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x86u, 0x80u);
	a3 += 2u;
	a4 = mem_read32(a3);
	d4 = mem_read16(a3 + 4u);
	d7 = 0u;
	memory_sp = memory_sp - 4u;
	func_008CCC((uint8_t)d4, d7, a4, p_a5, &left_caller);
	if (left_caller == 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		memory_sp = memory_sp + 4u;
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

void func_007D32(void)
{
}

void func_007D34(uint32_t a0, uint32_t *p_d4, uint32_t *p_a5)
{
	uint8_t d7_2 = 0;
	uint16_t d4 = 0, d7 = 0;
	uint32_t a3 = 0, a4 = 0, left_caller = 0;

	d7 = (uint16_t)((uint32_t)io_read16(a0 + 0x22u) << 2);
	a3 = TABLE32(data_007cea, (uint32_t)(int16_t)d7) + 4u;
	a4 = mem_read32(a3);
	d4 = mem_read16(a3 + 4u);
	d7_2 = mem_read8(TABLE32(data_0078c6, (uint32_t)(int16_t)d7));
	memory_sp = memory_sp - 4u;
	func_008CCC((uint8_t)d4, d7_2, a4, p_a5, &left_caller);
	if (left_caller == 0u)
	{
		io_write8(a0 + 0x6Cu, 0x2Cu);
		io_write8(a0 + 0xECu, 0x2Cu);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
		io_write8(a0 + 0x30u, 0xCu);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		memory_sp = memory_sp + 4u;
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
}

void func_007D86(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x6Cu, 0u);
		io_write8(a0 + 0xECu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
		io_write8(a0 + 0x31u, 1u);
	}
}

void func_007DA8(uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_007DBC(a0);
		return;
	case 4:
		func_007E06();
		return;
	}
}

void func_007DBC(uint32_t a0)
{
	uint32_t a3 = 0;

	a3 = TABLE32(base_records_007dea, (uint32_t)(int16_t)((uint32_t)io_read16(a0 + 0x22u) << 2));
	io_write8(a0 + 0x21u, 1u);
	io_write8(a0 + 6u, (uint8_t)mem_read16(a3));
	a3 += 2u;
	io_write16(a0 + 0x50u, mem_read16(a3));
	a3 += 2u;
	io_write16(a0 + 0x54u, mem_read16(a3));
	io_write32(a0 + 0x4Cu, mem_read32(a3 + 2u));
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_007E06(void)
{
}

void func_007E08(uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_007E20(a0);
		return;
	case 4:
		func_007E4C();
		return;
	case 8:
		func_007E4E(a0);
		return;
	}
}

void func_007E20(uint32_t a0)
{
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write16(a0 + 0x50u, 0x100u);
	io_write16(a0 + 0x54u, 0x68u);
	io_write32(a0 + 0x4Cu, animation_table_00801c_ADDRESS + 0x4u);
	io_write8(a0 + 0x18u, 1u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_007E4C(void)
{
}

void func_007E4E(uint32_t a0)
{
	io_write16(a0 + 2u, 0u);
}

void func_008476(uint8_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t count = *p_count;
	uint32_t a6 = *p_a6;
	uint32_t d1 = 0, d2 = 0;

	func_0084B6(&d1, &d2);
	if ((d7 & 1u) != 0u)
	{
		a6 = TILE_RAM + 0x1000u;
		func_0084C4(d1, d2, &d0, &count, &a6);
	}
	func_0084B6(&d1, &d2);
	if ((d7 & 2u) != 0u)
	{
		a6 = TILE_RAM + 0x2000u;
		func_00852C(d1, d2, &d0, &a6);
	}
	if ((d7 & 4u) != 0u)
	{
		a6 = TILE_RAM + 0x3000u;
		func_00852C(d1, d2, &d0, &a6);
	}
	unk_104136--;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d2 = d2;
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_a6 = a6;
}

void func_0084B6(uint32_t *p_d1, uint32_t *p_d2)
{
	*p_d1 = 0u;
	*p_d2 = 0x10101010u;
}

void func_0084C4(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint16_t count = 0;
	uint32_t a6_2 = 0, d0 = 0, d1_2 = 0, d2_2 = 0;
	uint16_t t1 = 0;

	d0 = 0xFu;
	func_008530(d1, d2, &d0, &a6);
	a6_2 = TILE_RAM;
	d1_2 = 0u;
	d2_2 = 0x90909090u;
	count = 0x1Fu;
	do
	{
		io_write8(a6_2, d1_2 >> 24);
		io_write8(a6_2 + 2u, d1_2 >> 16);
		io_write8(a6_2 + 4u, d1_2 >> 8);
		io_write8(a6_2 + 6u, d1_2);
		io_write8(a6_2 + 1u, d2_2 >> 24);
		io_write8(a6_2 + 3u, d2_2 >> 16);
		io_write8(a6_2 + 5u, d2_2 >> 8);
		io_write8(a6_2 + 7u, d2_2);
		io_write8(a6_2 + 8u, d1_2 >> 24);
		io_write8(a6_2 + 0xAu, d1_2 >> 16);
		io_write8(a6_2 + 0xCu, d1_2 >> 8);
		io_write8(a6_2 + 0xEu, d1_2);
		io_write8(a6_2 + 9u, d2_2 >> 24);
		io_write8(a6_2 + 0xBu, d2_2 >> 16);
		io_write8(a6_2 + 0xDu, d2_2 >> 8);
		io_write8(a6_2 + 0xFu, d2_2);
		io_write8(a6_2 + 0x10u, d1_2 >> 24);
		io_write8(a6_2 + 0x12u, d1_2 >> 16);
		io_write8(a6_2 + 0x14u, d1_2 >> 8);
		io_write8(a6_2 + 0x16u, d1_2);
		io_write8(a6_2 + 0x11u, d2_2 >> 24);
		io_write8(a6_2 + 0x13u, d2_2 >> 16);
		io_write8(a6_2 + 0x15u, d2_2 >> 8);
		io_write8(a6_2 + 0x17u, d2_2);
		io_write8(a6_2 + 0x18u, d1_2 >> 8);
		io_write8(a6_2 + 0x1Au, d1_2);
		io_write8(a6_2 + 0x19u, d2_2 >> 8);
		io_write8(a6_2 + 0x1Bu, d2_2);
		io_write8(a6_2 + 0x64u, d1_2 >> 24);
		io_write8(a6_2 + 0x66u, d1_2 >> 16);
		io_write8(a6_2 + 0x68u, d1_2 >> 8);
		io_write8(a6_2 + 0x6Au, d1_2);
		io_write8(a6_2 + 0x65u, d2_2 >> 24);
		io_write8(a6_2 + 0x67u, d2_2 >> 16);
		io_write8(a6_2 + 0x69u, d2_2 >> 8);
		io_write8(a6_2 + 0x6Bu, d2_2);
		io_write8(a6_2 + 0x6Cu, d1_2 >> 24);
		io_write8(a6_2 + 0x6Eu, d1_2 >> 16);
		io_write8(a6_2 + 0x70u, d1_2 >> 8);
		io_write8(a6_2 + 0x72u, d1_2);
		io_write8(a6_2 + 0x6Du, d2_2 >> 24);
		io_write8(a6_2 + 0x6Fu, d2_2 >> 16);
		io_write8(a6_2 + 0x71u, d2_2 >> 8);
		io_write8(a6_2 + 0x73u, d2_2);
		io_write8(a6_2 + 0x74u, d1_2 >> 24);
		io_write8(a6_2 + 0x76u, d1_2 >> 16);
		io_write8(a6_2 + 0x78u, d1_2 >> 8);
		io_write8(a6_2 + 0x7Au, d1_2);
		io_write8(a6_2 + 0x75u, d2_2 >> 24);
		io_write8(a6_2 + 0x77u, d2_2 >> 16);
		io_write8(a6_2 + 0x79u, d2_2 >> 8);
		io_write8(a6_2 + 0x7Bu, d2_2);
		io_write8(a6_2 + 0x7Cu, d1_2 >> 8);
		io_write8(a6_2 + 0x7Eu, d1_2);
		io_write8(a6_2 + 0x7Du, d2_2 >> 8);
		io_write8(a6_2 + 0x7Fu, d2_2);
		a6_2 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a6 = a6_2;
}

void func_00852C(uint32_t d1, uint32_t d2, uint32_t *p_d0, uint32_t *p_a6)
{
	uint32_t count = 0;

	count = 0xFu;
	func_008530(d1, d2, &count, p_a6);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (count & 0xFFFFu);
}

void func_008530(uint32_t d1, uint32_t d2, uint32_t *p_count, uint32_t *p_a6)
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
		io_write8(a6 - 0x28u, d1 >> 24);
		io_write8(a6 - 0x26u, d1 >> 16);
		io_write8(a6 - 0x24u, d1 >> 8);
		io_write8(a6 - 0x22u, d1);
		io_write8(a6 - 0x27u, d2 >> 24);
		io_write8(a6 - 0x25u, d2 >> 16);
		io_write8(a6 - 0x23u, d2 >> 8);
		io_write8(a6 - 0x21u, d2);
		io_write8(a6 - 0x30u, d1 >> 24);
		io_write8(a6 - 0x2Eu, d1 >> 16);
		io_write8(a6 - 0x2Cu, d1 >> 8);
		io_write8(a6 - 0x2Au, d1);
		io_write8(a6 - 0x2Fu, d2 >> 24);
		io_write8(a6 - 0x2Du, d2 >> 16);
		io_write8(a6 - 0x2Bu, d2 >> 8);
		io_write8(a6 - 0x29u, d2);
		io_write8(a6 - 0x38u, d1 >> 24);
		io_write8(a6 - 0x36u, d1 >> 16);
		io_write8(a6 - 0x34u, d1 >> 8);
		io_write8(a6 - 0x32u, d1);
		io_write8(a6 - 0x37u, d2 >> 24);
		io_write8(a6 - 0x35u, d2 >> 16);
		io_write8(a6 - 0x33u, d2 >> 8);
		io_write8(a6 - 0x31u, d2);
		io_write8(a6 - 0x40u, d1 >> 24);
		io_write8(a6 - 0x3Eu, d1 >> 16);
		io_write8(a6 - 0x3Cu, d1 >> 8);
		io_write8(a6 - 0x3Au, d1);
		io_write8(a6 - 0x3Fu, d2 >> 24);
		io_write8(a6 - 0x3Du, d2 >> 16);
		io_write8(a6 - 0x3Bu, d2 >> 8);
		io_write8(a6 - 0x39u, d2);
		io_write8(a6 - 0x48u, d1 >> 24);
		io_write8(a6 - 0x46u, d1 >> 16);
		io_write8(a6 - 0x44u, d1 >> 8);
		io_write8(a6 - 0x42u, d1);
		io_write8(a6 - 0x47u, d2 >> 24);
		io_write8(a6 - 0x45u, d2 >> 16);
		io_write8(a6 - 0x43u, d2 >> 8);
		io_write8(a6 - 0x41u, d2);
		io_write8(a6 - 0x50u, d1 >> 24);
		io_write8(a6 - 0x4Eu, d1 >> 16);
		io_write8(a6 - 0x4Cu, d1 >> 8);
		io_write8(a6 - 0x4Au, d1);
		io_write8(a6 - 0x4Fu, d2 >> 24);
		io_write8(a6 - 0x4Du, d2 >> 16);
		io_write8(a6 - 0x4Bu, d2 >> 8);
		io_write8(a6 - 0x49u, d2);
		io_write8(a6 - 0x58u, d1 >> 24);
		io_write8(a6 - 0x56u, d1 >> 16);
		io_write8(a6 - 0x54u, d1 >> 8);
		io_write8(a6 - 0x52u, d1);
		io_write8(a6 - 0x57u, d2 >> 24);
		io_write8(a6 - 0x55u, d2 >> 16);
		io_write8(a6 - 0x53u, d2 >> 8);
		io_write8(a6 - 0x51u, d2);
		io_write8(a6 - 0x60u, d1 >> 24);
		io_write8(a6 - 0x5Eu, d1 >> 16);
		io_write8(a6 - 0x5Cu, d1 >> 8);
		io_write8(a6 - 0x5Au, d1);
		io_write8(a6 - 0x5Fu, d2 >> 24);
		io_write8(a6 - 0x5Du, d2 >> 16);
		io_write8(a6 - 0x5Bu, d2 >> 8);
		io_write8(a6 - 0x59u, d2);
		io_write8(a6 - 0x68u, d1 >> 24);
		io_write8(a6 - 0x66u, d1 >> 16);
		io_write8(a6 - 0x64u, d1 >> 8);
		io_write8(a6 - 0x62u, d1);
		io_write8(a6 - 0x67u, d2 >> 24);
		io_write8(a6 - 0x65u, d2 >> 16);
		io_write8(a6 - 0x63u, d2 >> 8);
		io_write8(a6 - 0x61u, d2);
		io_write8(a6 - 0x70u, d1 >> 24);
		io_write8(a6 - 0x6Eu, d1 >> 16);
		io_write8(a6 - 0x6Cu, d1 >> 8);
		io_write8(a6 - 0x6Au, d1);
		io_write8(a6 - 0x6Fu, d2 >> 24);
		io_write8(a6 - 0x6Du, d2 >> 16);
		io_write8(a6 - 0x6Bu, d2 >> 8);
		io_write8(a6 - 0x69u, d2);
		io_write8(a6 - 0x78u, d1 >> 24);
		io_write8(a6 - 0x76u, d1 >> 16);
		io_write8(a6 - 0x74u, d1 >> 8);
		io_write8(a6 - 0x72u, d1);
		io_write8(a6 - 0x77u, d2 >> 24);
		io_write8(a6 - 0x75u, d2 >> 16);
		io_write8(a6 - 0x73u, d2 >> 8);
		io_write8(a6 - 0x71u, d2);
		io_write8(a6 - 0x80u, d1 >> 24);
		io_write8(a6 - 0x7Eu, d1 >> 16);
		io_write8(a6 - 0x7Cu, d1 >> 8);
		io_write8(a6 - 0x7Au, d1);
		io_write8(a6 - 0x7Fu, d2 >> 24);
		io_write8(a6 - 0x7Du, d2 >> 16);
		io_write8(a6 - 0x7Bu, d2 >> 8);
		io_write8(a6 - 0x79u, d2);
		io_write8(a6 - 0x88u, d1 >> 24);
		io_write8(a6 - 0x86u, d1 >> 16);
		io_write8(a6 - 0x84u, d1 >> 8);
		io_write8(a6 - 0x82u, d1);
		io_write8(a6 - 0x87u, d2 >> 24);
		io_write8(a6 - 0x85u, d2 >> 16);
		io_write8(a6 - 0x83u, d2 >> 8);
		io_write8(a6 - 0x81u, d2);
		io_write8(a6 - 0x90u, d1 >> 24);
		io_write8(a6 - 0x8Eu, d1 >> 16);
		io_write8(a6 - 0x8Cu, d1 >> 8);
		io_write8(a6 - 0x8Au, d1);
		io_write8(a6 - 0x8Fu, d2 >> 24);
		io_write8(a6 - 0x8Du, d2 >> 16);
		io_write8(a6 - 0x8Bu, d2 >> 8);
		io_write8(a6 - 0x89u, d2);
		io_write8(a6 - 0x98u, d1 >> 24);
		io_write8(a6 - 0x96u, d1 >> 16);
		io_write8(a6 - 0x94u, d1 >> 8);
		io_write8(a6 - 0x92u, d1);
		io_write8(a6 - 0x97u, d2 >> 24);
		io_write8(a6 - 0x95u, d2 >> 16);
		io_write8(a6 - 0x93u, d2 >> 8);
		io_write8(a6 - 0x91u, d2);
		io_write8(a6 - 0xA0u, d1 >> 24);
		io_write8(a6 - 0x9Eu, d1 >> 16);
		io_write8(a6 - 0x9Cu, d1 >> 8);
		io_write8(a6 - 0x9Au, d1);
		io_write8(a6 - 0x9Fu, d2 >> 24);
		io_write8(a6 - 0x9Du, d2 >> 16);
		io_write8(a6 - 0x9Bu, d2 >> 8);
		io_write8(a6 - 0x99u, d2);
		io_write8(a6 - 0xA8u, d1 >> 24);
		io_write8(a6 - 0xA6u, d1 >> 16);
		io_write8(a6 - 0xA4u, d1 >> 8);
		io_write8(a6 - 0xA2u, d1);
		io_write8(a6 - 0xA7u, d2 >> 24);
		io_write8(a6 - 0xA5u, d2 >> 16);
		io_write8(a6 - 0xA3u, d2 >> 8);
		io_write8(a6 - 0xA1u, d2);
		io_write8(a6 - 0xB0u, d1 >> 24);
		io_write8(a6 - 0xAEu, d1 >> 16);
		io_write8(a6 - 0xACu, d1 >> 8);
		io_write8(a6 - 0xAAu, d1);
		io_write8(a6 - 0xAFu, d2 >> 24);
		io_write8(a6 - 0xADu, d2 >> 16);
		io_write8(a6 - 0xABu, d2 >> 8);
		io_write8(a6 - 0xA9u, d2);
		io_write8(a6 - 0xB8u, d1 >> 24);
		io_write8(a6 - 0xB6u, d1 >> 16);
		io_write8(a6 - 0xB4u, d1 >> 8);
		io_write8(a6 - 0xB2u, d1);
		io_write8(a6 - 0xB7u, d2 >> 24);
		io_write8(a6 - 0xB5u, d2 >> 16);
		io_write8(a6 - 0xB3u, d2 >> 8);
		io_write8(a6 - 0xB1u, d2);
		io_write8(a6 - 0xC0u, d1 >> 24);
		io_write8(a6 - 0xBEu, d1 >> 16);
		io_write8(a6 - 0xBCu, d1 >> 8);
		io_write8(a6 - 0xBAu, d1);
		io_write8(a6 - 0xBFu, d2 >> 24);
		io_write8(a6 - 0xBDu, d2 >> 16);
		io_write8(a6 - 0xBBu, d2 >> 8);
		io_write8(a6 - 0xB9u, d2);
		io_write8(a6 - 0xC8u, d1 >> 24);
		io_write8(a6 - 0xC6u, d1 >> 16);
		io_write8(a6 - 0xC4u, d1 >> 8);
		io_write8(a6 - 0xC2u, d1);
		io_write8(a6 - 0xC7u, d2 >> 24);
		io_write8(a6 - 0xC5u, d2 >> 16);
		io_write8(a6 - 0xC3u, d2 >> 8);
		io_write8(a6 - 0xC1u, d2);
		io_write8(a6 - 0xD0u, d1 >> 24);
		io_write8(a6 - 0xCEu, d1 >> 16);
		io_write8(a6 - 0xCCu, d1 >> 8);
		io_write8(a6 - 0xCAu, d1);
		io_write8(a6 - 0xCFu, d2 >> 24);
		io_write8(a6 - 0xCDu, d2 >> 16);
		io_write8(a6 - 0xCBu, d2 >> 8);
		io_write8(a6 - 0xC9u, d2);
		io_write8(a6 - 0xD8u, d1 >> 24);
		io_write8(a6 - 0xD6u, d1 >> 16);
		io_write8(a6 - 0xD4u, d1 >> 8);
		io_write8(a6 - 0xD2u, d1);
		io_write8(a6 - 0xD7u, d2 >> 24);
		io_write8(a6 - 0xD5u, d2 >> 16);
		io_write8(a6 - 0xD3u, d2 >> 8);
		io_write8(a6 - 0xD1u, d2);
		io_write8(a6 - 0xE0u, d1 >> 24);
		io_write8(a6 - 0xDEu, d1 >> 16);
		io_write8(a6 - 0xDCu, d1 >> 8);
		io_write8(a6 - 0xDAu, d1);
		io_write8(a6 - 0xDFu, d2 >> 24);
		io_write8(a6 - 0xDDu, d2 >> 16);
		io_write8(a6 - 0xDBu, d2 >> 8);
		io_write8(a6 - 0xD9u, d2);
		io_write8(a6 - 0xE8u, d1 >> 24);
		io_write8(a6 - 0xE6u, d1 >> 16);
		io_write8(a6 - 0xE4u, d1 >> 8);
		io_write8(a6 - 0xE2u, d1);
		io_write8(a6 - 0xE7u, d2 >> 24);
		io_write8(a6 - 0xE5u, d2 >> 16);
		io_write8(a6 - 0xE3u, d2 >> 8);
		io_write8(a6 - 0xE1u, d2);
		io_write8(a6 - 0xF0u, d1 >> 24);
		io_write8(a6 - 0xEEu, d1 >> 16);
		io_write8(a6 - 0xECu, d1 >> 8);
		io_write8(a6 - 0xEAu, d1);
		io_write8(a6 - 0xEFu, d2 >> 24);
		io_write8(a6 - 0xEDu, d2 >> 16);
		io_write8(a6 - 0xEBu, d2 >> 8);
		io_write8(a6 - 0xE9u, d2);
		io_write8(a6 - 0xF8u, d1 >> 24);
		io_write8(a6 - 0xF6u, d1 >> 16);
		io_write8(a6 - 0xF4u, d1 >> 8);
		io_write8(a6 - 0xF2u, d1);
		io_write8(a6 - 0xF7u, d2 >> 24);
		io_write8(a6 - 0xF5u, d2 >> 16);
		io_write8(a6 - 0xF3u, d2 >> 8);
		io_write8(a6 - 0xF1u, d2);
		io_write8(a6 - 0x100u, d1 >> 24);
		io_write8(a6 - 0xFEu, d1 >> 16);
		io_write8(a6 - 0xFCu, d1 >> 8);
		io_write8(a6 - 0xFAu, d1);
		io_write8(a6 - 0xFFu, d2 >> 24);
		io_write8(a6 - 0xFDu, d2 >> 16);
		io_write8(a6 - 0xFBu, d2 >> 8);
		io_write8(a6 - 0xF9u, d2);
		a6 -= 0x100u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a6 = a6;
}

void func_00863A(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint8_t d6 = 0, d7_2 = 0;
	uint32_t a4 = 0, a6 = 0;

	d7 = (uint16_t)((uint32_t)d7 << 2);
	if ((d7 & 0x200u) != 0u)
	{
		a6 = TABLE32(game_texts, d7 & 0x1FFu);
		d7_2 = unk_104130;
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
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
				mem_write8(a4, d7_2);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(game_texts, d7);
	d7_2 = unk_104130;
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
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
			if (d6 == 0x5Bu)
			{
				mem_write8(a4, d7_2 | 1u);
				a4++;
				mem_write8(a4, 0xEDu);
				a4++;
				continue;
			}
			mem_write8(a4, d7_2);
			a4++;
			mem_write8(a4, d6 - 0x30u);
			a4++;
		}
	}
}

void func_0086A8(uint8_t d7)
{
	unk_104130 = d7;
}

void func_0086B0(uint8_t d7)
{
	unk_104131 = d7;
}

void func_0086B8(uint8_t d7, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d3 = (uint8_t)*p_d3;
	uint32_t d4_2 = 0;

	if (unk_10418C != 0u)
	{
		d3 = (uint8_t)d7;
		d4_2 = 0u;
		if ((d3 & 0x10u) != 0u)
			func_0086F6(d3, &d4_2, p_d5, p_d6, p_a4, p_a5, p_a6);
		d4_2 = 1u;
		if ((d3 & 0x20u) != 0u)
			func_0086F6(d3, &d4_2, p_d5, p_d6, p_a4, p_a5, p_a6);
		d4_2 = 2u;
		if ((d3 & 0x40u) != 0u)
			func_0086F6(d3, &d4_2, p_d5, p_d6, p_a4, p_a5, p_a6);
		*p_d4 = 3u;
		if ((d3 & 0x80u) != 0u)
			func_0086F6(d3, p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
	}
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
}

void func_0086F6(uint8_t d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t a4_2 = 0, a5_2 = 0, a6_2 = 0, d7_2 = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0;

	t1 = d3 & 0xFu;
	d7 = t1;
	if (t1 != 0u)
	{
		extend = 0u;
		a5_2 = data_009b8e[d7 & 0x3FFFu] - 1u;
		t2 = mem_read8(a5_2);
		a4_2 = data_0087b6[*p_d4 & 0x3FFFu] + 3u;
		t3 = mem_read8(a4_2);
		t4 = m68k_abcd(t3, t2, extend);
		carry = m68k_abcd_cy(t3, t2, extend);
		extend = carry;
		mem_write8(a4_2, t4);
		a5_2--;
		t5 = mem_read8(a5_2);
		a4_2--;
		t6 = mem_read8(a4_2);
		t7 = m68k_abcd(t6, t5, extend);
		carry = m68k_abcd_cy(t6, t5, extend);
		extend = carry;
		mem_write8(a4_2, t7);
		a5_2--;
		t8 = mem_read8(a5_2);
		a4_2--;
		t9 = mem_read8(a4_2);
		t10 = m68k_abcd(t9, t8, extend);
		carry = m68k_abcd_cy(t9, t8, extend);
		extend = carry;
		mem_write8(a4_2, t10);
		a4_2--;
		mem_write8(a4_2, m68k_abcd(mem_read8(a4_2), mem_read8(a5_2 - 1u), extend));
		if (mem_read8(a4_2) >= 0x10u)
			mem_write32(a4_2, 0x9999990u);
		d7_2 = mem_read32(a4_2);
		a6_2 = unk_104120_ADDRESS;
		if (d7_2 <= unk_104120)
			func_008744(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		else
		{
			unk_104120 = d7_2;
			func_008744(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		}
	}
}

void func_008744(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	*p_d6 = (uint8_t)*p_d4;
	*p_d6 = (uint16_t)(*p_d6 << 2);
	switch (*p_d6)
	{
	case 0:
		func_008756(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		return;
	case 4:
		func_008766(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		return;
	case 8:
		func_008776(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		return;
	case 12:
		func_008786(p_d4, p_d5, p_d6, p_a4, p_a5, p_a6);
		return;
	}
}

void func_008756(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = 0;

	*p_a6 = unk_104206_ADDRESS;
	*p_a4 = TILE_RAM + 0x19Eu;
	func_008864(*p_a6, p_d4, p_d5, &d6, p_a4, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008766(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = 0;

	*p_a6 = unk_104246_ADDRESS;
	*p_a4 = TILE_RAM + 0x1B0u;
	func_008864(*p_a6, p_d4, p_d5, &d6, p_a4, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008776(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = 0;

	*p_a6 = unk_104286_ADDRESS;
	*p_a4 = TILE_RAM + 0x1C2u;
	func_008864(*p_a6, p_d4, p_d5, &d6, p_a4, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008786(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = 0;

	*p_a6 = unk_1042C6_ADDRESS;
	*p_a4 = TILE_RAM + 0x1D4u;
	func_008864(*p_a6, p_d4, p_d5, &d6, p_a4, p_a5);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_008796(void)
{
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a6 = unk_104120_ADDRESS;
	a4 = TILE_RAM + 0x1B8u;
	func_008864(a6, &ignored, &ignored_2, &ignored_3, &a4, &ignored_4);
}

void func_0087C6(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	a4 += 2u;
	if ((mem_read8(a6) & 0xFu) != 0u)
	{
		func_008814(a4, a6);
		return;
	}
	a4 = func_008858(a4);
	if (mem_read8(a6 + 1u) >> 4 != 0u)
	{
		func_00881E(a4, a6);
		return;
	}
	a4 = func_008858(a4);
	if ((mem_read8(a6 + 1u) & 0xFu) != 0u)
	{
		func_008828(a4, a6);
		return;
	}
	a4 = func_008858(a4);
	if (mem_read8(a6 + 2u) >> 4 != 0u)
	{
		func_008834(a4, a6);
		return;
	}
	a4 = func_008858(a4);
	if ((mem_read8(a6 + 2u) & 0xFu) != 0u)
	{
		d6 = mem_read8(a6 + 2u) & 0xFu;
		a4 = func_00885C(d6, a4);
	}
	else
		a4 = func_008858(a4);
	mem_write8(a4, 1u);
	mem_write8(a4 + 1u, 0x7Fu);
}

void unreached_00880c(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	d6 = mem_read8(a6) >> 4;
	a4 = func_00885C(d6, a4);
	func_008814(a4, a6);
}

void func_008814(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	d6 = mem_read8(a6) & 0xFu;
	a4 = func_00885C(d6, a4);
	func_00881E(a4, a6);
}

void func_00881E(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	d6 = mem_read8(a6 + 1u) >> 4;
	a4 = func_00885C(d6, a4);
	func_008828(a4, a6);
}

void func_008828(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	d6 = mem_read8(a6 + 1u) & 0xFu;
	a4 = func_00885C(d6, a4);
	func_008834(a4, a6);
}

void func_008834(uint32_t a4, uint32_t a6)
{
	uint8_t d6 = 0;

	d6 = mem_read8(a6 + 2u) >> 4;
	a4 = func_00885C(d6, a4);
	d6 = mem_read8(a6 + 2u) & 0xFu;
	a4 = func_00885C(d6, a4);
	mem_write8(a4, 1u);
	mem_write8(a4 + 1u, 0x7Fu);
}

uint32_t func_008858(uint32_t a4)
{
	uint8_t d6 = 0;

	d6 = 0x10u;
	return func_00885C(d6, a4);
}

uint32_t func_00885C(uint8_t d6, uint32_t a4)
{
	mem_write8(a4, 0u);
	a4++;
	mem_write8(a4, d6);
	a4++;
	return a4;
}

void func_008864(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t a4 = *p_a4;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	if ((mem_read8(a6) & 0xFu) != 0u)
	{
		a4 = func_008930(a4);
		func_0088C2(a6, p_d4, p_d5, &d6, &a4, p_a5);
	}
	else if (mem_read8(a6 + 1u) >> 4 != 0u)
	{
		a4 = func_008930(a4);
		func_0088D2(a6, p_d4, p_d5, &d6, &a4, p_a5);
	}
	else
	{
		func_008948(p_d4, &a4);
		if ((mem_read8(a6 + 1u) & 0xFu) != 0u)
		{
			a4 = func_008930(a4);
			func_0088E2(a6, p_d4, p_d5, &d6, &a4, p_a5);
		}
		else
		{
			func_008948(p_d4, &a4);
			if (mem_read8(a6 + 2u) >> 4 != 0u)
			{
				a4 = func_008930(a4);
				func_0088F4(a6, p_d4, p_d5, &d6, &a4, p_a5);
			}
			else
			{
				func_008948(p_d4, &a4);
				if ((mem_read8(a6 + 2u) & 0xFu) != 0u)
				{
					a4 = func_008930(a4);
					func_008904(a6, p_d4, p_d5, &d6, &a4, p_a5);
				}
				else
				{
					func_008948(p_d4, &a4);
					if (mem_read8(a6 + 3u) >> 4 != 0u)
					{
						a4 = func_008930(a4);
						d6 = mem_read8(a6 + 3u) >> 4;
						func_00893E(p_d4, &ignored, &d6, &a4, &ignored_2);
					}
					else
					{
						func_008948(p_d4, &a4);
						a4 = func_008930(a4);
					}
					d6 = mem_read8(a6 + 3u) & 0xFu;
					func_00893E(p_d4, p_d5, &d6, &a4, p_a5);
				}
			}
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a4 = a4;
}

void unreached_0088b0(uint32_t a4, uint32_t a6)
{
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a4 = func_008930(a4);
	d6 = mem_read8(a6) >> 4;
	func_00893E(&ignored, &ignored_2, &d6, &a4, &ignored_3);
	func_0088C2(a6, &ignored, &ignored_2, &ignored_4, &a4, &ignored_3);
}

void func_0088C2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = mem_read8(a6) & 0xFu;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	func_0088D2(a6, &d4, p_d5, &d6, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0088D2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = mem_read8(a6 + 1u) >> 4;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	func_0088E2(a6, &d4, p_d5, &d6, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0088E2(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = mem_read8(a6 + 1u) & 0xFu;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	func_0088F4(a6, &d4, p_d5, &d6, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0088F4(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = mem_read8(a6 + 2u) >> 4;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	func_008904(a6, &d4, p_d5, &d6, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008904(uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = 0, d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = mem_read8(a6 + 2u) & 0xFu;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	d6 = mem_read8(a6 + 3u) >> 4;
	func_00893E(&ignored, &ignored_2, &d6, p_a4, &ignored_3);
	d6 = mem_read8(a6 + 3u) & 0xFu;
	func_00893E(&d4, p_d5, &d6, p_a4, p_a5);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_008930(uint32_t a4)
{
	uint8_t d4 = 0, d5 = 0;
	uint16_t d5_2 = 0;
	uint32_t a5 = 0, d6 = 0;

	d6 = 0x2Eu;
	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	a5 = font_table_0090e4[d5_2 / 4u];
	d4 = (uint8_t)((uint32_t)d4 << 5);
	func_009042(d4, (uint8_t)d5_2, a5, &d6, &a4);
	return a4;
}

void func_00893E(uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint8_t d4 = 0, d5 = 0;
	uint32_t d5_2 = 0;

	d4 = 0u;
	d5 = 0u;
	d5_2 = 0u;
	d5_2 = (uint16_t)(d5_2 << 2);
	*p_a5 = font_table_0090e4[d5_2 / 4u];
	d4 = (uint8_t)((uint32_t)d4 << 5);
	func_009042(d4, (uint8_t)d5_2, *p_a5, &d6, p_a4);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_d5 = d5_2;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_008948(uint32_t *p_d4, uint32_t *p_a4)
{
	uint8_t d5 = 0;
	uint16_t d5_2 = 0;
	uint32_t a5 = 0, d4 = 0, d6 = 0;

	d5 = 0u;
	d6 = 0x10u;
	d4 = 0u;
	d5_2 = 0u;
	a5 = font_table_0090e4[d5_2 / 4u];
	d4 = (uint8_t)(d4 << 5);
	func_009042((uint8_t)d4, (uint8_t)d5_2, a5, &d6, p_a4);
	*p_d4 = d4;
}

void func_00894E(uint8_t d7)
{
	if ((d7 & 1u) != 0u)
		unk_104206 = 0u;
	if ((d7 & 2u) != 0u)
		unk_104246 = 0u;
	if ((d7 & 4u) != 0u)
		unk_104286 = 0u;
	if ((d7 & 8u) != 0u)
		unk_1042C6 = 0u;
	if ((d7 & 0x10u) != 0u)
		unk_104120 = 0u;
}

void func_00898C(uint8_t d7, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0, a5 = 0, ignored = 0;

	if ((d7 & 1u) == 0u)
		d4 = (d4 & ~0xFFu) | unk_104170;
	else
		d4 = (d4 & ~0xFFu) | 0xFu;
	a5 = word_map_008a28_ADDRESS;
	a4 = TILE_RAM + 0x11Cu;
	func_008A06(&d6, &a4, &a5, &ignored);
	a5 = word_map_008a64_ADDRESS;
	a4 = TILE_RAM + 0x12Eu;
	func_008A06(&d6, &a4, &a5, &ignored);
	a5 = word_map_008aa0_ADDRESS;
	a4 = TILE_RAM + 0x140u;
	func_008A06(&d6, &a4, &a5, &ignored);
	a5 = word_map_008adc_ADDRESS;
	a4 = TILE_RAM + 0x152u;
	func_008A06(&d6, &a4, &a5, p_a6);
	if ((d4 & 1u) != 0u)
		func_008756(&d4, p_d5, &d6, &a4, &a5, p_a6);
	if ((d4 & 2u) != 0u)
		func_008766(&d4, p_d5, &d6, &a4, &a5, p_a6);
	if ((d4 & 4u) != 0u)
		func_008776(&d4, p_d5, &d6, &a4, &a5, p_a6);
	if ((d4 & 8u) != 0u)
		func_008786(&d4, p_d5, &d6, &a4, &a5, p_a6);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_a4 = a4;
	*p_a5 = a5;
}

void func_008A06(uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a4 = *p_a4;
	uint32_t a5 = *p_a5;
	uint8_t d6 = 0, d7 = 0;
	uint32_t a6 = 0;

	a6 = a4;
	for (;;)
	{
		d6 = mem_read8(a5);
		a5++;
		d7 = mem_read8(a5);
		a5++;
		if (d7 != 0xFEu)
		{
			if (d7 == 0xFFu)
				break;
			io_write8(a4, d6);
			a4++;
			io_write8(a4, d7);
			a4++;
			continue;
		}
		a6 += 0x80u;
		a4 = a6;
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
	*p_a4 = a4;
	*p_a5 = a5;
	*p_a6 = a6;
}

void func_008B5A(uint16_t d7, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint16_t count = 0;
	uint32_t a3 = 0, a5 = 0, a6 = 0, d6 = 0, d7_3 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;
	uint16_t t4 = 0, t5 = 0;

	a3 = memory_sp - 8u;
	mem_write16(a3 - 8u, 0u);
	mem_write16(a3 - 0xAu, 0u);
	d6 = 0u;
	do
	{
		carry = d7 & 1u;
		d7 = (uint16_t)d7 >> 1;
		if (carry)
		{
			a6 = a3 - 7u;
			a5 = 0x8BC1u + (int16_t)((d6 << 1) + d6);
			count = 2u;
			extend = 0u;
			do
			{
				a5--;
				t1 = DATA8(a5);
				a6--;
				t2 = mem_read8(a6);
				t3 = m68k_abcd(t2, t1, extend);
				carry = m68k_abcd_cy(t2, t1, extend);
				extend = carry;
				mem_write8(a6, t3);
				t4 = count - 1u;
				count = t4;
			} while (t4 != 0xFFFFu);
		}
		d6 = (uint16_t)(d6 + 1u);
	} while (d6 <= 0xFu);
	a6 = a3 - 6u;
	a5 = a3 - 0xAu;
	count = 2u;
	do
	{
		d7_2 = mem_read8(a5);
		d6 = (d6 & ~0xFFu) | d7_2;
		mem_write8(a6, d7_2 >> 4);
		d6 = d6 & ~0xF0u;
		a6++;
		mem_write8(a6, d6);
		t5 = count - 1u;
		count = t5;
		a5++;
		a6++;
	} while (t5 != 0xFFFFu);
	d6 = mem_read16(a3 - 6u);
	d7_3 = mem_read32(a3 - 4u);
	memory_sp = a3 + 4u;
	a6 = mem_read32(memory_sp);
	mem_write16(memory_sp + 2u, d7_3);
	mem_write16(memory_sp, d7_3 >> 16);
	memory_sp = memory_sp - 2u;
	mem_write16(memory_sp, d6);
	*p_d6 = d6;
	*p_a5 = a5;
	*p_a6 = a6;
}

void func_008BEE(uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t a4 = *p_a4;
	uint32_t d6 = 0;

	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &d6, p_a5, p_a6);
	io_write8(a4 + 1u, 0x10u);
	io_write8(a4 + 3u, 0x10u);
	io_write8(a4 + 5u, 0x10u);
	io_write8(a4 + 7u, 0x10u);
	io_write8(a4 + 9u, 0x10u);
	io_write8(a4 + 0xBu, 0x10u);
	d6 = (d6 & ~0xFFu) | unk_104131;
	io_write8(a4, d6);
	io_write8(a4 + 2u, d6);
	io_write8(a4 + 4u, d6);
	io_write8(a4 + 6u, d6);
	io_write8(a4 + 8u, d6);
	io_write8(a4 + 0xAu, d6);
	*p_d5 = 5u;
	memory_sp = memory_sp + 4u;
	*p_a4 = a4;
	func_008C2E((uint8_t)d6, p_d5, p_a3, p_a4);
	*p_d6 = d6;
}

void func_008C2E(uint8_t d6, uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a4)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a4 = *p_a4;
	uint8_t d7 = 0;
	uint32_t a3 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0;

	a3 = memory_sp - 4u;
	for (;;)
	{
		t1 = mem_read8(a3);
		d7 = t1;
		if (t1 != 0u)
		{
			do
			{
				io_write8(a4, d6);
				io_write8(a4 + 1u, mem_read8(a3));
				a4 += 2u;
				t2 = count - 1u;
				count = t2;
				a3++;
			} while (t2 != 0xFFFFu);
			break;
		}
		a3++;
		t3 = count - 1u;
		count = t3;
		if (t3 == 0xFFFFu)
		{
			io_write8(a4, d6);
			io_write8(a4 + 1u, d7);
			a4 += 2u;
			break;
		}
	}
	memory_sp = a3 + 4u;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a3 = a3;
	*p_a4 = a4;
}

void unreached_008c5e(uint16_t d7, uint32_t a4)
{
	uint8_t d6 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d7 &= 0xFFu;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &ignored, &ignored_2, &ignored_3);
	mem_write8(a4 + 1u, 0x10u);
	mem_write8(a4 + 3u, 0x10u);
	d6 = unk_104131;
	mem_write8(a4, d6);
	mem_write8(a4 + 2u, d6);
	count = 1u;
	memory_sp = memory_sp + 8u;
	func_008C2E(d6, &count, &ignored_4, &a4);
}

void func_008C86(uint8_t d4, uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_left_caller)
{
	uint32_t a4 = *p_a4;
	uint32_t d6 = 0;

	d7 = (uint16_t)d7;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &d6, p_a5, p_a6);
	io_write8(a4 + 1u, 0x10u);
	io_write8(a4 + 3u, 0x10u);
	io_write8(a4 + 5u, 0x10u);
	d6 = (d6 & ~0xFFu) | (uint8_t)d4;
	d6 = (d6 & ~0xFFu) | (uint8_t)(d6 << 5);
	io_write8(a4, d6);
	io_write8(a4 + 2u, d6);
	io_write8(a4 + 4u, d6);
	*p_d5 = 2u;
	*p_left_caller = 1u;
	memory_sp = memory_sp + 7u;
	*p_a4 = a4;
	func_008C2E((uint8_t)d6, p_d5, p_a3, p_a4);
	*p_d6 = d6;
}

void func_008CB6(uint8_t d4, uint16_t d7, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d7 = (uint16_t)d7;
	memory_sp = memory_sp - 4u;
	func_008B5A(d7, &d6, p_a5, &ignored);
	d6 = (d6 & ~0xFFu) | (uint8_t)d4;
	d6 = (d6 & ~0xFFu) | (uint8_t)(d6 << 5);
	*p_d5 = 2u;
	*p_left_caller = 1u;
	memory_sp = memory_sp + 7u;
	func_008C2E((uint8_t)d6, p_d5, &ignored_2, p_a4);
	*p_d6 = d6;
}
