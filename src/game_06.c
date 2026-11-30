/**
 *    Name:        game_06.c
 *    Description: the game's functions, part 06 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_013CB0(uint32_t a0)
{
	uint16_t d7 = 0;

	d7 = io_read16(a0 + 0x50u);
	if (d7 < 0x60u || d7 >= 0x1A0u || io_read16(a0 + 0x54u) >= 0x100u)
	{
		io_write16(a0 + 2u, 0u);
		io_write16(a0 + 0x60u, 0u);
		io_write16(a0, 0u);
		io_write16(a0 + 6u, 0u);
	}
}

void func_013CDC(uint32_t a0, uint32_t *p_count, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint16_t d7 = 0;
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	do
	{
		d7 = mem_read16(a6);
		io_write16(a4 + 2u, io_read16(a4 + 2u) | d7);
		a6 += 2u;
		io_write16(a4 + 0x60u, mem_read16(a6));
		a6 += 2u;
		io_write16(a4 + 0xAu, mem_read16(a6));
		io_write16(a4 + 0x62u, mem_read16(a6));
		a6 += 2u;
		io_write8(a4 + 0x6Eu, mem_read8(a6));
		a6++;
		d7 = (uint16_t)((d7 & ~0xFFu) | mem_read8(a6));
		t1 = count - 1u;
		count = t1;
		a6++;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_a6 = a6;
}

void func_013D08(uint32_t a0, uint32_t a6)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	t1 = unk_1041A1;
	d7 = t1;
	if (t1 != 0u)
		d7--;
	d7 = mem_read16(a6 + (int16_t)((uint32_t)d7 << 1));
	io_write16(a0 + 0xAu, d7);
	io_write16(a0 + 0x62u, d7);
	if ((io_read8(a0 + 0x61u) & 0x40u) != 0u && (io_read8(a0 + 0x61u) & 0x80u) != 0u)
	{
		unk_10585A = 0u;
		unk_10585C = 0u;
		unk_10585E = 0u;
		unk_105860 = 0u;
	}
}

void func_013D4C(uint32_t a0, uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_extend)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = *p_extend;
	uint32_t ignored = 0;

	*p_a4 = a0;
	func_013D4E(*p_a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, p_a3, p_a5, &a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_extend = extend;
}

void func_013D4E(uint32_t a4, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_extend)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = *p_extend;

	io_write32(a4 + 0x44u, *p_a6);
	io_write8(a4 + 0x3Au, mem_read8(*p_a6 + 1u));
	func_013D5E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_extend = extend;
}

void func_013D5C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = a0;
	func_013D5E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &ignored_3, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_013D5E(uint32_t a4, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_extend)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = *p_extend;
	uint32_t carry = 0;
	uint32_t a5 = 0, d0 = 0;
	uint8_t t1 = 0;

	a5 = io_read32(a4 + 0x44u);
	if (io_read8(a4 + 0x3Au) != 0u)
	{
		t1 = io_read8(a4 + 0x3Au);
		carry = t1 == 0u;
		extend = carry;
		io_write8(a4 + 0x3Au, t1 - 1u);
		if (t1 == 1u)
		{
			d0 = mem_read8(a5);
			d0 = d0 & 0xFu;
			if ((mem_read8(a5) & 0x80u) == 0u)
			{
				if ((mem_read8(a5) & 0x40u) != 0u)
					a5 = mem_read32(a5 + 2u);
				if ((mem_read8(a5) & 0x10u) != 0u)
					func_013EB6(a4, a5, &d2, &d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a6, &carry, &extend);
				else
					func_013DB4(a4, a5, &d2, &d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a6, &carry, &extend);
				if (carry == 0u)
					d0 = 0u;
				a5 += 8u;
				io_write8(a4 + 0x3Au, mem_read8(a5 + 1u));
				io_write32(a4 + 0x44u, a5);
			}
		}
		else
			d0 = 0u;
	}
	else
		d0 = 0xFu;
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a5 = a5;
	*p_extend = extend;
}

void func_013DB4(uint32_t a4, uint32_t a5, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a6, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d2 = 0;
	uint32_t a3 = 0, a6 = 0, d7_2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t35 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0;

	d7 = IN_PAGE(d7, mem_read8(a5 + 2u));
	d7 = LINKED(d7, d7 & 0xFu);
	d7 = LINKED(d7, (uint16_t)(d7 << 3));
	a3 = rom_013FB8[(uint16_t)d7 / 4u] - 0x80u;
	stack = object_slots[(uint16_t)d7 / 4u] - 0x80u;
	a6 = 0x15128u;
	d2 = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(a5 + 3u));
	d7 = LINKED(d7, d2);
	for (;;)
	{
		if ((mem_read8(a3 + 2u) & 1u) != 0u)
		{
			d7 = LINKED(d7, d2);
			a3 -= 0x80u;
			if (stack < a3)
				continue;
			extend = 0u;
			carry = 0u;
			break;
		}
		t1 = d7;
		d7 = IN_PAGE(d7, (uint8_t)(t1 - 1u));
		if (t1 != 1u)
		{
			a3 -= 0x80u;
			if (stack < a3)
				continue;
			extend = 0u;
			carry = 0u;
			break;
		}
		*p_a2 = a3;
		d3 = (uint16_t)d2;
		d6 = 0u;
		d5 = 0u;
		d4 = 0u;
		do
		{
			d7 = d4;
			t2 = a3 + 0x80u - 4u;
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
			mem_write16(t6 + 2u, d7);
			mem_write16(t6, d7 >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, d6);
			mem_write16(t7, d6 >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, d5);
			mem_write16(t8, d5 >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, d4);
			mem_write16(t9, d4 >> 16);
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
			mem_write16(t14 + 2u, d7);
			mem_write16(t14, d7 >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, d6);
			mem_write16(t15, d6 >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, d5);
			mem_write16(t16, d5 >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, d4);
			mem_write16(t17, d4 >> 16);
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
			mem_write16(t22 + 2u, d7);
			mem_write16(t22, d7 >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, d6);
			mem_write16(t23, d6 >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, d5);
			mem_write16(t24, d5 >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, d4);
			mem_write16(t25, d4 >> 16);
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
			mem_write16(t30 + 2u, d7);
			mem_write16(t30, d7 >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, d6);
			mem_write16(t31, d6 >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, d5);
			mem_write16(t32, d5 >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, d4);
			mem_write16(t33, d4 >> 16);
			a6 = t33;
			mem_write8(a3 + 2u, 1u);
			mem_write8(a3 + 0x20u, mem_read8(a5 + 3u));
			mem_write16(a3 + 0x22u, mem_read16(a5 + 4u));
			mem_write8(a3 + 0x21u, (uint8_t)d2);
			if (d3 == d2)
			{
				d7_2 = mem_read8(a5 + 6u);
				d7_2 = (uint16_t)(int8_t)d7_2;
				mem_write32(a3 + 0x50u, ((d7_2 << 16) | (d7_2 >> 16)) + io_read32(a4 + 0x50u));
				d7 = mem_read8(a5 + 7u);
				d7 = (uint16_t)(int8_t)d7;
				d7 = ((d7 << 16) | (d7 >> 16)) + io_read32(a4 + 0x54u);
				mem_write32(a3 + 0x54u, d7);
				a6 = unk_105CA0_ADDRESS;
				d7 = IN_PAGE(d7, mem_read8(a5 + 2u));
				d7 = LINKED(d7, d7 & 0xF0u);
				d7 = (d7 & ~0xFFu) | ((uint8_t)d7 >> 4);
				mem_write8(a3 + 0x2Cu, d7);
				if (unk_105CA0((uint16_t)d7) != 0xFFu)
				{
					t34 = a6 + (uint16_t)d7;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
			}
			t35 = (uint8_t)d3;
			d3 = (uint8_t)(t35 - 1u);
			a3 += 0x80u;
		} while (t35 != 1u);
		extend = 0u;
		carry = 1u;
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a3 = a3;
	*p_a6 = a6;
	*p_carry = carry;
	*p_extend = extend;
}

void func_013EB6(uint32_t a4, uint32_t a5, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a6, uint32_t *p_carry, uint32_t *p_extend)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t d2 = 0;
	uint32_t a3 = 0, a6 = 0, d7_2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t35 = 0;
	uint32_t t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0;

	d7 = IN_PAGE(d7, mem_read8(a5 + 2u));
	d7 = LINKED(d7, d7 & 0xFu);
	d7 = LINKED(d7, (uint16_t)(d7 << 3));
	a3 = object_slots[(uint16_t)d7 / 4u];
	stack = rom_013FB8[(uint16_t)d7 / 4u];
	a6 = 0x15128u;
	d2 = DATA8(0x15128u + (int16_t)(int8_t)mem_read8(a5 + 3u));
	d7 = LINKED(d7, d2);
	for (;;)
	{
		if ((mem_read8(a3 + 2u) & 1u) != 0u)
		{
			d7 = LINKED(d7, d2);
			a3 += 0x80u;
			if (a3 < stack)
				continue;
			extend = 0u;
			carry = 0u;
			break;
		}
		t1 = d7;
		d7 = IN_PAGE(d7, (uint8_t)(t1 - 1u));
		if (t1 != 1u)
		{
			a3 += 0x80u;
			if (a3 < stack)
				continue;
			extend = 0u;
			carry = 0u;
			break;
		}
		count = (uint16_t)(d2 - 1u);
		d6 = 0u;
		d5 = 0u;
		d4 = 0u;
		do
		{
			d7 = d4;
			t2 = a3 + 0x80u - 4u;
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
			mem_write16(t6 + 2u, d7);
			mem_write16(t6, d7 >> 16);
			t7 = t6 - 4u;
			mem_write16(t7 + 2u, d6);
			mem_write16(t7, d6 >> 16);
			t8 = t7 - 4u;
			mem_write16(t8 + 2u, d5);
			mem_write16(t8, d5 >> 16);
			t9 = t8 - 4u;
			mem_write16(t9 + 2u, d4);
			mem_write16(t9, d4 >> 16);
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
			mem_write16(t14 + 2u, d7);
			mem_write16(t14, d7 >> 16);
			t15 = t14 - 4u;
			mem_write16(t15 + 2u, d6);
			mem_write16(t15, d6 >> 16);
			t16 = t15 - 4u;
			mem_write16(t16 + 2u, d5);
			mem_write16(t16, d5 >> 16);
			t17 = t16 - 4u;
			mem_write16(t17 + 2u, d4);
			mem_write16(t17, d4 >> 16);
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
			mem_write16(t22 + 2u, d7);
			mem_write16(t22, d7 >> 16);
			t23 = t22 - 4u;
			mem_write16(t23 + 2u, d6);
			mem_write16(t23, d6 >> 16);
			t24 = t23 - 4u;
			mem_write16(t24 + 2u, d5);
			mem_write16(t24, d5 >> 16);
			t25 = t24 - 4u;
			mem_write16(t25 + 2u, d4);
			mem_write16(t25, d4 >> 16);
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
			mem_write16(t30 + 2u, d7);
			mem_write16(t30, d7 >> 16);
			t31 = t30 - 4u;
			mem_write16(t31 + 2u, d6);
			mem_write16(t31, d6 >> 16);
			t32 = t31 - 4u;
			mem_write16(t32 + 2u, d5);
			mem_write16(t32, d5 >> 16);
			t33 = t32 - 4u;
			mem_write16(t33 + 2u, d4);
			mem_write16(t33, d4 >> 16);
			a6 = t33;
			mem_write8(a3 + 2u, 1u);
			mem_write8(a3 + 0x20u, mem_read8(a5 + 3u));
			mem_write16(a3 + 0x22u, mem_read16(a5 + 4u));
			mem_write8(a3 + 0x21u, (uint8_t)d2);
			if ((uint8_t)count == 0u)
			{
				d7_2 = mem_read8(a5 + 6u);
				d7_2 = (uint16_t)(int8_t)d7_2;
				mem_write32(a3 + 0x50u, ((d7_2 << 16) | (d7_2 >> 16)) + io_read32(a4 + 0x50u));
				d7 = mem_read8(a5 + 7u);
				d7 = (uint16_t)(int8_t)d7;
				d7 = ((d7 << 16) | (d7 >> 16)) + io_read32(a4 + 0x54u);
				mem_write32(a3 + 0x54u, d7);
				a6 = unk_105CA0_ADDRESS;
				d7 = IN_PAGE(d7, mem_read8(a5 + 2u));
				d7 = LINKED(d7, d7 & 0xF0u);
				d7 = (d7 & ~0xFFu) | ((uint8_t)d7 >> 4);
				mem_write8(a3 + 0x2Cu, d7);
				if (unk_105CA0((uint16_t)d7) != 0xFFu)
				{
					t34 = a6 + (uint16_t)d7;
					mem_write8(t34, mem_read8(t34) + 1u);
				}
			}
			t35 = count - 1u;
			count = t35;
			a3 -= 0x80u;
		} while (t35 != 0xFFFFu);
		*p_a2 = a3 + 0x80u;
		extend = 0u;
		carry = 1u;
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
	*p_d7 = d7;
	*p_a3 = a3;
	*p_a6 = a6;
	*p_carry = carry;
	*p_extend = extend;
}

void func_013FDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint8_t d7 = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & ~2u);
	if (unk_104317 == 0u || (io_read8(a0 + 0x61u) & 0x20u) != 0u || io_read16(a0 + 0xAu) == 0xFFFFu || (io_read8(a0 + 0x60u) & 0x40u) == 0u)
	{
		if ((io_read8(a0 + 0x60u) & 1u) == 0u)
			func_014180(a0, &d0, p_d1, p_d2, &d6);
		else if (io_read16(a0 + 0xAu) == 0xFFFFu)
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & ~1u);
			if ((io_read8(a0 + 0x60u) & 0x40u) != 0u)
			{
				d7 = 0x4Fu;
				func_00B18C(d7, 0u);
			}
		}
		else
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & ~1u);
			if ((io_read8(a0 + 0x61u) & 0x40u) != 0u)
			{
				if (unk_1041A1 >= 4u)
				{
					d6 = (d6 & ~0xFFFFu) | 0xAu;
					func_014108((uint16_t)d6, a0);
					t1 = io_read16(a0 + 0xAu);
					io_write16(a0 + 0xAu, t1 - d6);
					if (t1 <= (uint16_t)d6)
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
						io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
						io_write8(a0 + 0x31u, 0xFFu);
						func_014180(a0, &d0, p_d1, p_d2, &d6);
						func_0145BA(0u, a0);
					}
					else
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 2u);
						if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
						{
							d7 = 0x52u;
							func_00B18C(d7, 0u);
						}
						a4 = a0;
						func_0145EE(a4);
						if ((io_read8(a0 + 0x61u) & 0x10u) == 0u)
						{
							d0 = func_014142(a0);
							io_write8(a0 + 0x2Fu, 2u);
						}
					}
				}
				else if (unk_1041A1 >= 3u)
				{
					d6 = (d6 & ~0xFFFFu) | 0xBu;
					func_014108((uint16_t)d6, a0);
					t2 = io_read16(a0 + 0xAu);
					io_write16(a0 + 0xAu, t2 - d6);
					if (t2 <= (uint16_t)d6)
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
						io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
						io_write8(a0 + 0x31u, 0xFFu);
						func_014180(a0, &d0, p_d1, p_d2, &d6);
						func_0145BA(0u, a0);
					}
					else
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 2u);
						if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
						{
							d7 = 0x52u;
							func_00B18C(d7, 0u);
						}
						a4 = a0;
						func_0145EE(a4);
						if ((io_read8(a0 + 0x61u) & 0x10u) == 0u)
						{
							d0 = func_014142(a0);
							io_write8(a0 + 0x2Fu, 2u);
						}
					}
				}
				else if (unk_1041A1 >= 2u)
				{
					d6 = (d6 & ~0xFFFFu) | 0xCu;
					func_014108((uint16_t)d6, a0);
					t3 = io_read16(a0 + 0xAu);
					io_write16(a0 + 0xAu, t3 - d6);
					if (t3 <= (uint16_t)d6)
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
						io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
						io_write8(a0 + 0x31u, 0xFFu);
						func_014180(a0, &d0, p_d1, p_d2, &d6);
						func_0145BA(0u, a0);
					}
					else
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 2u);
						if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
						{
							d7 = 0x52u;
							func_00B18C(d7, 0u);
						}
						a4 = a0;
						func_0145EE(a4);
						if ((io_read8(a0 + 0x61u) & 0x10u) == 0u)
						{
							d0 = func_014142(a0);
							io_write8(a0 + 0x2Fu, 2u);
						}
					}
				}
				else
				{
					d6 = (d6 & ~0xFFFFu) | 0x10u;
					func_014108((uint16_t)d6, a0);
					t4 = io_read16(a0 + 0xAu);
					io_write16(a0 + 0xAu, t4 - d6);
					if (t4 <= (uint16_t)d6)
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
						io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
						io_write8(a0 + 0x31u, 0xFFu);
						func_014180(a0, &d0, p_d1, p_d2, &d6);
						func_0145BA(0u, a0);
					}
					else
					{
						io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 2u);
						if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
						{
							d7 = 0x52u;
							func_00B18C(d7, 0u);
						}
						a4 = a0;
						func_0145EE(a4);
						if ((io_read8(a0 + 0x61u) & 0x10u) == 0u)
						{
							d0 = func_014142(a0);
							io_write8(a0 + 0x2Fu, 2u);
						}
					}
				}
			}
			else
			{
				t5 = io_read16(a0 + 0xAu);
				io_write16(a0 + 0xAu, t5 - 2u);
				if (t5 <= 2u)
				{
					io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
					io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
					io_write8(a0 + 0x31u, 0xFFu);
					func_014180(a0, &d0, p_d1, p_d2, &d6);
					func_0145BA(0u, a0);
				}
				else
				{
					io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 2u);
					if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
					{
						d7 = 0x52u;
						func_00B18C(d7, 0u);
					}
					a4 = a0;
					func_0145EE(a4);
					if ((io_read8(a0 + 0x61u) & 0x10u) == 0u)
					{
						d0 = func_014142(a0);
						io_write8(a0 + 0x2Fu, 2u);
					}
				}
			}
		}
	}
	else
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Eu);
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 8u);
		io_write8(a0 + 0x31u, 0xFFu);
		func_014180(a0, &d0, p_d1, p_d2, &d6);
	}
	*p_d0 = d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_014108(uint16_t d6, uint32_t a0)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;
	uint32_t t2 = 0;

	if ((io_read8(a0 + 0x61u) & 0x80u) != 0u)
	{
		t1 = io_read8(a0 + 0x61u) & 0xFu;
		d7 = t1;
		if (t1 != 0u)
		{
			t2 = unk_10585A_ADDRESS + (uint16_t)((uint32_t)data_014132[d7] << 1);
			mem_write16(t2, mem_read16(t2) + d6);
		}
	}
}

uint32_t func_014142(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	a4 = a0;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	do
	{
		if ((io_read8(a4 + 0x61u) & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u)
		{
			d7 = io_read8(a4 + 0x19u);
			if (io_read8(a0 + 0x2Fu) == 0u)
				io_write8(a4 + 0xEu, d7);
			io_write8(a4 + 0x19u, (d7 & 0xE0u) | 0x1Du);
		}
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_014180(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6)
{
	uint32_t count = *p_count;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if (io_read8(a0 + 0x2Fu) == 0u)
		return;
	t1 = io_read8(a0 + 0x2Fu);
	io_write8(a0 + 0x2Fu, t1 - 1u);
	if (t1 != 1u)
		return;
	a4 = a0;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	func_0141BE(a0, p_d1, p_d2, &d6);
	do
	{
		if ((io_read8(a4 + 0x61u) & 0x10u) == 0u && (io_read8(a4 + 3u) & 0x80u) == 0u)
		{
			io_write8(a4 + 0x19u, io_read8(a4 + 0xEu));
			func_0141FE((uint8_t)*p_d1, a4);
		}
		t2 = count - 1u;
		count = t2;
		a4 += 0x80u;
	} while (t2 != 0xFFFFu);
	*p_count = count;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0141BE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = 0;
	uint16_t t1 = 0;

	*p_d1 = 0u;
	if (io_read16(a0 + 0x62u) != 0u && (int8_t)io_read8(a0 + 0x31u) >= 0)
	{
		*p_d2 = 0u;
		d7 = (uint32_t)io_read16(a0 + 0xAu) << 3;
		t1 = io_read16(a0 + 0x62u);
		d7 = t1 == 0u ? d7 : m68k_divu(d7, t1);
		if (t1 == 0u)
			func_001ED4();
		io_write8(a0 + 0x2Fu, 1u);
		d6 = (d6 & ~0xFFFFu) | TABLE16(data_014214, (uint32_t)(int16_t)(d7 << 1));
		if ((d6 & shl32(1u, (int)((uint8_t)unk_104176 & 0xFu))) != 0u)
			*p_d1 = 1u;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0141FE(uint8_t d1, uint32_t a4)
{
	if (d1 != 0u)
		io_write8(a4 + 0x19u, (io_read8(a4 + 0x19u) & 0xE0u) | 0x1Eu);
}

void func_014226(uint32_t a4)
{
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & ~2u);
	if (unk_104317 != 0u && (io_read8(a4 + 0x61u) & 0x20u) == 0u && io_read16(a4 + 0xAu) != 0xFFFFu && (io_read8(a4 + 0x60u) & 0x40u) != 0u)
	{
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & 0x3Eu);
		io_write8(a4 + 0x31u, 0xFFu);
		func_014308(a4);
		return;
	}
	if ((io_read8(a4 + 0x60u) & 1u) == 0u)
	{
		func_014308(a4);
		return;
	}
	if (io_read16(a4 + 0xAu) == 0xFFFFu)
	{
		io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & ~1u);
		io_write8(a4 + 0x61u, io_read8(a4 + 0x61u) & ~0xFu);
		if ((io_read8(a4 + 0x60u) & 0x40u) == 0u)
			return;
		d7 = 0x4Fu;
		func_00B18C(d7, 0u);
		return;
	}
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & ~1u);
	t1 = io_read16(a4 + 0xAu);
	io_write16(a4 + 0xAu, t1 - 2u);
	if (t1 <= 2u)
	{
		func_0142B2(a4);
		return;
	}
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) | 2u);
	func_014288(a4);
}

void unreached_014282(uint32_t a4)
{
	uint16_t t1 = 0;

	t1 = mem_read16(a4 + 0xAu);
	mem_write16(a4 + 0xAu, t1 - 3u);
	if (t1 <= 3u)
	{
		func_0142B2(a4);
		return;
	}
	func_014288(a4);
}

void func_014288(uint32_t a4)
{
	uint8_t d7 = 0;

	if ((io_read8(a4 + 0x61u) & 0x80u) != 0u)
	{
		d7 = 0x52u;
		func_00B18C(d7, 0u);
	}
	func_0145EE(a4);
	if ((io_read8(a4 + 0x61u) & 0x10u) == 0u)
	{
		func_0142EC(a4);
		io_write8(a4 + 0x2Fu, 2u);
	}
}

void func_0142B2(uint32_t a4)
{
	uint16_t d7 = 0;
	uint16_t stack = 0;

	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & 0x3Fu);
	io_write8(a4 + 2u, io_read8(a4 + 2u) | 8u);
	io_write8(a4 + 0x31u, 0xFFu);
	func_014308(a4);
	d7 = 0x402u;
	stack = d7;
	d7 = (uint16_t)(((io_read8(a4 + 0x61u) & 0xFu) << 4) | stack);
	func_002666(d7);
}

void func_0142EC(uint32_t a4)
{
	uint8_t d7 = 0;

	d7 = io_read8(a4 + 0x19u);
	if (io_read8(a4 + 0x2Fu) == 0u)
		io_write8(a4 + 0xEu, d7);
	io_write8(a4 + 0x19u, (d7 & 0xE0u) | 0x1Du);
}

void func_014308(uint32_t a4)
{
	uint8_t t1 = 0;

	if (io_read8(a4 + 0x2Fu) != 0u)
	{
		t1 = io_read8(a4 + 0x2Fu);
		io_write8(a4 + 0x2Fu, t1 - 1u);
		if (t1 == 1u)
			io_write8(a4 + 0x19u, io_read8(a4 + 0xEu));
	}
}

uint32_t func_01431C(uint32_t a0)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0, t2 = 0;

	io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + io_read16(a0 + 0x7Au));
	t1 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a0 + 0x78u) << 8);
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + io_read16(a0 + 0x7Eu));
	d7 = (uint32_t)(int16_t)io_read16(a0 + 0x7Cu) << 8;
	t2 = io_read32(a0 + 0x54u) + d7;
	io_write16(a0 + 0x56u, t2);
	io_write16(a0 + 0x54u, t2 >> 16);
	return d7;
}

uint32_t func_014346(uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 2u) & 0x10u) == 0u)
		return d7;
	if ((io_read8(a0 + 2u) & 0x20u) != 0u)
	{
		d7 = (d7 & ~0xFFFFu) | unk_104116;
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
		d7 = (d7 & ~0xFFFFu) | unk_104114;
		d7 = (d7 & ~0xFFFFu) | (uint16_t)(0u - d7);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d7);
		return d7;
	}
	d7 = (d7 & ~0xFFFFu) | unk_104112;
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	d7 = (d7 & ~0xFFFFu) | unk_104110;
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(0u - d7);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d7);
	return d7;
}

void func_014386(uint32_t *p_count, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a0 = *p_a0;
	uint32_t a0_2 = 0, a4 = 0, a6 = 0, count = 0;
	uint16_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	a4 = a0;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	if (io_read8(a0 + 2u) != 0u)
	{
		do
		{
			d7 = LINKED(d7, io_read16(a0 + 0x50u));
			d7 = LINKED(d7, (uint16_t)(d7 + io_read16(a4 + 0x68u)));
			io_write16(a4 + 0x3Cu, d7);
			d7 = LINKED(d7, io_read16(a0 + 0x54u));
			d7 = LINKED(d7, (uint16_t)(d7 + io_read16(a4 + 0x6Au)));
			io_write16(a4 + 0x3Eu, d7);
			if ((io_read8(a4 + 2u) & 0x40u) != 0u)
			{
				d7 = LINKED(d7, io_read16(a0 + 0x50u));
				d7 = LINKED(d7, (uint16_t)(d7 + io_read16(a4 + 0x58u)));
				d7 = LINKED(d7, (uint16_t)(d7 + (int8_t)io_read8(a4 + 0x5Cu)));
				io_write16(a4 + 0xCu, d7);
				d7 = LINKED(d7, io_read16(a0 + 0x54u));
				d7 = LINKED(d7, (uint16_t)(d7 + io_read16(a4 + 0x5Au)));
				d6 = (uint16_t)(int8_t)io_read8(a4 + 0x5Du);
				d7 = LINKED(d7, (uint16_t)(d7 + d6));
				io_write16(a4 + 8u, d7);
			}
			io_write8(a4, io_read8(a4) & 0x7Fu);
			if ((io_read8(a4 + 2u) & 0x80u) != 0u && ((io_read8(a4 + 3u) & 0x80u) == 0u || (unk_104176 & 1u) == 0u))
				io_write8(a4, io_read8(a4) | 0x80u);
			t1 = count - 1u;
			count = t1;
			a4 += 0x80u;
		} while (t1 != 0xFFFFu);
		a0_2 = a4;
	}
	else
	{
		a6 = unk_105CA0_ADDRESS;
		d7 = io_read8(a0 + 0x2Cu);
		if (d7 <= 7u && unk_105CA0(d7) != 0u)
		{
			t2 = a6 + d7;
			mem_write8(t2, mem_read8(t2) - 1u);
		}
		do
		{
			io_write16(a4 + 2u, 0u);
			io_write16(a4 + 0x60u, 0u);
			io_write16(a4, 0u);
			io_write8(a4 + 7u, 0u);
			io_write8(a4 + 6u, 0u);
			t3 = count - 1u;
			count = t3;
			a4 += 0x80u;
		} while (t3 != 0xFFFFu);
		a0_2 = a4;
	}
	*p_count = count;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = d7;
	*p_a0 = a0_2;
}

void func_01444C(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = box_014486_ADDRESS;
	func_014452(a0, a6);
}

void func_014452(uint32_t a0, uint32_t a6)
{
	uint16_t d7 = 0;

	d7 = io_read16(a0 + 0x50u);
	if ((int16_t)mem_read16(a6) <= (int16_t)d7 && (int16_t)d7 < (int16_t)mem_read16(a6 + 2u))
	{
		d7 = io_read16(a0 + 0x54u);
		if ((int16_t)d7 < (int16_t)mem_read16(a6 + 4u) || (int16_t)mem_read16(a6 + 6u) <= (int16_t)d7)
		{
			io_write16(a0 + 2u, 0u);
			io_write16(a0 + 0x60u, 0u);
			io_write8(a0, 0u);
			io_write8(a0 + 7u, 0u);
			io_write8(a0 + 6u, 0u);
		}
		return;
	}
	io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x60u, 0u);
	io_write8(a0, 0u);
	io_write8(a0 + 7u, 0u);
	io_write8(a0 + 6u, 0u);
}

void func_0144D6(uint32_t a4, uint32_t *p_d4, uint32_t *p_d7)
{
	uint8_t d4 = 0, d5 = 0, d6 = 0, d7 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(a4 + 0x26u);
	d5 = io_read8(a4 + 0x27u);
	if (d4 != d5)
	{
		d6 = io_read8(a4 + 0x29u);
		t1 = d5 - d4;
		d7 = t1;
		if ((int8_t)t1 < 0)
		{
			d7 = (uint8_t)(0u - d7);
			d6 = (uint8_t)(0u - d6);
		}
		if (io_read8(a4 + 0x29u) <= d7)
			d4 += d6;
		else
			d4 = (uint8_t)d5;
	}
	d7 = (uint8_t)d4;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_d7 = (*p_d7 & 0xFFFFFF00u) | d7;
}

void unreached_014500(uint32_t a4)
{
	uint8_t d4 = 0, d5 = 0, d7 = 0;
	uint8_t t1 = 0;

	d4 = mem_read8(a4 + 0x26u);
	d5 = mem_read8(a4 + 0x27u);
	if (d4 == d5)
		return;
	t1 = d5 - d4;
	d7 = t1;
	if ((int8_t)t1 < 0)
		d7 = (uint8_t)(0u - d7);
}

uint32_t func_014526(uint32_t d7)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7_2 = 0;
	uint16_t t1 = 0;

	if (unk_10418C == 0u)
	{
		d7_2 = (uint8_t)(unk_104192 >> 8u);
		carry = (uint16_t)(d7_2 + 0x5555u) < d7_2;
		extend = carry;
		d7_2 = (uint16_t)(d7_2 + 0x5555u);
		d7_2 = m68k_shift(M68K_ROR, d7_2, d7_2 & 0x3Fu, extend, 16);
		unk_104192 ^= d7_2;
		return d7_2;
	}
	d7 = (d7 & ~0xFFu) | unk_104194;
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + unk_104176);
	t1 = unk_104190;
	carry = (uint16_t)(d7 + t1) < (uint16_t)d7;
	extend = carry;
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + t1);
	d7 = (d7 & ~0xFFFFu) | m68k_shift(M68K_ROR, (uint16_t)d7, d7 & 0x3Fu, extend, 16);
	unk_104190 = d7;
	return d7;
}

void unreached_014560(uint32_t a0, uint32_t a6)
{
	uint32_t a4 = 0;

	a4 = func_01456E(a0, a6);
	mem_write16(a4 + 0x62u, mem_read16(a4 + 0xAu));
}

uint32_t func_01456E(uint32_t a0, uint32_t a6)
{
	uint16_t d5 = 0, d6 = 0, d7 = 0;
	uint32_t a4 = 0;
	uint8_t t1 = 0;

	a4 = a0;
	d7 = 0u;
	if (unk_104170 == 3u)
		d7 += 2u;
	d6 = mem_read16(a6 + d7);
	d5 = 0u;
	t1 = unk_104316;
	d7 = t1;
	a6 += 4u;
	if (t1 != 0u)
		d5 = mem_read16(a6 + (uint16_t)((uint32_t)(uint8_t)(d7 - 1u) << 1));
	mem_write16(a4 + 0xAu, d6 + d5);
	return a4;
}

void unreached_0145a2(uint8_t d0, uint16_t d1, uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		mem_write8(a6 + (int16_t)d1, d0);
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

uint32_t func_0145BA(uint32_t d7, uint32_t a0)
{
	uint32_t a4 = 0;
	uint16_t stack = 0;

	a4 = a0;
	d7 = IN_PAGE(d7, io_read8(a4 + 0x20u));
	d7 = LINKED(d7, (uint16_t)(int8_t)d7);
	d7 = (d7 & ~0xFFu) | DATA8(0x15228u + (int16_t)d7);
	d7 = LINKED(d7, d7 & 0xFu);
	d7 = LINKED(d7, (uint16_t)(d7 | 0x400u));
	stack = d7;
	d7 = IN_PAGE(d7, io_read8(a4 + 0x61u));
	d7 = LINKED(d7, d7 & 0xFu);
	d7 = LINKED(d7, (uint16_t)(d7 << 4));
	d7 = LINKED(d7, (uint16_t)(d7 | stack));
	func_002666((uint16_t)d7);
	return d7;
}

void func_0145EE(uint32_t a4)
{
	uint16_t d7 = 0;
	uint16_t stack = 0;

	d7 = 0x401u;
	stack = d7;
	d7 = (uint16_t)(((io_read8(a4 + 0x61u) & 0xFu) << 4) | stack);
	func_002666(d7);
}

void func_0145F4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;

	*p_a4 = a0;
	func_0145F6(a0, *p_a4, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_0145F6(uint32_t a0, uint32_t a4, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;

	func_014604(a0, p_d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7);
	io_write8(a4 + 0x12u, *p_d0);
	io_write16(a4 + 0x5Eu, *p_d3);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_014604(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t zero = 0;
	uint32_t a6 = 0;

	*p_d0 = 0u;
	*p_d3 = 0xFFFFFFFFu;
	d4 = (d4 & ~0xFFu) | 1u;
	a6 = SPRITE_RAM + 0x1C80u;
	func_014668(a0, a6, &d4, &d5, &d6, &d7, &zero);
	if (zero == 0u)
		func_01465E((uint16_t)d4, (uint16_t)d5, (uint16_t)d6, (uint16_t)d7, p_d0, &d1, &d2, p_d3);
	d4 = (d4 & ~0xFFu) | 2u;
	a6 = SPRITE_RAM + 0x1F80u;
	func_014668(a0, a6, &d4, &d5, &d6, &d7, &zero);
	if (zero == 0u)
		func_01465A((uint16_t)d4, (uint16_t)d5, (uint16_t)d6, (uint16_t)d7, p_d0, &d1, &d2, p_d3);
	d4 = (d4 & ~0xFFu) | 3u;
	a6 = SPRITE_RAM + 0x2280u;
	func_014668(a0, a6, &d4, &d5, &d6, &d7, &zero);
	if (zero == 0u)
		func_01465A((uint16_t)d4, (uint16_t)d5, (uint16_t)d6, (uint16_t)d7, p_d0, &d1, &d2, p_d3);
	d4 = (d4 & ~0xFFu) | 4u;
	a6 = SPRITE_RAM + 0x2580u;
	func_014668(a0, a6, &d4, &d5, &d6, &d7, &zero);
	if (zero == 0u)
		func_01465A((uint16_t)d4, (uint16_t)d5, (uint16_t)d6, (uint16_t)d7, p_d0, &d1, &d2, p_d3);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_01465A(uint16_t d4, uint16_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	if ((uint16_t)d7 <= (uint16_t)d3)
		func_01465E(d4, d5, d6, d7, &d0, &d1, &d2, &d3);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_01465E(uint16_t d4, uint16_t d5, uint16_t d6, uint16_t d7, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3)
{
	uint16_t d0 = 0, d1 = 0, d2 = 0, d3 = 0;

	d0 = (uint16_t)d4;
	d1 = (uint16_t)d5;
	d2 = (uint16_t)d6;
	d3 = (uint16_t)d7;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
}

void func_014668(uint32_t a0, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_zero)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t zero = *p_zero;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	d7 = (uint16_t)((d7 & ~0xFFu) | io_read8(a6 + 0x60u));
	t1 = d7 & 0xC0u;
	d7 = (uint16_t)((d7 & ~0xFFu) | t1);
	if (t1 != 0u)
	{
		t2 = io_read16(a0 + 0x3Cu);
		t3 = io_read16(a6 + 0x3Cu);
		d5 = (uint16_t)(t3 - t2);
		if (t3 < t2)
			d5 = (uint16_t)(0u - d5);
		t4 = io_read16(a0 + 0x3Eu);
		t5 = io_read16(a6 + 0x3Eu);
		d6 = (uint16_t)(t5 - t4);
		if (t5 < t4)
			d6 = (uint16_t)(0u - d6);
		d7 = (uint16_t)(d5 + d6);
		zero = (uint8_t)*p_d4 == 0u;
	}
	else
	{
		zero = 0u == 0u;
		*p_d4 = 0u;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_zero = zero;
}

void func_014696(uint32_t a4, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_zero)
{
	uint32_t zero = *p_zero;
	uint32_t a6 = 0;

	a6 = TABLE32(ram_addresses_0146ac, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a4 + 0x12u) << 2));
	zero = a6 == 0u;
	*p_d7 = a6;
	*p_a6 = a6;
	*p_zero = zero;
}

uint32_t func_0146C0(void)
{
	uint32_t a6 = 0, d7 = 0;

	d7 = 0u;
	a6 = SPRITE_RAM + 0x1C80u;
	if ((io_read8(SPRITES_181CE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 1u;
	a6 = SPRITE_RAM + 0x1F80u;
	if ((io_read8(SPRITES_181FE0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 2u;
	a6 = SPRITE_RAM + 0x2280u;
	if ((io_read8(SPRITES_1822E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 4u;
	a6 = SPRITE_RAM + 0x2580u;
	if ((io_read8(SPRITES_1825E0) & 0x40u) != 0u && (io_read8(a6 + 3u) & 0x10u) != 0u)
		d7 |= 8u;
	return d7;
}

void func_01472C(uint16_t d7, uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		mem_write8(a6 + d7, mem_read8(a0 + d7));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void unreached_014746(uint16_t d7, uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(mem_read8(a0 + 0x21u) - 1u);
	a6 = a0;
	do
	{
		mem_write16(a6 + (int16_t)d7, mem_read16(a0 + (int16_t)d7));
		t1 = count - 1u;
		count = t1;
		a6 += 0x80u;
	} while (t1 != 0xFFFFu);
}

void unreached_014760(uint32_t a0, uint32_t a6)
{
	uint32_t a4 = 0;

	a4 = a0;
	func_014762(a0, a4, a6);
}

void func_014762(uint32_t a0, uint32_t a4, uint32_t a6)
{
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	d6 = (uint16_t)(mem_read16(a6 + 0x3Cu) - io_read16(a0 + 0x3Cu));
	d7 = (uint16_t)(mem_read16(a6 + 0x3Eu) - io_read16(a0 + 0x3Eu));
	func_014798(&ignored, &d6, &d7);
	io_write8(a4 + 0x27u, d7);
}

void unreached_01477c(uint32_t a0, uint32_t a6)
{
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	a4 = a0;
	func_01477E(a0, a4, a6, &ignored, &ignored_2, &ignored_3);
}

void func_01477E(uint32_t a0, uint32_t a4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d5 = 0, d6 = 0, d7 = 0;

	d6 = (uint16_t)(mem_read16(a6 + 0x3Cu) - io_read16(a0 + 0x3Cu));
	d7 = (uint16_t)(mem_read16(a6 + 0x3Eu) - io_read16(a0 + 0x3Eu));
	func_014798(&d5, &d6, &d7);
	io_write8(a4 + 0x28u, d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_014798(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t d5 = 0;

	d6 = (uint16_t)((int16_t)d6 >> 1);
	d7 = (uint16_t)((int16_t)d7 >> 1);
	if ((int16_t)d6 < 0)
	{
		if ((int16_t)d7 < 0)
		{
			d6 = (uint16_t)(0u - d6);
			d7 = (uint16_t)(0u - d7);
			func_0147D0(&d5, &d6, &d7);
			d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0x80u);
		}
		else
		{
			d6 = (uint16_t)(0u - d6);
			func_0147D0(&d5, &d6, &d7);
			d7 = (d7 & ~0xFFu) | (uint8_t)(0u - d7);
		}
	}
	else if ((int16_t)d7 < 0)
	{
		d7 = (uint16_t)(0u - d7);
		func_0147D0(&d5, &d6, &d7);
		d7 = (d7 & ~0xFFu) | (uint8_t)(0u - d7);
		d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0x80u);
	}
	else
		func_0147D0(&d5, &d6, &d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_0147D0(uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d7 = (uint16_t)*p_d7;
	uint16_t d5 = 0, d7_2 = 0;
	uint16_t t1 = 0;

	d5 = d7 | d6;
	for (;;)
	{
		t1 = d5 & 0xF0u;
		d5 = t1;
		if (t1 == 0u)
			break;
		d5 = d5 >> 1;
		d6 = d6 >> 1;
		d7 = d7 >> 1;
	}
	d6 = (uint16_t)((uint32_t)d6 << 4);
	d7_2 = angle_table[(d7 + d6) & 0xFFu];
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7_2;
}

void func_0148FA(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t a4 = 0, d4 = 0;

	a4 = a0;
	d4 = io_read8(a4 + 0x26u);
	d5 = io_read16(a4 + 0x76u);
	func_014904(d5, a4, &d4, p_d6);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_014904(uint16_t d5, uint32_t a4, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint32_t d7 = 0, ignored = 0;

	func_014912(d5, &d4, p_d6, &d7, &ignored);
	io_write16(a4 + 0x78u, *p_d6);
	io_write16(a4 + 0x7Cu, d7);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
}

void func_014912(uint16_t d5, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6)
{
	uint16_t d4 = (uint16_t)*p_d4;
	uint32_t a6 = 0, d6 = 0;

	d4 = (uint16_t)((d4 & 0xFFu) << 2);
	a6 = direction_vectors_ADDRESS + d4;
	d6 = DATA16(a6);
	a6 += 2u;
	d6 = (int32_t)((uint32_t)(int16_t)d6 * (int16_t)d5) >> 8;
	*p_d7 = (int32_t)((uint32_t)(int16_t)(0u - DATA16(a6)) * (int16_t)d5) >> 8;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d6 = d6;
	*p_a6 = a6;
}

void unreached_014930(uint32_t a0)
{
	mem_write16(a0 + 0x22u, 0u);
	mem_write16(a0 + 0x76u, 0u);
	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write16(a0 + 0x7Eu, 0u);
	mem_write16(a0 + 0x7Cu, 0u);
}

void unreached_014d42(uint32_t a0)
{
	uint8_t d3 = 0, d4 = 0;
	uint32_t a4 = 0, d0 = 0, d1 = 0, d2 = 0;

	a4 = a0;
	d0 = mem_read8(a4 + 0x26u);
	d1 = mem_read8(a4 + 0x27u);
	d2 = mem_read8(a4 + 0x29u);
	d3 = mem_read8(a4 + 0x2Cu);
	d4 = mem_read8(a4 + 0x2Du);
	func_014D72(d3, d4, &d0, &d1, &d2);
	if ((uint8_t)d0 == mem_read8(a4 + 0x26u))
	{
		mem_write8(a4 + 0x26u, d0);
		return;
	}
	mem_write8(a4 + 0x26u, d0);
}

void func_014D6E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint8_t d3 = 0, d4 = 0;

	d3 = 0u;
	d4 = 0u;
	func_014D72(d3, d4, &d0, &d1, &d2);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | d3;
}

void func_014D72(uint16_t d3, uint8_t d4, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint8_t d1 = (uint8_t)*p_d1;
	uint8_t d2 = (uint8_t)*p_d2;
	uint8_t d5 = 0, d7 = 0;
	uint32_t d1_2 = 0;
	uint8_t t1 = 0;

	t1 = d1;
	d1_2 = (uint8_t)(t1 - d0);
	if (t1 != d0)
	{
		if ((int8_t)d1_2 >= 0)
		{
			d7 = (uint8_t)d1_2;
			if (d7 <= d2)
				d2 = (uint8_t)d7;
			d0 = (uint8_t)(d0 + d2);
		}
		else
		{
			d1_2 = (uint8_t)(0u - d1_2);
			d7 = (uint8_t)d1_2;
			if (d7 <= d2)
				d2 = (uint8_t)d7;
			d2 = (uint8_t)(0u - d2);
			d0 = (uint8_t)(d0 + d2);
			d2 = (uint8_t)(0u - d2);
		}
		if (d4 != 0u)
		{
			d5 = d4 >> 1;
			d1_2 = (uint8_t)(d3 + d5);
			d1_2 = func_014DC8((uint8_t)d0, d1_2);
			if (d5 < (uint8_t)d1_2)
			{
				d1_2 = d3;
				d1_2 = func_014DC8((uint8_t)d0, d1_2);
				d2 = (uint8_t)d1_2;
				d1_2 = (uint8_t)(d3 + d4);
				d1_2 = func_014DC8((uint8_t)d0, d1_2);
				if (d2 < (uint8_t)d1_2)
					d0 = (uint16_t)d3;
				else
				{
					d0 = (uint16_t)d3;
					d0 = (uint8_t)(d0 + d4);
				}
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1_2 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | d2;
}

uint32_t func_014DC8(uint8_t d0, uint32_t d1)
{
	uint32_t d1_2 = 0;
	uint8_t t1 = 0;

	t1 = d1 - d0;
	d1_2 = t1;
	if ((int8_t)t1 < 0)
		d1_2 = (uint8_t)(0u - d1_2);
	return d1_2;
}

void func_0179D2(void)
{
	uint32_t jump_target = 0;

	jump_target = code_table_0179e8[unk_104005];
	switch (jump_target)
	{
	case func_0179F8_ADDRESS:
		func_0179F8();
		return;
	case func_017A36_ADDRESS:
		func_017A36();
		return;
	case func_017A54_ADDRESS:
		func_017A54();
		return;
	case func_017A94_ADDRESS:
		func_017A94();
		return;
	case func_017B0E_ADDRESS:
		func_017B0E();
		return;
	case func_017C6C_ADDRESS:
		func_017C6C();
		return;
	case func_018212_ADDRESS:
		func_018212();
		return;
	case func_018A46_ADDRESS:
		func_018A46();
		return;
	case func_018A4E_ADDRESS:
		func_018A4E();
		return;
	case func_018A9C_ADDRESS:
		func_018A9C();
		return;
	case func_018AD8_ADDRESS:
		func_018AD8();
		return;
	case func_018E50_ADDRESS:
		func_018E50();
		return;
	case func_019052_ADDRESS:
		func_019052();
		return;
	}
}

void func_0179F8(void)
{
	uint8_t d6 = 0, d7 = 0;
	uint32_t d7_2 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104005++;
	d6 = unk_104391;
	unk_104391 = 0xFFu;
	d7 = 0xF9u;
	func_018FB0(d7);
	unk_104391 = d6;
	d7_2 = func_0062E8();
	func_05AE4E((uint16_t)d7_2);
	func_0024BA(&ignored, &ignored_3, &ignored_4);
}

void func_017A36(void)
{
	uint16_t d7 = 0;

	unk_104005++;
	func_006390();
	unk_104136++;
	d7 = 7u;
	func_002666(d7);
}

void func_017A54(void)
{
	if (unk_104136 == 0u)
	{
		io_write8(PRIORITY_5C0709, 0x34u);
		io_write8(PRIORITY_5C0707, 0x2Cu);
		io_write8(TILES_603B00, 0x10u);
		io_write8(TILES_603E00, 0x32u);
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x25u);
		unk_104005++;
	}
}

void func_017A94(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_019434(&ignored, &ignored_2, &ignored_3, &ignored_4);
	unk_104002 = (unk_104002 & 0xFF00u) | ((uint8_t)unk_104002 + 1u & 0xFFu);
	unk_1061A3 = 1u;
	unk_104004 = 0u;
	unk_104005 = 0u;
	unk_104006 = 0u;
	unk_104007 = 0u;
	func_017AAE();
}

void func_017AAE(void)
{
}

void unreached_017ab0(void)
{
	uint16_t count = 0;
	uint32_t a1 = 0, a2 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	a1 = unk_104380_ADDRESS;
	a2 = data_019a52_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, DATA32(a2));
		t2 = count - 1u;
		count = t2;
		a2 += 4u;
	} while (t2 != 0xFFFFu);
}

void func_017AC6(void)
{
	uint32_t jump_target = 0;

	func_017AD2();
	jump_target = code_table_017aea[unk_104005];
	switch (jump_target)
	{
	case func_0179F8_ADDRESS:
		func_0179F8();
		return;
	case func_017A36_ADDRESS:
		func_017A36();
		return;
	case func_017A54_ADDRESS:
		func_017A54();
		return;
	case func_017A94_ADDRESS:
		func_017A94();
		return;
	case func_017B0E_ADDRESS:
		func_017B0E();
		return;
	case func_017C6C_ADDRESS:
		func_017C6C();
		return;
	case func_018212_ADDRESS:
		func_018212();
		return;
	case func_018A46_ADDRESS:
		func_018A46();
		return;
	case func_018A4E_ADDRESS:
		func_018A4E();
		return;
	case func_018A9C_ADDRESS:
		func_018A9C();
		return;
	case func_018AD8_ADDRESS:
		func_018AD8();
		return;
	case func_018E50_ADDRESS:
		func_018E50();
		return;
	case func_019052_ADDRESS:
		func_019052();
		return;
	}
}

void func_017AD2(void)
{
	uint8_t d0 = 0;

	d0 = unk_104058;
	unk_1061A4 = (unk_10405C ^ d0) & d0;
}

void func_017B0E(void)
{
	switch (unk_104007)
	{
	case 1:
		func_017B30();
		return;
	case 2:
		func_017BD8();
		return;
	case 0:
		func_017CC0();
		return;
	}
}

void func_017B30(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (unk_104136 != 0u)
		return;
	unk_104004 = 0u;
	unk_104006 = 0u;
	unk_104007++;
	a6 = palette_record_00e19a_ADDRESS;
	func_00D04E(a6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d7 = 0x1927u;
	func_002666(d7);
	d7 = 0x1928u;
	func_002666(d7);
	d7 = 0x192Au;
	func_002666(d7);
	d7 = 0x192Cu;
	func_002666(d7);
	d7 = 0x192Eu;
	func_002666(d7);
	d7 = 0x1930u;
	func_002666(d7);
	d7 = 0x1932u;
	func_002666(d7);
	d7 = 0x1934u;
	func_002666(d7);
	d7 = 0x1936u;
	func_002666(d7);
	d7_2 = 0xFAu;
	if (unk_104394 != 0u)
		d7_2 = 0xFBu;
	func_00B1B2(d7_2);
	d7_2 = 0xF9u;
	func_00B1B2(d7_2);
	d7 = unk_1061A3;
	d7 = (uint16_t)(((uint8_t)((uint32_t)d7 << 1) + 0x27u) | 0x1900u);
	func_002666(d7);
}

void func_017BD8(void)
{
	uint8_t d0 = 0;

	d0 = unk_1061A4 & 0x1Cu;
	if ((d0 & 0x10u) != 0u)
	{
		unk_104005 = unk_1061A3;
		unk_104007 = 0u;
		return;
	}
	switch (d0 & 0xCu)
	{
	case 0:
	case 12:
		func_017AAE();
		return;
	case 4:
		func_017C0C();
		return;
	case 8:
		func_017C24();
		return;
	}
}

void func_017C0C(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = unk_1061A3;
	t1 = unk_1061A3;
	unk_1061A3 = t1 - 1u;
	if (t1 != 1u)
	{
		func_017C42(d7);
		return;
	}
	unk_1061A3 = 8u;
	func_017C42(d7);
}

void func_017C24(void)
{
	uint8_t d7 = 0;

	d7 = unk_1061A3;
	unk_1061A3++;
	if (unk_1061A3 != 9u)
	{
		func_017C42(d7);
		return;
	}
	unk_1061A3 = 1u;
	func_017C42(d7);
}

void func_017C42(uint16_t d7)
{
	d7 = (uint16_t)d7;
	d7 = (uint16_t)(((uint8_t)((uint32_t)d7 << 1) + 0x26u) | 0x1900u);
	func_002666(d7);
	d7 = (uint16_t)((d7 & ~0xFFu) | unk_1061A3);
	d7 = (uint16_t)((((d7 & ~0xFFu) | (uint8_t)((uint32_t)d7 << 1)) + 0x27u) | 0x1900u);
	func_002666(d7);
}

void func_017C6C(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_017c8c[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_017CC0(void)
{
	uint16_t d7 = 0;

	unk_104136++;
	d7 = 7u;
	func_002666(d7);
	unk_104007++;
}

void func_017CD8(void)
{
	unk_104007++;
	unk_106202 = 0u;
}

void func_017CE6(void)
{
	uint16_t count = 0;
	uint32_t a0 = 0, a1 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	unk_104007++;
	a0 = unk_104380_ADDRESS;
	a1 = unk_106400_ADDRESS;
	count = 0x1Fu;
	do
	{
		t1 = a1;
		a1 += 4u;
		mem_write32(t1, mem_read32(a0));
		t2 = count - 1u;
		count = t2;
		a0 += 4u;
	} while (t2 != 0xFFFFu);
}

void func_017D02(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	unk_104007++;
	unk_1061A5 = 0u;
	d7 = 0x1940u;
	func_002666(d7);
	d7_2 = unk_1061A5;
	func_0181E6(d7_2);
}

void func_017D22(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, d2 = 0, d3 = 0, d7 = 0;
	uint32_t a2 = 0, a3 = 0, a4 = 0, a6 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	func_017EFC();
	count = 8u;
	a6 = unk_106400_ADDRESS;
	a4 = data_019070_ADDRESS;
	do
	{
		a3 = DATA32(a4);
		a2 = mem_read32(a3);
		a3 += 4u;
		d3 = mem_read16(a3);
		d1 = 0x60u;
		d2 = unk_106400((uint32_t)(int16_t)d3);
		a4 += 4u;
		a3 += 2u;
		if (d2 != TABLE8(data_019a52, (uint32_t)(int16_t)d3))
			d1 = 0x20u;
		d2 = (uint16_t)d2;
		jump_target = mem_read32(a3);
		switch (jump_target)
		{
		case func_017D78_ADDRESS:
			func_017D78(d1, (uint8_t)d2, a2);
			break;
		case func_017D98_ADDRESS:
			func_017D98(d1, (uint8_t)d2, a2);
			break;
		case func_017E38_ADDRESS:
			func_017E38(d1, d2, a2);
			break;
		case func_017E58_ADDRESS:
			func_017E58();
			break;
		case func_017E6A_ADDRESS:
			func_017E6A(d1, (uint8_t)d2, a2);
			break;
		case func_017E7C_ADDRESS:
			func_017E7C(d1, (uint8_t)d2, a2);
			break;
		case func_017E8E_ADDRESS:
			func_017E8E(d1, (uint8_t)d2, a2);
			break;
		case func_017EA0_ADDRESS:
			func_017EA0();
			break;
		case func_0182CE_ADDRESS:
			func_0182CE(d1, (uint8_t)d2, a2);
			break;
		case func_0182E4_ADDRESS:
			func_0182E4();
			break;
		case func_018304_ADDRESS:
			func_018304(d1, (uint8_t)d2, a2);
			break;
		case func_01833A_ADDRESS:
			func_01833A(d1, a2);
			break;
		case func_01839C_ADDRESS:
			func_01839C(d1, a2);
			break;
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = 0x1998u;
	if (unk_1061A5 >= 9u)
		d7 = 0x1918u;
	func_002666(d7);
}

void func_017D78(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_019120_ADDRESS;
	if (d2 == 1u)
		a3 = data_019132_ADDRESS;
	a2 = func_017EB2(d1, a2, a3);
	a2 -= 0xEu;
	mem_write8(a2, d1);
	mem_write8(a2 + 1u, d2);
}

void func_017D98(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_019144_ADDRESS;
	if (d2 != 3u)
	{
		a3 = data_01916c_ADDRESS;
		a2 = func_017EB2(d1, a2, a3);
		a2 -= 0x14u;
		a3 = 0x10641Bu;
		a2 = func_017DE8(d1, a2, a3);
		a2 += 0x66u;
		a3 = data_01915a_ADDRESS;
		if (unk_106416 != 0xFFFFFFFFu)
		{
			a3 = data_01917e_ADDRESS;
			a2 = func_017EB2(d1, a2, a3);
			a2 -= 0x14u;
			a3 = 0x106417u;
			func_017DE8(d1, a2, a3);
			return;
		}
	}
	func_017EB2(d1, a2, a3);
}

uint32_t func_017DE8(uint8_t d1, uint32_t a2, uint32_t a3)
{
	uint8_t d3 = 0, d5 = 0;
	uint16_t count = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	d3 = 0u;
	count = 2u;
	do
	{
		t1 = mem_read8(a3) >> 4;
		d5 = t1;
		if (t1 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(a2, d1);
		mem_write8(a2 + 1u, d5);
		a2 += 2u;
		t2 = mem_read8(a3) & 0xFu;
		d5 = t2;
		a3++;
		if (t2 != 0u || d3 != 0u)
			d3 = 1u;
		else
			d5 = 0x10u;
		mem_write8(a2, d1);
		mem_write8(a2 + 1u, d5);
		a2 += 2u;
		t3 = count - 1u;
		count = t3;
	} while (t3 != 0xFFFFu);
	return a2;
}

void func_017E38(uint8_t d1, uint16_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_017ed0[d2 & 0x3FFFu];
	a2 = func_017EB2(d1, a2, a3);
	a2 -= 0x18u;
	mem_write8(a2, d1 | 1u);
	mem_write8(a2 + 1u, 0xFEu);
}

void func_017E58(void)
{
}

void unreached_017e5a(uint8_t d1, uint16_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = TABLE32(data_017ef0, (uint32_t)(int16_t)((uint32_t)d2 << 2));
	func_017EB2(d1, a2, a3);
}

void func_017E6A(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_019246_ADDRESS;
	if (d2 == 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019252_ADDRESS;
	func_017EB2(d1, a2, a3);
}

void func_017E7C(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_01925e_ADDRESS;
	if (d2 != 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019268_ADDRESS;
	func_017EB2(d1, a2, a3);
}

void func_017E8E(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_019272_ADDRESS;
	if (d2 != 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019276_ADDRESS;
	func_017EB2(d1, a2, a3);
}

void func_017EA0(void)
{
}

void unreached_017ea2(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_019272_ADDRESS;
	if ((uint8_t)d2 == 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019276_ADDRESS;
	func_017EB2(d1, a2, a3);
}

uint32_t func_017EB2(uint8_t d1, uint32_t a2, uint32_t a3)
{
	uint8_t d3 = 0;

	for (;;)
	{
		d3 = mem_read8(a3);
		a3++;
		if (d3 == 0x3Fu)
			break;
		if (d3 != 0x2Fu)
		{
			mem_write8(a2, d1);
			a2++;
			mem_write8(a2, d3 - 0x30u);
			a2++;
			continue;
		}
		a2 = mem_read32(a3);
		a3 += 4u;
	}
	return a2;
}

void func_017EFC(void)
{
	uint8_t d1 = 0, d2 = 0;
	uint16_t d0 = 0;
	uint32_t a5 = 0, a6 = 0;
	uint8_t t1 = 0, t2 = 0;

	d0 = unk_1061A4;
	d1 = (uint8_t)d0;
	if (d0 == 0u)
	{
		func_017FD0();
		return;
	}
	t1 = d0 & 0xCu;
	d0 = t1;
	if (t1 != 0u)
	{
		switch (d0)
		{
		case 4:
			func_017F1E();
			return;
		case 8:
			func_017F74();
			return;
		case 0:
		case 12:
			func_017FD0();
			return;
		}
	}
	d2 = 3u;
	if (unk_1061A5 >= 9u)
		d2 = 0x10u;
	t2 = d1 & d2;
	d1 = t2;
	if (t2 == 0u)
	{
		func_017FD0();
		return;
	}
	a6 = unk_106400_ADDRESS;
	a5 = data_019a52_ADDRESS;
	switch (unk_1061A5)
	{
	case 0:
		func_01803C(d1, a6);
		return;
	case 1:
		func_01806E(d1, a6);
		return;
	case 2:
		func_0180D4(d1, a6);
		return;
	case 3:
		func_018102(d1, a6);
		return;
	case 4:
		func_018152(a6);
		return;
	case 5:
		func_01817A(a6);
		return;
	case 6:
		func_018182(a6);
		return;
	case 7:
		func_01818A(a6);
		return;
	case 8:
		func_018192(a6);
		return;
	case 10:
		func_01819A();
		return;
	case 11:
		func_0181A2();
		return;
	case 9:
		func_0181AA(a5, a6);
		return;
	}
}

void func_017F1E(void)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	d7 = unk_1061A5;
	t1 = unk_1061A5;
	unk_1061A5 = t1 - 1u;
	if (t1 == 0u)
		unk_1061A5 = 0xBu;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5--;
		func_0181E6(d7);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5--;
		func_0181E6(d7);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5 -= 2u;
		func_0181E6(d7);
		return;
	}
	func_0181E6(d7);
}

void func_017F74(void)
{
	uint8_t d7 = 0;

	d7 = unk_1061A5;
	unk_1061A5++;
	if (unk_1061A5 >= 0xCu)
		unk_1061A5 = 0u;
	if (unk_1061A5 == 3u)
	{
		unk_1061A5++;
		func_0181E6(d7);
		return;
	}
	if (unk_1061A5 == 7u)
	{
		unk_1061A5 += 2u;
		func_0181E6(d7);
		return;
	}
	if (unk_1061A5 == 8u)
	{
		unk_1061A5++;
		func_0181E6(d7);
		return;
	}
	func_0181E6(d7);
}

void func_017FD0(void)
{
}

void func_01803C(uint8_t d1, uint32_t a6)
{
	if ((d1 & 1u) != 0u)
	{
		unk_106410--;
		if (unk_106410 != 0u)
		{
			func_017FD0();
			return;
		}
		unk_106410 = 9u;
		return;
	}
	unk_106410++;
	if (unk_106410 < 0xAu)
	{
		func_017FD0();
		return;
	}
	unk_106410 = 1u;
}

void func_01806E(uint8_t d1, uint32_t a6)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((d1 & 1u) != 0u)
	{
		t1 = unk_106422;
		unk_106422 = t1 - 1u;
		if (t1 == 0u)
			unk_106422 = 3u;
	}
	else
	{
		unk_106422++;
		if (unk_106422 >= 4u)
			unk_106422 = 0u;
	}
	d0 = (uint16_t)((unk_106422 & 3u) << 3);
	unk_10641A = data_0180b4[d0 / 4u];
	unk_106416 = rom_0180B8[d0 / 4u];
}

void func_0180D4(uint8_t d1, uint32_t a6)
{
	uint8_t t1 = 0;

	if ((d1 & 1u) != 0u)
	{
		t1 = unk_106413;
		unk_106413 = t1 - 1u;
		if (t1 != 0u)
		{
			func_017FD0();
			return;
		}
		unk_106413 = 7u;
		return;
	}
	unk_106413++;
	if (unk_106413 < 8u)
	{
		func_017FD0();
		return;
	}
	unk_106413 = 0u;
}

void func_018102(uint8_t d1, uint32_t a6)
{
	uint16_t d0 = 0;
	uint8_t t1 = 0;

	if ((d1 & 1u) != 0u)
	{
		t1 = unk_106423;
		unk_106423 = t1 - 1u;
		if (t1 != 0u)
		{
			func_017FD0();
			return;
		}
		unk_106423 = 2u;
		d0 = (uint16_t)((unk_106423 & 3u) << 1);
		unk_106412 = data_01814c[d0];
		unk_10641F = rom_01814D[d0];
		return;
	}
	unk_106423++;
	if (unk_106423 < 3u)
	{
		func_017FD0();
		return;
	}
	unk_106423 = 0u;
	d0 = (uint16_t)((unk_106423 & 3u) << 1);
	unk_106412 = data_01814c[d0];
	unk_10641F = rom_01814D[d0];
}

void func_018152(uint32_t a6)
{
	uint8_t d0 = 0;

	unk_10641E ^= 0xFFu;
	d0 = unk_10641E;
	func_01815C(d0);
}

void func_01815C(uint8_t d0)
{
	unk_1040A7 &= ~1u;
	unk_1040A7 |= d0 & 1u;
	io_write8(TILES_603D00, unk_1040A7);
}

void func_01817A(uint32_t a6)
{
	unk_106414 ^= 1u;
}

void func_018182(uint32_t a6)
{
	unk_106411 ^= 0xFFu;
}

void func_01818A(uint32_t a6)
{
	unk_106421 ^= 0xFFu;
}

void func_018192(uint32_t a6)
{
	unk_106420 ^= 0xFFu;
}

void func_01819A(void)
{
	unk_104007 += 3u;
}

void func_0181A2(void)
{
	unk_104007++;
}

void func_0181AA(uint32_t a5, uint32_t a6)
{
	uint8_t d0 = 0;

	AT32(unk_106410, -3) = mem_read32(a5 + 0x10u);
	AT32(unk_106414, -3) = mem_read32(a5 + 0x14u);
	AT32(unk_106416, -2) = mem_read32(a5 + 0x18u);
	AT32(unk_10641A, -2) = mem_read32(a5 + 0x1Cu);
	AT32(unk_106420, -3) = mem_read32(a5 + 0x20u);
	unk_106424 = mem_read32(a5 + 0x24u);
	unk_106428 = mem_read32(a5 + 0x28u);
	unk_10642C = mem_read32(a5 + 0x2Cu);
	d0 = unk_10641E;
	func_01815C(d0);
}

void func_0181E6(uint8_t d7)
{
	uint32_t a0 = 0;

	a0 = data_0193c4_ADDRESS;
	func_0181EC(d7, a0);
}

void func_0181EC(uint8_t d7, uint32_t a0)
{
	uint16_t d7_2 = 0;

	d7_2 = mem_read16(a0 + (uint16_t)((uint32_t)d7 << 2));
	func_002666(d7_2);
	d7_2 = mem_read16(a0 + 2u + (uint16_t)((uint32_t)unk_1061A5 << 2));
	func_002666(d7_2);
}

void func_018212(void)
{
	uint32_t jump_target = 0;

	if (unk_104136 != 0u)
	{
		func_017AAE();
		return;
	}
	jump_target = code_table_01821c[unk_104007];
	switch (jump_target)
	{
	case func_017CC0_ADDRESS:
		func_017CC0();
		return;
	case func_017CD8_ADDRESS:
		func_017CD8();
		return;
	case func_017CE6_ADDRESS:
		func_017CE6();
		return;
	case func_017D02_ADDRESS:
		func_017D02();
		return;
	case func_017D22_ADDRESS:
		func_017D22();
		return;
	case func_018250_ADDRESS:
		func_018250();
		return;
	case func_018274_ADDRESS:
		func_018274();
		return;
	case func_01884C_ADDRESS:
		func_01884C();
		return;
	case func_0188DE_ADDRESS:
		func_0188DE();
		return;
	case func_01897A_ADDRESS:
		func_01897A();
		return;
	case func_0189A4_ADDRESS:
		func_0189A4();
		return;
	case func_0189BC_ADDRESS:
		func_0189BC();
		return;
	case func_0189E4_ADDRESS:
		func_0189E4();
		return;
	case func_018A16_ADDRESS:
		func_018A16();
		return;
	case func_018A26_ADDRESS:
		func_018A26();
		return;
	case func_018A64_ADDRESS:
		func_018A64();
		return;
	case func_018A88_ADDRESS:
		func_018A88();
		return;
	case func_018AB2_ADDRESS:
		func_018AB2();
		return;
	case func_018AEE_ADDRESS:
		func_018AEE();
		return;
	case func_018B14_ADDRESS:
		func_018B14();
		return;
	case func_018E66_ADDRESS:
		func_018E66();
		return;
	case func_018EA8_ADDRESS:
		func_018EA8();
		return;
	}
}

void func_018250(void)
{
	uint8_t d7_2 = 0;
	uint16_t d7 = 0;

	unk_104007++;
	unk_1061A5 = 0u;
	d7 = 0x1941u;
	func_002666(d7);
	func_0183FA();
	d7_2 = unk_1061A5;
	func_0187D8(d7_2);
}

void func_018274(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, d2 = 0, d3 = 0, d7 = 0;
	uint32_t a2 = 0, a3 = 0, a4 = 0, a6 = 0;
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	func_0184DE();
	func_0183FA();
	count = 4u;
	a6 = unk_106400_ADDRESS;
	a4 = data_01905c_ADDRESS;
	do
	{
		a3 = DATA32(a4);
		a2 = mem_read32(a3);
		a3 += 4u;
		d3 = mem_read16(a3);
		d1 = 0x60u;
		d2 = unk_106400((uint32_t)(int16_t)d3);
		a4 += 4u;
		a3 += 2u;
		if (d2 != TABLE8(data_019a52, (uint32_t)(int16_t)d3))
			d1 = 0x20u;
		d2 = (uint16_t)d2;
		jump_target = mem_read32(a3);
		switch (jump_target)
		{
		case func_017D78_ADDRESS:
			func_017D78(d1, (uint8_t)d2, a2);
			break;
		case func_017D98_ADDRESS:
			func_017D98(d1, (uint8_t)d2, a2);
			break;
		case func_017E38_ADDRESS:
			func_017E38(d1, d2, a2);
			break;
		case func_017E58_ADDRESS:
			func_017E58();
			break;
		case func_017E6A_ADDRESS:
			func_017E6A(d1, (uint8_t)d2, a2);
			break;
		case func_017E7C_ADDRESS:
			func_017E7C(d1, (uint8_t)d2, a2);
			break;
		case func_017E8E_ADDRESS:
			func_017E8E(d1, (uint8_t)d2, a2);
			break;
		case func_017EA0_ADDRESS:
			func_017EA0();
			break;
		case func_0182CE_ADDRESS:
			func_0182CE(d1, (uint8_t)d2, a2);
			break;
		case func_0182E4_ADDRESS:
			func_0182E4();
			break;
		case func_018304_ADDRESS:
			func_018304(d1, (uint8_t)d2, a2);
			break;
		case func_01833A_ADDRESS:
			func_01833A(d1, a2);
			break;
		case func_01839C_ADDRESS:
			func_01839C(d1, a2);
			break;
		}
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	d7 = 0x1998u;
	if (unk_1061A5 >= 5u)
		d7 = 0x1918u;
	func_002666(d7);
}

void func_0182CE(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	a3 = data_01927a_ADDRESS;
	if (d2 == 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019280_ADDRESS;
	func_017EB2(d1, a2, a3);
}

void func_0182E4(void)
{
}

void unreached_0182e6(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint32_t a3 = 0;

	if (unk_106400(0) != 0u)
		return;
	a3 = data_019284_ADDRESS;
	if ((uint8_t)d2 == 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019290_ADDRESS;
	func_017EB2(d1, a2, a3);
}

void func_018304(uint8_t d1, uint8_t d2, uint32_t a2)
{
	uint8_t d4 = 0;
	uint32_t a3 = 0;

	if (unk_106400(0) != 0u || unk_106406 == 0u)
		return;
	a3 = data_01927a_ADDRESS;
	if (d2 == 0u)
	{
		func_017EB2(d1, a2, a3);
		return;
	}
	a3 = data_019280_ADDRESS;
	a2 = func_017EB2(d1, a2, a3);
	a2 += 2u;
	d4 = unk_106401;
	mem_write8(a2, d1);
	mem_write8(a2 + 1u, d4);
}

void func_01833A(uint8_t d1, uint32_t a2)
{
	uint8_t d3 = 0, d4 = 0;
	uint32_t a3 = 0;

	if (unk_106400(0) != 0u)
		return;
	a3 = data_01929c_ADDRESS;
	a2 = func_017EB2(d1, a2, a3);
	a2 -= 0x22u;
	d3 = 0x10u;
	d4 = (uint8_t)(unk_106402 + unk_106401);
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d4);
	a2 += 0xBu;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d3);
	a2 += 3u;
	d3 = 0x10u;
	d4 = unk_106403;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d4);
	a2 += 0xFu;
	mem_write8(a2, d1);
	mem_write8(a2 + 1u, d3);
}

void func_01839C(uint8_t d1, uint32_t a2)
{
	uint8_t d3 = 0, d4 = 0;
	uint32_t a3 = 0;

	if (unk_106400(0) != 0u)
		return;
	a3 = data_01929c_ADDRESS;
	a2 = func_017EB2(d1, a2, a3);
	a2 -= 0x22u;
	d3 = 0x10u;
	d4 = unk_106404;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d4);
	a2 += 0xBu;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d3);
	a2 += 3u;
	d3 = 0x10u;
	d4 = unk_106405;
	if (d4 != 1u)
		d3 = 0x23u;
	mem_write8(a2, d1);
	a2++;
	mem_write8(a2, d4);
	a2 += 0xFu;
	mem_write8(a2, d1);
	mem_write8(a2 + 1u, d3);
}

void func_0183FA(void)
{
	uint8_t d1 = 0;
	uint32_t a2 = 0, a3 = 0;

	if (unk_106400(0) != 0u)
	{
		a2 = TILE_RAM + 0x41Eu;
		a3 = data_0192ac_ADDRESS;
		d1 = 0u;
		func_017EB2(d1, a2, a3);
		return;
	}
	a2 = TILE_RAM + 0x51Eu;
	a3 = data_019376_ADDRESS;
	d1 = 0u;
	if (unk_1061A5 == 2u)
		d1 = 0x80u;
	func_017EB2(d1, a2, a3);
	if (unk_106406 != 0u)
	{
		a2 = TILE_RAM + 0x624u;
		a3 = data_01934a_ADDRESS;
		d1 = 0u;
		if (unk_1061A5 == 3u)
			d1 = 0x80u;
		func_017EB2(d1, a2, a3);
		a2 = TILE_RAM + 0x724u;
		a3 = data_019358_ADDRESS;
		d1 = 0u;
		if (unk_1061A5 == 4u)
			d1 = 0x80u;
		func_017EB2(d1, a2, a3);
		return;
	}
	a2 = TILE_RAM + 0x624u;
	a3 = data_01932e_ADDRESS;
	d1 = 0u;
	if (unk_1061A5 == 3u)
		d1 = 0x80u;
	func_017EB2(d1, a2, a3);
	a2 = TILE_RAM + 0x724u;
	a3 = data_01933c_ADDRESS;
	d1 = 0u;
	if (unk_1061A5 == 4u)
		d1 = 0x80u;
	func_017EB2(d1, a2, a3);
	a2 = TILE_RAM + 0x51Eu;
	a3 = data_019316_ADDRESS;
	d1 = 0u;
	func_017EB2(d1, a2, a3);
}
