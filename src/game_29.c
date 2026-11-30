/**
 *    Name:        game_29.c
 *    Description: the game's functions, part 29 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_055526(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t d1 = 0, ignored = 0;

	*p_d0 = 0u;
	d1 = 0xFFu;
	func_05553E(a0, p_d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05552E(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;

	*p_d1 = 0u;
	func_05553E(a0, p_count, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_055532(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;

	*p_d1 = 0u;
	if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		func_05553E(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 << 16) | (d0 >> 16);
		func_05553E(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a1, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05553E(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;

	*p_a1 = a0 + 0x17u;
	*p_a3 = a0 + 0x62u;
	*p_a5 = io_read32(a0 + 0xA8u);
	*p_d7 = 1u;
	func_05554C((uint8_t)*p_d7, a0, *p_a3, p_count, &d1, &d2, p_d3, p_d4, p_count_3, p_a1, p_a5, p_a6, &carry);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05554C(uint8_t d7, uint32_t a0, uint32_t a3, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t count = *p_count;
	uint8_t d1 = (uint8_t)*p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t d4 = *p_d4;
	uint32_t count_3 = *p_count_3;
	uint32_t a1 = *p_a1;
	uint32_t a5 = *p_a5;
	uint32_t a6 = *p_a6;
	uint32_t carry = *p_carry;
	uint32_t count_4 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0, t3 = 0, t4 = 0;

	io_write16(a3, count);
	io_write8(a1, d1);
	if ((int8_t)d1 < 0)
	{
		count_4 = 5u;
		a1 = a0;
		do
		{
			carry = 0u;
			io_write8(a1 + 7u, 0u);
			t1 = count_4 - 1u;
			count_4 = t1;
			a1 += 0x80u;
		} while (t1 != 0xFFFFu);
	}
	else
	{
		a6 = mem_read32(io_read32(a0 + 0x4Cu) + (int16_t)(count << 2));
		d2 = mem_read16(a6);
		count_3 = d2;
		d2 = (uint16_t)((d2 & ~0xFFu) | (uint8_t)(d2 + 1u));
		a6 += 2u;
		a1 = func_0555F0(d7, a0, a1, a5);
		do
		{
			count_4 = a5 - a0;
			count_4 = 0x80u == 0u ? count_4 : count_4 / 0x80u;
			if (0x80u == 0u)
				func_001ED4();
			count = (uint16_t)count_4;
			carry = count < 6u;
			if (count >= 6u)
				break;
			count_4 = (count_4 & ~0xFFu) | mem_read8(a6);
			d4 = (d4 & ~0xFFu) | (uint8_t)count_4;
			count_4 = count_4 & ~0xF0u;
			io_write8(a5, count_4);
			count_4 = (count_4 & ~0xFFu) | (uint8_t)d4;
			count_4 = count_4 & ~0xCFu;
			io_write8(a5 + 0xEu, count_4);
			count_4 = (count_4 & ~0xFFFFu) | count;
			a6++;
			if ((d4 & 0x80u) != 0u)
			{
				count_4 = (count_4 & ~0xFFu) | (uint8_t)(0u - count_4);
				d1 = 1u;
				a1 = a0;
				t2 = count - 1u;
				count = (count & ~0xFFu) | t2;
				if ((int8_t)t2 >= 0)
				{
					do
					{
						io_write8(a1 + 7u, d1);
						t3 = count - 1u;
						count = t3;
						a1 += 0x80u;
					} while (t3 != 0xFFFFu);
				}
			}
			else
				count_4 = 0u;
			if ((uint8_t)d7 != 0u)
				io_write8(a5 + 7u, count_4);
			io_write8(a5 + 0x1Au, 0u);
			func_05565E(a0, a5, &count_4, &d4, &a6);
			io_write8(a5 + 0x74u, d7);
			func_05561E(a0, a5, &count, &a6);
			io_write16(a5 + 0x14u, io_read16(a0 + 0x14u));
			io_write16(a5 + 0x10u, io_read16(a0 + 0x10u));
			io_write8(a5 + 2u, io_read8(a5 + 2u) | 0x81u);
			carry = 0u;
			io_write8(a5 + 3u, io_read8(a0 + 3u));
			t4 = count_3 - 1u;
			count_3 = t4;
			a5 += 0x80u;
		} while (t4 != 0xFFFFu);
	}
	*p_count = count;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_count_2 = count_4;
	*p_d4 = d4;
	*p_count_3 = count_3;
	*p_a1 = a1;
	*p_a5 = a5;
	*p_a6 = a6;
	*p_carry = carry;
}

uint32_t func_0555F0(uint8_t d7, uint32_t a0, uint32_t a1, uint32_t a5)
{
	uint32_t count = 0;
	uint16_t t1 = 0;

	if ((uint8_t)d7 == 0u)
		return a1;
	count = a5 - a0;
	count = 0x80u == 0u ? count : count / 0x80u;
	if (0x80u == 0u)
		func_001ED4();
	count &= 0xFFu;
	if (count >= 6u)
		return a1;
	a1 = a0;
	do
	{
		io_write8(a1 + 7u, 0u);
		a1 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	return a1;
}

void func_05561E(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_a6)
{
	uint32_t a6 = *p_a6;
	uint16_t d0 = 0;

	if (io_read8(a5 + 0x74u) == 0u)
	{
		d0 = (uint16_t)(int8_t)mem_read8(a6);
		a6++;
		if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(a5 + 0x58u, d0);
		d0 = (uint16_t)(int8_t)mem_read8(a6);
		a6++;
		if ((io_read8(a0 + 0xBu) & 0x20u) != 0u)
			d0 = (uint16_t)(0u - d0);
		io_write16(a5 + 0x5Au, d0);
	}
	else
	{
		d0 = (uint16_t)(io_read16(a0 + 0x62u) - 0xB0u);
		if (d0 < 3u)
			a6 += 2u;
		else
		{
			d0 = (uint16_t)(int8_t)mem_read8(a6);
			a6++;
			if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
				d0 = (uint16_t)(0u - d0);
			io_write16(a5 + 0x58u, d0);
			d0 = (uint16_t)(int8_t)mem_read8(a6);
			a6++;
			if ((io_read8(a0 + 0xBu) & 0x20u) != 0u)
				d0 = (uint16_t)(0u - d0);
			io_write16(a5 + 0x5Au, d0);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_a6 = a6;
}

void func_05565E(uint32_t a0, uint32_t a5, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t a6 = *p_a6;
	uint8_t d0 = 0, d3 = 0;
	uint16_t d3_2 = 0;

	d3 = mem_read8(a6);
	d0 = (uint8_t)d3;
	d3 &= 0x1Fu;
	a6++;
	if ((d4 & 0x40u) != 0u)
		d3 += io_read8(a0 + 0x20u);
	d0 = (d0 >> 5) & 3u;
	io_write8(a5 + 0x72u, d0);
	if (d0 == 0u)
		d0 = io_read8(a0 + 0x38u);
	io_write8(a5 + 0x19u, d3 | ((uint32_t)d0 << 5));
	d3_2 = mem_read16(a6);
	d4 = (d4 & ~0xFFFFu) | d3_2;
	d3_2 &= 0x3FFFu;
	io_write16(a5 + 4u, d3_2);
	d4 = d4 << 2;
	d4 = (d4 << 16) | (d4 >> 16);
	d4 = d4 & ~0xFCu;
	io_write8(a5 + 0x18u, d4);
	a6 += 2u;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3_2;
	*p_d4 = d4;
	*p_a6 = a6;
}

uint32_t func_0556A2(uint32_t d1, uint32_t a0)
{
	uint8_t d0 = 0;
	uint8_t t1 = 0;

	d0 = mem_read8(io_read32(a0 + 0x28u));
	d1 = (d1 & ~0xFFu) | d0;
	d1 = d1 & ~0xF0u;
	if ((uint8_t)d1 != 8u)
	{
		io_write8(a0 + 0xFBu, 0u);
		d1 = (d1 & ~0xFFu) | mem_read8(io_read32(a0 + 0xA0u));
		io_write8(a0 + 0x70u, d0);
		d1 = d1 ^ d0;
		d1 = d1 & (d0 | 0xFFFFFF00u);
		io_write8(a0 + 0x71u, d1);
		return d1;
	}
	if (io_read8(a0 + 0xFBu) == 0u)
	{
		io_write8(a0 + 0xFBu, 4u);
		d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x70u);
		d0 = (uint8_t)((d0 & ~0xFu) | d1);
		d1 = (d1 & ~0xFFu) | mem_read8(io_read32(a0 + 0xA0u));
		io_write8(a0 + 0x70u, d0);
		d1 = d1 ^ d0;
		d1 = d1 & (d0 | 0xFFFFFF00u);
		io_write8(a0 + 0x71u, d1);
		return d1;
	}
	t1 = io_read8(a0 + 0xFBu);
	io_write8(a0 + 0xFBu, t1 - 1u);
	if (t1 != 1u)
	{
		d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x70u);
		d0 = (uint8_t)((d0 & ~0xFu) | d1);
		d1 = (d1 & ~0xFFu) | mem_read8(io_read32(a0 + 0xA0u));
		io_write8(a0 + 0x70u, d0);
		d1 = d1 ^ d0;
		d1 = d1 & (d0 | 0xFFFFFF00u);
		io_write8(a0 + 0x71u, d1);
		return d1;
	}
	d0 = (uint8_t)((d0 & ~0xFu) | d1);
	io_write8(a0 + 0xFBu, 0u);
	d1 = (d1 & ~0xFFu) | mem_read8(io_read32(a0 + 0xA0u));
	io_write8(a0 + 0x70u, d0);
	d1 = d1 ^ d0;
	d1 = d1 & (d0 | 0xFFFFFF00u);
	io_write8(a0 + 0x71u, d1);
	return d1;
}

void func_0556F0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	t1 = io_read8(a0 + 0x31u);
	carry = t1 < 4u;
	if (t1 != 4u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		t2 = d0 & 0xCC72u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t2;
		if (t2 == 0u)
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x400u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x185u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write16(a0 + 0x7Eu, 0xFF80u);
			io_write8(a0 + 0x35u, 2u);
			func_055A2E(a0, &d0, p_d1, p_d2, &ignored, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			carry = 0u;
			if (io_read8(a0 + 0x13u) == 0u)
			{
				carry = 0u;
				io_write8(a0 + 0x32u, 0u);
			}
		}
	}
	*p_d0 = d0;
	*p_carry = carry;
}

uint32_t func_05573C(uint32_t d0, uint32_t a0)
{
	uint32_t carry = 0;

	if (io_read8(a0 + 0x31u) == 4u)
		return d0;
	io_write8(a0 + 0x13u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x9278u);
	io_write8(a0 + 0x35u, 0xDu);
	io_write16(a0 + 0x32u, 4u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	carry = func_054C78(a0);
	func_053D2A(a0, &d0, &carry);
	if (io_read8(a0 + 0x17u) != 0xFFu)
		io_write8(a0 + 0x17u, 0u);
	if (io_read8(a0 + 0xAu) != 0xFFu)
		io_write8(a0 + 0xAu, 0u);
	return d0;
}

void func_05578E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x12u, 0u);
	io_write8(a0 + 0x13u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x10u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB23Du);
	*p_d0 = 1u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	count = 0x22u;
	*p_d1 = 6u;
	func_055500(a0, &count, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x10u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	io_write16(a0 + 0xAEu, 0xFFDFu);
	carry = func_054C78(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0557E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x23u) & 0x20u) == 0u)
		func_0557EC(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_0557EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0xC2u, 0u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x20u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xA23Du);
	*p_d0 = 0x1Du;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	count = 0x3Bu;
	*p_d1 = 8u;
	func_055500(a0, &count, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0x15u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	carry = func_054C78(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05583E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4)
{
	uint16_t d4 = 0, d5 = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;

	d4 = io_read16(a0 + 0xB8u);
	d5 = io_read16(a0 + 0xBCu);
	d6 = (uint16_t)(d4 + io_read16(a0 + 0x68u));
	d7 = (uint16_t)(d5 + io_read16(a0 + 0x6Au));
	io_write16(a0 + 0x3Cu, d6);
	io_write16(a0 + 0x3Eu, d7);
	*p_d0 = io_read8(a0 + 0x21u);
	func_05586C(d4, d5, a0, p_d0, &ignored, &d6, &d7, p_a4);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_055862(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4)
{
	uint32_t d1 = *p_d1;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint16_t d4 = 0, d5 = 0;

	d4 = io_read16(a0 + 0x50u);
	d5 = io_read16(a0 + 0x54u);
	*p_d0 = 1u;
	func_05586C(d4, d5, a0, p_d0, &d1, &d6, &d7, p_a4);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_05586C(uint16_t d4, uint16_t d5, uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4)
{
	uint16_t count = (uint16_t)*p_count;
	uint8_t d1 = (uint8_t)*p_d1;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t a4 = 0;
	uint16_t t1 = 0, t2 = 0;

	a4 = a0;
	count--;
	if (io_read8(a0 + 2u) != 0u)
	{
		do
		{
			d6 = (uint16_t)(d4 + io_read16(a4 + 0x58u));
			io_write16(a4 + 0xCu, d6);
			d7 = (uint16_t)(d5 + io_read16(a4 + 0x5Au));
			io_write16(a4 + 8u, d7);
			io_write8(a4, io_read8(a4) & 0x7Fu);
			if ((io_read8(a4 + 2u) & 0x80u) != 0u)
			{
				if ((io_read8(a4 + 3u) & 0x80u) == 0u)
					io_write8(a4, io_read8(a4) | 0x80u);
				else
				{
					d1 = (uint8_t)unk_104176 & 7u;
					if (d1 < 6u)
						io_write8(a4, io_read8(a4) | 0x80u);
				}
			}
			a4 += 0x80u;
			t1 = count - 1u;
			count = t1;
		} while (t1 != 0xFFFFu);
	}
	else
	{
		do
		{
			io_write16(a4 + 2u, 0u);
			io_write16(a4 + 0x60u, 0u);
			io_write16(a4, 0u);
			io_write8(a4 + 7u, 0u);
			io_write8(a4 + 6u, 0u);
			a4 += 0x80u;
			t2 = count - 1u;
			count = t2;
		} while (t2 != 0xFFFFu);
	}
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_a4 = a4;
}

void func_0558DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	*p_d0 = io_read8(a0 + 0x35u);
	*p_d0 = (uint16_t)(*p_d0 << 2);
	switch (*p_d0)
	{
	case 4:
		func_0559B6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 0:
		func_055B2E();
		return;
	case 8:
		func_055BAC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 96:
		func_055C34(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 12:
		func_055D46(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 16:
		func_055D90(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 20:
		func_055E1E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 24:
		func_055EB6(a0, p_d2, p_d3);
		return;
	case 28:
		func_055F24(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 32:
	case 68:
		func_055F5A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 36:
		func_055FC8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 40:
		func_056034(a0, p_d1, p_d2, p_d3);
		return;
	case 44:
		func_05608C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 48:
		func_056126(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 52:
		func_0561D0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 56:
		func_056202(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 60:
		func_056230(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 64:
		func_056266(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 72:
		func_05629A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 76:
	case 80:
	case 84:
		func_0562C4();
		return;
	case 88:
		func_0562C6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 92:
		func_056390(a0, p_d0, p_d1, p_d2, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 100:
		func_0563CA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 104:
		func_056408(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 108:
		func_05642E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 112:
		func_056442(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 116:
		func_056456(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 120:
		func_056470(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 124:
		func_05648E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 128:
		func_0564A2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		return;
	case 132:
		func_0564DC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	case 136:
		func_056524(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		return;
	}
}

void func_0559B6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
	d0 = d0 & ~0xF0u;
	if ((io_read8(a0 + 0x36u) & 2u) == 0u || (uint8_t)d0 != 4u)
	{
		if ((io_read8(a0 + 0x36u) & 4u) == 0u || (uint8_t)d0 != 8u)
		{
			t1 = io_read8(a0 + 0x34u);
			io_write8(a0 + 0x34u, t1 - 1u);
			if (t1 != 1u)
				func_055B2E();
			else
				func_0559E2(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		}
		else
		{
			d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x34u);
			stack = d0;
			func_054D8C(a0, &ignored, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
			d0 = stack;
			io_write8(a0 + 0x34u, d0);
			func_054CDC(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		}
	}
	else
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x34u);
		stack = d0;
		func_054D8C(a0, &ignored, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		d0 = stack;
		io_write8(a0 + 0x34u, d0);
		func_054C3E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored_2, &ignored_3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
}

void func_0559E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;

	d7 = 0x1Cu;
	*p_a6 = func_00B18C(d7, *p_a6);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDE7Fu);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 2u);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xEFFFu);
	io_write8(a0 + 0x35u, 2u);
	io_write16(a0 + 0x7Cu, 0x600u);
	if ((unk_106118 & 8u) != 0u && io_read32(a0 + 0x54u) >= 0xC90000u)
		io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
	func_055A2E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_055A2E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint16_t d1_2 = 0;
	uint32_t d0 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
	{
		d0 = 0x12E00CCu;
		func_0554E4(a0, &d0, &ignored_5, &d2, p_d4, p_d6, p_a6);
		d0 = data_055b8c[io_read8(a0 + 0x25u)];
		func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		d0 = 0x14u;
		if (io_read8(a0 + 0x25u) == 0u)
			d0 = 0x46u;
		io_write16(a0 + 0x64u, 6u);
		io_write16(a0 + 0x66u, 0x15u);
		io_write16(a0 + 0x68u, 0u);
		io_write16(a0 + 0x6Au, 0u);
		if (io_read8(a0 + 0x2Eu) == 0u)
		{
			d2 = IN_PAGE(d2, io_read8(a0 + 0x25u));
			d2 = LINKED(d2, d2 & 0xFFu);
			d2 = LINKED(d2, (uint16_t)(d2 << 2));
			if (io_read8(a0 + 0x2Cu) == 0u)
			{
				if ((io_read8(a0 + 0x22u) & 0x10u) != 0u)
				{
					d0 = 0x14u;
					func_0554D4(a0, &d0, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
					func_055518(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
				}
				else if ((uint8_t)d2 == 8u || (uint8_t)d2 == 0x18u)
				{
					func_0554D4(a0, &d0, &ignored_5, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
					func_05022E(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6);
					io_write8(a0 + 0x75u, 0u);
				}
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x1000u);
					d1 = 0x11u;
					if ((io_read8(a0 + 0x27u) & 2u) != 0u)
						d1 = (uint8_t)(d1 + 9u);
					stack = d1;
					d0 = 0x14u;
					func_0554D4(a0, &d0, &ignored_5, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
					d1 = stack;
					d0 = (d0 & ~0xFFFFu) | d1;
					func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
					if (io_read8(a0 + 0x2Eu) == 0u && io_read8(a0 + 0xCDu) == 0u)
						io_write8(a0 + 0x75u, 2u);
				}
			}
			else if ((io_read8(a0 + 0x22u) & 2u) != 0u)
			{
				if (io_read8(a0 + 0xCCu) != 0u)
				{
					d0 = 0x14u;
					func_0554D4(a0, &d0, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
					func_055518(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
				}
				else
				{
					d0 = 0x46u;
					func_0554D4(a0, &d0, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
					func_055518(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
				}
			}
			else
			{
				d1_2 = (uint16_t)TABLE32(animation_pairs_055b30, (uint16_t)d2);
				stack = d1_2;
				func_0554D4(a0, &d0, &ignored_5, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)stack;
				func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_7, p_a3, p_a5, p_a6, &carry);
				if (io_read8(a0 + 0x2Eu) == 0u && io_read8(a0 + 0xCDu) == 0u)
					io_write8(a0 + 0x75u, 2u);
			}
		}
		else
		{
			d1 = 0x2Eu;
			stack = d1;
			d0 = 0x14u;
			func_0554D4(a0, &d0, &ignored_5, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_6);
			d1 = stack;
			d0 = (d0 & ~0xFFFFu) | d1;
			func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			if (io_read8(a0 + 0x2Eu) == 0u && io_read8(a0 + 0xCDu) == 0u)
				io_write8(a0 + 0x75u, 2u);
		}
		func_055FAA(a0, &d0, &d1, &d2, p_d3, p_d4, p_d7, p_a6);
		func_053D2A(a0, &d0, &carry);
		func_055B2E();
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = d2;
	*p_carry = carry;
}

void func_055B2E(void)
{
}

void func_055BAC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + *p_d0;
	io_write16(a0 + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		if (io_read8(a0 + 0x32u) != 0u)
		{
			t2 = io_read8(a0 + 0x32u);
			io_write8(a0 + 0x32u, t2 - 1u);
			if (t2 == 1u)
				io_write8(a0 + 0x24u, 0u);
		}
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a5, p_a6);
		else if (unk_104300 != 3u)
			func_055C06(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a5, p_a6);
		else
		{
			func_055D10(a0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a5, &carry);
			if (carry)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x16u);
				func_055C20(a0);
				io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
				io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
				func_05578E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
			}
		}
	}
}

void func_055C06(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_055CD4(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d7);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 3u);
		func_055C20(a0);
		func_05578E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a5, p_a6);
	}
}

void func_055C20(uint32_t a0)
{
	if (io_read8(a0 + 0x39u) == 0u)
		io_write8(a0 + 0x60u, 0xC0u);
	io_write8(a0 + 0x6Cu, 1u);
}

void func_055C34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + *p_d0;
	io_write16(a0 + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	}
}

void func_055C4E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d7 = *p_d7;
	uint32_t a6 = *p_a6;
	uint32_t ignored = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0xD4u, 0u);
	io_write8(a0 + 0xE5u, 0u);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
	d0 = d0 & ~0xFFF8u;
	if ((uint16_t)d0 != 4u)
	{
		d7 = (d7 & ~0xFFFFu) | 0x10u;
		a6 = func_00B18C((uint8_t)d7, a6);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x5Bu;
		*p_d1 &= ~0xFFFFu;
		func_059AD4(a0, &d0, p_d1, p_d2, p_d3, p_d4, &ignored, &a6);
		d7 = 0x16u;
		a6 = func_00B18C((uint8_t)d7, a6);
	}
	d7 = func_0519AC(d7, a0);
	io_write16(a0 + 0x52u, 0u);
	if ((io_read8(a0 + 0x22u) & 2u) == 0u)
	{
		func_054EBC(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, &d7, p_a5, &a6);
		io_write8(a0 + 0x34u, 2u);
		io_write8(a0 + 0x35u, 3u);
		io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x2000u);
		io_write8(a0 + 0x13u, 0u);
	}
	else
	{
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x35u, 0x1Fu);
	}
	*p_d0 = d0;
	*p_d7 = d7;
	*p_a6 = a6;
}

void func_055CD4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	*p_d6 = 0u;
	*p_d7 = 0x22u;
	d0 = 0u;
	func_05A01C((uint8_t)d0, a0, &d1, p_d2, &d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		d3 = d3 & ~0xF8u;
		if ((uint8_t)d3 != 5u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			d0 = 0x10u;
			if ((d3 & 0x800u) != 0u)
				d0 = 0x20u;
			io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
			carry = 0u;
			io_write8(a0 + 3u, io_read8(a0 + 3u) | d0);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = d3;
	*p_carry = carry;
}

void func_055D10(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d1 = 0;

	*p_d6 = 0u;
	*p_d7 = 0x22u;
	func_012660((uint16_t)*p_d6, (uint16_t)*p_d7, a0, &d1, &d3, &d4, &d5, p_a5, &carry);
	if (carry)
	{
		d3 = d3 & ~0xF0u;
		if ((uint8_t)d3 != 0xBu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
		{
			io_write32(a0 + 0xDCu, *p_a5);
			carry = 0u;
			io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | 0x1000u);
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_055D36(uint32_t a0)
{
	if (io_read16(a0 + 0x7Cu) < 0xFA00u)
		io_write16(a0 + 0x7Cu, 0xFA00u);
}

void func_055D46(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x24u, 0u);
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, &ignored_2, p_a5, p_a6);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x93FDu);
	func_054898(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_055D90(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	if ((io_read8(a0 + 0x36u) & 2u) == 0u)
	{
		io_write16(a0 + 0xB4u, 0x600u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB7FFu);
		func_055C20(a0);
		func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
		return;
	}
	func_055D9E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a5, p_a6);
}

void func_055D9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t count = 0, d0 = 0, d3 = 0, d6 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDE7Fu);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x802u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write16(a0 + 0x7Cu, 0x600u);
	count = 0x15u;
	func_0554D4(a0, &count, p_d1, p_d2, &ignored, &d4, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, &d0, p_d1, p_d2, &d3, &d4, &ignored_2, &ignored_3, p_a3, p_a5, p_a6, &carry);
	io_write8(a0 + 0x24u, 1u);
	io_write8(a0 + 6u, 0x10u);
	d7 = 0x1Du;
	*p_a6 = func_00B18C(d7, *p_a6);
	func_055FAA(a0, &d0, p_d1, p_d2, &d3, &d4, &ignored_3, p_a6);
	io_write16(a0 + 0xAEu, 0xFFD7u);
	d6 = 0u;
	d7_2 = 0x1Fu;
	d0 &= ~0xFFFFu;
	func_055E9E((uint8_t)d0, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, &d7_2, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		d4 = 0xEu;
		d3 = d3 | 0x10u;
		io_write16(a0 + 0xD4u, d3);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d4);
	}
	else
	{
		d6 = 0u;
		d7_2 = 0x27u;
		func_055E9E((uint8_t)d0, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, &d7_2, p_a2, p_a4, p_a5, p_a6, &carry);
		if (carry)
		{
			d4 = 6u;
			d3 = d3 | 0x10u;
			io_write16(a0 + 0xD4u, d3);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d4);
		}
		else
		{
			d6 = 0u;
			d7_2 = 0x2Du;
			func_055E9E((uint8_t)d0, a0, p_d1, p_d2, &d3, &d4, p_d5, &d6, &d7_2, p_a2, p_a4, p_a5, p_a6, &carry);
			if (carry)
			{
				d4 = 0u;
				d3 = d3 | 0x10u;
				io_write16(a0 + 0xD4u, d3);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d4);
			}
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d4 = d4;
	*p_d6 = d6;
	*p_d7 = d7_2;
}

void func_055E1E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0xD4u);
	*p_d3 = (*p_d3 & ~0xFFFFu) | t1;
	if (t1 != 0u)
	{
		*p_d3 = *p_d3 & ~0xF8u;
		if ((uint8_t)*p_d3 != 5u)
		{
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write16(a0 + 0xB6u, *p_d3);
			*p_d0 = 2u;
			func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d7);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x18u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x24u, 0u);
		*p_d0 = 0x5Eu;
		func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x10u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		return;
	}
	if (io_read16(a0 + 0x54u) >= 0xC0u)
	{
		io_write16(a0 + 0x7Eu, 0x80u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB7FFu);
		func_055C20(a0);
		io_write8(a0 + 0x35u, 2u);
		func_055A2E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		return;
	}
	*p_d6 = 0u;
	*p_d7 = 0x2Du;
	*p_d0 = 0u;
	func_055E9E((uint8_t)*p_d0, a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_d3 != 5u)
	{
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0xB6u, *p_d3);
		*p_d0 = 2u;
		func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d7);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x18u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x24u, 0u);
	*p_d0 = 0x5Eu;
	func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x10u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
}

void func_055E9E(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d1 = 0;

	func_05A01C(d0, a0, &d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
	{
		d3 = d3 & ~0xF8u;
		carry = (uint8_t)d3 < 3u;
		if ((uint8_t)d3 != 3u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = d3;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_055EB6(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a1 = 0;

	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	d0 = io_read16(a0 + 0xECu);
	if (io_read8(a0 + 0xAu) == 1u)
	{
		d1 = (uint16_t)d0;
		a1 = offset_pairs_055f14_ADDRESS + (int16_t)((d0 - 0x15u) << 2);
		d2 = DATA16(a1);
		d3 = DATA16(a1 + 2u);
		if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
			d2 = (uint16_t)(0u - d2);
		io_write16(a0 + 0x78u, d2);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d3);
		if (d1 == 0x18u)
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x10u);
			io_write16(a0 + 0x7Cu, 0x400u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
}

void func_055F24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t zero = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + *p_d0;
	zero = t1 == 0u;
	io_write16(a0 + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) == 0u)
		{
			func_055C06(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
			return;
		}
		func_055C20(a0);
		func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
		return;
	}
	if (zero)
	{
		*p_d0 = 3u;
		func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
		io_write8(a0 + 0x24u, 0u);
		io_write8(a0 + 6u, 8u);
	}
}

void func_055F5A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		func_055F60(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a5, p_a6);
}

void func_055F60(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDE7Au);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x4002u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, io_read16(a0 + 0xB4u));
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	count = 0x3Fu;
	func_0554D4(a0, &count, p_d1, p_d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_2, p_a3, p_a5, p_a6, &carry);
	func_053D2A(a0, p_d0, &carry);
	io_write16(a0 + 0xAEu, 0xFFD7u);
	io_write8(a0 + 0x24u, 1u);
	*p_d7 = 0x1Cu;
	*p_a6 = func_00B18C((uint8_t)*p_d7, *p_a6);
	func_055FAA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d7, p_a6);
}

void func_055FAA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d0 = 0;

	d0 = io_read16(a0 + 0x36u) & 0xFu;
	if (d0 == 4u)
	{
		d0 = 0x80u;
		d1 = 8u;
		func_059AD4(a0, &d0, &d1, p_d2, &d3, p_d4, p_count, p_a6);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_055FC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t negative = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + *p_d0;
	negative = t1 >> 15;
	io_write16(a0 + 0x7Cu, t1);
	if (t1 == 0u)
	{
		*p_d0 = 0x40u;
		func_0554D4(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a5, p_a6);
		io_write8(a0 + 6u, 0x10u);
		return;
	}
	if (negative == 0u)
	{
		return;
	}
	func_055D36(a0);
	if ((io_read8(a0 + 0x23u) & 0x40u) == 0u)
	{
		*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		if (io_read16(a0 + 0xACu) < (uint16_t)*p_d0)
		{
			io_write8(a0 + 0x38u, 1u);
			return;
		}
	}
	io_write8(a0 + 0x24u, 0u);
	if ((io_read8(a0 + 0x37u) & 0x40u) == 0u || (io_read8(a0 + 0x36u) & 8u) != 0u)
	{
		return;
	}
	func_055C20(a0);
	io_write8(a0 + 6u, 0x20u);
	if ((io_read8(a0 + 0x23u) & 0x40u) == 0u)
	{
		func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
}

void func_056034(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d1 = *p_d1;
	uint16_t d2 = (uint16_t)*p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint16_t d0 = 0, d4 = 0;

	d1 = func_056196(d1, a0);
	d0 = io_read16(a0 + 0xECu);
	if (io_read8(a0 + 0xAu) == 1u)
	{
		d1 = (d1 & ~0xFFFFu) | 0x10u;
		d2 = 0xFFEFu;
		d3 = 0x14u;
		d4 = 6u;
		if (d0 == 0x1Eu)
		{
			d1 = (d1 & ~0xFFFFu) | 4u;
			d2 = 0xFFF3u;
			d3 = 0x18u;
			d4 = 8u;
			io_write16(a0 + 0x68u, 8u);
			io_write16(a0 + 0x6Au, 4u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - d1);
		io_write16(a0 + 0xAEu, d2);
		io_write16(a0 + 0x64u, d3);
		io_write16(a0 + 0x66u, d4);
	}
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
}

void func_05608C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d0 = 0, ignored = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(a0 + 0x78u) < 0)
	{
		d0 = io_read16(a0 + 0x36u);
		d1 = (d1 & ~0xFFFFu) | d0;
		if ((d0 & 0x8020u) != 0u)
		{
			d0 = 5u;
			func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
			io_write16(a0 + 0xAEu, 0xFFEFu);
			io_write16(a0 + 0x64u, 0xDu);
			io_write16(a0 + 0x66u, 6u);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
		else
		{
			d1 = d1 & ~0xFFF0u;
			if ((uint16_t)d1 == 2u)
			{
				d0 = 5u;
				func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
				io_write16(a0 + 0xAEu, 0xFFEFu);
				io_write16(a0 + 0x64u, 0xDu);
				io_write16(a0 + 0x66u, 6u);
				io_write16(a0 + 0x68u, 0u);
				io_write16(a0 + 0x6Au, 0u);
				io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			}
			else
			{
				d1 = func_056196(d1, a0);
				d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x34u);
				t1 = d0 & 3u;
				d0 = (d0 & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					d0 = io_read16(a0 + 0x36u);
					d0 = d0 & 7u;
					if (d0 == 4u)
					{
						d0 = 0x40u;
						d1 = (d1 & ~0xFFFFu) | 4u;
						func_059B3E((uint16_t)d1, a0, &d0, p_d2, p_d3, p_d4, p_d7, p_a6);
					}
					else
						func_059958(a0, p_d2, p_d3, p_d4, p_d7, p_a6);
				}
				t2 = io_read8(a0 + 0x34u);
				io_write8(a0 + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					d0 = 5u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
					io_write16(a0 + 0xAEu, 0xFFEFu);
					io_write16(a0 + 0x64u, 0xDu);
					io_write16(a0 + 0x66u, 6u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
				}
			}
		}
	}
	else
	{
		d0 = io_read16(a0 + 0x36u);
		d1 = (d1 & ~0xFFFFu) | d0;
		if ((d0 & 0x4010u) != 0u)
		{
			d0 = 5u;
			func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
			io_write16(a0 + 0xAEu, 0xFFEFu);
			io_write16(a0 + 0x64u, 0xDu);
			io_write16(a0 + 0x66u, 6u);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
		else
		{
			d1 = d1 & ~0xFFF0u;
			if ((uint16_t)d1 == 1u)
			{
				d0 = 5u;
				func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
				io_write16(a0 + 0xAEu, 0xFFEFu);
				io_write16(a0 + 0x64u, 0xDu);
				io_write16(a0 + 0x66u, 6u);
				io_write16(a0 + 0x68u, 0u);
				io_write16(a0 + 0x6Au, 0u);
				io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			}
			else
			{
				d1 = func_056196(d1, a0);
				d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x34u);
				t1 = d0 & 3u;
				d0 = (d0 & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					d0 = io_read16(a0 + 0x36u);
					d0 = d0 & 7u;
					if (d0 == 4u)
					{
						d0 = 0x40u;
						d1 = (d1 & ~0xFFFFu) | 4u;
						func_059B3E((uint16_t)d1, a0, &d0, p_d2, p_d3, p_d4, p_d7, p_a6);
					}
					else
						func_059958(a0, p_d2, p_d3, p_d4, p_d7, p_a6);
				}
				t2 = io_read8(a0 + 0x34u);
				io_write8(a0 + 0x34u, t2 - 1u);
				if (t2 == 1u)
				{
					d0 = 5u;
					func_055216(a0, &d0, &d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
					io_write16(a0 + 0xAEu, 0xFFEFu);
					io_write16(a0 + 0x64u, 0xDu);
					io_write16(a0 + 0x66u, 6u);
					io_write16(a0 + 0x68u, 0u);
					io_write16(a0 + 0x6Au, 0u);
					io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
}

void func_056126(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;

	d1 = func_056196(d1, a0);
	d0 = io_read16(a0 + 0xECu);
	if (d0 == 0x21u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	if (io_read8(a0 + 0xAu) == 1u)
	{
		d1 = (d1 & ~0xFFFFu) | 0xFFFCu;
		d2 = 0xFFF3u;
		io_write16(a0 + 0x64u, 6u);
		io_write16(a0 + 0x66u, 0xAu);
		io_write16(a0 + 0x68u, 0u);
		io_write16(a0 + 0x6Au, 0u);
		if (d0 != 0x21u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d1);
			io_write16(a0 + 0xAEu, d2);
		}
		else
		{
			func_0501EC(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, &ignored_2, p_a5, p_a6);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDFFBu);
			io_write8(a0 + 0x35u, 0u);
			io_write8(a0 + 0x12u, 0u);
			io_write8(a0 + 0x13u, 0u);
			func_054898(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a5, p_a6);
			func_053D2A(a0, &d0, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

uint32_t func_056196(uint32_t d1, uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = io_read16(a0 + 0x78u);
	return func_05619A(d0, d1, a0);
}

uint32_t func_05619A(uint16_t d0, uint32_t d1, uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t d1_2 = 0;

	io_write16(a0 + 0x78u, d0);
	io_write16(a0 + 0x7Cu, 0u);
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x36u);
	d1 = d1 & ~0xFFF8u;
	d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - 1u);
	if ((uint16_t)d1 == 1u)
	{
		d1_2 = 0xFC00u;
		func_0561BE(a0, &d1_2, &carry);
		return d1_2;
	}
	if ((uint16_t)d1 != 0u)
		return d1;
	d1_2 = fill_000400_ADDRESS;
	func_0561BE(a0, &d1_2, &carry);
	return d1_2;
}

void func_0561BE(uint32_t a0, uint32_t *p_d1, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
		d1 = (uint16_t)(0u - d1);
	d1 = (int16_t)d1;
	carry = 0u;
	io_write16(a0 + 0x7Cu, d1);
	*p_d1 = d1;
	*p_carry = carry;
}

void func_0561D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	count = 2u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x32u, 0x10u);
	d0_2 = (d0_2 & ~0xFFFFu) | 0x200u;
	if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		d0_2 = (d0_2 & ~0xFFFFu) | (uint16_t)(0u - d0_2);
	io_write16(a0 + 0x78u, d0_2);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056202(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x78u, 0u);
		if (io_read8(a0 + 0x20u) == 3u)
		{
			*p_d0 = 0x25u;
			func_055216(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
			io_write8(a0 + 0x35u, 0x20u);
		}
		else
		{
			io_write16(a0 + 0x32u, 0x3Cu);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056230(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		func_0501E6(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, &ignored_2, p_a5, p_a6);
		io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
		io_write8(a0 + 0x35u, 0u);
		io_write8(a0 + 0x12u, 0u);
		func_054898(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
	}
	else
	{
		d0 = io_read16(a0 + 0x32u);
		d1 = (d1 & ~0xFFFFu) | 1u;
		t2 = d0 & 1u;
		d0 = t2;
		if (t2 != 0u)
			d1 = (d1 & ~0xFFFFu) | (uint16_t)(0u - d1);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d1);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056266(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x12u, 0u);
	io_write8(a0 + 0x2Cu, 3u);
	io_write8(a0 + 0x2Eu, io_read8(a0 + 0x2Eu) + 1u);
	func_053D2A(a0, &ignored, &carry);
	count = 0x34u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_4, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05629A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t negative = 0;
	uint32_t d0 = 0, ignored = 0;
	uint16_t t1 = 0;

	d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + d0;
	negative = t1 >> 15;
	io_write16(a0 + 0x7Cu, t1);
	if (t1 == 0u)
	{
		d0 = 0x40u;
		func_0554D4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a5, p_a6);
	}
	else if (negative)
	{
		func_055D36(a0);
		io_write8(a0 + 0x24u, 0u);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			func_055C4E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	}
	*p_d0 = d0;
}

void func_0562C4(void)
{
}

void func_0562C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint32_t negative = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0;

	d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + d0;
	negative = t1 >> 15;
	io_write16(a0 + 0x7Cu, t1);
	if (t1 == 0u)
	{
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		{
			d0 = 0x12E00CCu;
			func_0554E4(a0, &d0, p_d1, p_d2, p_d4, p_d6, p_a6);
			func_055518(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_4, p_a5, p_a6);
			io_write16(a0 + 0x64u, 8u);
			io_write16(a0 + 0x66u, 0xCu);
			io_write16(a0 + 0x68u, 4u);
			io_write16(a0 + 0x6Au, 0x18u);
		}
	}
	else if (negative)
	{
		func_055D36(a0);
		d0 = io_read16(a0 + 0x54u);
		t2 = io_read16(a0 + 0xE0u);
		t3 = d0;
		d0 = (uint16_t)(t3 - t2);
		if (t3 <= t2)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0xE0u));
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write16(a0 + 0xD4u, 0u);
			io_write8(a0 + 0xE5u, 0u);
			io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
			d0 = io_read16(a0 + 0x36u);
			d0 = d0 & 7u;
			if (d0 == 4u)
			{
				d0 = 0x5Bu;
				*p_d1 &= ~0xFFFFu;
				func_059AD4(a0, &d0, p_d1, p_d2, &ignored, p_d4, &ignored_2, &ignored_3);
			}
			io_write8(a0 + 0x35u, 0u);
			io_write8(a0 + 0x12u, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB3FDu);
			d0 = (d0 & ~0xFFFFu) | 0x513Eu;
			func_0551FC(a0, &d0, p_d1, p_d2, p_d4, p_d6, p_a2, p_a6);
			func_055518(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_4, p_a5, p_a6);
			func_0599C0(a0, &d0, p_d1, p_d3, p_d4, &d5, p_d6, p_d7, p_a6);
			io_write16(a0 + 0x64u, 8u);
			io_write16(a0 + 0x66u, 0xBu);
			io_write16(a0 + 0x68u, 0u);
			io_write16(a0 + 0x6Au, 0x21u);
		}
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056390(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	if ((io_read8(a0 + 0x22u) & 2u) == 0u)
	{
		io_write8(a0 + 0x13u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x10u);
		d0_2 = io_read16(a0 + 0x22u);
		d0_2 = d0_2 & 0x8000u;
		stack = d0_2;
		io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
		func_0556F0(a0, &ignored, p_d1, p_d2, p_d4, p_d6, p_d7, p_a2, &ignored_2, p_a5, p_a6, &carry);
		*p_d0 = stack;
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | *p_d0);
		io_write8(a0 + 0x35u, 0x18u);
	}
}

void func_0563CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((io_read8(a0 + 0x22u) & 2u) != 0u)
		return;
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x35u, 6u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x802u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xBE7Fu);
	carry = func_054C78(a0);
	*p_d0 = 0x5Eu;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x10u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056408(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(a0 + 0x13u, 0u);
	func_053D2A(a0, &ignored, &carry);
	func_0501E6(a0, &ignored, &ignored_2, p_d2, &ignored_3, p_d4, p_d6, &ignored_4, &ignored_5, &ignored_6, &ignored_7, p_a6);
	io_write16(a0 + 0x78u, io_read16(a0 + 0xB2u));
	io_write8(a0 + 0x32u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 2u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
	io_write8(a0 + 0x35u, 1u);
	func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored_6, p_a5, p_a6, &carry);
}

void func_05642E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x6Du, 0u);
	io_write8(a0 + 0x35u, 4u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x800u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	func_055D9E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored, &ignored_2, p_a5, p_a6);
	carry = func_054C78(a0);
}

void func_056442(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(a0 + 0x13u, 0u);
	func_054CFC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a5, p_a6, &carry);
}

void func_056456(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(a0 + 0x13u, 0u);
	func_054D8C(a0, &ignored, &ignored_2, p_d2, &ignored_3, p_d4, p_d6, &ignored_4, p_a2, &ignored_5, &ignored_6, p_a6, &carry);
	func_054D52(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_5, p_a5, p_a6, &carry);
}

void func_056470(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	d2 = (d2 & ~0xFFu) | io_read8(a0 + 0x13u);
	d2 = (d2 & ~0xFFu) | (uint8_t)(d2 - 1u);
	*p_d0 = io_read16(a0 + 0xB2u);
	io_write8(a0 + 0x13u, 0u);
	func_05517E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05648E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t t1 = 0;

	*p_d0 = io_read16(a0 + 0x22u);
	t1 = *p_d0 & 0x1200u;
	*p_d0 = t1;
	if (t1 != 0u)
	{
		return;
	}
	io_write8(a0 + 0x13u, 0u);
	func_054EBC(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	io_write8(a0 + 0x34u, 2u);
	io_write8(a0 + 0x35u, 3u);
	io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x2000u);
	io_write8(a0 + 0x13u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0564A2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	if (io_read8(a0 + 0xAu) != 0u)
		return;
	io_write16(a0 + 0x32u, 0x34u);
	func_0564AE(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0564AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t d0 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x35u, 0x21u);
	d0 = 0x80u;
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
		d0 = (uint16_t)(0u - d0);
	io_write16(a0 + 0x78u, d0);
	io_write16(a0 + 0x7Cu, 0x300u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d0 = 0x44u;
	func_0554D4(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0564DC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	func_05653E(a0);
	d0 = io_read16(a0 + 0x7Eu);
	t1 = io_read16(a0 + 0x7Cu) + d0;
	io_write16(a0 + 0x7Cu, t1);
	if ((int16_t)t1 < 0)
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			func_01CCD6(a0);
			io_write16(a0 + 0xD4u, 0u);
			io_write8(a0 + 0xE5u, 0u);
			func_0519AC(*p_d7, a0);
			if (io_read16(a0 + 0x32u) == 0u)
			{
				func_0501E6(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, &ignored_2, p_a5, p_a6);
				io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
				io_write8(a0 + 0x35u, 0u);
				io_write8(a0 + 0x12u, 0u);
				func_054898(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
			}
			else
			{
				d0 = 4u;
				func_0554D4(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_2, p_a5, p_a6);
				io_write8(a0 + 0x34u, 4u);
				io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			}
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056524(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	func_05653E(a0);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		if (io_read16(a0 + 0x32u) == 0u)
		{
			func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, &ignored_2, p_a5, p_a6);
			io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
			io_write8(a0 + 0x35u, 0u);
			io_write8(a0 + 0x12u, 0u);
			func_054898(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
		}
		else
		{
			io_write8(a0 + 0xBu, io_read8(a0 + 0xBu) ^ 0x10u);
			func_0564AE(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05653E(uint32_t a0)
{
	if (io_read16(a0 + 0x32u) != 0u)
		io_write16(a0 + 0x32u, io_read16(a0 + 0x32u) - 1u);
}

void func_05654A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t a0 = *p_a0;

	io_write8(a0 + 0x32u, 0u);
	d0 = IN_PAGE(d0, io_read8(a0 + 0x35u));
	d0 = LINKED(d0, d0 & 0xFFu);
	d0 = LINKED(d0, (uint16_t)(d0 << 2));
	switch ((uint16_t)d0)
	{
	case 0:
		func_0565B0(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d7, p_a6);
		break;
	case 4:
		func_0565D4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		break;
	case 8:
		func_056634(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		break;
	case 12:
		func_056654(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		break;
	case 16:
		func_056692(a0, &d0, p_d7, p_a6);
		break;
	case 20:
		func_0566E4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
		break;
	case 24:
		func_056738(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		break;
	case 28:
		func_056774(a0, p_d7, p_a6);
		break;
	case 32:
		func_05677E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		break;
	case 36:
		func_056794(a0);
		break;
	case 40:
		func_0567A6(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
		break;
	case 44:
		func_0567D0(a0, &d0, p_d7, p_a6);
		break;
	case 48:
		func_0567DA(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
		break;
	case 52:
		func_056822(a0);
		break;
	case 56:
		func_056838(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
		break;
	case 60:
		func_05688E(&d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &a0, p_a2, p_a3, p_a5, p_a6);
		break;
	case 64:
		func_05690A(&d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a5, p_a6);
		break;
	case 68:
		func_05695A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
		break;
	case 72:
		func_0569AA(a0, &d0, p_d7, p_a6);
		break;
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a0 = a0;
}

void func_0565B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d0_2 = 0;

	if (io_read8(a0 + 0xAu) != 0u)
		return;
	func_055FAA(a0, &d0_2, &d1, p_d2, &d3, p_d4, p_count, p_a6);
	io_write16(a0 + 0x78u, io_read16(a0 + 0xB2u));
	io_write16(a0 + 0x7Cu, 0x200u);
	io_write16(a0 + 0x7Eu, 0xFFE0u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0_2 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0565D4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x7Cu);
	*p_d0 = (*p_d0 & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0)
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			func_0565E8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
	}
}

void func_0565E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = 0;

	d0 = 0x2Bu;
	func_0554D4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
	io_write8(a0 + 0x34u, 4u);
	io_write8(a0 + 0x35u, 2u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	*p_d7 = func_0519AC(*p_d7, a0);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x10u);
	io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x10u);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
	d0 = d0 & ~0xFFF8u;
	if ((uint16_t)d0 == 4u)
	{
		d0 = (d0 & ~0xFFFFu) | 0x2Bu;
		*p_d1 &= ~0xFFFFu;
		func_059AD4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d7, p_a6);
	}
	*p_d0 = d0;
}

void func_056634(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_d0 = 0x2Cu;
	func_0554D4(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
	io_write16(a0 + 0x7Cu, 0x180u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056654(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x7Cu);
	*p_d0 = (*p_d0 & ~0xFFFFu) | t1;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	func_055D36(a0);
	if ((io_read8(a0 + 0x37u) & 0x40u) == 0u)
	{
		return;
	}
	*p_d0 = 0x2Du;
	func_0554D4(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, p_a3, p_a5, &ignored_2);
	func_0519AC(ignored, a0);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x34u, 0x20u);
	io_write8(a0 + 0x35u, 4u);
	func_04F8C4(a0);
	func_0569B6(a0, p_count, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056692(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		func_056698(a0, p_d0, p_d7, p_a6, &carry);
}

void func_056698(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	a1 = a0;
	count = 5u;
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write8(a1 + 0x74u, 0u);
		io_write16(a1 + 6u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write16(a0 + 0x60u, 0u);
	a1 = io_read32(a0 + 0xE6u);
	mem_write8(a1 + 0x14u, 4u);
	mem_write8(a1 + 0x11u, 0u);
	mem_write8(a1 + 0x10u, mem_read8(a1 + 0x10u) & 0x7Fu);
	io_write8(a0 + 0xE5u, 0u);
	io_write8(a0 + 0x16u, 0u);
	func_0569B6(a0, p_count, p_a6);
	carry = 0u;
	*p_d0 = io_read8(a0 + 0xFFu);
	unk_104174 |= shl32(1u, (int)(*p_d0 & 7u));
	*p_carry = carry;
}

void func_0566E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d0_2 = 0;

	if (io_read8(a0 + 0xAu) != 0u)
		return;
	io_write16(a0 + 0xACu, io_read16(a0 + 0x54u) - 0x18u);
	io_write8(a0 + 0xE5u, 1u);
	io_write8(a0 + 0x24u, 1u);
	io_write8(a0 + 0x38u, 1u);
	io_write16(a0 + 0x7Cu, 0xFF00u);
	io_write16(a0 + 0x7Eu, 0xFF80u);
	d0_2 = 8u;
	func_055216(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x800u);
	d0_2 = 0x10u;
	if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
		d0_2 = (uint16_t)(0u - d0_2);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0_2);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056738(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint16_t d0_2 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		if ((uint16_t)*p_d0 <= io_read16(a0 + 0xACu))
		{
			io_write8(a0 + 0x24u, 0u);
			if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
			{
				d0_2 = 8u;
				if ((io_read8(a0 + 0xBu) & 0x10u) == 0u)
					d0_2 = (uint16_t)(0u - d0_2);
				io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0_2);
				io_write8(a0 + 0xBu, io_read8(a0 + 0xBu) ^ 0x10u);
				func_0565E8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
				return;
			}
		}
	}
}

void func_056774(uint32_t a0, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x34u, 0x20u);
	io_write8(a0 + 0x35u, 4u);
	func_04F8C4(a0);
	func_0569B6(a0, p_count, p_a6);
}

void func_05677E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x7Cu);
	*p_d0 = (*p_d0 & ~0xFFFFu) | t1;
	if ((int16_t)t1 >= 0)
	{
		return;
	}
	*p_d0 = 0x2Au;
	func_0554D4(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
	io_write8(a0 + 0x35u, 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056794(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x32u, 0x40u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
}

void func_0567A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0554CC(a0, &d2, p_d4, p_count_3, &ignored);
	*p_d0 = 0x21u;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, p_a2, p_a3, p_a5, &ignored, &carry);
	io_write16(a0 + 0x94u, 0x40u);
	io_write16(a0 + 0x90u, 0x40u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_0569B6(a0, p_count, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0567D0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t carry = 0;

	if (io_read8(a0 + 0x17u) == 0u)
		func_056698(a0, p_d0, p_d7, p_a6, &carry);
}

void func_0567DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		return;
	func_055D36(a0);
	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	if (io_read16(a0 + 0xE0u) < (uint16_t)*p_d0)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0xE0u));
	func_0567F6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0567F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x10u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0xC0Au);
	*p_d0 = (uint8_t)(0x3Au + io_read8(a0 + 0xD4u));
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056822(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) < 0x10u)
	{
		io_write16(a0 + 0x50u, 0x10u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x10u);
	}
}

void func_056838(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;

	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		return;
	func_055D36(a0);
	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	if (io_read16(a0 + 0xE0u) < (uint16_t)*p_d0)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0xE0u));
	io_write16(a0 + 0x7Au, 0xFFF0u);
	io_write8(a0 + 0x35u, 0xFu);
	*p_d0 = 0x49u;
	func_056862(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056862(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0xC0Au);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x10u);
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &ignored_5);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, p_a3, p_a5, &ignored_5, &carry);
	func_059A26(a0, p_d0, p_d1, p_d3, p_d4, &d5, p_d6, &ignored_2, &ignored_5);
	func_0569B6(a0, p_count, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05688E(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint16_t t1 = 0;

	t1 = io_read16(*p_a0 + 0x78u);
	d0 = (d0 & ~0xFFFFu) | t1;
	if (t1 == 0u)
		func_0568C8(&d0, p_d7, p_a0, p_a6);
	else
	{
		if ((int16_t)io_read16(*p_a0 + 0x78u) < 0)
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
		if ((uint16_t)d0 >= 0x11u)
			func_0568C8(&d0, p_d7, p_a0, p_a6);
		else
		{
			d0 = 0x53u;
			func_0568A0(&d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a0, p_a2, p_a3, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0568A0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x80u);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) | 0x80u);
	io_write8(a0 + 0x103u, io_read8(a0 + 0x103u) | 0x80u);
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &ignored_5);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, p_a3, p_a5, &ignored_5, &carry);
	func_05993C(a0);
	func_0568C8(p_d0, p_d7, &a0, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a0 = a0;
}

void func_0568C8(uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;

	func_0569B6(a0, p_d7, p_a6);
	*p_d7 = func_014346(*p_d7, a0);
	if (io_read16(a0 + 0x50u) < 0x70u)
	{
		if (a0 == SPRITE_RAM + 0x1C80u || a0 == SPRITE_RAM + 0x1F80u || a0 == SPRITE_RAM + 0x2280u || a0 == SPRITE_RAM + 0x2580u)
			func_056698(a0, p_d0, p_d7, p_a6, &carry);
		else
		{
			a0 -= 0x100u;
			func_056698(a0, p_d0, p_d7, p_a6, &carry);
		}
	}
	*p_a0 = a0;
}

void func_05690A(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t a0 = *p_a0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x30u);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0xE1u);
	if ((uint16_t)d0 >= 2u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x2Cu);
		if ((uint16_t)d0 >= 2u)
			func_050AD8(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_a2, p_a3, p_a5, &ignored);
	}
	t1 = io_read16(a0 + 0x78u);
	d0 = (d0 & ~0xFFFFu) | t1;
	if (t1 == 0u)
		func_0568C8(&d0, p_d7, &a0, p_a6);
	else
	{
		if ((int16_t)io_read16(a0 + 0x78u) < 0)
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
		if ((uint16_t)d0 >= 0x11u)
			func_0568C8(&d0, p_d7, &a0, p_a6);
		else
		{
			io_write8(a0 + 0x203u, io_read8(a0 + 0x203u) | 0x80u);
			io_write8(a0 + 0x283u, io_read8(a0 + 0x283u) | 0x80u);
			io_write8(a0 + 0x303u, io_read8(a0 + 0x303u) | 0x80u);
			d0 = 0x60u;
			func_0568A0(&d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &a0, p_a2, p_a3, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a0 = a0;
}

void func_05695A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	func_055D36(a0);
	if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		func_056968(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056968(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t d0 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_01CCD6(a0);
	d0 = (uint16_t)(io_read16(a0 + 0xAEu) + 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
	io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) - d0);
	*p_d0 = 0x22u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, &ignored_5);
	count = 0x5Bu;
	func_05552E(a0, &count, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_6, p_a3, p_a5, &ignored_5);
	func_050B64(a0, p_d0, p_d1, p_a6);
	io_write16(a0 + 0x32u, 0x40u);
	*p_d7 = 0xBu;
	*p_a6 = func_00B18C((uint8_t)*p_d7, *p_a6);
	io_write8(a0 + 0x35u, 9u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0569AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0569B6(a0, &ignored, &ignored_2);
	func_056698(a0, p_d0, p_d7, p_a6, &carry);
}

void func_0569B6(uint32_t a0, uint32_t *p_count, uint32_t *p_a6)
{
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	a6 = io_read32(a0 + 0x1Cu);
	count = 7u;
	do
	{
		mem_write16(a6, 0u);
		mem_write16(a6 + 2u, 0u);
		mem_write16(a6 + 0x60u, 0u);
		mem_write16(a6 + 6u, 0u);
		mem_write8(a6 + 0x22u, 0u);
		a6 += 0x80u;
		t1 = count - 1u;
		count = t1;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_a6 = a6;
}

void func_0569DA(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t jump_target = 0;

	io_write8(*p_a0 + 0x37u, io_read8(*p_a0 + 0x37u) & 0xCFu);
	io_write8(*p_a0 + 0x32u, 0u);
	*p_d0 = IN_PAGE(*p_d0, io_read8(*p_a0 + 0x35u));
	*p_d0 = LINKED(*p_d0, *p_d0 & 0xFFu);
	*p_d0 = LINKED(*p_d0, (uint16_t)(*p_d0 << 2));
	jump_target = code_table_0569fa[(uint16_t)*p_d0 / 4u];
	switch (jump_target)
	{
	case func_056B72_ADDRESS:
		func_056B72(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056B82_ADDRESS:
		func_056B82(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056C04_ADDRESS:
		func_056C04(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056C72_ADDRESS:
		func_056C72(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_056D3A_ADDRESS:
		func_056D3A(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_056D48_ADDRESS:
		func_056D48(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_056D6A_ADDRESS:
		func_056D6A(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056DBC_ADDRESS:
		func_056DBC(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_056DD8_ADDRESS:
		func_056DD8(*p_a0, p_d2, p_d3, p_d4, p_a6);
		return;
	case func_056E18_ADDRESS:
		func_056E18(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056E30_ADDRESS:
		func_056E30(*p_a0, p_d2, p_d3, p_d4, p_a6);
		return;
	case func_056E4C_ADDRESS:
		func_056E4C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056E70_ADDRESS:
		func_056E70(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056ECA_ADDRESS:
		func_056ECA(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_056F3C_ADDRESS:
		func_056F3C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057054_ADDRESS:
		func_057054(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057078_ADDRESS:
		func_057078(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05719E_ADDRESS:
		func_05719E(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0571C2_ADDRESS:
		func_0571C2(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_05721A_ADDRESS:
		func_05721A(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057240_ADDRESS:
		func_057240(p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a0, p_a6);
		return;
	case func_0572E8_ADDRESS:
		func_0572E8(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0573CA_ADDRESS:
		func_0573CA(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057482_ADDRESS:
		func_057482(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0574D4_ADDRESS:
		func_0574D4();
		return;
	case func_057504_ADDRESS:
		func_057504(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057558_ADDRESS:
		func_057558(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057564_ADDRESS:
		func_057564(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057574_ADDRESS:
		func_057574();
		return;
	case func_057576_ADDRESS:
		func_057576(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0575B2_ADDRESS:
		func_0575B2(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0575FE_ADDRESS:
		func_0575FE(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05762C_ADDRESS:
		func_05762C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057654_ADDRESS:
		func_057654(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_05768C_ADDRESS:
		func_05768C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0576DC_ADDRESS:
		func_0576DC(*p_a0);
		return;
	case func_0576F6_ADDRESS:
		func_0576F6(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0576FE_ADDRESS:
		func_0576FE(*p_a0);
		return;
	case func_057726_ADDRESS:
		func_057726(*p_a0);
		return;
	case func_057738_ADDRESS:
		func_057738(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05774C_ADDRESS:
		func_05774C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057762_ADDRESS:
		func_057762(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_05777E_ADDRESS:
		func_05777E(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05779C_ADDRESS:
		func_05779C(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057880_ADDRESS:
		func_057880(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_05799A_ADDRESS:
		func_05799A(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_0579D6_ADDRESS:
		func_0579D6(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057A16_ADDRESS:
		func_057A16(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057A70_ADDRESS:
		func_057A70(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057A92_ADDRESS:
		func_057A92(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057AA8_ADDRESS:
		func_057AA8(d7, *p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057B3E_ADDRESS:
		func_057B3E(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057BAC_ADDRESS:
		func_057BAC(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057C04_ADDRESS:
		func_057C04(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057C54_ADDRESS:
		func_057C54(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057C88_ADDRESS:
		func_057C88(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057CD0_ADDRESS:
		func_057CD0(*p_a0);
		return;
	case func_057CDC_ADDRESS:
		func_057CDC(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057D3E_ADDRESS:
		func_057D3E(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057D72_ADDRESS:
		func_057D72(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057DBA_ADDRESS:
		func_057DBA(*p_a0);
		return;
	case func_057DCA_ADDRESS:
		func_057DCA(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057E56_ADDRESS:
		func_057E56(*p_a0);
		return;
	case func_057E80_ADDRESS:
		func_057E80(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057E94_ADDRESS:
		func_057E94(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057EB4_ADDRESS:
		func_057EB4(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057F14_ADDRESS:
		func_057F14(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_057F60_ADDRESS:
		func_057F60(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057F86_ADDRESS:
		func_057F86(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_057FA6_ADDRESS:
		func_057FA6(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_057FC8_ADDRESS:
		func_057FC8(*p_a0, p_d2, p_d3);
		return;
	case func_057FD4_ADDRESS:
		func_057FD4(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_058018_ADDRESS:
		func_058018(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_058076_ADDRESS:
		func_058076(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0580BE_ADDRESS:
		func_0580BE(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_058104_ADDRESS:
		func_058104(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_05812A_ADDRESS:
		func_05812A(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_058158_ADDRESS:
		func_058158(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_058184_ADDRESS:
		func_058184(*p_a0);
		return;
	case func_05818C_ADDRESS:
		func_05818C(*p_a0, a2, p_d0, p_d2, p_d3, p_d4, p_d5, p_a6);
		return;
	case func_058206_ADDRESS:
		func_058206(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_05823A_ADDRESS:
		func_05823A(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_0582D8_ADDRESS:
		func_0582D8(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_058380_ADDRESS:
		func_058380(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_05839C_ADDRESS:
		func_05839C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0583E0_ADDRESS:
		func_0583E0(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058420_ADDRESS:
		func_058420(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0584C6_ADDRESS:
		func_0584C6(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05855C_ADDRESS:
		func_05855C(*p_a0);
		return;
	case func_058572_ADDRESS:
		func_058572(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0585E4_ADDRESS:
		func_0585E4(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_0586BC_ADDRESS:
		func_0586BC(*p_a0, a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_05873C_ADDRESS:
		func_05873C(*p_a0, p_d0, p_a6);
		return;
	case func_058768_ADDRESS:
		func_058768();
		return;
	case func_0587E0_ADDRESS:
		func_0587E0(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
		return;
	case func_0587FA_ADDRESS:
		func_0587FA(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_05882E_ADDRESS:
		func_05882E(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	case func_058850_ADDRESS:
		func_058850(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058864_ADDRESS:
		func_058864(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058886_ADDRESS:
		func_058886(*p_a0);
		return;
	case func_058894_ADDRESS:
		func_058894(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0588D6_ADDRESS:
		func_0588D6(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0588F4_ADDRESS:
		*p_d0 = func_0588F4(*p_a0);
		return;
	case func_05890A_ADDRESS:
		func_05890A(*p_a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058936_ADDRESS:
		func_058936(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058958_ADDRESS:
		func_058958(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_05898C_ADDRESS:
		func_05898C(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0589B0_ADDRESS:
		func_0589B0(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_0589E6_ADDRESS:
		func_0589E6(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		return;
	case func_058A02_ADDRESS:
		func_058A02(*p_a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	}
}

void func_056B72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = 0;

	func_0519C6(a0);
	func_056BDC(a0);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0x3FFFu);
	func_056B82(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056B82(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = 0, d7 = 0, ignored = 0;

	io_write8(a0 + 0x38u, 2u);
	io_write8(a0 + 0xE4u, io_read8(a0 + 6u));
	io_write8(a0 + 6u, 4u);
	func_01CCD6(a0);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x6Cu, 0u);
	func_056C5C(a0, p_d6, &d7, &ignored);
	func_056BA6(d7, a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056BA6(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t d5 = 0;
	uint32_t a4 = 0, ignored = 0;

	func_014798(&ignored, p_d6, &d7);
	d5 = 0x200u;
	*p_d4 = (*p_d4 & ~0xFFFFu) | (uint16_t)d7;
	a4 = a0;
	func_014904(d5, a4, p_d4, p_d6);
	func_056BBA(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_056BBA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	d0 = 0x26u;
	func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, &ignored_6, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
	d0 = 0u;
	if ((int16_t)io_read16(a0 + 0x78u) < 0)
		d0 = 0x10u;
	io_write8(a0 + 0xBu, d0);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056BDC(uint32_t a0)
{
	uint32_t a5 = 0;

	a5 = io_read32(a0 + 0xDCu);
	if (mem_read8(a5 + 0x43u) == 0u)
	{
		if ((io_read8(a0 + 0x27u) & 2u) != 0u)
			mem_write8(a5 + 0x43u, 1u);
		return;
	}
	if ((io_read8(a0 + 0x27u) & 1u) == 0u)
		return;
	mem_write8(a5 + 0x43u, 0u);
}

void func_056C04(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t carry = 0;
	uint32_t a5 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0;

	func_056C5C(a0, p_d6, &d7, &a5);
	if ((uint16_t)(d7 + 3u) < 7u)
	{
		stack = a5;
		*p_count = 0x153u;
		func_0554D4(a0, p_count, p_d1, &d2, &ignored, &d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
		func_055526(a0, &ignored_5, p_d1, &d2, p_d3, &d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		a5 = stack;
		func_059EA2(a0, p_count, &carry);
		d4 = (d4 & ~0xFFFFu) | mem_read16(a5 + 0x50u);
		io_write16(a0 + 0x50u, d4);
		io_write16(a0 + 0x52u, 0u);
		d5 = mem_read16(a5 + 0x54u);
		io_write16(a0 + 0x54u, d5);
		io_write16(a0 + 0x56u, 0u);
		func_01CCD6(a0);
		mem_write8(a5 + 0x42u, 1u);
		io_write8(a0 + 6u, 2u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_056C5C(uint32_t a0, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint16_t d6 = 0, d7 = 0;
	uint32_t a5 = 0;

	a5 = io_read32(a0 + 0xDCu);
	d6 = (uint16_t)(mem_read16(a5 + 0x50u) - io_read16(a0 + 0x50u));
	d7 = (uint16_t)(mem_read16(a5 + 0x54u) - io_read16(a0 + 0x54u));
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_a5 = a5;
}

void func_056C72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a5 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	a5 = io_read32(a0 + 0xDCu);
	if (mem_read8(a5 + 0x31u) == 5u)
	{
		io_write8(a0 + 0xBu, 0u);
		if (mem_read8(a5 + 0x43u) == 0u)
		{
			count = 0xA5u;
			func_0554D4(a0, &count, p_d1, &d2, &ignored_5, p_d4, p_d6, &ignored, &ignored_3, &ignored_4, &ignored_6);
			*p_d0 = 0x28u;
			func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, &ignored_6, &carry);
			io_write8(a0 + 0x35u, 0xBu);
			if (unk_104300 == 2u)
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
				mem_write8(io_read32(a0 + 0xDCu) + 0x42u, 1u);
				io_write8(a0 + 6u, 4u);
			}
			if ((io_read8(a0 + 0x27u) & 2u) != 0u)
			{
				mem_write8(io_read32(a0 + 0xDCu) + 0x43u, 2u);
				func_059E0C(a0, p_d3, p_d4, p_a6);
			}
			else
				func_059DB0(a0, p_d3, p_d4, p_a6);
		}
		else if (unk_104300 == 2u)
		{
			*p_d0 = 0x27u;
			func_055216(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
			io_write8(a0 + 0x34u, 0x10u);
			io_write16(a0 + 0x7Cu, 0xFF00u);
			io_write8(a0 + 0x35u, 3u);
			mem_write8(io_read32(a0 + 0xDCu) + 0x42u, 1u);
			io_write8(a0 + 6u, 4u);
		}
		else
			func_056C92(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056C92(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	*p_d0 = 0x29u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, &ignored_6, &carry);
	io_write8(a0 + 0x35u, 4u);
	if ((io_read8(a0 + 0x27u) & 1u) != 0u)
	{
		mem_write8(io_read32(a0 + 0xDCu) + 0x43u, 2u);
		func_059E0C(a0, p_d3, p_d4, p_a6);
	}
	else
		func_059D54(a0, p_d3, p_d4, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056D3A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write16(a0 + 0x7Cu, 0u);
	func_056C92(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056D48(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0xAu) != 0u)
		return;
	*p_d0 = 0x2Au;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_d0 = 0x2Bu;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0x34u, 0x2Cu);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056D6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t a5 = 0, d0_2 = 0, d1_2 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		d1_2 = 0u;
		d2_2 = 0x10u;
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
		if ((uint16_t)d0 != 0xAEu)
			d2_2 = (uint8_t)(d2_2 + 1u);
		stack_8 = d1_2;
		stack = d2_2;
		func_0552D6(a0, &d0, &ignored_6, &d5, &ignored_4, &a5, p_a6);
		*p_d1 = stack_8;
		*p_d2 = stack;
		io_write16(a5 + 0x58u, *p_d1);
		io_write16(a5 + 0x5Au, *p_d2);
	}
	else
	{
		d0_2 = 0x2Cu;
		func_055216(a0, &d0_2, p_d1, p_d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
		func_055526(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
		if (io_read8(a0 + 0x20u) >= 2u)
			io_write8(a0 + 0x35u, 7u);
		else
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_056DBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(a0 + 0xAu) != 0u)
		return;
	*p_d0 = 0x2Du;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0x35u, 9u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056DD8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;

	if (io_read8(a0 + 0x20u) == 3u)
	{
		if (io_read16(a0 + 0xECu) == 0xB4u && io_read8(a0 + 0xAu) == 1u)
		{
			func_059C66(a0, &d3, p_d4, p_a6, &carry);
			if (carry == 0u)
				io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
	}
	else if (io_read8(a0 + 0xAu) == 0u)
	{
		func_059CD2(a0, &d2, &d3, p_d4, p_a6, &carry);
		if (carry == 0u)
		{
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			io_write8(a0 + 0x34u, 0x2Cu);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_056E18(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x20u) == 3u)
	{
		if (io_read8(a0 + 0xAu) == 0u)
			func_056E52(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	}
	else
	{
		t1 = io_read8(a0 + 0x34u);
		io_write8(a0 + 0x34u, t1 - 1u);
		if (t1 == 1u)
		{
			d0_2 = 0x2Du;
			func_055216(a0, &d0_2, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
			func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, p_a6, &carry);
			io_write8(a0 + 0x35u, 9u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056E30(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;

	if (io_read16(a0 + 0xECu) != 0xB9u || io_read8(a0 + 0xAu) != 1u)
		return;
	func_059BCC(a0, p_d2, &d3, p_d4, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_056E4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	if (io_read8(a0 + 0xAu) == 0u)
		func_056E52(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056E52(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t a5 = 0;

	io_write8(a0 + 0x35u, 0xCu);
	a5 = io_read32(a0 + 0xDCu);
	mem_write8(a5 + 0x42u, 1u);
	*p_d0 = 2u;
	if (mem_read8(a5 + 0x43u) != 2u)
		func_056E9C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	else
	{
		*p_d0 = 1u;
		func_056E9C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056E70(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t extend = 0;
	uint32_t a5 = 0, a6_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0x17u) == 0u)
	{
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		a6_2 = child_script_0682ce_ADDRESS;
		func_013D4C(a0, a6_2, &ignored, &d2, &ignored_2, p_d4, p_d5, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &extend);
		a5 = io_read32(a0 + 0xDCu);
		mem_write8(a5 + 0x42u, 2u);
		*p_d0 = 3u;
		if (mem_read8(a5 + 0x43u) != 2u)
			func_056E9C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		else
		{
			*p_d0 = 1u;
			func_056E9C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056E9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	func_051E70(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	func_059E68(a0);
	func_0519C6(a0);
	*p_d0 = 0x27u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_6, &ignored_7, &ignored_2, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_6, &ignored_2, &ignored_4, p_a6, &carry);
	io_write8(a0 + 6u, 4u);
	io_write16(a0 + 0x7Cu, 0xFE00u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056ECA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	*p_d6 = 0u;
	d7 = 0xFFDFu;
	*p_d0 = 0u;
	func_05A022(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a2, &ignored, &ignored_2, p_a6, &carry);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
		func_01CCD6(a0);
		carry = func_054C78(a0);
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x2Cu, 0u);
		io_write16(a0 + 0x22u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x178u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
		io_write8(a0 + 0x12u, 0u);
		io_write8(a0 + 0x6Cu, 1u);
		func_04F8BE(a0);
		io_write8(a0 + 0x31u, 3u);
		io_write8(a0 + 0x35u, 0u);
		io_write8(a0 + 6u, io_read8(a0 + 0xE4u));
		func_0501E6(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_2, p_a6);
		func_056F28(a0);
	}
}

void func_056F28(uint32_t a0)
{
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x40u);
	io_write8(a0 + 0x25u, 2u);
}

void func_056F3C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0, t2 = 0;

	if (io_read16(a0 + 0x7Cu) == 0u)
	{
		d0 = 0x12E00CCu;
		func_0554D8(a0, &d0, p_d1, &d2, p_d4, p_d6, p_a6);
		func_055518(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_4, &ignored_5, p_a6);
	}
	else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
		t1 = io_read16(a0 + 0xE0u);
		t2 = d0;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(t2 - t1);
		if (t2 <= t1)
		{
			d0 = (d0 & ~0xFFFFu) | 0x513Eu;
			func_0551F2(a0, &d0, p_d1, &d2, p_d4, p_d6, &ignored, p_a6);
			d0 = 0x1120101u;
			func_055532(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
			io_write16(a0 + 0x54u, io_read16(a0 + 0xE0u));
			func_056F28(a0);
			*p_d1 = func_056FF6(*p_d1, a0);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_056F7C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0, d0 = 0, d1_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	d0 = (uint16_t)(io_read16(a0 + 0xECu) - 0xCDu);
	if (d0 >= 8u)
	{
		d0 = (uint16_t)(d0 - 0x51u);
		if (d0 >= 8u)
			d0 = (uint16_t)(d0 - 0x11u);
	}
	d1 = (d1 & ~0xFFFFu) | 0xCDu;
	if ((io_read8(a0 + 0x27u) & 2u) != 0u)
		d1 = (d1 & ~0xFFFFu) | 0x12Fu;
	d0 = (uint16_t)(d0 + d1);
	stack = d1;
	d1_2 = io_read8(a0 + 0xAu);
	func_055500(a0, &d0, &d1_2, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
	d0 = 0x1120101u;
	func_055532(a0, &d0, &ignored_5, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_6, &ignored_3, p_a5, p_a6, &carry);
	d1_2 = stack;
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - d1_2);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	a1 = 0x66188u;
	if ((io_read8(a0 + 0x27u) & 2u) != 0u)
		a1 = steve_scripts_81_ADDRESS;
	io_write32(a0 + 0x48u, a1 + (uint16_t)d0);
	d1_2 = func_056FF6(d1_2, a0);
	*p_d0 = d0;
	*p_d1 = d1_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}
