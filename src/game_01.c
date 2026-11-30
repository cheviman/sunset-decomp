/**
 *    Name:        game_01.c
 *    Description: the game's functions, part 01 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void unreached_003f8c(void)
{
}

void func_003FA6(void)
{
	uint32_t zero = 0;
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	unk_1041E0 = 0u;
	func_003ED0(&ignored, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104044 != 0u))
		func_0040E6();
	func_003EEA(&ignored_2, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104046 != 0u))
		func_0040F4();
	func_003F04(&ignored_3, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_104048 != 0u))
		func_004102();
	func_003F1E(&ignored_4, &zero);
	if (zero == 0u && (unk_104380 != 0u || unk_10404A != 0u))
		func_004110();
	t1 = unk_1041E0;
	d0 = t1;
	if (t1 == 0u)
		return;
	unk_10404D = d0;
	unk_104170 = d0;
	unk_104172 = d0;
	unk_104173 = 0u;
	unk_10418C = 1u;
	unk_104171 = 1u;
	unk_1041A0 = 0u;
	d7 = 0x501u;
	func_002666(d7);
	d7 = 0x502u;
	func_002666(d7);
	d7 = 0x504u;
	func_002666(d7);
	d7 = 0x508u;
	func_002666(d7);
	unk_104202 = unk_10439A;
	unk_10420A = 0u;
	unk_104242 = unk_10439A;
	unk_10424A = 0u;
	unk_104282 = unk_10439A;
	unk_10428A = 0u;
	unk_1042C2 = unk_10439A;
	unk_1042CA = 0u;
	if ((unk_1041E0 & 1u) == 0u)
		func_0063C6(&ignored_5, &ignored);
	if ((unk_1041E0 & 2u) == 0u)
		func_0063DC(&ignored_5, &ignored);
	if ((unk_1041E0 & 4u) == 0u)
		func_0063F2(&ignored_5, &ignored);
	if ((unk_1041E0 & 8u) == 0u)
		func_006408(&ignored_5, &ignored);
}

void func_0040E6(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_0042A8(&ignored, &ignored_2, &ignored_3);
	unk_1041E0 |= 1u;
}

void func_0040F4(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_0042E4(&ignored, &ignored_2, &ignored_3);
	unk_1041E0 |= 2u;
}

void func_004102(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_004320(&ignored, &ignored_2, &ignored_3);
	unk_1041E0 |= 4u;
}

void func_004110(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_00435C(&ignored, &ignored_2, &ignored_3);
	unk_1041E0 |= 8u;
}

void func_00411E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t zero = 0;
	uint16_t d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	unk_1041E0 = 0u;
	if (unk_10418C != 0u && unk_1041A0 == 0u)
	{
		func_003ED0(p_d1, &zero);
		if (zero == 0u && (unk_104170 & 1u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | unk_104044;
			if ((uint8_t)(d0 | unk_104380) != 0u)
			{
				unk_1041E0 |= 1u;
				t1 = unk_104175;
				unk_104175 = t1 & ~1u;
				if ((t1 & 1u) == 0u)
				{
					func_00A34C(&d2, p_d3, p_d4);
					d7 = 0x501u;
					func_002666(d7);
					unk_104202 = unk_10439A;
					unk_10420A = 0u;
				}
				func_0042A8(&d0, p_d1, p_d6);
				func_0025D8();
			}
		}
		func_003EEA(&d2, &zero);
		if (zero == 0u && (unk_104170 & 2u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | unk_104046;
			if ((uint8_t)(d0 | unk_104380) != 0u)
			{
				unk_1041E0 |= 2u;
				t2 = unk_104175;
				unk_104175 = t2 & ~2u;
				if ((t2 & 2u) == 0u)
				{
					func_00A356(&d2, p_d3, p_d4);
					d7 = 0x502u;
					func_002666(d7);
					unk_104242 = unk_10439A;
					unk_10424A = 0u;
				}
				func_0042E4(&d0, p_d1, p_d6);
				func_0025DA();
			}
		}
		func_003F04(p_d3, &zero);
		if (zero == 0u && (unk_104170 & 4u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | unk_104048;
			if ((uint8_t)(d0 | unk_104380) != 0u)
			{
				unk_1041E0 |= 4u;
				t3 = unk_104175;
				unk_104175 = t3 & ~4u;
				if ((t3 & 4u) == 0u)
				{
					func_00A360(&d2, p_d3, p_d4);
					d7 = 0x504u;
					func_002666(d7);
					unk_104282 = unk_10439A;
					unk_10428A = 0u;
				}
				func_004320(&d0, p_d1, p_d6);
			}
		}
		func_003F1E(p_d4, &zero);
		if (zero == 0u && (unk_104170 & 8u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | unk_10404A;
			if ((uint8_t)(d0 | unk_104380) != 0u)
			{
				unk_1041E0 |= 8u;
				t4 = unk_104175;
				unk_104175 = t4 & ~8u;
				if ((t4 & 8u) == 0u)
				{
					func_00A36A(&d2, p_d3, p_d4);
					d7 = 0x508u;
					func_002666(d7);
					unk_1042C2 = unk_10439A;
					unk_1042CA = 0u;
				}
				func_00435C(&d0, p_d1, p_d6);
			}
		}
		t5 = unk_1041E0;
		d0 = (d0 & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			unk_10404D |= d0;
			unk_104170 |= d0;
			unk_104172 |= d0;
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0042A8(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6)
{
	uint32_t d7 = 0;

	func_0063C6(p_d0, p_d1);
	d7 = unk_104044;
	if (unk_104380 != 0u)
		d7 = 1u;
	*p_d6 = unk_104390;
	d7 = d7 * *p_d6;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104200 = d7;
	unk_104044 = 0u;
}

void func_0042E4(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6)
{
	uint32_t d7 = 0;

	func_0063DC(p_d0, p_d1);
	d7 = unk_104046;
	if (unk_104380 != 0u)
		d7 = 1u;
	*p_d6 = unk_104390;
	d7 = d7 * *p_d6;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104240 = d7;
	unk_104046 = 0u;
}

void func_004320(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6)
{
	uint32_t d7 = 0;

	func_0063F2(p_d0, p_d1);
	d7 = unk_104048;
	if (unk_104380 != 0u)
		d7 = 1u;
	*p_d6 = unk_104390;
	d7 = d7 * *p_d6;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_104280 = d7;
	unk_104048 = 0u;
}

void func_00435C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6)
{
	uint32_t d7 = 0;

	func_006408(p_d0, p_d1);
	d7 = unk_10404A;
	if (unk_104380 != 0u)
		d7 = 1u;
	*p_d6 = unk_104390;
	d7 = d7 * *p_d6;
	if (d7 >= 0x100u)
		d7 = 0xFFu;
	unk_1042C0 = d7;
	unk_10404A = 0u;
}

void func_004398(void)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	t1 = unk_104172;
	d0 = t1;
	if (t1 != 0u)
	{
		unk_104173 |= d0;
		unk_104172 = 0u;
		return;
	}
}

void func_0043B0(void)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;
	uint16_t t1 = 0;

	if (unk_10418C == 0u)
	{
		t1 = unk_105858;
		unk_105858 = t1 - 1u;
		if (t1 <= 1u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
			return;
		}
	}
	if (unk_104170 == 0u)
	{
		if ((unk_104176 & 1u) != 0u)
			return;
		unk_104005 = 6u;
		unk_104007 = 0u;
		return;
	}
	if (unk_104174 == 0u)
		return;
	if ((unk_104174 & 1u) != 0u)
	{
		if (unk_104200 > 1u || unk_104007 == 0u)
		{
			if (unk_10430C != 0xFFu)
				unk_10430C++;
			t2 = unk_104200;
			unk_104200 = t2 - 1u;
			if (t2 == 0u)
				unk_104200 = 0u;
			if (unk_104200 == 0u)
			{
				unk_104170 &= ~1u;
				unk_10404D &= ~1u;
				if (unk_10418C != 0u)
				{
					if (unk_1041A0 == 0u)
					{
						unk_104175 |= 1u;
						unk_10420B = 0x13u;
						d7 = 0x39u;
						func_00B18C(d7, 0u);
					}
					func_0025D4();
				}
			}
			else
				unk_104172 |= 1u;
		}
		else
			unk_104172 |= 1u;
	}
	if ((unk_104174 & 2u) != 0u)
	{
		if (unk_104240 > 1u || unk_104007 == 0u)
		{
			if (unk_10430D != 0xFFu)
				unk_10430D++;
			t3 = unk_104240;
			unk_104240 = t3 - 1u;
			if (t3 == 0u)
				unk_104240 = 0u;
			if (unk_104240 == 0u)
			{
				unk_104170 &= ~2u;
				unk_10404D &= ~2u;
				if (unk_10418C != 0u)
				{
					if (unk_1041A0 == 0u)
					{
						unk_104175 |= 2u;
						unk_10424B = 0x13u;
						d7 = 0x39u;
						func_00B18C(d7, ignored);
					}
					func_0025D6();
				}
			}
			else
				unk_104172 |= 2u;
		}
		else
			unk_104172 |= 2u;
	}
	if ((unk_104174 & 4u) != 0u)
	{
		if (unk_104280 > 1u || unk_104007 == 0u)
		{
			if (unk_10430E != 0xFFu)
				unk_10430E++;
			t4 = unk_104280;
			unk_104280 = t4 - 1u;
			if (t4 == 0u)
				unk_104280 = 0u;
			if (unk_104280 == 0u)
			{
				unk_104170 &= ~4u;
				unk_10404D &= ~4u;
				if (unk_10418C != 0u && unk_1041A0 == 0u)
				{
					unk_104175 |= 4u;
					unk_10428B = 0x13u;
					d7 = 0x39u;
					func_00B18C(d7, ignored);
				}
			}
			else
				unk_104172 |= 4u;
		}
		else
			unk_104172 |= 4u;
	}
	if ((unk_104174 & 8u) == 0u)
	{
		unk_10419F = unk_104174;
		unk_104174 = 0u;
		if (unk_104170 != 0u)
			return;
		if ((unk_104176 & 1u) == 0u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
		}
		return;
	}
	if (unk_1042C0 > 1u || unk_104007 == 0u)
	{
		if (unk_10430F != 0xFFu)
			unk_10430F++;
		t5 = unk_1042C0;
		unk_1042C0 = t5 - 1u;
		if (t5 == 0u)
			unk_1042C0 = 0u;
		if (unk_1042C0 == 0u)
		{
			unk_104170 &= ~8u;
			unk_10404D &= ~8u;
			if (unk_10418C == 0u || unk_1041A0 != 0u)
			{
				unk_10419F = unk_104174;
				unk_104174 = 0u;
				if (unk_104170 == 0u)
				{
					if ((unk_104176 & 1u) == 0u)
					{
						unk_104005 = 6u;
						unk_104007 = 0u;
					}
				}
				return;
			}
			unk_104175 |= 8u;
			unk_1042CB = 0x13u;
			d7 = 0x39u;
			func_00B18C(d7, ignored);
			unk_10419F = unk_104174;
			unk_104174 = 0u;
			if (unk_104170 == 0u)
			{
				if ((unk_104176 & 1u) == 0u)
				{
					unk_104005 = 6u;
					unk_104007 = 0u;
				}
			}
			return;
		}
		unk_104172 |= 8u;
		unk_10419F = unk_104174;
		unk_104174 = 0u;
		if (unk_104170 == 0u)
		{
			if ((unk_104176 & 1u) == 0u)
			{
				unk_104005 = 6u;
				unk_104007 = 0u;
			}
		}
		return;
	}
	unk_104172 |= 8u;
	unk_10419F = unk_104174;
	unk_104174 = 0u;
	if (unk_104170 == 0u)
	{
		if ((unk_104176 & 1u) == 0u)
		{
			unk_104005 = 6u;
			unk_104007 = 0u;
		}
	}
}

void func_00465C(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a3 = 0, left_caller = 0;

	left_caller = 0u;
	func_00466A(&d1, &d3, p_d4, p_d5, p_d6, p_a5, &left_caller);
	if (left_caller == 0u)
	{
		left_caller = 0u;
		func_00467A(&d1, &d3, p_d4, p_d5, p_d6, p_a5, &left_caller);
		if (left_caller == 0u)
		{
			left_caller = 0u;
			func_00468A(&d1, &d3, p_d4, p_d5, p_d6, p_a5, &left_caller);
			if (left_caller == 0u)
			{
				a3 = TILE_RAM + 0x1D2u;
				*p_a5 = unk_1042C0_ADDRESS;
				*p_d5 = 3u;
				func_0046A8(a3, &d1, &d3, p_d4, p_d5, p_d6, p_a5, &left_caller);
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_left_caller = left_caller;
}

void func_00466A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a3 = 0;

	a3 = TILE_RAM + 0x19Cu;
	*p_a5 = unk_104200_ADDRESS;
	*p_d5 = 0u;
	func_0046A8(a3, &d1, &d3, p_d4, p_d5, p_d6, p_a5, p_left_caller);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_00467A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a3 = 0;

	a3 = TILE_RAM + 0x1AEu;
	*p_a5 = unk_104240_ADDRESS;
	*p_d5 = 1u;
	func_0046A8(a3, &d1, &d3, p_d4, p_d5, p_d6, p_a5, p_left_caller);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_00468A(uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a3 = 0;

	a3 = TILE_RAM + 0x1C0u;
	*p_a5 = unk_104280_ADDRESS;
	*p_d5 = 2u;
	func_0046A8(a3, &d1, &d3, p_d4, p_d5, p_d6, p_a5, p_left_caller);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
}

void func_0046A8(uint32_t a3, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5, uint32_t *p_left_caller)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	bool L_004798 = false, L_004818 = false;
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, left_caller_2 = 0;
	uint8_t t1 = 0, t2 = 0;

	memory_sp = memory_sp - 4u;
	L_004798 = unk_10418C == 0u;
	if (!L_004798)
	{
		if (mem_read8(*p_a5) != 0u)
		{
			a6 = word_map_004a52_ADDRESS;
			func_004854(a3, a6);
			d4 = LINKED(d4, *p_d5);
			memory_sp = memory_sp - 4u;
			mem_write16(memory_sp + 2u, *p_a5);
			mem_write16(memory_sp, *p_a5 >> 16);
			func_008744(&d4, p_d5, p_d6, &ignored, &ignored_2, &ignored_3);
			*p_a5 = mem_read32(memory_sp);
			memory_sp = memory_sp + 4u;
			func_00487C(a3);
			d7 = mem_read8(*p_a5);
			*p_d6 = (*p_d6 & ~0xFFu) | 0x5Eu;
			a4 = a3 - 0x78u;
			if (d7 > 1u)
			{
				d7--;
				if (d7 > 4u)
				{
					a4 = func_0048D2((uint8_t)*p_d6, a4);
					memory_sp = memory_sp + 4u;
					func_008C86((uint8_t)d4, d7, p_d5, p_d6, &ignored_5, &a4, p_a5, &ignored_3, &left_caller_2);
					*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
					*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
					*p_d4 = d4;
					*p_left_caller = left_caller_2;
					return;
				}
				do
				{
					a4 = func_0048D2((uint8_t)*p_d6, a4);
					t1 = d7;
					d7 = (uint8_t)(t1 - 1u);
				} while (t1 != 1u);
			}
			memory_sp = memory_sp + 4u;
			*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d4 = d4;
			return;
		}
		L_004798 = (unk_104175 & shl32(1u, (int)(*p_d5))) == 0u;
		if (!L_004798)
		{
			switch ((uint16_t)(*p_d5 << 2))
			{
			case 0:
				func_003ED0(&d1, &zero);
				break;
			case 4:
				func_003EEA(&ignored_4, &zero);
				break;
			case 8:
				func_003F04(&d3, &zero);
				break;
			case 12:
				func_003F1E(&d4, &zero);
				break;
			}
			if (zero == 0u && unk_1041A2 != 0u && mem_read8(*p_a5 + 0xBu) != 0u)
				mem_write8(*p_a5 + 0xBu, mem_read8(*p_a5 + 0xBu) - 1u);
			if ((unk_104176 & 0x3Fu) == 0u)
			{
				t2 = mem_read8(*p_a5 + 0xBu);
				mem_write8(*p_a5 + 0xBu, t2 - 1u);
				if (t2 == 0u)
				{
					unk_104175 &= ~shl32(1u, (int)(*p_d5));
					a6 = unk_104044_ADDRESS;
					if (unk_104386 != 0u)
						a6 = ram_addresses_004834[*p_d5 & 0x3FFFu];
					if (mem_read8(a6) == 0u)
						unk_10404F &= ~shl32(1u, (int)(*p_d5));
					mem_write8(*p_a5 + 0xBu, 0x60u);
					if (unk_1041A2 != 0u)
						func_00497A((uint8_t)*p_d5, &d4, p_d6);
					mem_write8(*p_a5 + 0xBu, mem_read8(*p_a5 + 0xBu) - 1u);
					a6 = word_map_004a7a_ADDRESS;
					func_004854(a3, a6);
					memory_sp = memory_sp + 4u;
					func_00487C(a3);
					*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
					*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
					*p_d4 = d4;
					return;
				}
			}
			if (unk_1041A2 != 0u)
			{
				func_004964((uint8_t)*p_d5, *p_a5, &d4, p_d6);
				L_004818 = unk_104380 != 0u;
				if (!L_004818)
				{
					a6 = unk_104044_ADDRESS;
					if (unk_104386 != 0u)
					{
						d4 = *p_d5;
						d4 = (uint16_t)(d4 << 2);
						a6 = ram_addresses_004834[d4 / 4u];
					}
					if (mem_read8(a6) == 0u)
					{
						a6 = word_map_004a02_ADDRESS;
						d4 = IN_PAGE(d4, (uint8_t)unk_104176);
						d4 = d4 & ~0xF8u;
						func_004854(a3, a6);
						memory_sp = memory_sp + 4u;
						func_00487C(a3);
						*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
						*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
						*p_d4 = d4;
						return;
					}
					L_004818 = true;
				}
			}
			if (!L_004818)
			{
				if (!L_004818)
				{
					a6 = word_map_004aca_ADDRESS;
					func_004854(a3, a6);
					func_004946(a3, *p_a5, &d4, p_d6);
					func_00487C(a3);
					a4 = a3 - 0x7Au;
					if (unk_104386 == 0u)
					{
						memory_sp = memory_sp + 4u;
						*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
						*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
						*p_d4 = d4;
						return;
					}
					if (unk_104380 != 0u)
					{
						io_write8(a4, 0xA0u);
						a4++;
						io_write8(a4, 0x16u);
						a4++;
						io_write8(a4, 0xA0u);
						a4++;
						io_write8(a4, 0x22u);
						a4++;
						io_write8(a4, 0xA0u);
						a4++;
						io_write8(a4, 0x15u);
						a4++;
						io_write8(a4, 0xA0u);
						io_write8(a4 + 1u, 0x15u);
						memory_sp = memory_sp + 4u;
						*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
						*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
						*p_d4 = d4;
						return;
					}
					io_write8(a4, 0xA0u);
					a4++;
					io_write8(a4, 0x80u);
					a4++;
					io_write8(a4, 0xA0u);
					a4++;
					io_write8(a4, 0x81u);
					a4++;
					io_write8(a4, 0xA0u);
					a4++;
					io_write8(a4, 0x82u);
					d7 = mem_read8(ram_addresses_004834[*p_d5 & 0x3FFFu]);
					d4 = IN_PAGE(d4, 5u);
					a4++;
					memory_sp = memory_sp + 4u;
					func_008CB6((uint8_t)d4, d7, p_d5, p_d6, &a4, p_a5, &left_caller_2);
					*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
					*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
					*p_d4 = d4;
					*p_left_caller = left_caller_2;
					return;
				}
			}
		}
	}
	if (L_004798)
	{
		if (unk_104380 == 0u)
		{
			a6 = unk_104044_ADDRESS;
			if (unk_104386 != 0u)
			{
				d4 = *p_d5;
				d4 = (uint16_t)(d4 << 2);
				a6 = ram_addresses_004834[d4 / 4u];
			}
			if (mem_read8(a6) == 0u)
			{
				if (mem_read8(*p_a5 + 0xBu) == 0u)
				{
					if (unk_1041A2 != 0u)
						func_00498C((uint8_t)*p_d5);
					a6 = word_map_004a02_ADDRESS;
					d4 = IN_PAGE(d4, (uint8_t)unk_104176);
					d4 = d4 & ~0xF8u;
					func_004854(a3, a6);
					memory_sp = memory_sp + 4u;
					func_00487C(a3);
					*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
					*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
					*p_d4 = d4;
					return;
				}
				if (unk_1041A2 != 0u)
					func_00497A((uint8_t)*p_d5, &d4, p_d6);
				mem_write8(*p_a5 + 0xBu, mem_read8(*p_a5 + 0xBu) - 1u);
				a6 = word_map_004a7a_ADDRESS;
				func_004854(a3, a6);
				memory_sp = memory_sp + 4u;
				func_00487C(a3);
				*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
				*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
				*p_d4 = d4;
				return;
			}
		}
		if (unk_1041A2 != 0u)
			func_00498C((uint8_t)*p_d5);
		L_004818 = true;
	}
	if (L_004818)
	{
		a6 = word_map_004a2a_ADDRESS;
		d4 = IN_PAGE(d4, (uint8_t)unk_104176);
		d4 = d4 & ~0xFCu;
		func_004854(a3, a6);
		func_00487C(a3);
		a4 = a3 - 0x7Au;
		if (unk_104386 == 0u)
		{
			memory_sp = memory_sp + 4u;
			*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d4 = d4;
			return;
		}
		if (unk_104380 != 0u)
		{
			io_write8(a4, 0xA0u);
			a4++;
			io_write8(a4, 0x16u);
			a4++;
			io_write8(a4, 0xA0u);
			a4++;
			io_write8(a4, 0x22u);
			a4++;
			io_write8(a4, 0xA0u);
			a4++;
			io_write8(a4, 0x15u);
			a4++;
			io_write8(a4, 0xA0u);
			io_write8(a4 + 1u, 0x15u);
			memory_sp = memory_sp + 4u;
			*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
			*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
			*p_d4 = d4;
			return;
		}
		io_write8(a4, 0xA0u);
		a4++;
		io_write8(a4, 0x80u);
		a4++;
		io_write8(a4, 0xA0u);
		a4++;
		io_write8(a4, 0x81u);
		a4++;
		io_write8(a4, 0xA0u);
		a4++;
		io_write8(a4, 0x82u);
		d7 = mem_read8(ram_addresses_004834[*p_d5 & 0x3FFFu]);
		d4 = IN_PAGE(d4, 5u);
		a4++;
		memory_sp = memory_sp + 4u;
		func_008CB6((uint8_t)d4, d7, p_d5, p_d6, &a4, p_a5, &left_caller_2);
		*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
		*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
		*p_d4 = d4;
		*p_left_caller = left_caller_2;
		return;
	}
}

void func_004854(uint32_t a3, uint32_t a6)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint32_t stack = 0;

	a4 = a3;
	stack = a4;
	for (;;)
	{
		d7 = mem_read8(a6);
		a6++;
		d6 = mem_read8(a6);
		a6++;
		if (d6 == 0xFFu)
			break;
		if (d6 == 0xFEu)
		{
			a4 = stack + 0x80u;
			stack = a4;
			continue;
		}
		io_write8(a4, d7);
		a4++;
		io_write8(a4, d6);
		a4++;
	}
}

void func_00487C(uint32_t a3)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	a4 = a3 - 0x7Au;
	count = 4u;
	do
	{
		io_write8(a4, 0u);
		a4++;
		io_write8(a4, 0x10u);
		t1 = count - 1u;
		count = t1;
		a4++;
	} while (t1 != 0xFFFFu);
	io_write8(a4, 0x21u);
	io_write8(a4 + 1u, 0x7Au);
}

uint32_t func_0048D2(uint8_t d6, uint32_t a4)
{
	io_write8(a4, 0u);
	a4++;
	io_write8(a4, d6);
	a4++;
	return a4;
}

void func_004946(uint32_t a3, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0, d4 = 0;

	a4 = a3 + 0xEu;
	d7 = mem_read8(a5 + 0xBu);
	d4 = 4u;
	func_009522(d7, a4, &d4, p_d6);
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
}

void func_004964(uint8_t d5, uint32_t a5, uint32_t *p_d4, uint32_t *p_d6)
{
	uint8_t d7 = 0;

	*p_d6 = d5;
	d7 = mem_read8(a5 + 0xBu);
	func_00989E(d7, p_d4, p_d6);
}

void func_00497A(uint8_t d5, uint32_t *p_d4, uint32_t *p_d6)
{
	*p_d6 = d5;
	func_009912(p_d4, p_d6);
}

void func_00498C(uint8_t d5)
{
	uint8_t d4 = 0, d5_2 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;

	a4 = data_0049e8[d5 & 0x3FFFu];
	d4 = 5u;
	d5_2 = 0u;
	a6 = data_0049f8_ADDRESS;
	func_0093B8(d4, d5_2, a6, &a4, &ignored);
}

void unreached_0049ba(uint8_t d5)
{
	uint8_t d5_2 = 0;
	uint32_t a4 = 0, a6 = 0;

	a4 = data_0049e8[(uint8_t)d5];
	d5_2 = 0u;
	a6 = data_0049f8_ADDRESS;
	func_0093CE(d5_2, a4, a6);
}

void func_004AF2(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_004B14();
		break;
	case 1:
		func_004B42();
		break;
	}
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}

void func_004B14(void)
{
	uint16_t d7 = 0;

	if (unk_104136 == 0u)
	{
		func_0062E8();
		func_0063BA();
		unk_104007++;
		unk_104136++;
		d7 = 7u;
		func_002666(d7);
		func_0025D2();
	}
}

void func_004B42(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		unk_104005++;
		unk_104006 = 0u;
		unk_104007 = 0u;
		unk_104008 = 0u;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		unk_10400C = 0u;
		unk_10400D = 0u;
		unk_10400E = 0u;
		unk_10400F = 0u;
	}
}

void func_004BA0(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	unk_1041A4 = 0u;
	unk_1041A5 = 1u;
	unk_1041A6 = 2u;
	unk_1041A7 = 3u;
	unk_104005++;
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}

void func_004BCC(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_004BF2();
		break;
	case 1:
		func_004C08();
		break;
	case 2:
		func_004DF2();
		break;
	}
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}

void func_004BF2(void)
{
	uint8_t d7 = 0;

	unk_104007++;
	unk_104009 = 0u;
	d7 = 0x8Eu;
	func_00B18C(d7, 0u);
}

void func_004C08(void)
{
	func_0025C4();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_004C36();
		return;
	case 1:
		func_004C52();
		return;
	case 2:
		func_004C98();
		return;
	case 3:
		func_004D62();
		return;
	case 4:
		func_004D94();
		return;
	}
}

void func_004C36(void)
{
	uint16_t d7 = 0;

	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
	unk_104009++;
}

void func_004C52(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		unk_105800 = 0u;
		unk_104009++;
	}
}

void func_004C98(void)
{
	uint32_t carry = 0;
	uint16_t d7 = 0;

	carry = func_00CFC2();
	if (carry)
		return;
	d7 = unk_104300;
	if (d7 >= 5u)
		d7 = 4u;
	func_05ADBA(d7);
	func_00630A();
	func_004CCC();
	unk_104009++;
}

void func_004CCC(void)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;

	d7 = unk_104300;
	t1 = area_bytes_004cf4[d7];
	d7 = t1;
	if ((int8_t)t1 < 0)
		return;
	a6 = sprite_list_table_004cfc[d7 & 0x3FFFu];
	func_0034A0(a6);
}

void func_004D62(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (unk_1060AC != 0u)
		return;
	unk_104009++;
	unk_10400A = 1u;
	unk_10400B = 0x10u;
	a6 = palette_table_00d8e2[unk_104300];
	func_00CCA0(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
}

void func_004D94(void)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t d1 = 0, d2 = 0, d3 = 0, d4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t t1 = 0;
	uint32_t unk_10400A_halfword = 0, unk_10400A_halfword_2 = 0;

	if ((((uint32_t)unk_10400A << 8u) | unk_10400B) <= 0x100u)
		func_00CD40(&ignored, &ignored_2, &ignored_3, &carry);
	if ((((uint32_t)unk_10400A << 8u) | unk_10400B) <= 0xD0u && unk_10418C != 0u)
	{
		func_003EC2(&d1, &d2, &d3, &d4);
		if ((uint8_t)d1 == 0u && (uint8_t)d2 == 0u && (uint8_t)d3 == 0u && (uint8_t)d4 == 0u)
		{
			t1 = (((uint32_t)unk_10400A << 8u) | unk_10400B);
			unk_10400A_halfword = t1 - 1u;
			unk_10400A = (uint8_t)(unk_10400A_halfword >> 8u);
			unk_10400B = (uint8_t)unk_10400A_halfword;
			if (t1 == 1u)
			{
				d7 = 0xFDu;
				func_00B18C(d7, 0u);
				unk_104007++;
				unk_104009 = 0u;
				unk_10400A = 0u;
				unk_10400B = 0u;
			}
			return;
		}
		d7 = 0xFDu;
		func_00B18C(d7, 0u);
		unk_104007++;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
		return;
	}
	t1 = (((uint32_t)unk_10400A << 8u) | unk_10400B);
	unk_10400A_halfword_2 = t1 - 1u;
	unk_10400A = (uint8_t)(unk_10400A_halfword_2 >> 8u);
	unk_10400B = (uint8_t)unk_10400A_halfword_2;
	if (t1 == 1u)
	{
		d7 = 0xFDu;
		func_00B18C(d7, 0u);
		unk_104007++;
		unk_104009 = 0u;
		unk_10400A = 0u;
		unk_10400B = 0u;
	}
}

void func_004DF2(void)
{
	unk_104005++;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_104303 = 0u;
	unk_104305 = 0u;
	unk_105CA0(0) = 0u;
	unk_105CA1 = 0u;
	unk_105CA2 = 0u;
	unk_105CA3 = 0u;
	unk_105CA4 = 0u;
	unk_105CA5 = 0u;
	unk_105CA6 = 0u;
	unk_105CA7 = 0u;
}

void func_004E42(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_004398();
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_004E7A();
		break;
	case 1:
		func_004EF0();
		break;
	case 2:
		func_004F12();
		break;
	case 3:
		func_004F26();
		break;
	case 4:
		func_004F88();
		break;
	case 5:
		func_004F9E();
		break;
	}
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}

void func_004E7A(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	if (unk_104136 == 0u)
	{
		unk_104136++;
		d7 = 7u;
		func_002666(d7);
		func_0062E8();
		unk_104308 = 0u;
		unk_104318 = 0u;
		unk_10432B = 0u;
		unk_104317 = 0u;
		unk_104068 = 0u;
		unk_10406C = 0u;
		unk_104069 = 0u;
		unk_10406D = 0u;
		unk_10406A = 0u;
		unk_10406E = 0u;
		unk_10406B = 0u;
		unk_10406F = 0u;
		unk_104007++;
		d7_2 = 0u;
		func_00B18C(d7_2, 0u);
	}
}

void func_004EF0(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (unk_104136 == 0u)
	{
		unk_104007++;
		a6 = palette_record_00d1bc_ADDRESS;
		func_00D04E(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		unk_105800 = 0u;
	}
}

void func_004F12(void)
{
	uint32_t carry = 0;

	carry = func_00D008();
	if (carry == 0u)
	{
		unk_104007++;
		func_00233C();
	}
}

void func_004F26(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		unk_104007++;
		a6 = colour_cycles_010da4_ADDRESS;
		func_00CDE0(a6);
		func_00CDC4();
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		func_04DA90();
		func_011C88();
		func_005004();
	}
}

void func_004F88(void)
{
	func_04DCDC();
	if (unk_106043 == 0u)
		unk_104007++;
}

void func_004F9E(void)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	func_004FF2();
	if (unk_10418C != 0u)
	{
		d7 = 0xF43u;
		func_002666(d7);
		unk_104006 = 0x60u;
	}
	else
	{
		d7 = 0xF49u;
		func_002666(d7);
		unk_104006 = 0u;
		unk_105858 = 0x3840u;
	}
	unk_104005++;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

void func_004FF2(void)
{
	uint32_t a5 = 0;

	a5 = queued_words_004ffe_ADDRESS;
	func_002684(a5);
}

void func_005004(void)
{
	uint8_t d7 = 0;

	d7 = unk_104300;
	if (unk_10418C != 0u)
	{
		d7 = (uint8_t)TABLE16(data_00502e, (uint32_t)(int16_t)((uint32_t)(int8_t)d7 << 1));
		unk_104305 = d7;
		func_00B18C(d7, 0u);
		return;
	}
}

void func_0050F8(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0;

	if (unk_105805 == 0u)
	{
		t1 = unk_105801;
		d7 = t1;
		if (t1 != 0u)
		{
			unk_105801--;
			if ((d7 & 3u) != 0u)
			{
				io_write8(PRIORITY_5C0713, 4u);
				io_write8(PRIORITY_5C0715, 0x25u);
			}
			else
			{
				io_write8(PRIORITY_5C0713, 0xCu);
				io_write8(PRIORITY_5C0715, 0x36u);
			}
			func_00CEA4(&d3, &d4);
			func_006426(0u);
			func_004398();
			func_0025C2();
			switch ((uint32_t)(int8_t)unk_104007)
			{
			case 0:
				func_00518C(d2, d3, d4, d6, a2);
				break;
			case 1:
				func_0051BA(d2, d3, d4, d6, a2);
				break;
			case 2:
				func_005306(d2, d3, d4, d6, a2);
				break;
			case 3:
				func_005318(d2, d3, d4, d6, a2);
				break;
			case 4:
				func_0056A0(d2, d3, d4, d6, a2);
				break;
			case 5:
				func_005728(d2, d3, d4, d6, a2);
				break;
			case 6:
				func_005758();
				break;
			}
			func_005780();
			func_0043B0();
			func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
			return;
		}
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		func_00CEA4(&d3, &d4);
		func_006426(0u);
		func_004398();
		func_0025C2();
		switch ((uint32_t)(int8_t)unk_104007)
		{
		case 0:
			func_00518C(d2, d3, d4, d6, a2);
			break;
		case 1:
			func_0051BA(d2, d3, d4, d6, a2);
			break;
		case 2:
			func_005306(d2, d3, d4, d6, a2);
			break;
		case 3:
			func_005318(d2, d3, d4, d6, a2);
			break;
		case 4:
			func_0056A0(d2, d3, d4, d6, a2);
			break;
		case 5:
			func_005728(d2, d3, d4, d6, a2);
			break;
		case 6:
			func_005758();
			break;
		}
		func_005780();
		func_0043B0();
		func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		return;
	}
	func_00CEA4(&d3, &d4);
	func_006426(0u);
	func_004398();
	func_0025C2();
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_00518C(d2, d3, d4, d6, a2);
		break;
	case 1:
		func_0051BA(d2, d3, d4, d6, a2);
		break;
	case 2:
		func_005306(d2, d3, d4, d6, a2);
		break;
	case 3:
		func_005318(d2, d3, d4, d6, a2);
		break;
	case 4:
		func_0056A0(d2, d3, d4, d6, a2);
		break;
	case 5:
		func_005728(d2, d3, d4, d6, a2);
		break;
	case 6:
		func_005758();
		break;
	}
	func_005780();
	func_0043B0();
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
}

void func_00518C(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint16_t d7 = 0;
	uint32_t a1 = 0, a5 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	if (unk_104006 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			d7 = 0xFC3u;
			func_002666(d7);
		}
	}
	func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011C90(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
}

void func_0051BA(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint8_t d0 = 0, d6_2 = 0;
	uint16_t d0_3 = 0, d5_2 = 0, d7 = 0;
	uint32_t a1 = 0, a5 = 0, a6 = 0, d0_2 = 0, d1 = 0, d2_2 = 0, d3_2 = 0, d4_2 = 0, d5 = 0, ignored = 0, left_caller = 0;
	uint16_t t1 = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	unk_104007++;
	unk_104309 = 0u;
	unk_104006 = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	io_write8(PRIORITY_5C070B, 0x26u);
	func_04DDF8(&d0_2, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011C90(d0_2, d1, d2, d3, d4, d5, d6, a1, a2, a5);
	func_013B84();
	d1 = unk_10585A;
	d2_2 = unk_10585C;
	d3_2 = unk_10585E;
	d4_2 = unk_105860;
	t1 = d1 + d2_2 + d3_2 + d4_2;
	d0_3 = t1;
	if (t1 == 0u)
	{
		unk_105862 = 0u;
		unk_105864 = 0u;
		unk_105866 = 0u;
		unk_105868 = 0u;
		d0 = 0u;
	}
	else
	{
		d1 = d1 << 8;
		d1 = d0_3 == 0u ? d1 : m68k_divu(d1, d0_3);
		if (d0_3 == 0u)
			func_001ED4();
		d1 = (uint16_t)d1 * 0x64u;
		unk_105862 = d1;
		d2_2 = d2_2 << 8;
		d2_2 = d0_3 == 0u ? d2_2 : m68k_divu(d2_2, d0_3);
		if (d0_3 == 0u)
			func_001ED4();
		d2_2 = (uint16_t)d2_2 * 0x64u;
		unk_105864 = d2_2;
		d3_2 = d3_2 << 8;
		d3_2 = d0_3 == 0u ? d3_2 : m68k_divu(d3_2, d0_3);
		if (d0_3 == 0u)
			func_001ED4();
		d3_2 = (uint16_t)d3_2 * 0x64u;
		unk_105866 = d3_2;
		d4_2 = d4_2 << 8;
		d4_2 = d0_3 == 0u ? d4_2 : m68k_divu(d4_2, d0_3);
		if (d0_3 == 0u)
			func_001ED4();
		d4_2 = (uint16_t)d4_2 * 0x64u;
		unk_105868 = d4_2;
		d0 = (uint8_t)(uint16_t)(0u - (((uint16_t)d1 >> 8) + ((uint16_t)d2_2 >> 8) + ((uint16_t)d3_2 >> 8) + ((uint16_t)d4_2 >> 8)) + 0x64u);
	}
	d5_2 = 0u;
	a6 = unk_105862_ADDRESS;
	a5 = unk_10586A_ADDRESS;
	unk_10586A = 0u;
	d7 = 0u;
	do
	{
		if ((unk_104170 & shl32(1u, (int)(d5_2 & 7u))) != 0u)
		{
			d6_2 = mem_read8(a5);
			if (d6_2 <= mem_read8(a6))
			{
				if (d6_2 < mem_read8(a6))
				{
					d7 = (uint16_t)d5_2;
					a5 = a6;
				}
				else if (d6_2 > 1u)
				{
					if (mem_read16(a5) <= mem_read16(a6))
					{
						mem_write8(a5, mem_read8(a5) - 1u);
						mem_write8(a6, mem_read8(a6) + 1u);
						mem_write8(a6 + 1u, 0u);
						d7 = (uint16_t)d5_2;
						a5 = a6;
					}
					else
					{
						mem_write8(a5, mem_read8(a5) + 1u);
						mem_write8(a5 + 1u, 0u);
						mem_write8(a6, mem_read8(a6) - 1u);
					}
				}
				else if (mem_read16(a5) <= mem_read16(a6))
				{
					d7 = (uint16_t)d5_2;
					a5 = a6;
				}
			}
		}
		d5_2++;
		a6 += 2u;
	} while (d5_2 < 4u);
	mem_write8(a5, mem_read8(a5) + d0);
	unk_105810 = TABLE8(data_005302, (uint32_t)(int16_t)d7);
}

void func_005306(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint32_t a1 = 0, a5 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0, left_caller = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
}

void func_005318(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint32_t extend = 0;
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a1 = 0, a4 = 0, a5 = 0, a6 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	if (unk_104309 != 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 > 1u)
		{
			func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
			func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
			return;
		}
		if (unk_1040A0 < 0x70u)
		{
			unk_1040A0 += 0x10u;
			io_write8(IO_1C0301, unk_1040A0);
			unk_104006 = 8u;
			func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
			func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
			return;
		}
		unk_104007++;
		d7 = unk_105810 & 0xFu;
		a6 = tally_player_texts[data_0054e4[d7]];
		func_0093A8(a6, &ignored_2, &ignored_3);
		d7 = unk_105810 & 0xFu;
		d7 = (uint16_t)((uint32_t)data_0054e4[d7] << 2);
		a6 = tally_name_texts[((d7 & ~0xFFu) | mem_read8(data_00552c[d7 / 4u])) & 0x3FFFu];
		func_0093A8(a6, &ignored_2, &ignored_3);
		a6 = tally_reward_texts[unk_104300];
		func_0093A8(a6, &ignored_2, &a5);
		unk_104006 = 0u;
		if (unk_105862 != 0u || (unk_104170 & 1u) != 0u)
		{
			unk_104006++;
			a6 = tally_ratio_1up_text_ADDRESS;
			func_008D06(&ignored_4, &a4, &a6, &extend);
			d7_2 = (uint8_t)(unk_105862 >> 8u);
			func_0054C8(d7_2, a4, &d5, &d6, &a5);
		}
		if (unk_105864 != 0u || (unk_104170 & 2u) != 0u)
		{
			unk_104006++;
			a6 = tally_ratio_2up_text_ADDRESS;
			func_008D06(&ignored_4, &a4, &a6, &extend);
			d7_2 = (uint8_t)(unk_105864 >> 8u);
			func_0054C8(d7_2, a4, &d5, &d6, &a5);
		}
		if (unk_105866 != 0u || (unk_104170 & 4u) != 0u)
		{
			unk_104006++;
			a6 = tally_ratio_3up_text_ADDRESS;
			func_008D06(&ignored_4, &a4, &a6, &extend);
			d7_2 = (uint8_t)(unk_105866 >> 8u);
			func_0054C8(d7_2, a4, &d5, &d6, &a5);
		}
		if (unk_105868 != 0u || (unk_104170 & 8u) != 0u)
		{
			unk_104006++;
			a6 = tally_ratio_4up_text_ADDRESS;
			func_008D06(&ignored_4, &a4, &a6, &extend);
			d7_2 = (uint8_t)(unk_105868 >> 8u);
			func_0054C8(d7_2, a4, &d5, &d6, &a5);
		}
		if (unk_104006 != 0u)
		{
			a6 = tally_ratio_text_ADDRESS;
			func_008D06(&d6, &ignored_2, &a6, &extend);
		}
		unk_104006 = 0u;
		unk_105814 = 0x64u;
		unk_105812 = 0x20u;
	}
	func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
}

void func_0054C8(uint8_t d7, uint32_t a4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d4 = 0;
	uint32_t left_caller = 0;
	uint32_t t1 = 0, t2 = 0;

	t1 = a4;
	a4++;
	mem_write8(t1, 0x81u);
	t2 = a4;
	a4++;
	mem_write8(t2, 0xF5u);
	d4 = 4u;
	memory_sp = memory_sp - 4u;
	func_008CB6(d4, d7, p_d5, p_d6, &a4, p_a5, &left_caller);
	if (left_caller == 0u)
	{
		io_write8(a4, 0x81u);
		io_write8(a4 + 1u, 0xF7u);
		memory_sp = memory_sp + 4u;
	}
}

void func_0056A0(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a1 = 0, a5 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	t1 = unk_105812;
	unk_105812 = t1 - 1u;
	if (t1 > 1u)
	{
		func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
		func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
		return;
	}
	d6 = unk_104300;
	d7 = (uint8_t)((uint32_t)unk_105810 << 4);
	d7 = d7 | data_005720[d6] | 0x400u;
	func_002666(d7);
	if ((unk_105814 & 1u) == 0u)
	{
		d7_2 = 0x25u;
		func_00B18C(d7_2, 0u);
	}
	unk_105812 = 2u;
	t2 = unk_105814;
	unk_105814 = t2 - 1u;
	if (t2 == 1u)
	{
		unk_104006 = 0x20u;
		unk_104007++;
		d7_2 = 0xFEu;
		func_00B18C(d7_2, ignored_2);
	}
	func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
}

void func_005728(uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint16_t d7 = 0;
	uint32_t a1 = 0, a5 = 0, d0 = 0, d1 = 0, d5 = 0, ignored = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00465C(&ignored, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	t1 = unk_104006;
	unk_104006 = t1 - 1u;
	if (t1 <= 1u)
	{
		unk_104007++;
		unk_104136++;
		d7 = 1u;
		func_002666(d7);
	}
	func_04DDF8(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011CBE(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
}

void func_005758(void)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	if (unk_104136 != 0u)
		return;
	d7 = 0x600u;
	func_002666(d7);
	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	unk_104005 = 5u;
	unk_104007 = 0u;
}

void func_005780(void)
{
	uint32_t a0 = 0;

	if (unk_10418C == 0u)
		return;
	if ((unk_104170 & 1u) != 0u)
	{
		a0 = unk_104200_ADDRESS;
		func_0057DA(a0);
	}
	if ((unk_104170 & 2u) != 0u)
	{
		a0 = unk_104240_ADDRESS;
		func_0057DA(a0);
	}
	if ((unk_104170 & 4u) != 0u)
	{
		a0 = unk_104280_ADDRESS;
		func_0057DA(a0);
	}
	if ((unk_104170 & 8u) != 0u)
	{
		a0 = unk_1042C0_ADDRESS;
		func_0057DA(a0);
	}
}

void func_0057DA(uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;

	if (mem_read8(a0 + 0xAu) >= 2u || mem_read32(a0 + 6u) < mem_read32(a0 + 2u))
		return;
	d7 = mem_read8(a0);
	carry = (uint8_t)(d7 + 1u) < d7;
	d7++;
	if (carry == 0u)
	{
		mem_write8(a0, d7);
		d7 = 0x6Eu;
		func_00B18C(d7, 0u);
	}
	d7 = mem_read8(a0 + 0xAu);
	carry = (uint8_t)(d7 + 1u) < d7;
	d7++;
	if (carry == 0u)
		mem_write8(a0 + 0xAu, d7);
	mem_write32(a0 + 2u, (((uint32_t)unk_104396 << 24u) | ((uint32_t)unk_104397 << 16u) | ((uint32_t)unk_104398 << 8u) | unk_104399));
}

void unreached_005818(uint32_t a0)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a5 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	extend = 0u;
	t1 = unk_104399;
	a5 = a0 + 5u;
	t2 = mem_read8(a5);
	t3 = m68k_abcd(t2, t1, extend);
	carry = m68k_abcd_cy(t2, t1, extend);
	extend = carry;
	mem_write8(a5, t3);
	t4 = unk_104398;
	a5--;
	t5 = mem_read8(a5);
	t6 = m68k_abcd(t5, t4, extend);
	carry = m68k_abcd_cy(t5, t4, extend);
	extend = carry;
	mem_write8(a5, t6);
	t7 = unk_104397;
	a5--;
	t8 = mem_read8(a5);
	t9 = m68k_abcd(t8, t7, extend);
	carry = m68k_abcd_cy(t8, t7, extend);
	extend = carry;
	mem_write8(a5, t9);
	t10 = unk_104396;
	a5--;
	t11 = mem_read8(a5);
	carry = m68k_abcd_cy(t11, t10, extend);
	mem_write8(a5, m68k_abcd(t11, t10, extend));
	if (carry)
		mem_write32(a5, 0xFFFFFFFFu);
}

void func_005838(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	func_00CEA4(&d3, &d4);
	func_004398();
	func_00411E(&d0, &d1, &d2, &d3, &d4, &d6);
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_00586C();
		return;
	case 1:
		func_0058C0(d0, d1, d2, d3, d4, d6, a1, a2);
		return;
	case 2:
		func_005B88();
		return;
	}
}

void func_00586C(void)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	d7 = 0u;
	func_00B18C(d7, 0u);
	if (unk_10418C != 0u)
	{
		unk_104007++;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

void func_0058C0(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104300)
	{
	case 0:
		func_0058FC();
		break;
	case 1:
	case 4:
		func_005976(d0, d2, d3, d4, a2);
		break;
	case 2:
		func_0059A8(d0, d1, d2, d3, d4, d6, a1, a2);
		break;
	case 3:
		func_005A46(d0, d1, d2, d3, d4, d6, a1, a2);
		break;
	case 5:
		func_005AF0();
		break;
	case 6:
		func_005B1A(d0, d1, d2, d3, d4, d6, a2);
		break;
	case 7:
		func_005B5E();
		break;
	}
}

void func_0058FC(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_00591E();
		return;
	case 1:
		func_005944();
		return;
	case 2:
		func_00596E();
		return;
	}
}

void func_00591E(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;

	d7 = 0u;
	func_00B18C(d7, 0u);
	unk_104136++;
	d7_2 = 7u;
	func_002666(d7_2);
	unk_104009++;
	func_0062E8();
}

void func_005944(void)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (unk_104136 == 0u)
	{
		d7 = unk_1040A0 & 0xFu;
		unk_1040A0 = d7;
		io_write8(IO_1C0301, d7);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		unk_104009++;
	}
}

void func_00596E(void)
{
	unk_104007++;
}

void func_005976(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_005994(d0, d2, d3, d4, a2);
		return;
	case 1:
		func_0059A0();
		return;
	}
}

void func_005994(uint32_t d0, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t a2)
{
	func_0067C8(d0, d2, d3, d4, a2);
	func_005780();
}

void func_0059A0(void)
{
	unk_104007++;
}

void func_0059A8(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_0059CA();
		return;
	case 1:
		func_0059E8();
		return;
	case 2:
		func_005A24(d0, d1, d2, d3, d4, d6, a1, a2);
		return;
	}
}

void func_0059CA(void)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	d7 = 0u;
	func_00B18C(d7, 0u);
	unk_104009++;
	unk_104008 = 0u;
}

void func_0059E8(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	t1 = unk_104008;
	unk_104008 = t1 - 1u;
	if (t1 > 1u)
		return;
	if (unk_1040A0 <= 0xFu)
	{
		unk_104009++;
		return;
	}
	unk_1040A0 -= 0x10u;
	io_write8(IO_1C0301, unk_1040A0);
	unk_104008 = 8u;
}

void func_005A24(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	uint32_t a5 = 0, d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left_caller = 0;

	func_00465C(&d1, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	func_05B028(&d0, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &ignored, &ignored_2, &a5, &ignored_3);
	func_011C90(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
	if (unk_106157 == 0u)
		unk_104007++;
}

void func_005A46(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_0059CA();
		return;
	case 1:
		func_005A6C();
		return;
	case 2:
		func_005AA6(d0, d1, d2, d3, d4, d6, a1, a2);
		return;
	case 3:
		func_005AE8();
		return;
	}
}

void func_005A6C(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;

	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	unk_1040A0 &= 0xFu;
	io_write8(IO_1C0301, unk_1040A0);
	unk_1040AD &= 0xEFu;
	io_write8(IO_1C0201, unk_1040AD);
	io_write8(PRIORITY_5C070D, 0x20u);
	unk_104009++;
}

void func_005AA6(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a1, uint32_t a2)
{
	uint32_t a5 = 0, d5 = 0, left_caller = 0;

	func_00465C(&d1, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	func_05B1D0(&d0, &d1, &d2, &d3, &d4, &d5, &d6, &a1, &a2, &a5);
	func_011C90(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
	if (unk_106157 == 0u)
	{
		unk_1040AD |= 0x10u;
		io_write8(IO_1C0201, unk_1040AD);
		io_write8(PRIORITY_5C070D, 0x32u);
		unk_104009++;
		unk_104008 = 0u;
	}
}

void func_005AE8(void)
{
	unk_104007++;
}

void func_005AF0(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_00591E();
		return;
	case 1:
		func_005944();
		return;
	case 2:
		func_005B12();
		return;
	}
}

void func_005B12(void)
{
	unk_104007++;
}

void func_005B1A(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_0059CA();
		return;
	case 1:
		func_0059E8();
		return;
	case 2:
		func_005B3C(d0, d1, d2, d3, d4, d6, a2);
		return;
	}
}

void func_005B3C(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d6, uint32_t a2)
{
	uint32_t a1 = 0, a5 = 0, d5 = 0, left_caller = 0;

	func_00465C(&d1, &d3, &d4, &d5, &d6, &a5, &left_caller);
	if (left_caller != 0u)
		return;
	a1 = func_05B3B4();
	func_011C90(d0, d1, d2, d3, d4, d5, d6, a1, a2, a5);
	if (unk_106157 == 0u)
		unk_104007++;
}

void func_005B5E(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_00591E();
		return;
	case 1:
		func_005944();
		return;
	case 2:
		func_005B80();
		return;
	}
}

void func_005B80(void)
{
	unk_104007++;
}

void func_005B88(void)
{
	uint8_t d7 = 0;

	unk_1040AD |= 0x10u;
	io_write8(IO_1C0201, unk_1040AD);
	io_write8(PRIORITY_5C070D, 0x32u);
	d7 = 0u;
	func_00B18C(d7, 0u);
	if (unk_10418C != 0u)
	{
		unk_104300++;
		if (unk_104300 == 8u)
		{
			unk_104005 = 8u;
			unk_104007 = 0u;
			unk_104009 = 0u;
			unk_10400B = 0u;
			unk_10400D = 0u;
			return;
		}
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

void func_005C3A(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, left_caller = 0;

	func_00CEA4(&ignored, &ignored_2);
	func_00465C(&ignored_3, &ignored, &ignored_2, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	func_00411E(&ignored_7, &ignored_3, &ignored_8, &ignored, &ignored_2, &ignored_5);
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		break;
	}
	func_005C66();
}

void func_005C66(void)
{
	uint8_t d7 = 0;

	unk_105801 = 0u;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_104307 = 1u;
	d7 = 0u;
	func_00B18C(d7, 0u);
	if (unk_10418C != 0u)
	{
		unk_1041A2 = 1u;
		unk_104005++;
		unk_104007 = 0u;
		return;
	}
	unk_104174 = 0u;
	unk_104005 = 8u;
	unk_104007 = 0u;
	unk_104009 = 0u;
	unk_10400B = 0u;
	unk_10400D = 0u;
}

void func_005CAE(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_005CEC();
		return;
	case 1:
		func_005D10();
		return;
	case 2:
		func_005D94();
		return;
	case 3:
		func_005FA0();
		return;
	case 4:
		func_005FEA();
		return;
	case 5:
		func_006014();
		return;
	case 6:
		func_00601C();
		return;
	case 7:
		func_006024();
		return;
	case 8:
		func_006044();
		return;
	case 9:
		func_00604E();
		return;
	}
}

void func_005CEC(void)
{
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, left_caller = 0;

	func_00CF2E();
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	func_00465C(&ignored_2, &ignored_4, &ignored_5, &ignored_7, &ignored_6, &ignored_8, &left_caller);
	if (left_caller != 0u)
		return;
	unk_104007++;
	d7 = 0xFC3u;
	func_002666(d7);
}

void func_005D10(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, left_caller = 0;

	func_00CF2E();
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	func_00465C(&ignored_2, &ignored_4, &ignored_5, &ignored_7, &ignored_6, &ignored_8, &left_caller);
	if (left_caller != 0u)
		return;
	if (unk_10418C == 0u)
	{
		unk_104174 = 0u;
		unk_104005 = 8u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	unk_104006 = 0x14u;
	unk_104008 = 0u;
	unk_10400A = 0u;
	unk_10400C = 0x50u;
	unk_1040A0 |= 0x70u;
	io_write8(IO_1C0301, unk_1040A0);
	func_009860();
	unk_104007++;
	unk_104009 = 0u;
}

void func_005D94(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_005DB2();
		return;
	case 1:
		func_005F3A();
		return;
	}
}

void func_005DB2(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0, left_caller = 0;
	uint8_t t1 = 0, t2 = 0;

	func_00CF2E();
	func_00411E(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	func_00465C(&ignored_2, &ignored_4, &ignored_5, &ignored_7, &ignored_6, &ignored_8, &left_caller);
	if (left_caller != 0u)
		return;
	if (unk_105801 == 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
	}
	else
	{
		unk_105801--;
		t1 = d7;
		if (0u != 0u)
		{
			io_write8(PRIORITY_5C0713, 4u);
			io_write8(PRIORITY_5C0715, 0x25u);
		}
		else
		{
			io_write8(PRIORITY_5C0713, 0xCu);
			io_write8(PRIORITY_5C0715, 0x36u);
		}
	}
	if ((unk_104176 & 0x3Fu) == 0u)
		unk_105801 = 2u;
	if (unk_10400C != 0u)
	{
		t2 = unk_10400C;
		unk_10400C = t2 - 1u;
		if (t2 == 1u)
		{
			d7 = 0x85u;
			func_00B18C(d7, 0u);
		}
	}
	if (unk_104170 != 0u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		unk_1040A0 &= 0x8Fu;
		io_write8(IO_1C0301, unk_1040A0);
		unk_1041A2 = 0u;
		unk_104006 = 0u;
		unk_104008 = 0u;
		unk_10400A = 0u;
		unk_10400C = 0u;
		unk_105801 = 0u;
		unk_104136++;
		d7_2 = 1u;
		func_002666(d7_2);
		d7 = 0u;
		func_00B18C(d7, ignored_9);
		unk_104005 = 7u;
		unk_104007 = 2u;
		unk_104009 = 1u;
		return;
	}
	if (unk_104175 != 0u)
		return;
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	unk_1040A0 &= 0x8Fu;
	io_write8(IO_1C0301, unk_1040A0);
	unk_104007++;
	unk_104009 = 0u;
	unk_1041A2 = 0u;
	unk_104006 = 0u;
	unk_104008 = 0u;
	unk_10400A = 0u;
	unk_10400C = 0u;
	unk_105801 = 0u;
	d7 = 0u;
	func_00B18C(d7, ignored_9);
	func_006390();
	func_0062F0();
	func_00630A();
	d7_2 = 0x200u;
	func_002666(d7_2);
	unk_104136++;
	d7_2 = 7u;
	func_002666(d7_2);
}

void func_005F3A(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, left_caller = 0;
	uint8_t t1 = 0;

	func_00CF2E();
	if (unk_104136 != 0u)
		return;
	d7 = 0x200u;
	func_002666(d7);
	unk_104174 = 0u;
	d7 = 0x601u;
	func_002666(d7);
	func_00465C(&ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &left_caller);
	if (left_caller != 0u)
		return;
	unk_104303 &= ~3u;
	unk_104308 = 0u;
	unk_104317 = 0u;
	t1 = unk_104305;
	d7_2 = t1;
	if (t1 != 0u)
		func_00B18C(d7_2, 0u);
	unk_104005 = 4u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

void func_005FA0(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	func_00CF2E();
	if (unk_104136 == 0u)
	{
		unk_1040A0 &= 0x8Fu;
		io_write8(IO_1C0301, unk_1040A0);
		unk_104006 = 0xF0u;
		d7 = 0xF41u;
		func_002666(d7);
		unk_104174 = 0u;
		unk_104007++;
		d7_2 = 0x86u;
		func_00B18C(d7_2, 0u);
	}
}

void func_005FEA(void)
{
	uint8_t d7 = 0;
	uint32_t d1 = 0, d2 = 0, d3 = 0, d4 = 0;
	uint8_t t1 = 0;

	func_00CF2E();
	func_003EC2(&d1, &d2, &d3, &d4);
	if ((uint8_t)(d1 | d2 | d3 | d4) == 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 == 1u)
		{
			unk_104007++;
			d7 = 0u;
			func_00B18C(d7, 0u);
		}
		return;
	}
	unk_104007++;
	d7 = 0u;
	func_00B18C(d7, 0u);
}

void func_006014(void)
{
	unk_104007++;
}

void func_00601C(void)
{
	unk_104007++;
}

void func_006024(void)
{
	unk_104007++;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

void func_006044(void)
{
	func_006426(0u);
	func_0025C0();
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_00A398();
		return;
	case 1:
		func_00A59C();
		return;
	}
}

void func_00604E(void)
{
	func_0062E8();
	unk_10418C = 0u;
	func_0063AA();
	unk_104171 = 0u;
	unk_104170 = 0u;
	unk_104001 = 1u;
	unk_104002 = (unk_104002 & 0xFF00u) | 0x7u;
	unk_104005 = 0u;
	unk_104007 = 0u;
	unk_104009 = 0u;
}

void func_00608C(void)
{
	switch ((uint32_t)(int8_t)unk_104007)
	{
	case 0:
		func_0060B2();
		return;
	case 1:
		func_0061E8();
		return;
	case 2:
		func_0061F0();
		return;
	case 3:
		func_0062A6();
		return;
	}
}

void func_0060B2(void)
{
	switch ((uint32_t)(int8_t)unk_104009)
	{
	case 0:
		func_0060E0();
		return;
	case 1:
		func_006104();
		return;
	case 2:
		func_006156();
		return;
	case 3:
		func_00615C();
		return;
	case 4:
		func_006176();
		return;
	case 5:
		func_0061C8();
		return;
	}
}

void func_0060E0(void)
{
	uint16_t d7 = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		func_0062E8();
		unk_104136++;
		d7 = 7u;
		func_002666(d7);
	}
}

void func_006104(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_10400B = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		a6 = palette_record_00e056_ADDRESS;
		func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
	}
}

void func_006156(void)
{
	uint8_t d1 = 0, d7 = 0;

	if (unk_106185 != 0u)
	{
		d1 = 0x10u;
		if ((unk_104058 & 0x10u) != 0u || (unk_104059 & d1) != 0u || (unk_10405A & d1) != 0u || (unk_10405B & d1) != 0u)
		{
			d7 = 0u;
			func_00B1AA(d7, 0u);
			unk_104009++;
			return;
		}
	}
	switch ((uint32_t)(int8_t)unk_10400B)
	{
	case 0:
		func_05C52C();
		break;
	case 1:
	case 8:
	case 20:
		func_05C55E();
		break;
	case 2:
	case 9:
	case 21:
		func_05C57E();
		break;
	case 3:
	case 10:
	case 22:
		func_05C594();
		break;
	case 4:
	case 11:
	case 23:
		func_05C5BC();
		break;
	case 5:
		func_05C5D6();
		break;
	case 6:
		func_05C5F2();
		break;
	case 7:
		func_05C616();
		break;
	case 12:
		func_05C63A();
		break;
	case 13:
		func_05C65E();
		break;
	case 14:
		func_05C674();
		break;
	case 15:
		func_05C6F2();
		break;
	case 16:
		func_05C722();
		break;
	case 17:
		func_05C788();
		break;
	case 18:
		func_05C7AA();
		break;
	case 19:
		func_05C7F8();
		break;
	case 24:
		func_05C81C();
		break;
	case 25:
		func_05C860();
		break;
	case 26:
		func_05C8CA();
		break;
	case 27:
		func_05C92E();
		break;
	case 28:
		func_05C99A();
		break;
	case 29:
		func_05CB44();
		break;
	}
	func_05C078();
	func_05BF3C();
}

void func_00615C(void)
{
	uint16_t d7 = 0;

	unk_104009++;
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	func_0062E8();
}

void func_006176(void)
{
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if (unk_104136 == 0u)
	{
		unk_104009++;
		unk_105801 = 0u;
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		io_write8(PRIORITY_5C070B, 0x26u);
		unk_1040A0 &= 0xFu;
		io_write8(IO_1C0301, unk_1040A0);
		func_0024BA(&ignored, &ignored_2, &ignored_3);
		a6 = palette_record_00d1aa_ADDRESS;
		func_00D04E(a6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_9);
	}
}

void func_0061C8(void)
{
	unk_104007++;
	unk_104008 = 0u;
	unk_104009 = 0u;
	unk_10400A = 0u;
	unk_10400B = 0u;
	unk_10400C = 0u;
	unk_10400D = 0u;
	unk_10400E = 0u;
	unk_10400F = 0u;
}

void func_0061E8(void)
{
	unk_104007++;
}

void func_0061F0(void)
{
	uint8_t d7 = 0;
	uint16_t d7_2 = 0;
	uint32_t ignored = 0;

	if (unk_104164 == 0u)
	{
		d7 = 0u;
		func_00B18C(d7, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	if (unk_10430B == 0u)
	{
		unk_10430B = 8u;
		d7 = 0u;
		func_00B18C(d7, 0u);
		unk_104300 = 0u;
		unk_104304 = 0u;
		unk_10432C = 0u;
		unk_104172 = unk_104170;
		unk_104307 = 0u;
		unk_104005 = 2u;
		unk_104007 = 0u;
		unk_104009 = 0u;
		unk_10400B = 0u;
		unk_10400D = 0u;
		return;
	}
	d7 = 0u;
	func_00B18C(d7, 0u);
	unk_104174 = 0u;
	unk_104200 = 0u;
	unk_104240 = 0u;
	unk_104280 = 0u;
	unk_1042C0 = 0u;
	unk_10404D = 0u;
	d7_2 = 0xF41u;
	func_002666(d7_2);
	unk_104006 = 0xF0u;
	unk_104007++;
	d7 = 0x86u;
	func_00B18C(d7, ignored);
}

void func_0062A6(void)
{
	uint8_t d7 = 0;
	uint32_t d1 = 0, d2 = 0, d3 = 0, d4 = 0;
	uint8_t t1 = 0;

	if (unk_104136 != 0u)
		return;
	func_003EC2(&d1, &d2, &d3, &d4);
	if ((uint8_t)(d1 | d2 | d3 | d4) == 0u)
	{
		t1 = unk_104006;
		unk_104006 = t1 - 1u;
		if (t1 != 1u)
			return;
	}
	unk_104005 = 7u;
	unk_104007 = 6u;
	unk_104009 = 0u;
	d7 = 0u;
	func_00B18C(d7, 0u);
}

uint32_t func_0062E8(void)
{
	func_006390();
	func_00633E();
	return func_0062F0();
}

uint32_t func_0062F0(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0, d7 = 0;

	do
	{
	} while ((io_read8(IO_1C0103) & 4u) != 0u);
	a6 = 0x184000u;
	count = 0x3Fu;
	d7 = func_006354(count, a6);
	return d7;
}

void func_00630A(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	d1 = 0u;
	do
	{
		io_write8(a6 + 1u, d1);
		d1++;
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void unreached_006326(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = 0x7Fu;
	do
	{
		io_write8(a6 + 1u, (uint8_t)count);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void func_00633E(void)
{
	uint16_t count = 0;
	uint32_t a6 = 0;

	a6 = unk_106000_ADDRESS;
	count = 0xCu;
	func_006354(count, a6);
	unk_1058FC = 0u;
}

uint32_t func_006354(uint16_t count, uint32_t a6)
{
	uint32_t a1 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint16_t t65 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0, t41 = 0, t42 = 0, t43 = 0, t44 = 0, t45 = 0, t46 = 0, t47 = 0, t48 = 0, t49 = 0, t50 = 0, t51 = 0, t52 = 0, t53 = 0, t54 = 0, t55 = 0, t56 = 0, t57 = 0, t58 = 0, t59 = 0, t60 = 0, t61 = 0, t62 = 0, t63 = 0, t64 = 0;

	func_00637E(&d1, &d2, &d3, &d4, &d5, &d6, &d7, &a1);
	do
	{
		t1 = a6 - 4u;
		mem_write16(t1 + 2u, a1);
		mem_write16(t1, a1 >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, d7);
		mem_write16(t2, d7 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, d6);
		mem_write16(t3, d6 >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, d5);
		mem_write16(t4, d5 >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, d4);
		mem_write16(t5, d4 >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, d3);
		mem_write16(t6, d3 >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, d2);
		mem_write16(t7, d2 >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, d1);
		mem_write16(t8, d1 >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, a1);
		mem_write16(t9, a1 >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, d7);
		mem_write16(t10, d7 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, d6);
		mem_write16(t11, d6 >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, d5);
		mem_write16(t12, d5 >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, d4);
		mem_write16(t13, d4 >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, d3);
		mem_write16(t14, d3 >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, d2);
		mem_write16(t15, d2 >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, d1);
		mem_write16(t16, d1 >> 16);
		t17 = t16 - 4u;
		mem_write16(t17 + 2u, a1);
		mem_write16(t17, a1 >> 16);
		t18 = t17 - 4u;
		mem_write16(t18 + 2u, d7);
		mem_write16(t18, d7 >> 16);
		t19 = t18 - 4u;
		mem_write16(t19 + 2u, d6);
		mem_write16(t19, d6 >> 16);
		t20 = t19 - 4u;
		mem_write16(t20 + 2u, d5);
		mem_write16(t20, d5 >> 16);
		t21 = t20 - 4u;
		mem_write16(t21 + 2u, d4);
		mem_write16(t21, d4 >> 16);
		t22 = t21 - 4u;
		mem_write16(t22 + 2u, d3);
		mem_write16(t22, d3 >> 16);
		t23 = t22 - 4u;
		mem_write16(t23 + 2u, d2);
		mem_write16(t23, d2 >> 16);
		t24 = t23 - 4u;
		mem_write16(t24 + 2u, d1);
		mem_write16(t24, d1 >> 16);
		t25 = t24 - 4u;
		mem_write16(t25 + 2u, a1);
		mem_write16(t25, a1 >> 16);
		t26 = t25 - 4u;
		mem_write16(t26 + 2u, d7);
		mem_write16(t26, d7 >> 16);
		t27 = t26 - 4u;
		mem_write16(t27 + 2u, d6);
		mem_write16(t27, d6 >> 16);
		t28 = t27 - 4u;
		mem_write16(t28 + 2u, d5);
		mem_write16(t28, d5 >> 16);
		t29 = t28 - 4u;
		mem_write16(t29 + 2u, d4);
		mem_write16(t29, d4 >> 16);
		t30 = t29 - 4u;
		mem_write16(t30 + 2u, d3);
		mem_write16(t30, d3 >> 16);
		t31 = t30 - 4u;
		mem_write16(t31 + 2u, d2);
		mem_write16(t31, d2 >> 16);
		t32 = t31 - 4u;
		mem_write16(t32 + 2u, d1);
		mem_write16(t32, d1 >> 16);
		t33 = t32 - 4u;
		mem_write16(t33 + 2u, a1);
		mem_write16(t33, a1 >> 16);
		t34 = t33 - 4u;
		mem_write16(t34 + 2u, d7);
		mem_write16(t34, d7 >> 16);
		t35 = t34 - 4u;
		mem_write16(t35 + 2u, d6);
		mem_write16(t35, d6 >> 16);
		t36 = t35 - 4u;
		mem_write16(t36 + 2u, d5);
		mem_write16(t36, d5 >> 16);
		t37 = t36 - 4u;
		mem_write16(t37 + 2u, d4);
		mem_write16(t37, d4 >> 16);
		t38 = t37 - 4u;
		mem_write16(t38 + 2u, d3);
		mem_write16(t38, d3 >> 16);
		t39 = t38 - 4u;
		mem_write16(t39 + 2u, d2);
		mem_write16(t39, d2 >> 16);
		t40 = t39 - 4u;
		mem_write16(t40 + 2u, d1);
		mem_write16(t40, d1 >> 16);
		t41 = t40 - 4u;
		mem_write16(t41 + 2u, a1);
		mem_write16(t41, a1 >> 16);
		t42 = t41 - 4u;
		mem_write16(t42 + 2u, d7);
		mem_write16(t42, d7 >> 16);
		t43 = t42 - 4u;
		mem_write16(t43 + 2u, d6);
		mem_write16(t43, d6 >> 16);
		t44 = t43 - 4u;
		mem_write16(t44 + 2u, d5);
		mem_write16(t44, d5 >> 16);
		t45 = t44 - 4u;
		mem_write16(t45 + 2u, d4);
		mem_write16(t45, d4 >> 16);
		t46 = t45 - 4u;
		mem_write16(t46 + 2u, d3);
		mem_write16(t46, d3 >> 16);
		t47 = t46 - 4u;
		mem_write16(t47 + 2u, d2);
		mem_write16(t47, d2 >> 16);
		t48 = t47 - 4u;
		mem_write16(t48 + 2u, d1);
		mem_write16(t48, d1 >> 16);
		t49 = t48 - 4u;
		mem_write16(t49 + 2u, a1);
		mem_write16(t49, a1 >> 16);
		t50 = t49 - 4u;
		mem_write16(t50 + 2u, d7);
		mem_write16(t50, d7 >> 16);
		t51 = t50 - 4u;
		mem_write16(t51 + 2u, d6);
		mem_write16(t51, d6 >> 16);
		t52 = t51 - 4u;
		mem_write16(t52 + 2u, d5);
		mem_write16(t52, d5 >> 16);
		t53 = t52 - 4u;
		mem_write16(t53 + 2u, d4);
		mem_write16(t53, d4 >> 16);
		t54 = t53 - 4u;
		mem_write16(t54 + 2u, d3);
		mem_write16(t54, d3 >> 16);
		t55 = t54 - 4u;
		mem_write16(t55 + 2u, d2);
		mem_write16(t55, d2 >> 16);
		t56 = t55 - 4u;
		mem_write16(t56 + 2u, d1);
		mem_write16(t56, d1 >> 16);
		t57 = t56 - 4u;
		mem_write16(t57 + 2u, a1);
		mem_write16(t57, a1 >> 16);
		t58 = t57 - 4u;
		mem_write16(t58 + 2u, d7);
		mem_write16(t58, d7 >> 16);
		t59 = t58 - 4u;
		mem_write16(t59 + 2u, d6);
		mem_write16(t59, d6 >> 16);
		t60 = t59 - 4u;
		mem_write16(t60 + 2u, d5);
		mem_write16(t60, d5 >> 16);
		t61 = t60 - 4u;
		mem_write16(t61 + 2u, d4);
		mem_write16(t61, d4 >> 16);
		t62 = t61 - 4u;
		mem_write16(t62 + 2u, d3);
		mem_write16(t62, d3 >> 16);
		t63 = t62 - 4u;
		mem_write16(t63 + 2u, d2);
		mem_write16(t63, d2 >> 16);
		t64 = t63 - 4u;
		mem_write16(t64 + 2u, d1);
		mem_write16(t64, d1 >> 16);
		a6 = t64;
		t65 = count - 1u;
		count = t65;
	} while (t65 != 0xFFFFu);
	return d7;
}

void func_00637E(uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1)
{
	*p_d1 = 0u;
	*p_d2 = 0u;
	*p_d3 = 0u;
	*p_d4 = 0u;
	*p_d5 = 0u;
	*p_d6 = 0u;
	*p_d7 = 0u;
	*p_a1 = 0u;
}

void func_006390(void)
{
	uint16_t count = 0;
	uint32_t a1 = 0, a6 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint16_t t17 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	a6 = 0x104A00u;
	count = 0xAu;
	func_00637E(&d1, &d2, &d3, &d4, &d5, &d6, &d7, &a1);
	do
	{
		t1 = a6 - 4u;
		mem_write16(t1 + 2u, a1);
		mem_write16(t1, a1 >> 16);
		t2 = t1 - 4u;
		mem_write16(t2 + 2u, d7);
		mem_write16(t2, d7 >> 16);
		t3 = t2 - 4u;
		mem_write16(t3 + 2u, d6);
		mem_write16(t3, d6 >> 16);
		t4 = t3 - 4u;
		mem_write16(t4 + 2u, d5);
		mem_write16(t4, d5 >> 16);
		t5 = t4 - 4u;
		mem_write16(t5 + 2u, d4);
		mem_write16(t5, d4 >> 16);
		t6 = t5 - 4u;
		mem_write16(t6 + 2u, d3);
		mem_write16(t6, d3 >> 16);
		t7 = t6 - 4u;
		mem_write16(t7 + 2u, d2);
		mem_write16(t7, d2 >> 16);
		t8 = t7 - 4u;
		mem_write16(t8 + 2u, d1);
		mem_write16(t8, d1 >> 16);
		t9 = t8 - 4u;
		mem_write16(t9 + 2u, a1);
		mem_write16(t9, a1 >> 16);
		t10 = t9 - 4u;
		mem_write16(t10 + 2u, d7);
		mem_write16(t10, d7 >> 16);
		t11 = t10 - 4u;
		mem_write16(t11 + 2u, d6);
		mem_write16(t11, d6 >> 16);
		t12 = t11 - 4u;
		mem_write16(t12 + 2u, d5);
		mem_write16(t12, d5 >> 16);
		t13 = t12 - 4u;
		mem_write16(t13 + 2u, d4);
		mem_write16(t13, d4 >> 16);
		t14 = t13 - 4u;
		mem_write16(t14 + 2u, d3);
		mem_write16(t14, d3 >> 16);
		t15 = t14 - 4u;
		mem_write16(t15 + 2u, d2);
		mem_write16(t15, d2 >> 16);
		t16 = t15 - 4u;
		mem_write16(t16 + 2u, d1);
		mem_write16(t16, d1 >> 16);
		a6 = t16;
		t17 = count - 1u;
		count = t17;
	} while (t17 != 0xFFFFu);
}
