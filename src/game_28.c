/**
 *    Name:        game_28.c
 *    Description: the game's functions, part 28 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0540CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x4037u;
	*p_d2 = 0xF300E6u;
	func_05412C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0540D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x4D44u;
	*p_d2 = 0x10E00FEu;
	func_05412C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0540E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x4138u;
	*p_d2 = 0xF700E9u;
	func_05412C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0540EE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x4F46u;
	*p_d2 = 0x1160104u;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x6E6Eu;
		*p_d2 = 0x17C017Cu;
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05410E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x3F36u;
	*p_d2 = 0xEF00E3u;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x6F6Fu;
		*p_d2 = 0x17F017Fu;
		func_05412C(a0, &d0, &d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05412C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint8_t d7 = (uint8_t)*p_d7;
	uint32_t a5 = *p_a5;
	uint32_t carry = *p_carry;
	uint32_t a5_2 = 0, d0_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	if (d7 != 0u)
	{
		stack = d2;
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
		d0_2 = stack;
		func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
		func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
	}
	else
	{
		io_write8(a0 + 0xCCu, io_read8(a0 + 0x26u));
		carry = func_0595C4(a0);
		if (carry)
		{
			stack = d2;
			func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
			d0_2 = stack;
			func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
			func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
		}
		else
		{
			func_0595DC(a0, &a5, p_a6, &carry);
			if (carry)
			{
				stack = d2;
				func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
				d0_2 = stack;
				func_055532(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, &ignored_5, p_a3, &a5_2, p_a6, &carry);
				func_054254(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7_2, p_a3, &a5_2, p_a6, &carry);
			}
			else
			{
				stack_C = d0;
				stack_8 = a5;
				stack = *p_a6;
				func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
				func_054AB2(a0);
				d0_2 = stack_C;
				io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x200u);
				func_055234(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &d7_2, p_a3, &ignored_4);
				func_054238(a0);
				a5_2 = stack_8;
				*p_a6 = stack;
				func_059290(a0, a5_2, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, p_a2, p_a4, p_a6, &carry);
				func_054176();
			}
		}
	}
	*p_d0 = d0_2;
	*p_d2 = d2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d7 = d7_2;
	*p_a5 = a5_2;
	*p_carry = carry;
}

void func_054176(void)
{
}

void func_054192(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = 0x54u;
	*p_d3 = 0x140u;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x13Fu;
	func_0541CC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05419E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = 0x58u;
	*p_d3 = 0x150u;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x14Fu;
	func_0541CC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0541AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = 0x56u;
	*p_d3 = 0x148u;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x147u;
	func_0541CC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0541B6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = 0x55u;
	*p_d3 = 0x144u;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x143u;
	func_0541CC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0541C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	*p_d0 = 0x57u;
	*p_d3 = 0x14Cu;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x14Bu;
	func_0541CC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0541CC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t d5 = *p_d5;
	uint32_t a5 = *p_a5;
	uint32_t carry = *p_carry;
	uint32_t a5_2 = 0, count = 0, d0_2 = 0, d3_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;

	io_write8(a0 + 0xCCu, io_read8(a0 + 0x26u));
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	carry = func_0595C4(a0);
	if (carry)
	{
		d0_2 = d3;
		stack = d0_2;
		count = (uint16_t)d2;
		func_0554D4(a0, &count, &ignored_7, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
		d0_2 = stack;
		func_05552E(a0, &d0_2, p_d1, &d2, &d3_2, p_d4, p_d6, p_d7, &ignored_8, p_a3, &a5_2, p_a6);
		func_054254(a0, &d0_2, p_d1, &d2, &d3_2, p_d4, &d5, p_d6, p_d7, p_a3, &a5_2, p_a6, &carry);
	}
	else
	{
		func_0595DC(a0, &a5, p_a6, &carry);
		if (carry)
		{
			d0_2 = d3;
			stack = d0_2;
			count = (uint16_t)d2;
			func_0554D4(a0, &count, &ignored_7, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, p_a6);
			d0_2 = stack;
			func_05552E(a0, &d0_2, p_d1, &d2, &d3_2, p_d4, p_d6, p_d7, &ignored_8, p_a3, &a5_2, p_a6);
			func_054254(a0, &d0_2, p_d1, &d2, &d3_2, p_d4, &d5, p_d6, p_d7, p_a3, &a5_2, p_a6, &carry);
		}
		else
		{
			stack_C = d0;
			stack_8 = a5;
			stack = *p_a6;
			count = (uint16_t)d2;
			func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
			func_054AB2(a0);
			d0_2 = stack_C;
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x200u);
			func_05524C(a0, &d0_2, p_d1, &d2, &d3_2, p_d4, p_d6, p_d7, &ignored_6, p_a3, &ignored_4, &ignored_5, &carry);
			func_054238(a0);
			a5_2 = stack_8;
			*p_a6 = stack;
			func_059290(a0, a5_2, &d0_2, p_d1, &d2, &d3_2, p_d4, p_d6, p_a2, p_a4, p_a6, &carry);
		}
	}
	*p_d0 = d0_2;
	*p_d2 = d2;
	*p_d3 = d3_2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a5 = a5_2;
	*p_carry = carry;
}

void func_054238(uint32_t a0)
{
	if ((io_read8(a0 + 0x27u) & 1u) != 0u && io_read8(a0 + 0xFDu) == 0u)
		io_write8(a0 + 0xFDu, 3u);
}

void func_05424E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	carry = 0u;
	if (io_read8(a0 + 0x17u) == 0u)
		func_054254(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054254(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEDFFu);
	if ((io_read8(a0 + 0x23u) & 0x40u) != 0u)
		io_write8(a0 + 0x12u, 0u);
	func_0547B0(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6);
	if ((io_read8(a0 + 0x27u) & 1u) == 0u || (io_read8(a0 + 0x22u) & 0x80u) != 0u || io_read8(a0 + 0x13u) != 0u)
		carry = func_0542DE(a0);
	else
	{
		io_write16(a0 + 0xD6u, 1u);
		carry = 0u;
		io_write8(a0 + 0x75u, 3u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_05428E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	if ((unk_104302 & 0x80u) != 0u)
		func_0543C2(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		t1 = io_read16(a0 + 0xD6u);
		carry = t1 == 0u;
		io_write16(a0 + 0xD6u, t1 - 1u);
		if (t1 == 1u)
		{
			if (io_read8(a0 + 0xFDu) == 0u)
			{
				d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
				if ((d0 & 0x10u) == 0u)
					carry = func_0542DE(a0);
				else
				{
					if ((io_read8(a0 + 0x23u) & 0x40u) != 0u && (io_read8(a0 + 0x23u) & 1u) == 0u && io_read8(a0 + 0xCCu) != 0u)
						func_0501E6(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
					io_write8(a0 + 0x17u, 0u);
					carry = 0u;
					io_write8(a0 + 0x75u, 1u);
				}
			}
			else
			{
				t2 = io_read8(a0 + 0xFDu);
				io_write8(a0 + 0xFDu, t2 - 1u);
				if (t2 != 1u)
				{
					if ((io_read8(a0 + 0x23u) & 0x40u) != 0u && (io_read8(a0 + 0x23u) & 1u) == 0u && io_read8(a0 + 0xCCu) != 0u)
						func_0501E6(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
					io_write8(a0 + 0x17u, 0u);
					carry = 0u;
					io_write8(a0 + 0x75u, 1u);
				}
				else
				{
					d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
					if ((d0 & 0x10u) == 0u)
						carry = func_0542DE(a0);
					else
					{
						if ((io_read8(a0 + 0x23u) & 0x40u) != 0u && (io_read8(a0 + 0x23u) & 1u) == 0u && io_read8(a0 + 0xCCu) != 0u)
							func_0501E6(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored, p_a3, p_a5, p_a6);
						io_write8(a0 + 0x17u, 0u);
						carry = 0u;
						io_write8(a0 + 0x75u, 1u);
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

uint32_t func_0542DE(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0xFCu, 0u);
	io_write8(a0 + 0xFDu, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEDFFu);
	if ((io_read8(a0 + 0x23u) & 0x40u) != 0u)
		io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0xD6u, 0x78u);
	carry = 0u;
	io_write8(a0 + 0x75u, 4u);
	return carry;
}

void func_054306(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t3 = 0;
	uint16_t t1 = 0, t2 = 0;

	if ((unk_104302 & 0x80u) != 0u)
	{
		if ((io_read8(a0 + 0x36u) & 0x10u) == 0u)
			func_0543C2(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	else if (io_read8(a0 + 0x25u) == 2u)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		t1 = d0 & 0xAC7Fu;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			t2 = io_read16(a0 + 0xD6u);
			carry = t2 == 0u;
			io_write16(a0 + 0xD6u, t2 - 1u);
			if (t2 == 1u)
			{
				io_write8(a0 + 0xFCu, 0u);
				io_write8(a0 + 0xFDu, 0u);
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
				func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
				func_054346(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			}
		}
	}
	else
	{
		t3 = io_read8(a0 + 0x25u);
		carry = t3 < 6u;
		if (t3 == 6u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			t1 = d0 & 0xAC7Fu;
			carry = 0u;
			d0 = (d0 & ~0xFFFFu) | t1;
			if (t1 == 0u)
			{
				t2 = io_read16(a0 + 0xD6u);
				carry = t2 == 0u;
				io_write16(a0 + 0xD6u, t2 - 1u);
				if (t2 == 1u)
				{
					io_write8(a0 + 0xFCu, 0u);
					io_write8(a0 + 0xFDu, 0u);
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
					func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
					func_054346(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054346(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if ((io_read8(a0 + 0x23u) & 1u) == 0u)
	{
		if (io_read8(a0 + 0xCCu) == 0u)
		{
			io_write8(a0 + 0x26u, 0x40u);
			io_write8(a0 + 0xCCu, 0x40u);
			io_write8(a0 + 0xBu, 0u);
			io_write8(a0 + 0x25u, 2u);
			func_053D2A(a0, &ignored, &carry);
			func_0501E6(a0, &ignored, p_d1, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		}
	}
	else
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~1u);
		if ((unk_104302 & 0x80u) == 0u)
		{
			func_053D2A(a0, &ignored, &carry);
			func_0501E6(a0, &ignored, p_d1, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		}
		else
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
			func_053D2A(a0, &ignored, &carry);
			func_0501E6(a0, &ignored, p_d1, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
		}
	}
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEDFFu);
	if (io_read8(a0 + 0x75u) == 8u || io_read8(a0 + 0x20u) < 2u)
	{
		io_write8(a0 + 0x75u, 5u);
		*p_d0 = 0x12u;
		func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		io_write8(a0 + 0x75u, 6u);
		*p_d0 = 0x13u;
		func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_0543C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	t1 = d0 & 0x2C7Fu;
	carry = 0u;
	d0 = (d0 & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		io_write8(a0 + 0xFCu, 0u);
		io_write8(a0 + 0xFDu, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		func_054346(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0543D2(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t t1 = 0;

	d0 = io_read16(a0 + 0x22u);
	d1 = (d1 & ~0xFFFFu) | d0;
	if ((d0 & 0x87Cu) == 0u)
	{
		t1 = d1 & 1u;
		d1 = (d1 & ~0xFFFFu) | t1;
		if (t1 == 0u)
			func_0543C2(a0, &ignored, &d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, &ignored_3, p_a5, p_a6, &carry);
		else
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~1u);
			func_053D2A(a0, &ignored, &carry);
			func_0501E6(a0, &ignored, &d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_2, &ignored_3, p_a5, p_a6);
		}
	}
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0543F8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) == 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		*p_d0 = 0x13u;
		func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054410(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) != 0u)
		func_054434();
	else
	{
		func_0552D6(a0, p_d0, &d2, &d5, &ignored, &ignored_2, p_a6);
		func_05022E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
		io_write16(a0 + 0xD6u, 0x78u);
		io_write8(a0 + 0x75u, 0u);
		io_write8(a0 + 0x2Cu, 0u);
		carry = 0u;
		io_write8(a0 + 0x12u, 0u);
		func_054434();
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054434(void)
{
}

void func_054436(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) != 0u)
		func_054434();
	else
	{
		io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x1000u);
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		*p_d0 = 0x11u;
		func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054458(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) != 0u)
		func_054434();
	else
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		io_write8(a0 + 0xFCu, 0u);
		io_write8(a0 + 0xFDu, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		func_054346(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054468(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0;

	carry = 0u;
	if (io_read8(a0 + 0x17u) != 0u)
		func_054434();
	else
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEFFFu);
		func_054A86(a0, &ignored, &d2, p_d4, &d5, p_d6, p_a6);
		*p_d0 = animation_pairs_055b30[io_read8(a0 + 0x25u)];
		func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_2, p_a3, p_a5, p_a6, &carry);
		carry = func_0542DE(a0);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_054496(uint32_t a0, uint32_t extend, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d0 & 0x2000u) != 0u)
	{
		func_0544A8(a0, extend, &d0, &ignored, &d2, &ignored_2, p_d4, p_d5, p_d6, &ignored_3, p_a2, &ignored_4, &ignored_5, p_a6, &carry);
		func_0545DA(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		carry = 0u;
		if (io_read8(a0 + 0xAu) == 0u)
			func_0544A8(a0, extend, &d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_0544A8(uint32_t a0, uint32_t extend, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d4 = *p_d4;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, d1 = 0, d2 = 0, d5 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(a0 + 0xC4u);
	d4 = (d4 & ~0xFFu) | io_read8(a0 + 0xFFu);
	d4 = d4 & ~0xFFFCu;
	d1 = m68k_shift(M68K_LSL, 1u, (uint8_t)d4, extend, 8);
	mem_write8(a1 + 0x61u, mem_read8(a1 + 0x61u) & ~0xFu);
	mem_write8(a1 + 0x61u, mem_read8(a1 + 0x61u) | d1);
	mem_write8(a1 + 0x31u, 3u);
	d5 = 0x40u;
	d4 = (d4 & ~0xFFFFu) | 0x300u;
	func_054526(p_d0, &d2);
	d1 = 0xFFEEu;
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
	{
		d5 = (uint8_t)(0u - d5);
		d4 = (d4 & ~0xFFFFu) | (uint16_t)(0u - d4);
		d1 = (uint16_t)(0u - d1);
	}
	d1 = (uint16_t)(d1 + io_read16(a0 + 0x50u));
	d2 = (uint16_t)(d2 + io_read16(a0 + 0x54u));
	mem_write16(a1 + 0x50u, d1);
	mem_write16(a1 + 0x54u, d2);
	mem_write8(a1 + 0x26u, d5);
	mem_write16(a1 + 0x7Au, 0u);
	mem_write16(a1 + 0x7Eu, 0xFFC0u);
	mem_write16(a1 + 0x78u, d4);
	mem_write16(a1 + 0x7Cu, 0x400u);
	io_write8(a0 + 0x2Eu, io_read8(a0 + 0x2Eu) | 0x80u);
	if (*p_d0 != 0u)
		func_055216(a0, p_d0, &d1, &d2, p_d3, &d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6);
	t1 = io_read8(a0 + 0x75u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(a0 + 0x75u, t1 + 1u);
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = d5;
	*p_carry = carry;
}

void func_054526(uint32_t *p_d0, uint32_t *p_d2)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d2 = 0;
	uint32_t d0_2 = 0;

	if ((d0 & 0x2000u) != 0u)
	{
		d2 = 0x20u;
		d0_2 = 0u;
	}
	else if ((d0 & 1u) != 0u)
	{
		d2 = 0x20u;
		d0_2 = 0x32u;
	}
	else if ((d0 & 0x402u) != 0u)
	{
		d2 = 0x1Au;
		d0_2 = 0x34u;
	}
	else
	{
		d2 = 0x20u;
		d0_2 = 0x2Fu;
	}
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
}

void func_054568(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d0 & 0x2000u) != 0u)
		func_0545DA(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	else
	{
		carry = 0u;
		if (io_read8(a0 + 0xAu) == 0u)
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x300u);
			io_write8(a0 + 0x2Eu, 0u);
			io_write8(a0 + 0x2Cu, 0u);
			if ((d0 & 1u) != 0u)
			{
				if ((io_read8(a0 + 0x70u) & 0xFu) != 8u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~1u);
					func_053D2A(a0, &ignored_7, &carry);
					func_0501E6(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, p_d6, &ignored_6, &ignored_3, &ignored, &ignored_2, p_a6);
					func_0552D6(a0, &d0, p_d2, &d5, &ignored, &ignored_2, p_a6);
					func_05022E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
					io_write16(a0 + 0xD6u, 0x78u);
					io_write8(a0 + 0x75u, 0u);
					io_write8(a0 + 0x2Cu, 0u);
					carry = 0u;
					io_write8(a0 + 0x12u, 0u);
					func_054434();
				}
				else
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~1u);
					func_053D2A(a0, &ignored_7, &carry);
					func_05267E(a0, &d0, p_d1, p_d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
				}
			}
			else if ((d0 & 0x402u) == 0u)
			{
				io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~1u);
				func_053D2A(a0, &ignored_7, &carry);
				func_0501E6(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, p_d6, &ignored_6, &ignored_3, &ignored, &ignored_2, p_a6);
				func_0552D6(a0, &d0, p_d2, &d5, &ignored, &ignored_2, p_a6);
				func_05022E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
				io_write16(a0 + 0xD6u, 0x78u);
				io_write8(a0 + 0x75u, 0u);
				io_write8(a0 + 0x2Cu, 0u);
				carry = 0u;
				io_write8(a0 + 0x12u, 0u);
				func_054434();
			}
			else
			{
				func_055A2E(a0, &d0, &ignored_4, p_d2, &ignored_5, p_d4, p_d6, &ignored_6, p_a2, &ignored, &ignored_2, p_a6, &carry);
				func_053D2A(a0, &d0, &carry);
				func_0552D6(a0, &d0, p_d2, &d5, &ignored, &ignored_2, p_a6);
				func_05022E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
				io_write16(a0 + 0xD6u, 0x78u);
				io_write8(a0 + 0x75u, 0u);
				io_write8(a0 + 0x2Cu, 0u);
				carry = 0u;
				io_write8(a0 + 0x12u, 0u);
				func_054434();
			}
		}
	}
	*p_d0 = d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0545DA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = *p_carry;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x301u);
	io_write8(a0 + 0x2Eu, 0u);
	io_write8(a0 + 0x2Cu, 0u);
	func_0552D6(a0, p_d0, &d2, &d5, &ignored, &ignored_2, p_a6);
	func_05022E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a3, p_a5, p_a6);
	io_write16(a0 + 0xD6u, 0x78u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x2Cu, 0u);
	carry = 0u;
	io_write8(a0 + 0x12u, 0u);
	func_054434();
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_carry = carry;
}

void func_0545EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0, t2 = 0;

	a1 = io_read32(a0 + 0xDCu);
	t1 = mem_read8(a1 + 0x31u);
	carry = t1 < 2u;
	if (t1 == 2u)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x200u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xF5u);
		io_write8(a0 + 0x26u, io_read8(a0 + 0x26u) + d0);
		t2 = io_read8(a0 + 0xCCu);
		carry = (uint8_t)(t2 + d0) < t2;
		extend = carry;
		io_write8(a0 + 0xCCu, t2 + d0);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xF3u);
		if ((uint8_t)d0 == io_read8(a0 + 0xCCu))
			io_write8(a0 + 0xF5u, 0u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
		mem_write8(a1 + 0x26u, d0);
		mem_write8(a1 + 0xA6u, d0);
		mem_write8(a1 + 0x126u, d0);
		mem_write8(a1 + 0x13u, 0u);
		mem_write8(a1 + 0x16u, 0u);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xFFu);
		d0 = d0 & ~0xFFFCu;
		*p_d1 = m68k_shift(M68K_LSL, 1u, (uint8_t)d0, extend, 8);
		mem_write8(a1 + 0x34u, *p_d1);
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
		if ((d0 & 0x10u) == 0u)
			func_053D78(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		else
		{
			mem_write8(a1 + 0x31u, mem_read8(a1 + 0x31u) + 1u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x200u);
			d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xCCu);
			d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 2);
			d0 = d0 & ~0xFFC3u;
			a1 = data_0546f8_ADDRESS + (uint16_t)d0;
			d0 = (d0 & ~0xFFFFu) | DATA16(a1);
			func_053DA0((uint16_t)d0, a0);
			d0 = (d0 & ~0xFFFFu) | DATA16(a1 + 2u);
			func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
			func_055526(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
			carry = 0u;
			io_write8(a0 + 0x34u, 4u);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_054692(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;
	uint8_t d0_2 = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	carry = 0u;
	if (io_read8(a0 + 0xAu) == 0u)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x200u);
		a1 = io_read32(a0 + 0xDCu);
		t1 = mem_read8(a1 + 0x31u);
		carry = t1 < 2u;
		if (t1 == 2u)
		{
			d0_2 = io_read8(a0 + 0xF5u);
			io_write8(a0 + 0x26u, io_read8(a0 + 0x26u) + d0_2);
			t2 = io_read8(a0 + 0xCCu);
			carry = (uint8_t)(t2 + d0_2) < t2;
			extend = carry;
			io_write8(a0 + 0xCCu, t2 + d0_2);
			if (io_read8(a0 + 0xF3u) == io_read8(a0 + 0xCCu))
				io_write8(a0 + 0xF5u, 0u);
			d0_2 = io_read8(a0 + 0xCCu);
			mem_write8(a1 + 0x26u, d0_2);
			mem_write8(a1 + 0xA6u, d0_2);
			mem_write8(a1 + 0x126u, d0_2);
			mem_write8(a1 + 0x13u, 0u);
			mem_write8(a1 + 0x16u, 0u);
			d0 = io_read8(a0 + 0xFFu) & 3u;
			*p_d1 = m68k_shift(M68K_LSL, 1u, d0, extend, 8);
			mem_write8(a1 + 0x34u, *p_d1);
			t3 = io_read8(a0 + 0x34u);
			carry = t3 == 0u;
			io_write8(a0 + 0x34u, t3 - 1u);
			if (t3 == 1u)
			{
				t4 = io_read8(a0 + 0x75u);
				carry = t4 == 0u;
				io_write8(a0 + 0x75u, t4 - 1u);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_054738(uint32_t a0)
{
	io_write8(a0 + 0x75u, 0xDu);
	io_write8(a0 + 0x34u, 0x30u);
}

void func_054746(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_054752(uint32_t a0)
{
	io_write8(a0 + 0x34u, 0x10u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_05475E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		func_0547AE();
	else
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		d0 = 0x35u;
		if (io_read8(a0 + 0x20u) == 3u && unk_104300 == 4u)
			d0 = 0x76u;
		func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
		func_055526(a0, &ignored_5, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05478A(uint32_t a0)
{
	if (io_read8(a0 + 0xAu) != 0u)
	{
		func_0547AE();
		return;
	}
	io_write8(a0 + 0x34u, 0x20u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_05479C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
	{
		func_0547AE();
		return;
	}
	unk_104309 = 1u;
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	func_0547AE();
}

void func_0547AE(void)
{
}

void func_0547B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint16_t d1_2 = 0;
	uint32_t d0_2 = 0, d1_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if ((io_read8(a0 + 0x27u) & 2u) != 0u && (io_read8(a0 + 0x23u) & 0x10u) == 0u)
	{
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
			if ((d0 & 1u) == 0u)
			{
				if ((d0 & 0x402u) != 0u)
				{
					d0_2 = io_read16(a0 + 0xECu);
					d1_2 = (uint16_t)(d0_2 - 0xCBu);
					if (d1_2 < 2u)
						d0_2 = (uint16_t)(d1_2 + 0x12Du);
					d1_3 = io_read8(a0 + 0xAu);
					func_055500(a0, &d0_2, &d1_3, &d2, &ignored_5, p_d4, p_count_3, &ignored_6, &ignored_2, &ignored_3, p_a6);
				}
				else
				{
					d0_2 = io_read16(a0 + 0xECu);
					d1_2 = (uint16_t)(d0_2 - 0xCDu);
					if (d1_2 < 8u)
						d0_2 = (uint16_t)(d1_2 + 0x12Fu);
					d1_3 = io_read8(a0 + 0xAu);
					func_055500(a0, &d0_2, &d1_3, &d2, &ignored_5, p_d4, p_count_3, &ignored_6, &ignored_2, &ignored_3, p_a6);
					io_write32(a0 + 0x48u, steve_scripts_81_ADDRESS + (uint16_t)(((io_read16(a0 + 0xECu) - 0x12Fu + 1u) & 7u) << 2));
				}
				d0 = data_055b8c[io_read8(a0 + 0x25u)];
				func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_4, p_a3, p_a5, p_a6, &carry);
			}
		}
		else if ((io_read8(a0 + 0x23u) & 1u) != 0u)
		{
			func_0552D6(a0, &d0, &d2, &d5, p_a3, p_a5, p_a6);
			d1 = IN_PAGE(d1, io_read8(a0 + 0x25u));
			d1 = LINKED(d1, d1 & 0xFFu);
			d1 = LINKED(d1, (uint16_t)(d1 - 2u));
			if ((uint16_t)d1 < 5u)
			{
				d0 = TABLE32(animation_pairs_055b50, (uint32_t)(int16_t)(d1 << 2));
				func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_4, p_a3, p_a5, p_a6, &carry);
			}
		}
		else
		{
			func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
			d0 = animation_pairs_055b30[io_read8(a0 + 0x25u)];
			func_055532(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_4, p_a3, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_054898(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint16_t t1 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	*p_d1 = (*p_d1 & ~0xFFFFu) | (uint16_t)d0;
	t1 = d0 & 0xAA74u;
	d0 = (d0 & ~0xFFFFu) | t1;
	if (t1 == 0u && (io_read8(a0 + 0x27u) & 1u) != 0u)
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
		if ((d0 & 0x10u) != 0u && io_read8(a0 + 0x2Eu) == 0u)
		{
			func_0548D2((uint8_t)d0, a0);
			if (io_read8(a0 + 0x2Cu) != 0u)
				func_0549CE(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
			else
				func_054992(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0548D2(uint8_t d0, uint32_t a0)
{
	uint8_t d0_3 = 0;
	uint16_t d0_2 = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	a1 = 0x54916u;
	t1 = d0 & 0xFu;
	d0_2 = t1;
	if (t1 != 0u)
	{
		a1 += (uint16_t)((uint32_t)d0_2 << 2);
		io_write8(a0 + 0x26u, DATA8(a1));
		a1++;
		io_write8(a0 + 0xCCu, DATA8(a1));
		a1++;
		d0_3 = DATA8(a1);
		a1++;
		if ((d0_3 & 0x80u) == 0u)
			io_write8(a0 + 0xBu, d0_3);
		io_write8(a0 + 0x25u, DATA8(a1));
		return;
	}
	d0_3 = (uint8_t)(((io_read8(a0 + 0xBu) & 0x10u) >> 3) + 4u);
	io_write8(a0 + 0x25u, d0_3);
	d0_3 = (uint8_t)((uint32_t)d0_3 << 5);
	io_write8(a0 + 0x26u, d0_3);
	io_write8(a0 + 0xCCu, d0_3);
}

void func_054956(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0;
	uint16_t t1 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	*p_d1 = (*p_d1 & ~0xFFFFu) | (uint16_t)d0;
	t1 = d0 & 0xEA24u;
	d0 = (d0 & ~0xFFFFu) | t1;
	if (t1 == 0u && (unk_104302 & 0x80u) == 0u && io_read8(a0 + 0x2Cu) != 4u && io_read8(a0 + 0x13u) == 0u)
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x71u);
		if ((d0 & 0x10u) != 0u)
		{
			if (io_read8(a0 + 0x2Eu) != 0u)
				func_054A28(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6, &carry);
			else if (io_read8(a0 + 0x2Cu) != 0u)
				func_0549CE(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
			else
				func_054992(a0, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_054992(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0;

	if ((io_read8(a0 + 0x23u) & 0x40u) != 0u)
	{
		io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
		io_write8(a0 + 0x17u, 0u);
		io_write8(a0 + 0x75u, 1u);
		func_0549E8(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	}
	else if ((io_read8(a0 + 0x23u) & 0x10u) != 0u)
	{
		io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
		func_0549CE(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	}
	else
	{
		if ((io_read8(a0 + 0x22u) & 0x10u) == 0u)
			func_054A6A(a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_d7, p_a2, &ignored, p_a5, p_a6);
		io_write8(a0 + 0x75u, 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0549CE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	io_write8(a0 + 0x17u, 0u);
	io_write8(a0 + 0x75u, 1u);
	if ((io_read8(a0 + 0x23u) & 0x40u) != 0u && (io_read8(a0 + 0x23u) & 0x10u) == 0u)
		func_0549E8(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0549E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0;

	if ((io_read8(a0 + 0x23u) & 1u) == 0u)
	{
		if ((io_read16(a0 + 0x22u) & 0x402u) != 0u)
		{
			d0 = 0x14u;
			if (io_read8(a0 + 0xCCu) == 0u)
				d0 = 0x46u;
			func_0554D4(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a5, p_a6);
		}
		else
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
			io_write8(a0 + 0x12u, 0u);
			d0 = 1u;
			if (io_read8(a0 + 0xCCu) == 0u)
				d0 = 0x45u;
			func_0554D4(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a5, p_a6);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_054A28(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t d0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = 0x20u;
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	if ((d1 & 1u) == 0u)
	{
		if ((d1 & 0x402u) == 0u)
		{
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else
			d0 = 0x33u;
	}
	else
	{
		d0 = 0x31u;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	func_055216(a0, &d0, &d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x200u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	carry = 0u;
	io_write8(a0 + 0x75u, 0xAu);
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_054A6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
	*p_d0 = 0x11u;
	func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x1200u);
	io_write8(a0 + 0x2Cu, io_read8(a0 + 0x2Du));
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_054A86(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(a0 + 0xCCu) != 0u)
		func_0552D6(a0, &ignored_5, &d2, &d5, &ignored_3, &ignored_4, p_a6);
	else
	{
		if ((io_read16(a0 + 0x22u) & 0x402u) != 0u)
			count = 0x46u;
		else
			count = 0x45u;
		func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_054AB2(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = (uint8_t)TABLE16(player_sounds, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x20u) << 1));
	func_00B18C(d7, 0u);
}

void func_054AD2(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x35u) == 3u)
	{
		d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x71u);
		if ((d0 & 0x20u) != 0u)
		{
			io_write8(a0 + 0x12u, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB3FDu);
			if ((io_read8(a0 + 0x2Cu) != 4u && io_read8(a0 + 0x2Eu) == 0u) || (io_read8(a0 + 0x22u) & 2u) == 0u)
			{
				if ((io_read8(a0 + 0x23u) & 0x10u) == 0u)
				{
					if ((io_read8(a0 + 0x23u) & 0x20u) == 0u)
						a1 = code_table_054b66_ADDRESS;
					else
						a1 = code_table_054be6_ADDRESS;
				}
				else
					a1 = code_table_054ba6_ADDRESS;
				d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
				func_054B5A(a1, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored, &ignored_2, p_a5, p_a6, &carry);
			}
		}
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		t1 = d0 & 0xCC06u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u && (unk_104302 & 0x80u) == 0u)
		{
			d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x71u);
			if ((d0 & 0x20u) != 0u)
			{
				if ((io_read8(a0 + 0x2Cu) != 4u && io_read8(a0 + 0x2Eu) == 0u) || (io_read8(a0 + 0x22u) & 2u) == 0u)
				{
					if ((io_read8(a0 + 0x23u) & 0x10u) == 0u)
					{
						if ((io_read8(a0 + 0x23u) & 0x20u) == 0u)
							a1 = code_table_054b66_ADDRESS;
						else
							a1 = code_table_054be6_ADDRESS;
					}
					else
						a1 = code_table_054ba6_ADDRESS;
					d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x70u);
					func_054B5A(a1, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, &ignored, &ignored_2, p_a5, p_a6, &carry);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_a0 = a0;
}

void func_054B5A(uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = *p_carry;
	uint32_t extend = 0;

	for (;;)
	{
		d0 = d0 & ~0xFFF0u;
		carry = (uint16_t)d0 >> 14;
		extend = carry;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
		a1 = mem_read32(a1 + (uint16_t)d0);
		switch (a1)
		{
		case func_04FF58_ADDRESS:
			func_04FF58(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05016C_ADDRESS:
			func_05016C(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0501C4_ADDRESS:
			func_0501C4(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05026A_ADDRESS:
			func_05026A(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_050852_ADDRESS:
			func_050852(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0508A2_ADDRESS:
			func_0508A2(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0508EE_ADDRESS:
			func_0508EE(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_050924_ADDRESS:
			func_050924(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0509DE_ADDRESS:
			func_0509DE(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_050C6C_ADDRESS:
			func_050C6C(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_050CFE_ADDRESS:
			func_050CFE(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_050DCC_ADDRESS:
			func_050DCC(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_051FA0_ADDRESS:
			func_051FA0(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_05221A_ADDRESS:
			func_05221A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_052534_ADDRESS:
			func_052534(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_052884_ADDRESS:
			func_052884(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_052B5E_ADDRESS:
			func_052B5E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_052E82_ADDRESS:
			func_052E82(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_0530D4_ADDRESS:
			func_0530D4(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_05331E_ADDRESS:
			func_05331E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_05366C_ADDRESS:
			func_05366C(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_053F14_ADDRESS:
			func_053F14(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_054176_ADDRESS:
			func_054176();
			break;
		case func_05424E_ADDRESS:
			func_05424E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
			break;
		case func_05428E_ADDRESS:
			func_05428E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054306_ADDRESS:
			func_054306(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_0543F8_ADDRESS:
			func_0543F8(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054410_ADDRESS:
			func_054410(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054436_ADDRESS:
			func_054436(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054458_ADDRESS:
			func_054458(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054468_ADDRESS:
			func_054468(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054496_ADDRESS:
			func_054496(a0, extend, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054568_ADDRESS:
			func_054568(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_0545EC_ADDRESS:
			func_0545EC(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054692_ADDRESS:
			func_054692(a0, &d0, p_d1, &carry);
			break;
		case func_054B5A_ADDRESS:
			continue;
		case func_054C26_ADDRESS:
			carry = func_054C26(a0);
			break;
		case func_054C34_ADDRESS:
			func_054C34(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_054C94_ADDRESS:
			func_054C94(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054CA0_ADDRESS:
			func_054CA0(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054D2A_ADDRESS:
			carry = func_054D2A(a0);
			break;
		case func_054D80_ADDRESS:
			func_054D80(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054D8C_ADDRESS:
			func_054D8C(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054D9A_ADDRESS:
			func_054D9A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054DC0_ADDRESS:
			func_054DC0(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054DC8_ADDRESS:
			func_054DC8(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054DDE_ADDRESS:
			func_054DDE(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054E36_ADDRESS:
			func_054E36(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_054E3E_ADDRESS:
			func_054E3E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_0550E8_ADDRESS:
			func_0550E8(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_055116_ADDRESS:
			func_055116(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_055128_ADDRESS:
			func_055128(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_0551DE_ADDRESS:
			func_0551DE(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			break;
		case func_058BEE_ADDRESS:
			func_058BEE(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05908A_ADDRESS:
			func_05908A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
			break;
		case func_0590FC_ADDRESS:
			func_0590FC(a0, &d0, p_d1, p_a2, &carry);
			break;
		case func_059108_ADDRESS:
			func_059108(a0, &d0, p_d6, &carry);
			break;
		case func_059142_ADDRESS:
			func_059142(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
			break;
		case func_059712_ADDRESS:
			func_059712(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6, &carry);
			break;
		case func_05973C_ADDRESS:
			func_05973C(a0, &d0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a4, &carry);
			break;
		case func_059764_ADDRESS:
			func_059764(a0, &d0, p_d1, p_d2, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, &carry);
			break;
		case func_05978E_ADDRESS:
			func_05978E(a0, &d0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a4, &carry);
			break;
		case func_0597B4_ADDRESS:
			func_0597B4(a0, &d0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a4, p_a6, &carry);
			break;
		case func_05982A_ADDRESS:
			func_05982A(a0, &d0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a4, p_a6, &carry);
			break;
		case func_0598B2_ADDRESS:
			func_0598B2(a0, &d0, p_d1, p_d3, p_d4, p_d5, p_d6, p_d7, p_a4, &carry);
			break;
		}
		break;
	}
	*p_d0 = d0;
	*p_a0 = a0;
	*p_carry = carry;
}

uint32_t func_054C26(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0x13u, 1u);
	carry = 0u;
	io_write8(a0 + 0x35u, 0x19u);
	return carry;
}

void func_054C34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x36u) & 2u) == 0u)
		func_054D8C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
		func_054C3E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054C3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x23u) & 8u) == 0u)
	{
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x6Cu, 0u);
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
		{
			io_write8(a0 + 0x6Du, 0u);
			io_write8(a0 + 0x35u, 4u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x800u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			func_055D9E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a3, p_a4, p_a5, p_a6);
			carry = func_054C78(a0);
		}
		else
		{
			carry = 0u;
			io_write8(a0 + 0x35u, 0x1Bu);
		}
	}
	*p_carry = carry;
}

uint32_t func_054C78(uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xEDFFu);
	t1 = io_read8(a0 + 0x2Eu) & 0x7Fu;
	io_write8(a0 + 0x2Eu, t1);
	if (t1 == 0u)
	{
		io_write8(a0 + 0x2Cu, 0u);
		io_write16(a0 + 0xC6u, 0u);
		io_write16(a0 + 0xC4u, 0u);
	}
	carry = 0u;
	io_write8(a0 + 0x75u, 0u);
	return carry;
}

void func_054C94(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d0 = 0u;
	*p_d2 = (*p_d2 & ~0xFFu) | 1u;
	func_0550AA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054CA0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
	{
		io_write8(a0 + 0x26u, 0x80u);
		io_write8(a0 + 0x25u, 4u);
	}
	else if ((io_read8(a0 + 0x22u) & 2u) == 0u)
	{
		func_053D2A(a0, p_d0, &carry);
		io_write8(a0 + 0x26u, 0x80u);
		io_write8(a0 + 0x25u, 4u);
	}
	t1 = unk_104300;
	carry = t1 < 3u;
	if ((t1 != 3u || (io_read8(a0 + 0x36u) & 0x10u) == 0u) && (io_read8(a0 + 0x36u) & 4u) == 0u)
	{
		if ((io_read8(a0 + 0x23u) & 8u) != 0u)
			func_054D8C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		else if ((io_read8(a0 + 0x22u) & 2u) == 0u)
			func_054D52(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
		else
		{
			carry = 0u;
			io_write8(a0 + 0x35u, 0x1Du);
		}
	}
	else
		func_054CDC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054CDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		func_054D8C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x6Cu, 0u);
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
			func_054CFC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
		else
		{
			carry = 0u;
			io_write8(a0 + 0x35u, 0x1Cu);
		}
	}
	*p_carry = carry;
}

void func_054CFC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(a0 + 0x35u, 8u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x4000u);
	io_write16(a0 + 0xB4u, 0x300u);
	io_write16(a0 + 0xACu, io_read16(a0 + 0x54u) - 0x18u);
	io_write8(a0 + 0xE5u, 1u);
	func_055F60(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
	carry = func_054C78(a0);
	*p_carry = carry;
}

uint32_t func_054D2A(uint32_t a0)
{
	uint32_t carry = 0;

	io_write8(a0 + 0x13u, 1u);
	carry = 0u;
	io_write8(a0 + 0x35u, 0x17u);
	return carry;
}

void func_054D52(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	io_write8(a0 + 0x35u, 0x11u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x4000u);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0xEFFFu);
	io_write16(a0 + 0xB4u, 0x280u);
	io_write16(a0 + 0xACu, io_read16(a0 + 0x54u) + 8u);
	func_055F60(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
	carry = func_054C78(a0);
	*p_carry = carry;
}

void func_054D80(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d0 = 0u;
	*p_d1 = 0u;
	*p_d2 = (*p_d2 & ~0xFFu) | 2u;
	func_0550AE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054D8C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x23u) & 0x20u) == 0u)
	{
		*p_d0 = 0u;
		func_054E02(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_carry = carry;
}

void func_054D9A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0x200u;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) != 0u || io_read32(a0 + 0x54u) < 0xC90000u)
		func_054E02(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		d0 &= ~0xFFFFu;
		func_054E02(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_carry = carry;
}

void func_054DC0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_052972(a0);
	func_054DCE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054DC8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_0531E6(a0);
	func_054DCE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054DCE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d0 = 0x200u;
	io_write8(a0 + 0xBu, 0u);
	*p_d2 = (*p_d2 & ~0xFFu) | 1u;
	func_0550AA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054DDE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;

	d0 = (d0 & ~0xFFFFu) | 0xFE00u;
	if ((unk_106118 & 8u) == 0u || (unk_106009 & 1u) == 0u || io_read32(a0 + 0x54u) < 0xC90000u)
		func_054E02(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		d0 &= ~0xFFFFu;
		func_054E02(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_carry = carry;
}

void func_054E02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t a2 = *p_a2;
	uint32_t carry = *p_carry;
	bool L_054F7E = false;
	uint8_t d7_2 = 0;
	uint16_t d0_2 = 0, d1_2 = 0;
	uint32_t a1 = 0, count = 0, d1_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;

	func_054E56(a0);
	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
	{
		io_write16(a0 + 0x78u, d0);
		io_write16(a0 + 0x7Au, 0u);
		io_write8(a0 + 0x32u, 0u);
		if ((io_read8(a0 + 0x23u) & 1u) != 0u)
		{
			d1_2 = 0x107u;
			a1 = data_05506a_ADDRESS;
			d2 = (d2 & ~0xFFFFu) | 0x11Au;
			a2 = data_05509a_ADDRESS;
			d0_2 = (uint16_t)(io_read16(a0 + 0x62u) - 0xECu);
			L_054F7E = d0_2 < 3u;
			if (!L_054F7E)
			{
				d1_2 = 0x104u;
				a1 = data_05505a_ADDRESS;
				d2 = (d2 & ~0xFFFFu) | 0x116u;
				a2 = data_05508a_ADDRESS;
				d0_2 -= 0x90u;
				L_054F7E = d0_2 < 3u;
				if (!L_054F7E)
				{
					d1_2 = 0xE3u;
					a1 = data_05504a_ADDRESS;
					d2 = (d2 & ~0xFFFFu) | 0xEFu;
					a2 = data_05507a_ADDRESS;
					d0_2 -= 3u;
					L_054F7E = d0_2 < 3u;
				}
			}
			if (L_054F7E)
			{
				if ((io_read8(a0 + 0x27u) & 2u) != 0u)
				{
					d1_2 = (uint16_t)d2;
					a1 = a2;
				}
				stack_8 = d1_2;
				stack = a1;
				stack_10 = (uint16_t)(d0_2 + d1_2);
				stack_C = io_read8(a0 + 0x17u);
				func_053B4A(a0, &d2, p_d4, p_d6, p_a6);
				count = stack_10;
				d1_3 = stack_C;
				func_05553E(a0, &count, &d1_3, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
				d1_2 = (uint16_t)stack_8;
				a1 = stack;
				if (io_read8(a0 + 0x17u) != 0u)
				{
					d0_2 = (uint16_t)(io_read16(a0 + 0x62u) - d1_2);
					d0_2 = (uint16_t)((d0_2 & ~0xFFu) | (uint8_t)(d0_2 + 1u));
					if ((uint8_t)d0_2 == 3u)
						d0_2 = 0u;
					io_write32(a0 + 0xC8u, DATA32(a1 + (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 2)) + (int16_t)((uint32_t)d0_2 << 2));
				}
			}
		}
		d7_2 = 0x1Cu;
		*p_a6 = func_00B18C(d7_2, *p_a6);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 2u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
		io_write8(a0 + 0x35u, 0x16u);
		io_write16(a0 + 0x7Cu, 0x480u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write32(a0 + 0xE0u, io_read32(a0 + 0x54u));
		io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
		d0 = 0x12D00CBu;
		func_0554E4(a0, &d0, p_d1, &d2, p_d4, p_d6, p_a6);
		func_055518(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6);
		func_05992E(a0);
		func_055FAA(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d7, p_a6);
		io_write16(a0 + 0x64u, 0xAu);
		io_write16(a0 + 0x66u, 0xAu);
		io_write16(a0 + 0x68u, 0xFFF8u);
		carry = 0u;
		io_write16(a0 + 0x6Au, 0x2Au);
	}
	else if ((io_read8(a0 + 0x23u) & 1u) == 0u || (io_read8(a0 + 0x22u) & 2u) == 0u)
	{
		io_write16(a0 + 0x78u, d0);
		io_write8(a0 + 0x32u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 2u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
		io_write8(a0 + 0x35u, 1u);
		func_0559E2(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &a2, p_a3, p_a5, p_a6, &carry);
	}
	else
	{
		io_write16(a0 + 0xB2u, d0);
		io_write8(a0 + 0x13u, 1u);
		carry = 0u;
		io_write8(a0 + 0x35u, 0x1Au);
	}
	*p_d0 = d0;
	*p_d2 = d2;
	*p_a2 = a2;
	*p_carry = carry;
}

void func_054E36(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_052C4E(a0);
	func_054E44(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054E3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_052F98(a0);
	func_054E44(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054E44(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d0 = 0xFE00u;
	io_write8(a0 + 0xBu, 0x10u);
	*p_d2 = (*p_d2 & ~0xFFu) | 1u;
	func_0550AA(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_054E56(uint32_t a0)
{
	if (io_read8(a0 + 0x2Cu) == 4u)
		io_write8(a0 + 0x2Cu, 0u);
}

void unreached_054e80(uint32_t d4, uint32_t a0)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	mem_write16(a0 + 0x7Au, 0u);
	mem_write16(a0 + 0x78u, 0u);
	mem_write8(a0 + 0x32u, 0u);
	mem_write16(a0 + 0x22u, mem_read16(a0 + 0x22u) | 0x2002u);
	mem_write16(a0 + 0x22u, mem_read16(a0 + 0x22u) & ~0x181u);
	mem_write8(a0 + 0x35u, 1u);
	mem_write8(a0 + 0x34u, 2u);
	mem_write16(a0 + 0xB4u, 0x600u);
	mem_write16(a0 + 0x7Eu, 0xFFC0u);
	mem_write16(a0 + 0x7Cu, 0u);
	mem_write32(a0 + 0xE0u, mem_read32(a0 + 0x54u));
	mem_write16(a0 + 0xB6u, mem_read16(a0 + 0x36u));
	func_054EBC(a0, &ignored, &ignored_2, &ignored_3, &ignored_4, &d4, &ignored_5, &ignored_6, &ignored_7, &ignored_8);
}

void func_054EBC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	count = 0x12u;
	if (io_read8(a0 + 0x20u) == 3u && unk_104300 == 4u && io_read8(a0 + 0xCDu) != 0u)
		count = 0x68u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x17u));
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_3, p_a5, p_a6, &carry);
	func_053D2A(a0, p_d0, &carry);
	io_write16(a0 + 0x64u, 6u);
	io_write16(a0 + 0x66u, 0xBu);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0550AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_d1 = 0x600u;
	func_0550AE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0550AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d1 = (uint16_t)*p_d1;
	uint32_t carry = *p_carry;
	uint32_t d0_2 = 0, d1_2 = 0;

	io_write16(a0 + 0xB4u, d1);
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) | *p_d2);
	io_write16(a0 + 0xB2u, d0);
	io_write8(a0 + 0x32u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 2u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x1A1u);
	io_write8(a0 + 0x35u, 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write32(a0 + 0xE0u, io_read32(a0 + 0x54u));
	*p_d0 = d0_2;
	*p_d1 = d1_2;
	func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0550E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;
	uint16_t t1 = 0;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		func_054D9A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
		t1 = d0 & 0x4010u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
			d0 = d0 & ~0xFFF0u;
			carry = (uint16_t)d0 == 0u;
			if ((uint16_t)d0 != 1u)
			{
				d0 = (d0 & ~0xFFFFu) | 0x400u;
				*p_d2 = 0u;
				func_055154(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			}
		}
	}
	*p_d0 = d0;
	*p_carry = carry;
}

void func_055116(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_053786(a0);
	*p_d0 = 0x200u;
	*p_d1 = 0u;
	*p_d2 = (*p_d2 & ~0xFFu) | 2u;
	func_0550AE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_055128(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = *p_carry;
	uint16_t t1 = 0;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
		func_054DDE(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
		t1 = d0 & 0x8020u;
		carry = 0u;
		d0 = (d0 & ~0xFFFFu) | t1;
		if (t1 == 0u)
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
			d0 = d0 & ~0xFFF0u;
			carry = (uint16_t)d0 < 2u;
			if ((uint16_t)d0 != 2u)
			{
				d0 = (d0 & ~0xFFFFu) | 0xFC00u;
				*p_d2 = 0x10u;
				func_055154(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
			}
		}
	}
	*p_d0 = d0;
	*p_carry = carry;
}

void func_055154(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint16_t t1 = 0;

	func_054E56(a0);
	d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x22u);
	t1 = d1 & 0x48u;
	carry = 0u;
	d1 = (d1 & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		if ((io_read8(a0 + 0x22u) & 2u) == 0u)
			func_05517E(a0, p_d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
		else
		{
			d2 = (uint8_t)(d2 + 1u);
			io_write8(a0 + 0x13u, d2);
			io_write16(a0 + 0xB2u, *p_d0);
			carry = 0u;
			io_write8(a0 + 0x35u, 0x1Eu);
		}
	}
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05517E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint8_t d7 = 0;
	uint32_t a6 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write8(a0 + 0x32u, 0u);
	io_write8(a0 + 0x34u, 0xCu);
	io_write8(a0 + 0xBu, d2);
	*p_d1 = func_05619A(d0, *p_d1, a0);
	func_053D2A(a0, &ignored, &carry);
	d7 = 2u;
	func_00B18C(d7, a6);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 4u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x181u);
	io_write8(a0 + 0x35u, 0xAu);
	d0_2 = 4u;
	func_055216(a0, &d0_2, p_d1, &d2, &ignored_2, p_d4, p_d6, &ignored_3, p_a2, &ignored_4, &ignored_5, p_a6);
	func_055526(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a3, p_a5, p_a6, &carry);
	io_write16(a0 + 0x64u, 8u);
	io_write16(a0 + 0x66u, 0xEu);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	carry = func_054C78(a0);
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_0551DE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	carry = func_053438(a0);
	*p_d0 = 0xFE00u;
	*p_d1 = 0u;
	*p_d2 = (*p_d2 & ~0xFFu) | 2u;
	func_0550AE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	*p_carry = carry;
}

void func_0551F2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	else
	{
		d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 8);
		func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0551FC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a2, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((io_read8(a0 + 0x27u) & 2u) != 0u || (io_read8(a0 + 0x2Du) == 2u && io_read8(a0 + 0xCCu) == 0xE0u))
	{
		d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 8);
		func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	}
	else
		func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, p_a2, &ignored_3, &ignored_4, p_a6);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_055216(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0, a2 = 0;

	io_write8(a0 + 0x21u, 0u);
	a2 = func_055268((uint8_t)*p_d0, a0);
	io_write32(a0 + 0x48u, a2);
	a1 = a0 + 0xAu;
	a2 = a0 + 0x48u;
	*p_a3 = a0 + 0xECu;
	*p_a5 = a0;
	*p_d7 = 0u;
	func_055326(a0, a1, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &a2, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a2 = a2;
}

void func_055234(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		func_05524C(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, &ignored_2, p_a6, &carry);
	else
	{
		d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 8);
		func_05524C(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, &ignored_2, p_a6, &carry);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_055240(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;

	if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	else
	{
		*p_d0 = (uint8_t)(*p_d0 + 9u);
		func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a2, p_a3, p_a5, p_a6, &carry);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_carry = carry;
}

void func_05524C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, a2 = 0;

	a2 = func_055268((uint8_t)*p_d0, a0);
	io_write32(a0 + 0xC8u, a2);
	a1 = a0 + 0x17u;
	a2 = a0 + 0xC8u;
	*p_a3 = a0 + 0x62u;
	*p_a5 = io_read32(a0 + 0xA8u);
	*p_d7 = 1u;
	func_055326(a0, a1, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &a2, p_a3, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a2 = a2;
	*p_carry = carry;
}

uint32_t func_055268(uint8_t d0, uint32_t a0)
{
	uint32_t a2 = 0;

	a2 = mem_read32(io_read32(a0 + 0xA4u) + (uint16_t)((d0 & 0xFFu) << 2));
	return a2;
}

void func_055278(uint32_t d0, uint32_t d1, uint32_t d2, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t a0_2 = 0, count = 0, d0_2 = 0, d7 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	io_write8(a0 + 0x21u, 0u);
	func_0552EA(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	func_0552FC(d0, a0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a3, p_a5, p_a6);
	d0_2 = io_read8(a0 + 0x21u);
	d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x3Bu);
	d1 = (d1 & ~0xFFu) | (uint8_t)(d1 + 1u);
	d0_2 = (uint8_t)(d0_2 - d1);
	d0_2 = (uint8_t)(0u - d0_2);
	t1 = d0_2 - 1u;
	count = t1;
	if ((int8_t)t1 >= 0)
	{
		a0_2 = io_read32(a0 + 0xA8u);
		do
		{
			if (mem_read8(a0_2 + 0x1Au) == 0u)
			{
				mem_write16(a0_2, 0u);
				mem_write16(a0_2 + 2u, 0u);
				mem_write8(a0_2 + 0x74u, 0u);
				mem_write8(a0_2 + 0x1Au, 0u);
				mem_write8(a0_2 + 6u, 0u);
				mem_write8(a0_2 + 7u, 0u);
			}
			else
			{
				stack = count;
				func_0553B8(count, &d1, &d2, p_d3, p_d4, p_d5, p_d6, &d7, &a0_2, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
				count = stack;
				if (carry)
				{
					mem_write16(a0_2, 0u);
					mem_write16(a0_2 + 2u, 0u);
					mem_write8(a0_2 + 0x74u, 0u);
					mem_write8(a0_2 + 0x1Au, 0u);
					mem_write8(a0_2 + 6u, 0u);
					mem_write8(a0_2 + 7u, 0u);
				}
			}
			t2 = count - 1u;
			count = t2;
			a0_2 += 0x80u;
		} while (t2 != 0xFFFFu);
	}
}

void func_0552D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d5, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;

	io_write8(a0 + 0x21u, 0u);
	*p_a3 = a0 + 0xECu;
	*p_a5 = a0;
	if ((int8_t)io_read8(a0 + 0xAu) < 0)
		io_write32(a0 + 0xA8u, *p_a5);
	else
		func_05535C(a0, *p_a3, p_d0, &d2, &d5, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0552EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t a1 = 0, a2 = 0, a3 = 0, a5 = 0, d7 = 0;

	a1 = a0 + 0xAu;
	a2 = a0 + 0x48u;
	a3 = a0 + 0xECu;
	a5 = a0;
	d7 = 0u;
	func_05530E(a0, a1, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, &d7, &a2, &a3, &a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0552FC(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t a1 = 0;

	a1 = a0 + 0x17u;
	*p_a2 = a0 + 0xC8u;
	*p_a3 = a0 + 0x62u;
	*p_a5 = io_read32(a0 + 0xA8u);
	*p_d7 = 1u;
	func_05530E(a0, a1, &d0, p_d1, &d2, p_d3, p_d4, &d5, p_d6, p_d7, p_a2, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05530E(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t a3 = *p_a3;
	uint32_t carry = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(a1);
	d1 = (d1 & ~0xFFu) | t1;
	if ((int8_t)t1 < 0)
		io_write32(a0 + 0xA8u, *p_a5);
	else if (io_read8(a1) == 0u)
	{
		io_write8(a1, d1);
		func_05535C(a0, a3, &d0, &d2, &d5, p_a5, p_a6);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x22u);
		d0 = d0 & ~0xFF5Fu;
		if ((uint16_t)d0 == 0x20u)
			func_05535C(a0, a3, &d0, &d2, &d5, p_a5, p_a6);
		else
		{
			t2 = d1;
			d1 = (d1 & ~0xFFu) | (uint8_t)(t2 - 1u);
			if (t2 != 1u)
			{
				io_write8(a1, d1);
				func_05535C(a0, a3, &d0, &d2, &d5, p_a5, p_a6);
			}
			else
				func_055326(a0, a1, &d0, &d1, &d2, p_d3, p_d4, p_d6, p_d7, p_a2, &a3, p_a5, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_a3 = a3;
}

void func_055326(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = *p_carry;
	uint32_t a6 = 0;
	uint32_t t1 = 0, t2 = 0;

	a6 = io_read32(*p_a2);
	t1 = a6;
	a6 += 2u;
	*p_d0 = (*p_d0 & ~0xFFFFu) | mem_read16(t1);
	t2 = a6;
	a6 += 2u;
	d1 = (d1 & ~0xFFFFu) | mem_read16(t2);
	memory_sp = memory_sp - 4u;
	func_0553F6(a0, p_d0, &d1, p_d7, &a1, p_a2, p_a3, p_a5, &a6);
	if ((d1 & 0x40u) != 0u)
	{
		a6 = mem_read32(a6);
		d1 = d1 & ~0xC0u;
	}
	mem_write32(*p_a2, a6);
	func_05554C((uint8_t)*p_d7, a0, *p_a3, p_d0, &d1, &d2, p_count_2, p_d4, p_count_3, &a1, p_a5, &a6, &carry);
	io_write8(a0 + 0x21u, io_read8(a0 + 0x21u) + d2);
	if (io_read8(a0 + 0x21u) >= 7u)
		io_write8(a0 + 0x21u, 6u);
	carry = 0u;
	io_write32(a0 + 0xA8u, *p_a5);
	memory_sp = memory_sp + 4u;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a6 = a6;
	*p_carry = carry;
}

void func_05535C(uint32_t a0, uint32_t a3, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_count, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t a5 = *p_a5;
	bool L_0553A2 = false;
	uint16_t count = 0, d2 = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0, t3 = 0, t5 = 0;
	uint32_t t4 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a3);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	a6 = mem_read32(io_read32(a0 + 0x4Cu) + (int16_t)d0);
	d2 = mem_read16(a6);
	count = (uint16_t)d2;
	d2++;
	io_write8(a0 + 0x21u, io_read8(a0 + 0x21u) + d2);
	d2 = (uint16_t)((d2 & ~0xFFu) | io_read8(a0 + 0x21u));
	t1 = (uint8_t)d2;
	d2 = (uint16_t)((d2 & ~0xFFu) | (uint8_t)(t1 - 6u));
	a6 += 2u;
	do
	{
		if (L_0553A2 || (int8_t)t1 <= 6)
		{
			do
			{
				L_0553A2 = false;
				a6 += 4u;
				func_05561E(a0, a5, &d0, &a6);
				a5 += 0x80u;
				t2 = count - 1u;
				count = t2;
			} while (t2 != 0xFFFFu);
		}
		else
		{
			d2 &= 0xFFu;
			io_write8(a0 + 0x21u, 6u);
			t3 = count & 0xFFu;
			count = (uint16_t)(t3 - d2);
			if (d2 <= t3)
			{
				t4 = a5;
				d0 = t4 - a0;
				if (a0 <= t4)
				{
					d0 = 0x80u == 0u ? d0 : d0 / 0x80u;
					if (0x80u == 0u)
						func_001ED4();
					t5 = d0;
					d0 = (d0 & ~0xFFFFu) | (uint16_t)(t5 - 6u);
					if (t5 < 6u)
					{
						d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
						d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 1u);
						L_0553A2 = count <= (uint16_t)d0;
					}
				}
			}
		}
	} while (L_0553A2);
	io_write32(a0 + 0xA8u, a5);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a5 = a5;
	*p_a6 = a6;
}

void func_0553B8(uint32_t count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0;

	count = (count & ~0xFFu) | mem_read8(*p_a0 + 0x1Au);
	carry = (uint8_t)count < 0xBu;
	if ((uint8_t)count < 0xBu)
	{
		a1 = 0x553CAu;
		func_054B5A(a1, &count, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a0, p_a2, p_a3, p_a4, p_a5, p_a6, &carry);
	}
	*p_carry = carry;
}

void func_0553F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;

	memory_sp = memory_sp - 4u;
	mem_write32(memory_sp - 0x20u, *p_d0);
	mem_write32(memory_sp - 0x1Cu, d1);
	mem_write32(memory_sp - 0x18u, *p_d7);
	mem_write32(memory_sp - 0x14u, *p_a1);
	mem_write32(memory_sp - 0x10u, *p_a2);
	mem_write32(memory_sp - 0xCu, *p_a3);
	mem_write32(memory_sp - 8u, *p_a5);
	mem_write32(memory_sp - 4u, *p_a6);
	d1 = LINKED(d1, (uint16_t)d1 >> 6);
	d1 = LINKED(d1, d1 & 0x3FCu);
	memory_sp = memory_sp - 0x20u;
	if ((uint16_t)d1 < 0x2Cu)
	{
		switch ((uint16_t)d1)
		{
		case 0:
			func_05544A();
			break;
		case 4:
			func_055444(a0);
			break;
		case 8:
			func_05544C(a0);
			break;
		case 12:
			func_055452();
			break;
		case 16:
			func_05545E();
			break;
		case 20:
			func_05546A(a0);
			break;
		case 24:
			func_055490();
			break;
		case 28:
			func_05549C();
			break;
		case 32:
			func_0554A8();
			break;
		case 36:
			func_0554B4();
			break;
		case 40:
			func_0554C0();
			break;
		}
		*p_d0 = mem_read32(memory_sp);
		d1 = mem_read32(memory_sp + 4u);
		*p_d7 = mem_read32(memory_sp + 8u);
		*p_a1 = mem_read32(memory_sp + 0xCu);
		*p_a2 = mem_read32(memory_sp + 0x10u);
		*p_a3 = mem_read32(memory_sp + 0x14u);
		*p_a5 = mem_read32(memory_sp + 0x18u);
		*p_a6 = mem_read32(memory_sp + 0x1Cu);
		memory_sp = memory_sp + 0x20u;
	}
	memory_sp = memory_sp + 4u;
	*p_d1 = d1;
}

void func_055444(uint32_t a0)
{
	io_write8(a0 + 0xBu, 0x30u);
	func_05544A();
}

void func_05544A(void)
{
}

void func_05544C(uint32_t a0)
{
	io_write8(a0 + 0xBu, 0u);
}

void func_055452(void)
{
	uint8_t d7 = 0;

	d7 = 0xFu;
	func_00B18C(d7, 0u);
}

void func_05545E(void)
{
	uint8_t d7 = 0;

	d7 = 0x1Bu;
	func_00B18C(d7, 0u);
}

void func_05546A(uint32_t a0)
{
	uint8_t d7 = 0;

	if ((io_read8(a0 + 0x37u) & 0xFu) == 4u)
	{
		d7 = 0x14u;
		func_00B18C(d7, 0u);
		return;
	}
	d7 = 0x1Fu;
	func_00B18C(d7, 0u);
}

void func_055490(void)
{
	uint8_t d7 = 0;

	d7 = 0x19u;
	func_00B18C(d7, 0u);
}

void func_05549C(void)
{
	uint8_t d7 = 0;

	d7 = 0x13u;
	func_00B18C(d7, 0u);
}

void func_0554A8(void)
{
	uint8_t d7 = 0;

	d7 = 0x6Bu;
	func_00B18C(d7, 0u);
}

void func_0554B4(void)
{
	uint8_t d7 = 0;

	d7 = 0x6Cu;
	func_00B18C(d7, 0u);
}

void func_0554C0(void)
{
	uint8_t d7 = 0;

	d7 = 0x17u;
	func_00B18C(d7, 0u);
}

void func_0554CC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t count = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	count = 0u;
	d1 = 0xFFu;
	func_055500(a0, &count, &d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0554D4(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	*p_d1 = 0u;
	func_055500(a0, p_count, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, p_a3, p_a5, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0554D8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_d1 = 0u;
	if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		func_055500(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	else
	{
		d0 = (d0 << 16) | (d0 >> 16);
		func_055500(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0554E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	*p_d1 = 0u;
	if ((io_read8(a0 + 0x27u) & 2u) != 0u || (io_read8(a0 + 0x2Du) == 2u && io_read8(a0 + 0xCCu) == 0xE0u))
	{
		d0 = (d0 << 16) | (d0 >> 16);
		func_055500(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	}
	else
		func_055500(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_055500(uint32_t a0, uint32_t *p_count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_count_2, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0;

	io_write8(a0 + 0x21u, 0u);
	a1 = a0 + 0xAu;
	*p_a3 = a0 + 0xECu;
	*p_a5 = a0;
	*p_d7 = 0u;
	func_05554C((uint8_t)*p_d7, a0, *p_a3, p_count, &d1, &d2, p_count_2, p_d4, p_count_3, &a1, p_a5, p_a6, &carry);
	io_write32(a0 + 0xA8u, *p_a5);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_055518(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a3, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d1 = 0, ignored = 0;

	*p_d0 = (*p_d0 & ~0xFFFFu) | io_read16(a0 + 0x62u);
	d1 = io_read8(a0 + 0x17u);
	func_05553E(a0, p_d0, &d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored, p_a3, p_a5, p_a6, &carry);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}
