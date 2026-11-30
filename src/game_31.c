/**
 *    Name:        game_31.c
 *    Description: the game's functions, part 31 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_058894(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0x2Cu) == 0u)
	{
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		d0 = 0x11u;
		func_055240(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
	}
	a1 = unk_10615C;
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	io_write8(a0 + 0xBu, 0u);
	d1 = (d1 & ~0xFFu) | 0x40u;
	if (mem_read16(a1 + 0x50u) <= (uint16_t)d0)
	{
		d1 = (d1 & ~0xFFu) | (uint8_t)(0u - d1);
		io_write8(a0 + 0xBu, 0x10u);
	}
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xCCu, d1);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0588D6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	if (io_read8(a0 + 0x17u) != 0u)
		return;
	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
	*p_d0 = 0x6E0000u;
	func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_a6, &carry);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

uint32_t func_0588F4(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = func_05876A(a0);
	if (io_read8(a0 + 0xC1u) != 0u)
		io_write8(a0 + 0x34u, 0x40u);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	return d0;
}

void func_05890A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0xC1u) == 0u)
		io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	else
	{
		t1 = io_read8(a0 + 0x34u);
		io_write8(a0 + 0x34u, t1 - 1u);
		if (t1 == 1u)
		{
			a4 = unk_10615C;
			*p_a6 = child_script_05892e_ADDRESS;
			func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &extend);
			io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_058936(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint8_t d7 = 0;

	if (unk_106158 == 0u || mem_read8(unk_106158 + 0x31u) != 4u)
		return;
	*p_d0 = (*p_d0 & ~0xFFu) | 0x42u;
	d7 = 0x44u;
	func_058966(d7, a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_058958(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	*p_d0 = (*p_d0 & ~0xFFu) | 0x48u;
	d7 = 0x46u;
	func_058966(d7, a0, p_d0, p_d1, &d2, p_d3, p_d4, &d5, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_058966(uint8_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x34u, d0);
	if (io_read8(a0 + 0xC1u) != 0u)
	{
		func_00B18C(d7, *p_a6);
		func_0552D6(a0, &d0, &d2, &d5, &ignored, &ignored_2, &ignored_3);
		d0 = (d0 & ~0xFFFFu) | 0x756Bu;
		func_055234(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_4, &ignored, p_a6);
	}
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05898C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x34u, 0x40u);
	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
	*p_d0 = 0x6E0000u;
	func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_a6, &carry);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0589B0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		if (unk_10615C != 0u)
			mem_write8(unk_10615C + 0x40u, 1u);
		func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
		if (io_read8(a0 + 0x20u) >= 2u)
		{
			*p_d0 = 0x13u;
			func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
			io_write8(a0 + 0xCDu, 0x16u);
		}
		else
		{
			*p_d0 = 0x12u;
			func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
			io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0589E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0x17u) != 0u)
		return;
	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
	*p_d0 = 0x13u;
	func_055240(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
	io_write8(a0 + 0xCDu, 0x16u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_058A02(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (io_read8(a0 + 0x17u) == 0u)
	{
		io_write8(a0 + 0x2Cu, 0u);
		func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
		if (io_read8(a0 + 0xC1u) != 0u)
		{
			d7 = 0x84u;
			*p_a6 = func_00B18C(d7, *p_a6);
			unk_105830 += 2u;
			io_write8(a0 + 0x75u, 0xCu);
		}
		io_write8(a0 + 0xCDu, 6u);
		func_058768();
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058A16(void)
{
}

void func_058A18(uint32_t count, uint32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, uint32_t d5, uint32_t d7, uint32_t a2, uint32_t a5)
{
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t a0 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a0 = SPRITE_RAM + 0x2880u;
	count = (count & ~0xFFFFu) | 0x1Fu;
	do
	{
		if (io_read8(a0 + 2u) != 0u)
		{
			stack = count;
			if (io_read8(a0 + 0x1Au) != 5u)
			{
				if (io_read8(a0 + 0x22u) != 0u)
				{
					func_055862(a0, &ignored, &d1, &d4, &d5, &ignored_2, &d7, &ignored_4);
					t1 = io_read8(a0 + 0x72u);
					d1 = (d1 & ~0xFFu) | t1;
					if (t1 == 0u)
						d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
					d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | d1);
				}
				else
				{
					func_058BBE(count, &d1, &d2, &d3, &d4, &d5, &d7, &a0, &a2, &a5);
					if (io_read8(a0 + 2u) != 0u)
					{
						func_058B24(a0, &ignored, &d1, &d3, &d4);
						io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
						io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
						func_058BA2(a0);
						func_014346(d7, a0);
						d7 = func_01431C(a0);
						d0 = io_read16(a0 + 0x50u);
						if (io_read16(a0 + 0x78u) == 0u || (d0 >= 0x60 && d0 <= 0x18F))
						{
							if (io_read16(a0 + 0x7Cu) == 0u)
							{
								func_055862(a0, &ignored, &d1, &d4, &d5, &ignored_2, &d7, &ignored_4);
								t1 = io_read8(a0 + 0x72u);
								d1 = (d1 & ~0xFFu) | t1;
								if (t1 == 0u)
									d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
								d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | d1);
							}
							else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
							{
								if (io_read16(a0 + 0x54u) < 0x10u)
									func_058AE6(a0, &ignored, &d1, &a2, &carry);
								else
								{
									func_055862(a0, &ignored, &d1, &d4, &d5, &ignored_2, &d7, &ignored_4);
									t1 = io_read8(a0 + 0x72u);
									d1 = (d1 & ~0xFFu) | t1;
									if (t1 == 0u)
										d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
									d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
									io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | d1);
								}
							}
							else if (io_read16(a0 + 0x54u) >= 0xF0u)
								func_058AE6(a0, &ignored, &d1, &a2, &carry);
							else
							{
								func_055862(a0, &ignored, &d1, &d4, &d5, &ignored_2, &d7, &ignored_4);
								t1 = io_read8(a0 + 0x72u);
								d1 = (d1 & ~0xFFu) | t1;
								if (t1 == 0u)
									d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
								d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
								io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | d1);
							}
						}
						else
							func_058AE6(a0, &ignored, &d1, &a2, &carry);
					}
				}
			}
			else
			{
				func_059764(a0, &ignored, &d1, &d2, &d4, &d5, &ignored_2, &d7, &a2, &ignored_3, &ignored_4, &carry);
				if (carry)
				{
					io_write16(a0, 0u);
					io_write16(a0 + 2u, 0u);
					io_write16(a0 + 0x60u, 0u);
					io_write16(a0 + 6u, 0u);
					io_write8(a0 + 0x1Au, 0u);
				}
				else
				{
					t1 = io_read8(a0 + 0x72u);
					d1 = (d1 & ~0xFFu) | t1;
					if (t1 == 0u)
						d1 = (d1 & ~0xFFu) | io_read8(a0 + 0x38u);
					d1 = (d1 & ~0xFFu) | (uint8_t)(d1 << 5);
					io_write8(a0 + 0x19u, (io_read8(a0 + 0x19u) & 0x1Fu) | d1);
				}
			}
			count = stack;
		}
		a0 += 0x80u;
		t2 = count - 1u;
		count = (count & ~0xFFFFu) | t2;
	} while (t2 != 0xFFFFu);
}

void func_058AE6(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, a2 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	a2 = a0;
	count = io_read8(a0 + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a2, 0u);
		io_write16(a2 + 2u, 0u);
		io_write16(a2 + 0x60u, 0u);
		io_write16(a2 + 6u, 0u);
		io_write8(a2 + 0x22u, 0u);
		a1 = io_read32(a0 + 0x44u);
		carry = 0u;
		*p_d0 = a1;
		if (a1 != 0u)
		{
			t1 = mem_read8(a1 + 0x16u);
			carry = t1 == 0u;
			mem_write8(a1 + 0x16u, t1 - 1u);
		}
		t2 = count - 1u;
		count = t2;
		a2 += 0x80u;
	} while (t2 != 0xFFFFu);
	*p_count = count;
	*p_a2 = a2;
	*p_carry = carry;
}

uint32_t func_058B1C(uint32_t a0)
{
	uint32_t zero = 0;

	zero = (io_read8(a0 + 0x60u) & 1u) == 0u;
	return zero;
}

void func_058B24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d0 = *p_d0;
	uint8_t d1 = (uint8_t)*p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a1 = 0, d1_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x17u);
	io_write8(a0 + 0x17u, t1 - 1u);
	if (t1 != 1u)
	{
		io_write8(a0 + 0x1Bu, 0u);
		return;
	}
	a1 = io_read32(a0 + 0x1Cu);
	func_058B2E(a0, a1, &d0, &d1_2, &d3, p_d4);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1_2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_058B2E(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d3 = *p_d3;
	uint8_t d0_2 = 0, d1 = 0, d3_2 = 0;
	uint32_t a5 = 0, a6 = 0;

	for (;;)
	{
		d0 = (uint16_t)((d0 & ~0xFFu) | mem_read8(a1));
		a1++;
		d1 = mem_read8(a1);
		a1++;
		if ((uint8_t)d0 == 0xFFu)
		{
			io_write8(a0 + 0x1Bu, 0xFFu);
			break;
		}
		if ((uint8_t)d0 != 0x80u)
		{
			io_write8(a0 + 0x17u, d1);
			a5 = a0;
			a6 = a1;
			d3_2 = mem_read8(a6);
			d0_2 = (uint8_t)d3_2;
			io_write8(a0, (io_read8(a0) & ~0xFu & (d3_2 >> 2) & 0x30u) | (d0_2 & 0xFu) | (d0_2 & 0x30u));
			*p_d4 = 0u;
			a6++;
			func_05565E(a0, a5, &d3, p_d4, &a6);
			io_write16(a0 + 0x5Cu, (int8_t)mem_read8(a6));
			a6++;
			d0 = (uint16_t)(int8_t)mem_read8(a6);
			io_write16(a0 + 0x5Eu, d0);
			io_write32(a0 + 0x1Cu, a6 + 1u);
			io_write8(a0 + 0x1Bu, 0u);
			break;
		}
		a1 = mem_read32(a1);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_058BA2(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = scale_table_ADDRESS;
	io_write16(a0 + 0x10u, scale_table[io_read8(a0 + 0xFu)]);
	io_write16(a0 + 0x14u, io_read16(a0 + 0x10u));
	return a6;
}

void func_058BBE(uint32_t count, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	count = (count & ~0xFFu) | io_read8(*p_a0 + 0x31u);
	a1 = code_table_058bce_ADDRESS;
	func_054B5A(a1, &count, p_d1, p_d2, p_d3, p_d4, p_d5, &ignored, p_d7, p_a0, p_a2, &ignored_2, &ignored_3, p_a5, &ignored_4, &carry);
}

void func_058BEE(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a0, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t a0 = *p_a0;
	uint32_t a3 = *p_a3;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint16_t d1_2 = 0;
	uint32_t a1 = 0, a2 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(a0 + 0x44u);
	a2 = a1;
	if ((mem_read8(a1 + 0x22u) & 2u) != 0u)
	{
		func_05955E(p_d6, &a1, &zero);
		if (zero == 0u)
		{
			io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
			d0 = (d0 & ~0xFFFFu) | mem_read16(a2 + 0x50u);
			d1_2 = 8u;
			if ((mem_read8(a2 + 0xBu) & 0x10u) != 0u)
				d1_2 = (uint16_t)(0u - d1_2);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d1_2);
			d1_2 = 8u;
			if (io_read16(a0 + 4u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | mem_read16(a1 + 0xCu);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + io_read16(a0 + 0x40u));
				d1_2 = 8u;
				io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
			}
			io_write16(a0 + 0x64u, d1_2);
			io_write16(a0 + 0x50u, d0);
			d0 = (d0 & ~0xFFFFu) | mem_read16(a2 + 0x54u);
			d1 = 0x10u;
			d2 = (d2 & ~0xFFFFu) | 8u;
			if ((mem_read8(a2 + 0x23u) & 1u) != 0u)
			{
				d1 = 0xEu;
				d2 = (d2 & ~0xFFFFu) | 4u;
			}
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d1);
			if (io_read16(a0 + 4u) != 0u)
			{
				d0 = (d0 & ~0xFFFFu) | mem_read16(a1 + 8u);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + io_read16(a0 + 0x42u));
				d2 = (d2 & ~0xFFu) | 8u;
			}
			io_write16(a0 + 0x54u, d0);
			io_write16(a0 + 0x64u, d2);
		}
	}
	func_05953E(a0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, &a2, p_a4, p_a5, p_a6);
	if (io_read8(a0 + 0x60u) != 0u)
	{
		t1 = io_read8(a0 + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
		{
			if (io_read8(a0 + 0x31u) == 4u)
			{
				d0 = (((uint16_t)((d0 & ~0xFFu) | io_read8(a0 + 0x26u)) >> 5) & 7u) * 0xAu;
				a1 = data_058f9a_ADDRESS + d0;
				d0 = DATA8(a1);
				stack = a1 + 1u;
				a1 = sprite_stream_0677ca_ADDRESS;
				if ((mem_read8(io_read32(a0 + 0x44u) + 0x27u) & 1u) != 0u)
					a1 = sprite_stream_067892_ADDRESS;
				stack_8 = a1;
				io_write8(a0, io_read8(a0) & 0xCFu);
				io_write8(a0, io_read8(a0) | d0);
				io_write8(a0 + 0xFu, 0x10u);
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				a1 = stack_8;
				a3 = stack;
				d0 = (d0 & ~0xFFu) | DATA8(a3);
				io_write8(a0 + 0x80u, io_read8(a0 + 0x80u) & 0xCFu);
				io_write8(a0 + 0x80u, io_read8(a0 + 0x80u) | d0);
				a2 = io_read32(a0 + 0x44u);
				a3++;
				if (io_read8(a0 + 0x23u) == 0u)
				{
					mem_write16(a2 + 0xF6u, io_read16(a0 + 0x50u));
					mem_write16(a2 + 0xF8u, io_read16(a0 + 0x54u));
				}
				else
				{
					io_write16(a0 + 0x50u, mem_read16(a2 + 0xF6u));
					io_write16(a0 + 0x54u, mem_read16(a2 + 0xF8u));
				}
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = (d0 & ~0xFFFFu) | mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & ~0xFFF6u;
						if ((uint16_t)d0 != 9u)
						{
							d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x26u);
							d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 5);
							d2 = (d2 & ~0xFFu) | (uint8_t)d0;
							d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
							a3 = data_058fea_ADDRESS + (uint16_t)d0;
							d0 = (d0 & ~0xFFFFu) | DATA16(a3);
							a3 += 2u;
							if (((uint8_t)d2 == 0u || (uint8_t)d2 == 4u) && (mem_read8(a2 + 0xBu) & 0x10u) != 0u)
								d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
							io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
							d0 = (d0 & ~0xFFFFu) | DATA16(a3);
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
						}
					}
				}
				io_write16(a0 + 0xD0u, io_read16(a0 + 0x50u));
				io_write16(a0 + 0xD4u, io_read16(a0 + 0x54u));
				if ((mem_read8(a2 + 0x27u) & 2u) != 0u)
				{
					d0 = (d0 & ~0xFFFFu) | mem_read16(a2 + 0x22u);
					if ((d0 & 0x10u) == 0u)
					{
						d0 = d0 & ~0xFFF6u;
						if ((uint16_t)d0 != 9u)
						{
							d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x26u);
							d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 5);
							d2 = (d2 & ~0xFFu) | (uint8_t)d0;
							d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 4);
							d1 = (uint16_t)((io_read8(a0 + 0x23u) & 3u) << 2);
							d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + d1);
							a3 = data_05900a_ADDRESS + (uint16_t)d0;
						}
					}
				}
				d0 = (d0 & ~0xFFFFu) | DATA16(a3);
				io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 4);
				io_write16(a0 + 0x3Cu, d0);
				a3 += 2u;
				d0 = (d0 & ~0xFFFFu) | DATA16(a3);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 4);
				io_write16(a0 + 0x3Eu, d0);
				a3 += 2u;
				d0 = (d0 & ~0xFFFFu) | DATA16(a3);
				io_write16(a0 + 0xD0u, io_read16(a0 + 0xD0u) + d0);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 4);
				io_write16(a0 + 0xBCu, d0);
				a3 += 2u;
				d0 = (d0 & ~0xFFFFu) | DATA16(a3);
				io_write16(a0 + 0xD4u, io_read16(a0 + 0xD4u) + d0);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 4);
				io_write16(a0 + 0xBEu, d0);
				io_write8(a0 + 0x30u, 1u);
				io_write16(a0 + 0x64u, 2u);
				io_write16(a0 + 0x66u, 2u);
				a3 += 2u;
				stack = a1;
				func_058CE4(a0, p_d4, p_d5, p_d6, p_d7, p_a6, &carry);
				a1 = stack;
				io_write8(a0 + 0x80u, io_read8(a0));
				stack = a0;
				a0 += 0x80u;
				io_write8(a0 + 0xFu, 0x10u);
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				a0 = stack;
				io_write16(a0 + 0xF8u, io_read16(a0 + 0x78u));
				io_write16(a0 + 0xFCu, io_read16(a0 + 0x7Cu));
				io_write16(a0 + 0xE4u, 2u);
				io_write16(a0 + 0xE6u, 2u);
				io_write8(a0 + 0xB1u, 5u);
				io_write8(a0 + 0xB0u, 1u);
				io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
				io_write8(a0 + 0xE0u, io_read8(a0 + 0x60u));
				io_write8(a0 + 0x21u, 1u);
				io_write8(a0 + 0xA2u, 0u);
				io_write8(a0 + 0xA1u, 1u);
				io_write16(a0 + 0x84u, io_read16(a0 + 4u));
				carry = 0u;
				io_write8(a0 + 0x99u, io_read8(a0 + 0x19u));
			}
			else
			{
				a2 = sprite_stream_table_058eda_ADDRESS;
				if ((mem_read8(io_read32(a0 + 0x44u) + 0x27u) & 1u) != 0u)
					a2 = sprite_stream_table_058f3a_ADDRESS;
				d0 = (((uint16_t)((d0 & ~0xFFu) | io_read8(a0 + 0x26u)) >> 4) & 0xFu) * 6u;
				a1 = a2 + d0;
				d0 = DATA16(a1);
				a1 = DATA32(a1 + 2u);
				io_write8(a0, io_read8(a0) & 0xCFu);
				io_write8(a0, io_read8(a0) | d0);
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				io_write16(a0 + 0x64u, 2u);
				io_write16(a0 + 0x66u, 2u);
				func_058CE4(a0, p_d4, p_d5, p_d6, p_d7, p_a6, &carry);
			}
		}
	}
	else
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		a1 = sprite_stream_067752_ADDRESS;
		func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
		carry = func_0590EA(a0);
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = d2;
	*p_a0 = a0;
	*p_a2 = a2;
	*p_a3 = a3;
	*p_carry = carry;
}

void func_058CE4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d5 = 0;
	uint32_t d4 = 0;
	uint8_t t1 = 0;

	d4 = io_read8(a0 + 0x26u);
	d5 = io_read16(a0 + 0x74u);
	func_014912(d5, &d4, p_d6, p_d7, p_a6);
	io_write16(a0 + 0x78u, *p_d6);
	io_write16(a0 + 0x7Cu, *p_d7);
	t1 = io_read8(a0 + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(a0 + 0x31u, t1 + 1u);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_carry = carry;
}

void func_05908A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint32_t a1 = 0, d7 = 0;
	uint8_t t1 = 0;

	func_05923A(a0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a4, p_a5, p_a6);
	zero = func_058B1C(a0);
	if (zero == 0u)
	{
		a1 = sprite_stream_067774_ADDRESS;
		func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
		carry = func_0590EA(a0);
	}
	else
	{
		d0 = io_read16(a0 + 0x36u);
		d1 = (d1 & ~0xFFu) | (uint8_t)d0;
		t1 = d0 & 0x30u;
		carry = 0u;
		d0 = (d0 & ~0xFFu) | t1;
		if (t1 != 0u)
		{
			a1 = sprite_stream_067752_ADDRESS;
			func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
			carry = func_0590EA(a0);
		}
		else if ((d1 & 0x40u) != 0u)
		{
			d1 = d1 & 7u;
			if (d1 == 4u)
			{
				d7 = func_0519AC(d7, a0);
				a1 = sprite_stream_0674a8_ADDRESS;
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				carry = func_0590EA(a0);
			}
			else
			{
				d7 = func_0519AC(d7, a0);
				a1 = sprite_stream_067486_ADDRESS;
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				carry = func_0590EA(a0);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d7 = d7;
	*p_carry = carry;
}

uint32_t func_0590EA(uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t t1 = 0;

	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x60u, 0u);
	t1 = io_read8(a0 + 0x31u);
	carry = (uint8_t)(t1 + 1u) < t1;
	io_write8(a0 + 0x31u, t1 + 1u);
	return carry;
}

void func_0590FC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a2, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x1Bu);
	carry = t1 < 0xFFu;
	if (t1 == 0xFFu)
		func_058AE6(a0, p_d0, p_d1, p_a2, &carry);
	*p_carry = carry;
}

void func_059108(uint32_t a0, uint32_t *p_d0, uint32_t *p_count, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = io_read32(a0 + 0x44u);
	func_05955E(p_count, &a1, &zero);
	if (zero == 0u)
	{
		io_write16(a0 + 0x50u, mem_read16(a1 + 0xCu) + io_read16(a0 + 0x40u));
		d0 = (uint16_t)(mem_read16(a1 + 8u) + io_read16(a0 + 0x42u));
		io_write16(a0 + 0x54u, d0);
	}
	t1 = io_read8(a0 + 0x30u);
	carry = t1 == 0u;
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 2u, 0x81u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 3u);
		carry = 0u;
		io_write8(a0 + 0x60u, 0x80u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_059142(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0;
	uint32_t a1 = 0, d7 = 0;
	uint8_t t1 = 0, t5 = 0;
	uint16_t t4 = 0;
	uint32_t t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x30u, 1u);
		if (io_read8(a0 + 0xFu) < 0x20u)
		{
			io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 1u);
			t2 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)io_read16(a0 + 0x3Cu) << 8);
			io_write16(a0 + 0x52u, t2);
			io_write16(a0 + 0x50u, t2 >> 16);
			d0 = (uint32_t)(int16_t)io_read16(a0 + 0x3Eu) << 8;
			t3 = io_read32(a0 + 0x54u) + d0;
			io_write16(a0 + 0x56u, t3);
			io_write16(a0 + 0x54u, t3 >> 16);
			d0 |= io_read8(a0 + 0xFu);
			d0 = d0 & ~0xFF00u;
			d0 = (d0 & ~0xFFFFu) | ((uint16_t)d0 >> 3);
			io_write16(a0 + 0x64u, d0);
			io_write16(a0 + 0x66u, d0);
		}
	}
	func_05923A(a0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a4, p_a5, p_a6);
	zero = func_058B1C(a0);
	if (zero == 0u)
	{
		a1 = sprite_stream_067774_ADDRESS;
		func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
		io_write8(a0 + 0xFu, 0x20u);
		carry = func_0590EA(a0);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x48u);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x4Au);
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 4u);
		t4 = io_read16(a0 + 0x54u);
		carry = (uint16_t)(t4 + d0) < t4;
		io_write16(a0 + 0x54u, t4 + d0);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x36u);
		d1 = (d1 & ~0xFFu) | (uint8_t)d0;
		t5 = d0 & 0x30u;
		carry = 0u;
		d0 = (d0 & ~0xFFu) | t5;
		if (t5 != 0u)
		{
			a1 = sprite_stream_06781a_ADDRESS;
			func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
			io_write8(a0 + 0xFu, 0x20u);
			carry = func_0590EA(a0);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x48u);
			io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x4Au);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 4u);
			t4 = io_read16(a0 + 0x54u);
			carry = (uint16_t)(t4 + d0) < t4;
			io_write16(a0 + 0x54u, t4 + d0);
		}
		else if ((d1 & 0x40u) != 0u)
		{
			d1 = d1 & 7u;
			if (d1 == 4u)
			{
				d7 = func_0519AC(d7, a0);
				a1 = sprite_stream_0674a8_ADDRESS;
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				io_write8(a0 + 0xFu, 0x20u);
				carry = func_0590EA(a0);
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x48u);
				io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x4Au);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 4u);
				t4 = io_read16(a0 + 0x54u);
				carry = (uint16_t)(t4 + d0) < t4;
				io_write16(a0 + 0x54u, t4 + d0);
			}
			else
			{
				d7 = func_0519AC(d7, a0);
				a1 = sprite_stream_0677e0_ADDRESS;
				func_058B2E(a0, a1, &d0, &d1, p_d3, p_d4);
				io_write8(a0 + 0xFu, 0x20u);
				carry = func_0590EA(a0);
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x48u);
				io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d0);
				d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x4Au);
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 4u);
				t4 = io_read16(a0 + 0x54u);
				carry = (uint16_t)(t4 + d0) < t4;
				io_write16(a0 + 0x54u, t4 + d0);
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d7 = d7;
	*p_carry = carry;
}

void func_059204(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t d1 = 0, d7 = 0;

	*p_d6 = 0u;
	d7 = 0xFFF4u;
	io_write16(a0 + 0x36u, 0u);
	d0 &= ~0xFFu;
	func_05A022(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
		*p_d4 = func_059270((uint8_t)*p_d3, *p_d4, (uint16_t)d7, a0);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | *p_d3);
	if (unk_104300 == 2u)
	{
		d0 = io_read16(a0 + 0x62u);
		if (io_read16(a0 + 0x54u) <= d0)
			io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x40u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_05923A(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint8_t d0 = 0;
	uint32_t d1 = 0, d6 = 0, d7 = 0;

	d6 = 4u;
	if (io_read16(a0 + 0x78u) == 0u)
		d6 = 0u;
	else if ((int16_t)io_read16(a0 + 0x78u) < 0)
		d6 = (uint16_t)(0u - d6);
	d7 = 8u;
	if (io_read16(a0 + 0x7Cu) == 0u)
		d7 = 0u;
	else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x36u, 0u);
	d0 = 0u;
	func_05A034(d0, a0, &d1, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	if (carry)
		*p_d4 = func_059270((uint8_t)*p_d3, *p_d4, (uint16_t)d7, a0);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) | *p_d3);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = d6;
	*p_d7 = d7;
}

uint32_t func_059270(uint8_t d3, uint32_t d4, uint16_t d7, uint32_t a0)
{
	d4 = (d4 & ~0xFFu) | (uint8_t)d3;
	d4 = d4 & ~0xF0u;
	if ((uint8_t)d4 == 3u)
	{
		io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x30u);
		return d4;
	}
	io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x40u);
	io_write16(a0 + 0x76u, d7);
	return d4;
}

void func_059290(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0, a2 = 0, d0 = 0, d1 = 0, d2 = 0, d3 = 0, ignored = 0;

	a1 = sprite_stream_table_067364_ADDRESS;
	if ((io_read8(a0 + 0x23u) & 0x10u) != 0u)
	{
		a2 = player_offset_table_067fc6_ADDRESS;
		d1 = 0u;
		d2 = 0u;
		func_059348(a0, a1, &d0, &d1, &d2, &d3, p_d4, p_count, &a2, p_a4, p_a6);
	}
	else
	{
		a2 = player_offset_table_067aa6_ADDRESS;
		if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		{
			d1 = 0u;
			d2 = 0u;
			func_059348(a0, a1, &d0, &d1, &d2, &d3, p_d4, p_count, &a2, p_a4, p_a6);
		}
		else
		{
			a2 = player_offset_table_067d36_ADDRESS;
			d1 = 0u;
			d2 = 0u;
			func_059348(a0, a1, &ignored, &d1, &d2, &d3, p_d4, p_count, &a2, p_a4, p_a6);
			d0 = io_read16(a0 + 0x22u) & 9u;
			if (d0 != 9u)
			{
				d2 = 2u;
				func_0592E4(a0, a5, &d0, &d1, &d2, &d3, p_d4, p_count, &a2, p_a4, p_a6);
			}
		}
	}
	carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = d1;
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a2 = a2;
	*p_carry = carry;
}

void func_0592E4(uint32_t a0, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint8_t d0 = 0;
	uint32_t a1 = 0, a6 = 0, d0_2 = 0, d3 = 0;

	a6 = a5;
	a1 = sprite_stream_table_067384_ADDRESS;
	*p_a2 = player_offset_table_068096_ADDRESS;
	d0 = io_read8(a0 + 0xCCu);
	d1 = (d1 & ~0xFFu) | 0x10u;
	if (d0 < 0x90u)
		d1 = (d1 & ~0xFFu) | (uint8_t)(0u - d1);
	if ((d0 == 0u || d0 == 0x80u) && (io_read8(a0 + 0xBu) & 0x10u) != 0u)
		d1 = (d1 & ~0xFFu) | (uint8_t)(0u - d1);
	if (io_read8(a0 + 0x2Du) == 2u)
	{
		a1 = sprite_stream_table_067364_ADDRESS;
		d1 = 0u;
	}
	func_059348(a0, a1, &d0_2, &d1, p_d2, &d3, p_d4, p_count, p_a2, p_a4, &a6);
	if (io_read8(a0 + 0x20u) < 2u)
	{
		io_write8(a6 + 2u, 1u);
		io_write8(a6 + 0x31u, io_read8(a6 + 0x31u) + 3u);
		io_write8(a6 + 0x30u, 2u);
		io_write8(a6 + 0x60u, 0u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0_2 & 0xFFFFu);
	*p_d1 = d1;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059348(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a6)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint8_t d2 = (uint8_t)*p_d2;
	uint32_t d4 = *p_d4;
	uint32_t a2 = *p_a2;
	uint32_t a6 = *p_a6;
	uint8_t d2_2 = 0;
	uint16_t d0 = 0, d1_2 = 0, d3 = 0;
	uint32_t a0_2 = 0, a1_2 = 0, a2_2 = 0, d2_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	if (io_read8(a0 + 0x2Du) == 2u)
		a6 -= 0x80u;
	io_write8(a6 + 0x60u, 0x80u);
	io_write8(a6 + 0x23u, d2);
	d2_2 = io_read8(a0 + 0xCCu);
	io_write8(a6 + 0x26u, d1 + d2_2);
	a1_2 = mem_read32(a1 + ((uint8_t)((d2_2 >> 3) + 2u) & 0x1Cu));
	stack = a0;
	a0_2 = a6;
	func_058B2E(a0_2, a1_2, &ignored, &ignored_2, &ignored_3, &d4);
	a0_2 = stack;
	io_write16(a0_2 + 0x58u, io_read16(a0_2 + 0x5Cu));
	io_write16(a0_2 + 0x5Au, io_read16(a0_2 + 0x5Eu));
	func_059592(a0_2, p_count, p_a4);
	d0 = io_read16(*p_a4 + 0xCu);
	d1_2 = io_read16(*p_a4 + 8u);
	d2_3 = io_read8(a0_2 + 0xCCu);
	d2_3 = d2_3 >> 3;
	d2_3 = (uint8_t)(d2_3 + 2u) >> 2;
	io_write8(a6 + 0x25u, d2_3);
	if ((io_read8(a0_2 + 0x23u) & 1u) != 0u)
	{
		d2_3 = (uint16_t)(d2_3 - 2u);
		if (d2_3 < 5u)
			d2_3 = (uint16_t)(d2_3 + 8u);
	}
	d2_3 = d2_3 * 6u;
	if ((io_read8(a0_2 + 0x23u) & 8u) != 0u)
		a2 += 0x148u;
	a2_2 = mem_read32(a2 + (int16_t)((uint32_t)(int8_t)io_read8(a0_2 + 0x20u) << 2));
	d3 = mem_read16(a2_2 + (int16_t)d2_3);
	d4 = (d4 & ~0xFFFFu) | mem_read16(a2_2 + 2u + (int16_t)d2_3);
	d2_3 = (d2_3 & ~0xFFu) | mem_read8(a2_2 + 4u + (int16_t)d2_3);
	if ((io_read8(a0_2 + 0xCCu) == 0u || io_read8(a0_2 + 0xCCu) == 0x80u) && (io_read8(a0_2 + 0xBu) & 0x10u) != 0u)
	{
		d3 = (uint16_t)(0u - d3);
		d2_3 = d2_3 ^ 0x10u;
	}
	io_write16(a6 + 0x40u, d3);
	io_write16(a6 + 0x42u, d4);
	d1_2 += d4;
	io_write16(a6 + 0x50u, d0 + d3);
	io_write16(a6 + 0x52u, 0u);
	io_write16(a6 + 0x54u, d1_2);
	io_write16(a6 + 0x56u, 0u);
	io_write8(a6, io_read8(a6) | d2_3);
	io_write8(a6 + 0x31u, 0u);
	io_write8(a6 + 2u, 0x81u);
	io_write16(a6 + 0x48u, 0u);
	io_write16(a6 + 0x4Au, 0xFFFCu);
	io_write32(a6 + 0x44u, a0_2);
	io_write8(a6 + 0xFu, 0x20u);
	io_write16(a6 + 0x10u, 0x40u);
	io_write16(a6 + 0x14u, 0x40u);
	io_write16(a6 + 0x78u, 0u);
	io_write16(a6 + 0x7Cu, 0u);
	io_write8(a6 + 0x6Eu, 1u);
	io_write8(a6 + 6u, 0x40u);
	if ((io_read8(a0_2 + 0x23u) & 8u) == 0u)
		io_write8(a6 + 2u, io_read8(a6 + 2u) | 0x10u);
	d0 = 0x600u;
	if ((io_read8(a0_2 + 0x27u) & 1u) != 0u)
		d0 = 0x7C0u;
	io_write16(a6 + 0x74u, d0);
	io_write16(a6 + 0x64u, 8u);
	io_write16(a6 + 0x66u, 8u);
	io_write8(a6 + 0x38u, 1u);
	if (io_read8(a0_2 + 0x2Du) == 2u)
	{
		io_write8(a6 + 0x20u, 2u);
		io_write8(a6 + 0x21u, 2u);
		io_write8(a0_2 + 0x16u, io_read8(a0_2 + 0x16u) + 2u);
		io_write8(a6 + 0x31u, io_read8(a6 + 0x31u) + 4u);
		a1_2 = a6 + 0x80u;
		io_write8(a1_2 + 0x23u, io_read8(a6 + 0x23u));
		io_write8(a1_2 + 0x23u, io_read8(a1_2 + 0x23u) + 1u);
		io_write8(a1_2 + 0x31u, 0u);
		io_write8(a1_2 + 2u, io_read8(a6 + 2u));
		io_write8(a1_2 + 2u, io_read8(a1_2 + 2u) & 0x7Fu);
		io_write8(a1_2 + 0xFu, 0x20u);
		io_write16(a1_2 + 0x10u, 0x40u);
		io_write16(a1_2 + 0x14u, 0x40u);
		io_write16(a1_2 + 0x78u, 0u);
		io_write16(a1_2 + 0x7Cu, 0u);
		io_write8(a1_2 + 0x6Eu, 1u);
		io_write8(a1_2 + 6u, 0x40u);
		io_write16(a1_2 + 0x64u, 8u);
		io_write16(a1_2 + 0x66u, 8u);
		io_write8(a1_2 + 0x38u, 1u);
		io_write8(a1_2 + 0x22u, 1u);
		io_write8(a1_2 + 0x20u, 2u);
		io_write8(a1_2 + 0x21u, 0u);
		io_write16(a1_2 + 0x58u, 0u);
		io_write16(a1_2 + 0x5Au, 0u);
		io_write8(a1_2 + 0x26u, io_read8(a6 + 0x26u));
		io_write32(a1_2 + 0x44u, a0_2);
	}
	else
	{
		io_write8(a6 + 0x21u, 1u);
		io_write8(a0_2 + 0x16u, io_read8(a0_2 + 0x16u) + 1u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1_2;
	*p_d2 = d2_3;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = d4;
	*p_a2 = a2_2;
	*p_a6 = a6;
}

void func_05953E(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;

	io_write8(a0 + 0x37u, io_read8(a0 + 0x37u) | 0x80u);
	if (io_read16(a0 + 4u) != 0u)
	{
		func_05923A(a0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6);
		if ((io_read8(a0 + 0x37u) & 0x30u) != 0u)
			io_write8(a0 + 0x60u, 0u);
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
}

void func_05955E(uint32_t *p_count, uint32_t *p_a1, uint32_t *p_zero)
{
	uint32_t count = *p_count;
	uint32_t a1 = *p_a1;
	uint32_t zero = *p_zero;
	uint32_t negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t t1 = 0, t2 = 0;
	uint16_t t3 = 0;

	count = (count & ~0xFFFFu) | mem_read16(a1 + 0x22u);
	count = count & ~0xFFF6u;
	if ((uint16_t)count == 1u)
	{
		t1 = mem_read8(a1 + 0x20u);
		zero = (uint8_t)(t1 - 1u) == 0u;
		if (t1 == 1u)
		{
			a1 += 0x80u;
			zero = ((((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFBu) >> 2) & 1u;
		}
	}
	else
	{
		count = 5u;
		for (;;)
		{
			t2 = mem_read8(a1 + 0x74u);
			zero = t2 == 0u;
			if (t2 != 0u)
				break;
			a1 += 0x80u;
			t3 = count - 1u;
			count = t3;
			if (t3 == 0xFFFFu)
			{
				zero = 1u;
				count &= ~0xFFu;
				break;
			}
		}
	}
	*p_count = count;
	*p_a1 = a1;
	*p_zero = zero;
}

void func_059592(uint32_t a0, uint32_t *p_count, uint32_t *p_a4)
{
	uint16_t t1 = 0;

	*p_a4 = a0;
	*p_count = (*p_count & ~0xFFFFu) | io_read16(a0 + 0x22u);
	*p_count = *p_count & ~0xFFF6u;
	if ((uint16_t)*p_count == 1u)
	{
		if (io_read8(a0 + 0x20u) != 1u)
		{
			return;
		}
		*p_a4 += 0x80u;
		return;
	}
	*p_count = 5u;
	do
	{
		if (io_read8(*p_a4 + 0x74u) != 0u)
		{
			return;
		}
		*p_a4 += 0x80u;
		t1 = *p_count - 1u;
		*p_count = t1;
	} while (t1 != 0xFFFFu);
	*p_a4 = a0;
}

uint32_t func_0595C4(uint32_t a0)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d1 = 0;

	d1 = io_read8(a0 + 0x16u);
	if ((io_read8(a0 + 0x27u) & 2u) != 0u)
		d1++;
	carry = d1 < io_read8(a0 + 0x1Bu);
	carry = (((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) ^ 1u) & 1u;
	return carry;
}

void func_0595DC(uint32_t a0, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint8_t t2 = 0, t3 = 0;
	uint16_t t1 = 0, t4 = 0;

	*p_a6 = io_read32(a0 + 0x1Cu);
	count = 7u;
	if (io_read8(a0 + 0x2Du) != 1u)
		count = 6u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(*p_a6 + 2u) != 0u)
		{
			*p_a6 += 0x80u;
			t1 = count - 1u;
			count = t1;
			if (t1 != 0xFFFFu)
				continue;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
		if (io_read8(a0 + 0x2Du) != 1u)
		{
			*p_a6 += 0x80u;
			carry = 0u;
			if (mem_read8(*p_a6 + 2u) != 0u)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		if ((io_read8(a0 + 0x27u) & 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
		*p_a5 = *p_a6 + 0x80u;
		t2 = count - 1u;
		carry = (uint8_t)count == 0u;
		count = (uint16_t)((count & ~0xFFu) | t2);
		if ((int8_t)t2 < 0)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			*p_carry = carry;
			return;
		}
		if (io_read8(a0 + 0x2Du) != 1u)
		{
			t3 = count - 1u;
			carry = (uint8_t)count == 0u;
			count = (uint16_t)((count & ~0xFFu) | t3);
			if ((int8_t)t3 < 0)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				*p_carry = carry;
				return;
			}
		}
		for (;;)
		{
			carry = 0u;
			if (mem_read8(*p_a5 + 2u) == 0u)
			{
				if (io_read8(a0 + 0x2Du) == 1u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				*p_a5 += 0x80u;
				carry = 0u;
				if (mem_read8(*p_a5 + 2u) == 0u)
				{
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
					break;
				}
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
			*p_a5 += 0x80u;
			t4 = count - 1u;
			count = t4;
			if (t4 == 0xFFFFu)
			{
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
				break;
			}
		}
		break;
	}
	*p_carry = carry;
}

void unreached_05965c(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t count = 0;
	uint32_t a6 = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	if ((mem_read8(a0 + 0x27u) & 1u) == 0u || mem_read8(a0 + 0xFDu) != 0u)
		return;
	a6 = mem_read32(a0 + 0x1Cu);
	count = 7u;
	d7 = 3u;
	if ((mem_read8(a0 + 0x27u) & 2u) != 0u)
		d7 += 3u;
	do
	{
		if (mem_read8(a6 + 2u) == 0u)
		{
			a6 += 0x80u;
			t1 = d7;
			d7 = (uint8_t)(t1 - 1u);
			if (t1 == 1u)
				return;
		}
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
}

void func_059694(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d7 = *p_d7;
	uint32_t a1 = 0;

	if (io_read8(a0 + 0x31u) == 0u && (int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_059204(a0, &d0, &d1, p_d2, &d3, p_d4, p_d5, p_d6, &d7, p_a2, p_a4, p_a5, p_a6);
		d3 = d3 & ~0xF8u;
		if ((uint8_t)d3 == 3u || (io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			d0 = io_read16(a0 + 0x76u);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d0);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			func_01CCD6(a0);
			a1 = sprite_stream_0675ae_ADDRESS;
			func_058B2E(a0, a1, &d0, &d1, &d3, p_d4);
			d7 = 0x3Bu;
			*p_a6 = func_00B18C((uint8_t)d7, *p_a6);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = d3;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_0596E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a1 = 0;

	if ((int16_t)io_read16(a0 + 0x78u) >= 0)
		io_write16(a0 + 0x7Au, 0u);
	if (io_read8(a0 + 0x31u) == 0u)
	{
		d0 = io_read16(a0 + 0x62u);
		if (io_read16(a0 + 0x54u) <= d0)
		{
			io_write16(a0 + 0x54u, d0);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			io_write16(a0 + 0x7Cu, 0u);
			a1 = sprite_stream_0677a8_ADDRESS;
			func_058B2E(a0, a1, &d0, &d1, &d3, p_d4);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_059712(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_059694(a0, p_d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, p_a4, p_a5, p_a6);
		func_058B24(a0, p_d0, &d1, p_d3, p_d4);
		t1 = io_read8(a0 + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
			io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
			func_0598EC(a0, p_d0, &d1, p_d4, p_d5, p_d6, p_d7, p_a4, &carry);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_carry = carry;
}

void func_05973C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_0596E0(a0, p_d0, &d1, &d3, p_d4);
		func_058B24(a0, p_d0, &d1, &d3, p_d4);
		t1 = io_read8(a0 + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
			io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
			func_0598EC(a0, p_d0, &d1, p_d4, &d5, &d6, p_d7, p_a4, &carry);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_059764(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		t1 = io_read16(a0 + 0x30u);
		carry = t1 == 0u;
		io_write16(a0 + 0x30u, t1 - 1u);
		if (t1 == 1u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			a1 = io_read32(a0 + 0x44u);
			*p_a2 = a0;
			func_059F7C(a1, *p_a2, &d1, p_d2, p_a3);
			io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
			io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
			func_0598EC(a0, p_d0, &d1, &d4, &d5, &d6, p_d7, p_a4, &carry);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_05978E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_058B24(a0, p_d0, &d1, &d3, p_d4);
		t1 = io_read8(a0 + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
			io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
			func_0598EC(a0, p_d0, &d1, p_d4, &d5, &d6, p_d7, p_a4, &carry);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_0597B4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0, ignored = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_0597EE(a0, &d1, p_d3, p_d4, &d6, &d7, p_a6);
		func_058B24(a0, &ignored, &d1, p_d3, p_d4);
		a1 = io_read32(a0 + 0x44u);
		io_write16(a0 + 0x50u, mem_read16(a1 + 0x50u) - io_read16(a0 + 0x40u));
		io_write16(a0 + 0x54u, mem_read16(a1 + 0x54u) - io_read16(a0 + 0x42u));
		io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
		io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
		func_055862(a0, p_d0, &d1, p_d4, &d5, &d6, &d7, p_a4);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_0597EE(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a0_2 = 0, a1 = 0, ignored = 0, ignored_2 = 0;

	a1 = io_read32(a0 + 0x44u);
	d1 = (d1 & ~0xFFu) | mem_read8(a1 + 0x37u);
	d1 = d1 & ~0xF0u;
	if ((uint8_t)d1 != (mem_read16(a1 + 0xEAu) & 0xFu))
	{
		a1 = a0;
		a0_2 = io_read32(a0 + 0x44u);
		if (io_read8(a1 + 0x1Au) == 6u)
			func_0599C0(a0_2, &ignored, &d1, p_d3, p_d4, &ignored_2, &d6, &d7, p_a6);
		else
			func_059A26(a0_2, &ignored, &d1, p_d3, p_d4, &ignored_2, &d6, &d7, p_a6);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_05982A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_059848(a0, &d1, &d3, p_d4, p_a6);
		func_058B24(a0, p_d0, &d1, &d3, p_d4);
		io_write16(a0 + 0x58u, io_read16(a0 + 0x5Cu));
		io_write16(a0 + 0x5Au, io_read16(a0 + 0x5Eu));
		func_0598EC(a0, p_d0, &d1, p_d4, &d5, &d6, p_d7, p_a4, &carry);
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_059848(uint32_t a0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t a1 = 0, ignored = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	if (io_read8(a0 + 0x35u) != 0u)
	{
		if (io_read8(a0 + 0x35u) == 1u)
		{
			a1 = sprite_stream_0678ec_ADDRESS;
			func_058B2E(a0, a1, &ignored, &d1, &d3, p_d4);
			io_write8(a0 + 0xFu, 8u);
			*p_a6 = func_058BA2(a0);
			io_write8(a0 + 0x34u, 0x20u);
			io_write8(a0 + 6u, 0x40u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
		else if (io_read8(a0 + 0x35u) == 3u)
		{
			t1 = io_read8(a0 + 0x34u);
			io_write8(a0 + 0x34u, t1 - 1u);
			if (t1 == 1u)
			{
				io_write8(a0 + 0x1Au, 0u);
				io_write16(a0 + 2u, 0u);
			}
		}
		else
		{
			t2 = io_read32(a0 + 0x54u) + pose_008000_ADDRESS;
			io_write16(a0 + 0x56u, t2);
			io_write16(a0 + 0x54u, t2 >> 16);
			io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 1u);
			*p_a6 = func_058BA2(a0);
			t3 = io_read8(a0 + 0x34u);
			io_write8(a0 + 0x34u, t3 - 1u);
			if (t3 == 1u)
			{
				io_write8(a0 + 0x34u, 0x10u);
				io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0598B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d1_2 = 0;
	uint32_t d0_2 = 0;
	uint8_t t1 = 0;

	carry = 0u;
	if (io_read8(a0 + 2u) == 0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
	{
		func_058B24(a0, &d0, &d1, &d3, p_d4);
		t1 = io_read8(a0 + 0x1Bu);
		carry = t1 < 0xFFu;
		if (t1 == 0xFFu)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			d0_2 = (int16_t)(int16_t)io_read16(a0 + 0x5Cu) * 0x40u;
			d1_2 = io_read16(a0 + 0x14u);
			d0_2 = d1_2 == 0u ? d0_2 : m68k_divs(d0_2, d1_2);
			if (d1_2 == 0u)
				func_001ED4();
			io_write16(a0 + 0x58u, d0_2);
			d0 = (int16_t)(int16_t)io_read16(a0 + 0x5Eu) * 0x40u;
			d1 = io_read16(a0 + 0x10u);
			d0 = d1 == 0u ? d0 : m68k_divs(d0, d1);
			if (d1 == 0u)
				func_001ED4();
			io_write16(a0 + 0x5Au, d0);
			func_0598EC(a0, &d0, &d1, p_d4, &d5, &d6, p_d7, p_a4, &carry);
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_0598EC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a4, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d7 = 0;

	func_014346(d7, a0);
	*p_d7 = func_01431C(a0);
	if (io_read8(a0 + 0x1Au) == 5u)
	{
		func_055862(a0, &d0, &d1, &d4, &d5, &d6, p_d7, p_a4);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x60u);
		carry = (uint16_t)d0 < 0x130u;
		if ((uint16_t)d0 >= 0x130u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x10u);
			carry = (uint16_t)d0 < 0xE0u;
			if ((uint16_t)d0 >= 0xE0u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			else
			{
				func_055862(a0, &d0, &d1, &d4, &d5, &d6, p_d7, p_a4);
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_05992E(uint32_t a0)
{
	uint32_t a1 = 0;

	a1 = a0 + 0x280u;
	if (io_read8(a1 + 0x1Au) == 6u)
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
		}
	}
}

void func_05993C(uint32_t a0)
{
	uint32_t a1 = 0;

	a1 = a0 + 0x180u;
	if (io_read8(a1 + 0x1Au) == 8u && io_read8(a1 + 2u) != 0u)
	{
		io_write8(a1 + 0x1Au, 0u);
		io_write16(a1 + 2u, 0u);
	}
}

void func_059958(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, p_count, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a0_2 = a6;
		a1 = sprite_stream_0674da_ADDRESS;
		func_058B2E(a0_2, a1, &ignored, &ignored_2, &d3, p_d4);
		a0_2 = stack;
		d0 = io_read16(a0_2 + 0x50u);
		d1 = io_read16(a0_2 + 0x54u);
		d2 = 8u;
		if ((io_read8(a0_2 + 0xBu) & 0x10u) == 0u)
			d2 = (uint16_t)(0u - d2);
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 1u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_0599C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a6 = *p_a6;
	uint32_t carry = 0;
	uint32_t a1 = 0;

	if (io_read8(a0 + 0x21u) < 6u)
	{
		a6 = a0 + 0x280u;
		func_059FD2(a6);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 6u);
		d6 = 0u;
		d7 = io_read16(a0 + 0xAEu);
		func_05A3CE(a0, p_d3, p_d4, &d5, &d6, &d7, &carry);
		if (carry)
		{
			io_write16(a0 + 0xEAu, *p_d3);
			io_write16(a0 + 0x36u, *p_d3);
			io_write16(a6 + 0x40u, 0u);
			io_write16(a6 + 0x42u, 0x18u);
			a1 = sprite_stream_0678a8_ADDRESS;
			func_059A8C(a0, a1, a6, &d0, &d1, p_d3, p_d4);
		}
		else
		{
			io_write16(a6 + 0x40u, 0x28u);
			io_write16(a6 + 0x42u, 0x18u);
			a1 = sprite_stream_0676cc_ADDRESS;
			func_059A8C(a0, a1, a6, &d0, &d1, p_d3, p_d4);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059A26(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a6 = *p_a6;
	uint32_t carry = 0;
	uint32_t a1 = 0;

	if (io_read8(a0 + 0x21u) < 4u)
	{
		a6 = a0 + 0x180u;
		func_059FD2(a6);
		io_write8(a6 + 0x1Au, 8u);
		d6 = 0u;
		d7 = 0xFFE7u;
		func_05A3CE(a0, p_d3, p_d4, &d5, &d6, &d7, &carry);
		if (carry)
		{
			io_write16(a6 + 0x40u, 0u);
			io_write16(a6 + 0x42u, 0xBu);
			io_write16(a6 + 0x10u, 0x50u);
			io_write16(a6 + 0x14u, 0x50u);
			a1 = sprite_stream_0678a8_ADDRESS;
			func_059A8C(a0, a1, a6, &d0, &d1, p_d3, p_d4);
		}
		else
		{
			io_write16(a6 + 0x40u, 4u);
			io_write16(a6 + 0x42u, 0xBu);
			io_write16(a6 + 0x10u, 0x40u);
			io_write16(a6 + 0x14u, 0x40u);
			a1 = sprite_stream_0676cc_ADDRESS;
			func_059A8C(a0, a1, a6, &d0, &d1, p_d3, p_d4);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059A8C(uint32_t a0, uint32_t a1, uint32_t a6, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d3, uint32_t *p_d4)
{
	uint32_t d3 = *p_d3;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	stack = a0;
	a0_2 = a6;
	func_058B2E(a0_2, a1, &ignored, &ignored_2, &d3, p_d4);
	a0_2 = stack;
	d0 = (uint16_t)(io_read16(a0_2 + 0x50u) - io_read16(a6 + 0x40u));
	d1 = (uint16_t)(io_read16(a0_2 + 0x54u) - io_read16(a6 + 0x42u));
	io_write16(a6 + 0x50u, d0);
	io_write16(a6 + 0x54u, d1);
	io_write8(a6 + 2u, 0x81u);
	io_write8(a6 + 0x21u, 1u);
	io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	io_write32(a6 + 0x44u, a0_2);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_059AD4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d1 = (uint16_t)*p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, p_count, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		io_write16(a6 + 0x54u, d1);
		io_write16(a6 + 0x10u, d0);
		io_write16(a6 + 0x14u, d0);
		stack = a0;
		a0_2 = a6;
		a1 = sprite_stream_0674fc_ADDRESS;
		func_058B2E(a0_2, a1, &ignored, &ignored_2, &d3, p_d4);
		a0_2 = stack;
		d0 = io_read16(a0_2 + 0x50u);
		d1 = io_read16(a0_2 + 0x54u);
		d2 = 4u;
		if ((io_read8(a0_2 + 0xBu) & 0x10u) == 0u)
			d2 = (uint16_t)(0u - d2);
		d0 += d2;
		io_write16(a6 + 0x50u, d0);
		d1 += io_read16(a0_2 + 0xAEu);
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + d1);
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 2u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059B3E(uint16_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint16_t d1_2 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, p_count, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		io_write8(a6, io_read8(a0 + 0xBu));
		io_write16(a6 + 0x54u, d1);
		io_write16(a6 + 0x10u, d0);
		io_write16(a6 + 0x14u, d0);
		stack = a0;
		a0_2 = a6;
		a1 = sprite_stream_067546_ADDRESS;
		func_058B2E(a0_2, a1, &ignored, &ignored_2, &d3, p_d4);
		a0_2 = stack;
		d0 = io_read16(a0_2 + 0x50u);
		d1_2 = io_read16(a0_2 + 0x54u);
		d2 = 0xCu;
		if ((io_read8(a0_2 + 0xBu) & 0x10u) == 0u)
			d2 = (uint16_t)(0u - d2);
		d0 += d2;
		io_write16(a6 + 0x50u, d0);
		io_write16(a6 + 0x54u, io_read16(a6 + 0x54u) + (d1_2 + io_read16(a0_2 + 0xAEu)));
		io_write8(a6 + 2u, 0x91u);
		io_write8(a6 + 0x1Au, 3u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059BAE(uint32_t a0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	count = 2u;
	a6 = a0 + 0x280u;
	for (;;)
	{
		carry = 0u;
		if (io_read8(a6 + 2u) == 0u)
			break;
		a6 -= 0x80u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_count = count;
	*p_a6 = a6;
	*p_carry = carry;
}

void func_059BCC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t d3 = (uint16_t)*p_d3;
	uint32_t carry = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a1 = sprite_stream_067568_ADDRESS;
		if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
			a1 = 0x67598u;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &ignored_4, p_d4);
		a0_2 = stack;
		d0 = io_read16(a0_2 + 0x50u);
		d1 = io_read16(a0_2 + 0x54u);
		d2 = 0x14u;
		d3 = 0xFC00u;
		if ((io_read8(a0_2 + 0xBu) & 0x10u) == 0u)
		{
			d2 = (uint16_t)(0u - d2);
			d3 = (uint16_t)(0u - d3);
		}
		io_write16(a6 + 0x50u, d0 + d2);
		io_write16(a6 + 0x54u, d1 + 0x17u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, d3);
		io_write16(a6 + 0x7Eu, 0xFFC0u);
		io_write16(a6 + 0x7Cu, 0x200u);
		io_write16(a6 + 0x62u, io_read16(a0_2 + 0x54u) - 0x21u);
	}
	*p_d2 = d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_a6 = a6;
}

void func_059C66(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_8 = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack_8 = a0;
		stack = a6;
		a1 = sprite_stream_067878_ADDRESS;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &d3, p_d4);
		d7 = 0x3Bu;
		func_00B18C(d7, a6);
		a0_2 = stack_8;
		a6 = stack;
		d1 = io_read16(a0_2 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0_2 + 0x50u));
		io_write16(a6 + 0x54u, d1 + 0x18u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 4u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write8(a6 + 0x31u, 1u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
	*p_carry = carry;
}

void func_059CD2(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6, uint32_t *p_carry)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a1 = sprite_stream_067796_ADDRESS;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &d3, p_d4);
		a0_2 = stack;
		d0 = io_read16(a0_2 + 0x50u);
		d1 = io_read16(a0_2 + 0x54u);
		d2 = (uint16_t)(d1 - 0x1Cu);
		io_write16(a6 + 0x62u, d2);
		io_write16(a6 + 0x50u, d0 - 8u);
		io_write16(a6 + 0x54u, d1 + 0xEu);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 7u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, 8u);
		io_write16(a6 + 0x78u, 0xFF00u);
		io_write16(a6 + 0x7Au, 0x10u);
		io_write16(a6 + 0x7Cu, 0xFA00u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
	*p_carry = carry;
}

void func_059D54(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a1 = sprite_stream_0678ce_ADDRESS;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &d3, p_d4);
		a0_2 = stack;
		d1 = io_read16(a0_2 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0_2 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059DB0(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a1 = sprite_stream_0678d8_ADDRESS;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &d3, p_d4);
		a0_2 = stack;
		d1 = io_read16(a0_2 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0_2 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 9u);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059E0C(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint16_t d1 = 0;
	uint32_t a0_2 = 0, a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	func_059BAE(a0, &ignored, &a6, &carry);
	if (carry == 0u)
	{
		func_059FD2(a6);
		stack = a0;
		a1 = sprite_stream_0678e2_ADDRESS;
		a0_2 = a6;
		func_058B2E(a0_2, a1, &ignored_2, &ignored_3, &d3, p_d4);
		a0_2 = stack;
		d1 = io_read16(a0_2 + 0x54u);
		io_write16(a6 + 0x50u, io_read16(a0_2 + 0x50u));
		io_write16(a6 + 0x54u, d1 - 0x16u);
		io_write8(a6 + 2u, 0x91u);
		io_write16(a6 + 0x10u, 0x40u);
		io_write16(a6 + 0x14u, 0x40u);
		io_write8(a6 + 0x1Au, 0xAu);
		io_write8(a6 + 0x21u, 1u);
		io_write8(a6 + 6u, io_read8(a0_2 + 6u));
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_a6 = a6;
}

void func_059E68(uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a1 = 0;
	uint16_t t1 = 0;

	count = 2u;
	for (;;)
	{
		a1 = a0 + 0x280u;
		if (io_read8(a1 + 0x1Au) == 9u)
		{
			if (io_read8(a1 + 2u) == 0u)
				return;
			io_write8(a1 + 0x1Au, 0u);
			io_write16(a1 + 2u, 0u);
			return;
		}
		if (io_read8(a1 + 0x1Au) == 0xAu)
			break;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
			return;
	}
	if (io_read8(a1 + 2u) == 0u)
		return;
	io_write8(a1 + 0x35u, 1u);
}

void func_059EA2(uint32_t a0, uint32_t *p_count, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, count = 0;
	uint8_t t1 = 0;
	uint16_t t2 = 0;

	count = 2u;
	do
	{
		a1 = a0 + 0x280u;
		t1 = io_read8(a1 + 0x1Au);
		carry = t1 < 5u;
		if (t1 == 5u)
		{
			carry = 0u;
			if (io_read8(a1 + 2u) == 0u)
				break;
			io_write8(a1 + 0x1Au, 0u);
			carry = 0u;
			io_write16(a1 + 2u, 0u);
			break;
		}
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	*p_count = count;
	*p_carry = carry;
}

void func_059EC6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d7, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0;
	uint32_t a6 = 0;

	if ((io_read8(a0 + 0x23u) & 8u) != 0u)
	{
		func_059F58(a0, p_d7, &a6, &carry);
		if (carry == 0u)
			func_059ED6(a0, a6, &d1, p_d2, &d3, p_d4, p_a2);
	}
	else
	{
		func_059BAE(a0, p_d7, &a6, &carry);
		if (carry == 0u)
			func_059ED6(a0, a6, &d1, p_d2, &d3, p_d4, p_a2);
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_059ED6(uint32_t a0, uint32_t a6, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_a2)
{
	uint32_t d3 = *p_d3;
	uint32_t a0_2 = 0, a1 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	func_059FD2(a6);
	stack = a0;
	a1 = sprite_stream_table_0673a4[(io_read8(a0 + 0xFFu) & 3u) * 4u + (io_read8(a0 + 0x20u) & 3u)];
	a0_2 = a6;
	func_058B2E(a0_2, a1, &ignored, &ignored_2, &d3, p_d4);
	a0_2 = stack;
	a1 = a0_2;
	*p_a2 = a6;
	func_059F7C(a1, *p_a2, &d1, p_d2, &ignored_3);
	io_write8(a6 + 2u, 0x91u);
	io_write8(a6 + 0xFu, 0x20u);
	io_write16(a6 + 0x10u, 0x40u);
	io_write16(a6 + 0x14u, 0x40u);
	io_write8(a6 + 0x1Au, 5u);
	io_write8(a6 + 0x21u, 1u);
	io_write8(a6 + 6u, 0x40u);
	io_write16(a6 + 0x30u, 0x78u);
	io_write32(a6 + 0x44u, a0_2);
	io_write8(a6 + 3u, io_read8(a6 + 3u) & 0x7Fu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_059F58(uint32_t a0, uint32_t *p_count, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a6 = 0, count = 0;
	uint16_t t1 = 0;

	a6 = io_read32(a0 + 0x1Cu) + 0x380u;
	count = 7u;
	for (;;)
	{
		carry = 0u;
		if (mem_read8(a6 + 2u) == 0u)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			break;
		}
		a6 -= 0x80u;
		t1 = count - 1u;
		count = t1;
		if (t1 == 0xFFFFu)
		{
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			break;
		}
	}
	*p_count = count;
	*p_a6 = a6;
	*p_carry = carry;
}

void func_059F7C(uint32_t a1, uint32_t a2, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_a3)
{
	uint16_t d0 = 0, d1 = 0;
	uint32_t a3 = 0, d2 = 0;

	d0 = io_read16(a1 + 0x50u);
	d1 = io_read16(a1 + 0x54u);
	d2 = io_read8(a1 + 0xFFu);
	d2 = (uint16_t)(d2 << 2);
	a3 = offset_pairs_059fb2_ADDRESS;
	if ((io_read8(a1 + 0x23u) & 8u) != 0u)
		a3 = 0x59FC2u;
	d1 += DATA16(a3 + 2u + d2);
	io_write16(a2 + 0x50u, d0 + DATA16(a3 + d2));
	io_write16(a2 + 0x54u, d1);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = d2;
	*p_a3 = a3;
}

void func_059FD2(uint32_t a6)
{
	for (uint32_t repeat = 0; repeat < 31u; repeat++)
	{
		io_write16(a6 + 2u, 0u);
		io_write16(a6, 0u);
		a6 += 4u;
	}
	io_write16(a6 + 2u, 0u);
	io_write16(a6, 0u);
}

void func_05A01C(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint8_t d1 = 0;

	d1 = 8u;
	func_05A04E(d0, d1, a0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &carry);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A022(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d1 = 0;

	d1 = 8u;
	func_05A038(d1, a0, &d0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &zero, &negative, &overflow, &carry, &extend);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A028(uint8_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint8_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d1 = 0x10u;
	func_05A04E(d0, d1, a0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, &ignored, p_a5, &ignored_2, &carry);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A02E(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d1 = 0x10u;
	func_05A038(d1, a0, &d0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, &ignored, p_a5, &ignored_2, &zero, &negative, &overflow, &carry, &extend);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

void func_05A034(uint32_t d0, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t d1 = 0;

	d1 = 0x20u;
	func_05A038(d1, a0, &d0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &zero, &negative, &overflow, &carry, &extend);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A038(uint8_t d1, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d0 = *p_d0;
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint16_t t1 = 0;

	d0 = (uint8_t)(d0 | 0x80u);
	d6 = (uint16_t)(d6 + io_read16(a0 + 0x50u) - 0x60u);
	t1 = io_read16(a0 + 0x54u);
	carry = (uint16_t)(d7 + t1) < (uint16_t)d7;
	extend = carry;
	d7 = (uint16_t)(d7 + t1);
	func_05A05A(d1, &d0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &zero, &negative, &overflow, &carry, &extend);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

void func_05A04A(uint8_t d0, uint32_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = *p_carry;
	uint8_t d1 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	d1 = 0x20u;
	func_05A04E(d0, d1, a0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, &ignored, p_a5, &ignored_2, &carry);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A04E(uint32_t d0, uint8_t d1, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t d6 = *p_d6;
	uint32_t d7 = *p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	d6 = (uint16_t)(d6 + io_read16(a0 + 0x50u) - 0x60u);
	d7 = (uint16_t)(d7 + io_read16(a0 + 0x54u));
	func_05A05A(d1, &d0, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a4, p_a5, p_a6, &zero, &negative, &overflow, &carry, &extend);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_carry = carry;
}

void func_05A05A(uint8_t d1, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6, uint32_t *p_zero, uint32_t *p_negative, uint32_t *p_overflow, uint32_t *p_carry, uint32_t *p_extend)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t d7 = *p_d7;
	uint32_t a2 = *p_a2;
	uint32_t zero = *p_zero;
	uint32_t negative = *p_negative;
	uint32_t overflow = *p_overflow;
	uint32_t carry = *p_carry;
	uint32_t extend = *p_extend;
	uint8_t d6_2 = 0;
	uint16_t d7_2 = 0;
	uint32_t stack = 0;
	uint8_t t2 = 0, t4 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;
	uint16_t t1 = 0, t3 = 0, t5 = 0, t6 = 0;

	unk_106106 = d6;
	unk_106108 = d7;
	if (unk_104300 != 1u || (d0 & 1u) == 0u)
	{
		func_05A1DC(&d0, &d2, &d3, &d4, &d5, p_a5, p_a6);
		unk_106160 = d5;
		func_05A2E6((uint16_t)d2, d6, &d0, &d3, &d4, &d5, &d7);
		if ((d0 & 0x40u) == 0u)
		{
			d4 = LINKED(d4, (uint16_t)(0u - d4));
			d5 = (d5 & ~0xFFFFu) | (uint16_t)(d5 - 0x100u);
			d5 = (d5 & ~0xFFFFu) | (uint16_t)(d5 + d4);
			d7 = (uint16_t)(d7 + d5);
			d5 = (d5 & ~0xFFFFu) | unk_105818;
			unk_105818 = d7 + d5;
			a2 = 0x106800u + (int16_t)io_read16(PROTECTION_1C0800);
			d4 = IN_PAGE(d4, mem_read8(a2));
		}
		else if ((d0 & 0x20u) == 0u)
		{
			d2 = ((uint16_t)d3 >> 3) & 3u;
			d3 = LINKED(d3, (uint16_t)d3 >> 5);
			d5 = ((uint16_t)d4 >> 3) & 3u;
			d4 = (uint16_t)d4 >> 5;
			d6_2 = (uint8_t)d4;
			d4 = (d4 >> 3) * ((uint16_t)d7 >> 8);
			if ((d0 & 4u) != 0u)
			{
				stack = d3;
				d4 = mem_read8(*p_a6 + (int16_t)(((uint16_t)d3 >> 3) + d4));
				d4 = (uint16_t)(d4 - 1u);
				d3 = stack & ~0xFFF8u;
			}
			d3 = LINKED(d3, (uint16_t)(d3 << 3));
			d4 = (uint16_t)(d4 << 6);
			d4 = (uint16_t)(d4 + (d6_2 & 7u));
			d3 = LINKED(d3, (uint16_t)(d3 + d4));
			d3 = LINKED(d3, (uint16_t)(d3 << 1));
			d4 = mem_read16(*p_a5 + (int16_t)d3);
			d3 = LINKED(d3, d4) << 7;
			d3 = (d3 << 16) | (d3 >> 16);
			d3 = LINKED(d3, d3 & 0x7Fu);
			d3 = LINKED(d3, (uint16_t)(d3 << 4));
			d6 = (uint16_t)(d2 << 2);
			d3 = LINKED(d3, (uint16_t)(d3 + d6));
			d3 = LINKED(d3, (uint16_t)(d3 + d5));
			d4 = IN_PAGE(d4, metatile_attributes_05e1da[(uint16_t)d3]);
		}
		*p_a4 = attribute_words_05e9da_ADDRESS;
		d4 = LINKED(d4, d4 & 0xFFu);
		d4 = LINKED(d4, (uint16_t)(d4 << 1));
		d4 = LINKED(d4, attribute_words_05e9da[(uint16_t)d4 / 2u]);
		d3 = LINKED(d3, (uint16_t)d4);
		d5 = (d5 & ~0xFFFFu) | (uint16_t)d4;
		d5 = d5 & ~0xFFF8u;
		d3 = LINKED(d3, (uint16_t)(d3 << 2));
		d3 = LINKED(d3, d3 & 0xF00u);
		d3 = LINKED(d3, (uint16_t)(d3 | d5));
		d7_2 = unk_106108;
		t1 = unk_106160;
		carry = (uint16_t)(d7_2 + t1) < d7_2;
		extend = carry;
		d7_2 = (d7_2 + t1) & 7u;
		t2 = d4 & d1;
		d4 = IN_PAGE(d4, t2);
		if (t2 == 0u)
		{
			t3 = 0u - d7_2;
			overflow = 0u - d7_2 != (uint32_t)(int16_t)(0u - d7_2);
			negative = t3 >> 15;
			zero = t3 == 0u;
			d7 = t3;
			t4 = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xEEu;
			extend = t4 >> 4;
			negative = t4 >> 3;
			zero = (t4 >> 2) & 1u;
			overflow = (t4 >> 1) & 1u;
			carry = t4 & 1u;
		}
		else
		{
			t5 = d7_2 ^ 7u;
			negative = t5 >> 15;
			overflow = 0u;
			carry = 0u;
			d7 = t5;
			zero = (d0 & 0x10u) == 0u;
			if ((d0 & 0x10u) != 0u)
			{
				zero = (d0 & 0x40u) == 0u;
				if ((d0 & 0x40u) == 0u)
				{
					d4 = LINKED(d4, (uint16_t)d3);
					d4 = (d4 & ~0xFFu) | (uint8_t)(d4 - 1u);
					if ((uint8_t)d4 < 2u)
					{
						d2 = LINKED(d2, (uint16_t)(unk_106012 >> 16u));
						d2 = LINKED(d2, (uint16_t)(d2 + unk_106106));
						d2 = LINKED(d2, d2 & 7u);
						if ((uint8_t)d4 != 0u)
							d2 = LINKED(d2, (uint16_t)(d2 ^ 7u));
						d2 = LINKED(d2, (uint16_t)(d2 - 8u));
						t6 = d7 + d2;
						carry = (uint16_t)(d7 + d2) < d7;
						overflow = d7 + (int16_t)d2 != (uint32_t)(int16_t)(d7 + d2);
						extend = carry;
						negative = t6 >> 15;
						zero = t6 == 0u;
						d7 = t6;
					}
					else
					{
						a2 -= 0x40u;
						if (a2 < 0x106800u)
							a2 = a2 - 0x106800u + unk_107000_ADDRESS;
						d2 = IN_PAGE(d2, mem_read8(a2));
						*p_a4 = attribute_words_05e9da_ADDRESS;
						d2 = LINKED(d2, d2 & 0xFFu);
						carry = (uint16_t)d2 >> 15;
						extend = carry;
						d2 = LINKED(d2, (uint16_t)(d2 << 1));
						d2 = LINKED(d2, attribute_words_05e9da[(uint16_t)d2 / 2u]);
						d4 = LINKED(d4, (uint16_t)d2);
						t7 = d2 & d1;
						negative = t7 >> 7;
						zero = t7 == 0u;
						overflow = 0u;
						carry = 0u;
						d2 = IN_PAGE(d2, t7);
						if (t7 != 0u)
						{
							d2 = LINKED(d2, (uint16_t)d4);
							d4 = LINKED(d4, d4 & 7u);
							carry = (uint8_t)d4 == 0u;
							extend = carry;
							d4 = (d4 & ~0xFFu) | (uint8_t)(d4 - 1u);
							t8 = d4 - 2u;
							carry = (uint8_t)d4 < 2u;
							overflow = (int8_t)d4 - 2u != (uint32_t)(int8_t)(d4 - 2u);
							negative = t8 >> 7;
							zero = t8 == 0u;
							if ((uint8_t)d4 < 2u)
							{
								d3 = LINKED(d3, d3 & 0xFC00u);
								d3 = LINKED(d3, (uint16_t)(d3 | d4));
								d3 = (d3 & ~0xFFu) | (uint8_t)(d3 + 1u);
								d2 = LINKED(d2, (uint16_t)(d2 << 2));
								d2 = LINKED(d2, d2 & 0xF00u);
								d3 = LINKED(d3, (uint16_t)(d3 | d2));
								d7 = (uint16_t)(d7 + 8u);
								d2 = LINKED(d2, (uint16_t)(unk_106012 >> 16u));
								d2 = LINKED(d2, (uint16_t)(d2 + unk_106106));
								d2 = LINKED(d2, d2 & 7u);
								if ((uint8_t)d4 != 0u)
									d2 = LINKED(d2, (uint16_t)(d2 ^ 7u));
								d2 = LINKED(d2, (uint16_t)(d2 - 8u));
								t6 = d7 + d2;
								carry = (uint16_t)(d7 + d2) < d7;
								overflow = d7 + (int16_t)d2 != (uint32_t)(int16_t)(d7 + d2);
								extend = carry;
								negative = t6 >> 15;
								zero = t6 == 0u;
								d7 = t6;
							}
						}
					}
				}
			}
			t9 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
			extend = t9 >> 4;
			negative = (t9 >> 3) & 1u;
			zero = (t9 >> 2) & 1u;
			overflow = (t9 >> 1) & 1u;
			carry = t9 & 1u;
		}
	}
	else
	{
		negative = 0u;
		zero = 0u == 0u;
		overflow = 0u;
		carry = 0u;
		d3 = 0u;
		t10 = (extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u;
		extend = t10 >> 4;
		negative = (t10 >> 3) & 1u;
		zero = (t10 >> 2) & 1u;
		overflow = (t10 >> 1) & 1u;
		carry = t10 & 1u;
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d2 = d2;
	*p_d3 = d3;
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
	*p_a2 = a2;
	*p_zero = zero;
	*p_negative = negative;
	*p_overflow = overflow;
	*p_carry = carry;
	*p_extend = extend;
}

void func_05A1DC(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint8_t d4_2 = 0;
	uint16_t d2 = 0, d3 = 0;

	if ((d0 & 1u) != 0u)
	{
		d4 = (d4 & ~0xFFu) | unk_106008;
		d4 = (d4 & ~0xFFu) | ((uint8_t)d4 >> 4);
		d4 = d4 & ~0xF9u;
		d4 = d4 | 0x80u;
		d0 = func_05A2E0(d0, (uint8_t)d4);
		d4 = (d4 & ~0xFFFFu) | (uint16_t)(unk_10601A >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D0 >> 16u) < 0)
			d4 += 0xFF00u;
		d4 = (d4 << 16) | (d4 >> 16);
		d5 = (d5 & ~0xFFFFu) | (uint16_t)(unk_10601E >> 16u);
		if ((int16_t)(uint16_t)(unk_1040D4 >> 16u) < 0)
			d5 += 0xFF00u;
		d5 = (d5 << 16) | (d5 >> 16);
		d2 = unk_10600E;
		d3 = unk_106010;
		*p_a5 = unk_1060F2;
		*p_a6 = unk_1060EA;
		unk_106100 = unk_1060FC;
		unk_106101 = unk_1060FD;
		unk_106102 = unk_1060FE;
		unk_106103 = unk_1060FF;
	}
	else
	{
		d4_2 = unk_106008 & 6u;
		d0 = func_05A2E0(d0, d4_2);
		d4 = unk_106012;
		if ((int16_t)(((uint32_t)unk_1040C8 << 8u) | unk_1040C9) < 0)
			d4 += 0xFF00u;
		d4 = (d4 << 16) | (d4 >> 16);
		d5 = unk_106016;
		if ((int16_t)(uint16_t)(unk_1040CC >> 16u) < 0)
			d5 += 0xFF00u;
		d5 = (d5 << 16) | (d5 >> 16);
		d2 = unk_10600A;
		d3 = AT16(unk_10600C, -1);
		*p_a5 = unk_1060EE;
		*p_a6 = unk_1060E6;
		unk_106100 = unk_1060F8;
		unk_106101 = unk_1060F9;
		unk_106102 = unk_1060FA;
		unk_106103 = unk_1060FB;
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = d4;
	*p_d5 = d5;
}

uint32_t func_05A2E0(uint32_t d0, uint8_t d4)
{
	d0 = (d0 & ~0xFFu) | ((uint8_t)d0 >> 3);
	d0 = d0 | (uint8_t)d4;
	return d0;
}

void func_05A2E6(uint16_t d2, uint16_t d6, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d7 = *p_d7;
	uint32_t carry = 0;
	uint8_t t1 = 0, t2 = 0;

	func_05A346((uint16_t)d4, (uint16_t)d5, d6, &d0, &d7, &carry);
	if (carry)
	{
		func_05A318(&d0, &d3, &d4, &d5, &d7, &carry);
		if (carry == 0u)
		{
			d4 = (uint16_t)(d4 - 0x160u + d6);
			if ((int16_t)d4 < 0)
			{
				t1 = unk_106103;
				d4 = (d4 & ~0xFFu) | t1;
				if (t1 == 0u)
				{
					d3 = (d3 & ~0xFFu) | (uint8_t)d4;
					d0 = (uint8_t)(d0 | 0x20u);
				}
				else
					d4 = 0u;
			}
			else if ((uint16_t)d2 <= d4)
			{
				t2 = unk_106102;
				d4 = (d4 & ~0xFFu) | t2;
				if (t2 == 0u)
				{
					d3 = (d3 & ~0xFFu) | (uint8_t)d4;
					d0 = (uint8_t)(d0 | 0x20u);
				}
				else
					d4 = (uint16_t)(d2 - 8u);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d7 = (*p_d7 & 0xFFFF0000u) | (d7 & 0xFFFFu);
}

void func_05A318(uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d7, uint32_t *p_carry)
{
	uint8_t d0 = (uint8_t)*p_d0;
	uint16_t d3 = (uint16_t)*p_d3;
	uint8_t d4 = (uint8_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint16_t t1 = 0;

	d5 = (uint16_t)(d5 - 0xF8u + d7);
	d7_2 = (uint16_t)d3;
	if ((int16_t)d5 < 0)
	{
		d4 = unk_106101;
		d3 = (uint16_t)((d3 & ~0xFFu) | d4);
		carry = 0u;
		d0 |= 0x20u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		t1 = d3 - 0x21u;
		carry = t1 < d5;
		d3 = (uint16_t)(t1 - d5);
		if (t1 < d5)
		{
			d4 = unk_106100;
			d3 = (uint16_t)((d3 & ~0xFFu) | d4);
			carry = 0u;
			d0 |= 0x20u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7_2;
	*p_carry = carry;
}

void func_05A346(uint16_t d4, uint16_t d5, uint16_t d6, uint32_t *p_d0, uint32_t *p_d7, uint32_t *p_carry)
{
	uint8_t d0 = (uint8_t)*p_d0;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;

	unk_105818 = d4;
	unk_105A0A = d5;
	d7 -= 0x10u;
	if ((d0 & 0x80u) != 0u)
	{
		unk_105CB0 = d6;
		unk_105806 = d7;
		unk_1058FC = 0x8ABCu;
		carry = 0u;
		d0 |= 0x40u;
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	else
	{
		unk_105CB0 = d6;
		if (d7 >= 0xE0u)
		{
			unk_105806 = d7;
			unk_1058FC = 0x8ABCu;
			carry = 0u;
			d0 |= 0x40u;
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
		else
		{
			unk_105806 = d7;
			if (d6 >= 0x160u)
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				d0 |= 0x40u;
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
			}
			else
			{
				unk_1058FC = 0x8ABCu;
				carry = 0u;
				d0 = (uint8_t)d0;
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_carry = carry;
}

void func_05A3CE(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_carry)
{
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint16_t d7 = (uint16_t)*p_d7;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d3 = 0;

	d3 = 0u;
	if (unk_104300 != 6u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		d4 = (uint16_t)((uint16_t)(unk_106012 >> 16u) - 0x160u);
		d6 = (uint16_t)(d6 + io_read16(a0 + 0x50u) - 0x60u + d4);
		carry = d6 < 0x24C0u;
		if (d6 < 0x24C0u)
		{
			if (d6 < 0x2000u)
				d3 = 0x100u;
			d7 += io_read16(a0 + 0x54u);
			carry = d7 < 0x58u;
			if (d7 < 0x58u)
			{
				d5 = 0x2420u;
				if (d7 < 0x40u)
				{
					d5 += 0x10u;
					if (d7 < 0x30u)
						d5 += 0x20u;
				}
				carry = d6 < d5;
				if (d6 < d5)
				{
					carry = (uint8_t)(d3 + 4u) < (uint8_t)d3;
					d3 |= (uint8_t)(d3 + 4u);
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 0x11u) & 1u;
				}
			}
		}
	}
	*p_d3 = d3;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_d7 = (*p_d7 & 0xFFFF0000u) | d7;
	*p_carry = carry;
}

void func_05A432(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint16_t d7_2 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint32_t stack = 0, stack_8 = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x25u);
	stack = d7;
	*p_a3 = func_05AE4E(d7);
	func_0024BA(p_d0, &ignored, &ignored_2);
	unk_105A0A = stack;
	unk_1058FC = 0x6003u;
	d7_2 = (uint16_t)(io_read16(PROTECTION_1C0800) * 0xCu);
	stack = protection_maps_ADDRESS + (int16_t)d7_2;
	func_05ABBC((uint8_t)d7_2, p_d0, p_d5, p_d6, &ignored_3);
	a6 = stack;
	*p_a4 = DATA32(a6);
	a6 += 4u;
	*p_a5 = DATA32(a6);
	a6 = DATA32(a6 + 4u);
	stack_8 = *p_a4;
	stack = *p_a5;
	func_00C506(p_d0, &ignored, &ignored_2, &d4, p_d5, p_d6, &ignored_4, &ignored_5, &a6);
	a6 = stack_8;
	func_00C506(p_d0, &ignored, &ignored_2, &d4, p_d5, p_d6, &ignored_4, &ignored_5, &a6);
	a6 = stack;
	func_00C506(p_d0, &ignored, p_d3, &d4, p_d5, p_d6, p_a1, p_a4, &a6);
	func_05AEC2(p_d2, p_d3, &a6);
	unk_1060AC = 0u;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_a6 = a6;
}

uint32_t func_05A50C(uint32_t count)
{
	uint32_t a6 = 0, d0 = 0;
	uint16_t t1 = 0;

	a6 = SPRITE_RAM;
	count = (count & ~0xFFFFu) | 0xFFFu;
	d0 = 0u;
	do
	{
		io_write32(a6, d0);
		t1 = count - 1u;
		count = (count & ~0xFFFFu) | t1;
		a6 += 4u;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_05A520(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a6 = 0, d2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0;
	uint32_t jump_target = 0;

	stack = d7;
	if (d7 != 0x13u)
		*p_d6 = func_05A50C(*p_d6);
	*p_a3 = func_05AE4E(d7);
	func_0024BA(&ignored, &ignored_2, p_d3);
	func_04E422();
	unk_106012 &= 0xFFFF0000u;
	unk_10601A &= 0xFFFF0000u;
	unk_106186 &= 0xFFFF0000u;
	unk_10618A &= 0xFFFF0000u;
	unk_1040F8 = 0u;
	unk_104100 = 0u;
	unk_1040FC = 0u;
	unk_104104 = 0u;
	unk_105A0A = stack;
	unk_1058FC = 0x6004u;
	a6 = 0x5A938u + (int16_t)(io_read16(PROTECTION_1C0800) * 0x18u);
	unk_106012 = (unk_106012 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10601A = (unk_10601A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_106186 = (unk_106186 & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	unk_10618A = (unk_10618A & 0xFFFFu) | ((DATA16(a6) & 0xFFFFu) << 16u);
	a6 += 2u;
	d0 = DATA8(a6);
	d1 = d0 & 0x80u;
	io_write8(PRIORITY_5C0709, d0 & 0x7Fu);
	a6++;
	d0 = DATA8(a6);
	d2 = d0;
	d2 = d2 & 0x80u;
	io_write8(PRIORITY_5C0707, d0 & 0x7Fu);
	a6++;
	io_write8(TILES_603B00, DATA8(a6));
	a6++;
	io_write8(TILES_603E00, DATA8(a6));
	a6++;
	*p_a4 = DATA32(a6);
	a6 += 4u;
	*p_a5 = DATA32(a6);
	stack_10 = d1;
	stack_C = d2;
	stack_8 = *p_a5;
	stack = a6 + 4u;
	*p_d0 = func_05C078();
	io_write8(TILES_603402, unk_1040C8);
	io_write8(TILES_603400, unk_1040C9);
	io_write8(TILES_603018, (uint8_t)(unk_1040CC >> 16u));
	io_write8(TILES_603403, (uint8_t)(unk_1040D0 >> 24u));
	io_write8(TILES_603401, (uint8_t)(unk_1040D0 >> 16u));
	io_write8(TILES_603019, (uint8_t)(unk_1040D4 >> 16u));
	a6 = *p_a4;
	d1 = (uint8_t)stack_10;
	func_05A640(d1, a6, p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a4, p_a5);
	d1 = (uint8_t)stack_C;
	a6 = stack_8;
	func_05A640(d1, a6, p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a4, p_a5);
	jump_target = DATA32(stack);
	switch (jump_target)
	{
	case func_05A6BE_ADDRESS:
		func_05A6BE();
		break;
	case func_05A6C0_ADDRESS:
		func_05A6C0(p_d0, p_d4, p_d5, p_d6, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A6DC_ADDRESS:
		func_05A6DC();
		break;
	case func_05A6F2_ADDRESS:
		func_05A6F2(p_d0, &d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		break;
	case func_05A6FE_ADDRESS:
		func_05A6FE(p_d0, &d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		break;
	case func_05A70A_ADDRESS:
		func_05A70A(p_d0, &d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		break;
	case func_05A71A_ADDRESS:
		func_05A71A(p_d0, &d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A726_ADDRESS:
		func_05A726(p_d0, &d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A732_ADDRESS:
		func_05A732(p_d0, &d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		break;
	case func_05A742_ADDRESS:
		func_05A742(p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A76C_ADDRESS:
		func_05A76C(p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A796_ADDRESS:
		func_05A796(p_d0, &d2, p_d3, p_d5, p_d6, p_a1, p_a2, p_a4, p_a5, &a6);
		break;
	case func_05A7A2_ADDRESS:
		func_05A7A2();
		break;
	case func_05A806_ADDRESS:
		func_05A806();
		break;
	case func_05A808_ADDRESS:
		func_05A808(p_d0, &d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, &a6);
		break;
	case func_05A88E_ADDRESS:
		func_05A88E(p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a3, p_a4, p_a5, &a6);
		break;
	}
	unk_1060AC = 0u;
	*p_d2 = d2;
	*p_a6 = a6;
}

void func_05A640(uint8_t d1, uint32_t a6, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t count = 0;
	uint32_t a6_2 = 0;

	if (a6 != 0xFFFFFFFFu)
	{
		if (d1 != 0u)
		{
			*p_a4 = mem_read32(a6);
			a6 += 4u;
			*p_d0 = mem_read32(a6);
			a6 += 4u;
			*p_a5 = mem_read32(a6);
			a6 += 4u;
			*p_d2 = mem_read8(a6);
			a6++;
			count = mem_read8(a6);
			a6++;
			*p_d3 = mem_read16(a6);
			a6_2 = mem_read32(a6 + 2u);
			func_05A666(*p_d0, count, *p_a5, a6_2, p_d2, p_d3, &d5, p_d6, p_a4);
		}
		else
			func_00C506(p_d0, p_d2, p_d3, &d4, &d5, p_d6, p_a1, p_a4, &a6);
	}
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A666(uint32_t d0, uint16_t count, uint32_t a5, uint32_t a6, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_count_2, uint32_t *p_count_3, uint32_t *p_a4)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a4 = *p_a4;
	uint16_t count_4 = 0, d6 = 0;
	uint32_t count_5 = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint16_t t9 = 0, t10 = 0, t11 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	d3 = (int16_t)d3;
	count = (uint8_t)(count - 1u);
	d2 = (uint8_t)(d2 - 1u);
	do
	{
		count_4 = (uint16_t)d2;
		stack = a4;
		do
		{
			d6 = mem_read8(a6);
			a6++;
			stack_8 = a5;
			a5 += (uint16_t)((uint32_t)d6 << 5);
			count_5 = 3u;
			do
			{
				t1 = a4;
				a4++;
				mem_write8(t1, mem_read8(a5));
				a5++;
				t2 = a4;
				a4++;
				mem_write8(t2, mem_read8(a5));
				a5++;
				t3 = a4;
				a4++;
				mem_write8(t3, mem_read8(a5));
				a5++;
				t4 = a4;
				a4++;
				mem_write8(t4, mem_read8(a5));
				a5++;
				t5 = a4;
				a4++;
				mem_write8(t5, mem_read8(a5));
				a5++;
				t6 = a4;
				a4++;
				mem_write8(t6, mem_read8(a5));
				a5++;
				t7 = a4;
				a4++;
				mem_write8(t7, mem_read8(a5));
				a5++;
				t8 = a4;
				mem_write8(t8, mem_read8(a5));
				a4 += 0x79u;
				t9 = count_5 - 1u;
				count_5 = t9;
				a5++;
			} while (t9 != 0xFFFFu);
			a5 = stack_8;
			a4 -= 0x1F8u;
			t10 = count_4 - 1u;
			count_4 = t10;
		} while (t10 != 0xFFFFu);
		a4 = stack + 0x200u;
		if (d0 <= a4)
			a4 -= 0x1000u;
		a6 += d3;
		t11 = count - 1u;
		count = t11;
	} while (t11 != 0xFFFFu);
	func_05A6BE();
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = d3;
	*p_count_2 = (*p_count_2 & 0xFFFF0000u) | count_4;
	*p_count_3 = count_5;
	*p_a4 = a4;
}

void func_05A6BE(void)
{
}

void func_05A6C0(uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint8_t d7 = 0;
	uint32_t d0 = 0, d4 = 0, ignored = 0, ignored_2 = 0;

	*p_a6 = palette_record_06d82c_ADDRESS;
	func_00D04E(*p_a6, &d4, &ignored, &ignored_2, p_a3, p_a4, p_a5);
	d7 = 0x81u;
	func_05ABA4(d7, &d0, p_d5, p_d6, p_a6);
	unk_1061AB = 0u;
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
}

void func_05A6DC(void)
{
	unk_104100 = pose_008000_ADDRESS;
	unk_104104 = pose_008000_ADDRESS;
}

void func_05A6F2(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0;

	*p_a6 = picture_script_06fcb6_ADDRESS;
	func_00C75C(p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A6FE(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0;

	*p_a6 = picture_script_06fcc0_ADDRESS;
	func_00C75C(p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A70A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0;

	func_05A914();
	*p_a6 = picture_script_06fcd2_ADDRESS;
	func_00C75C(p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A71A(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = 0;

	*p_a3 = object_list_070bf0_ADDRESS;
	func_05BF00(&d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
}

void func_05A726(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = 0;

	*p_a3 = object_list_070c12_ADDRESS;
	func_05BF00(&d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
}

void func_05A732(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0;

	func_05A914();
	*p_a6 = picture_script_06fd00_ADDRESS;
	func_00C75C(p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A742(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_05A914();
	unk_10400C = 4u;
	unk_10400D = 0u;
	*p_a6 = picture_script_06fd1c_ADDRESS;
	func_00C75C(p_d0, &ignored, p_d3, &d5, &ignored_2, p_a1, p_a2, &ignored_3, &ignored_4, p_a6);
	*p_a3 = object_list_070c4e_ADDRESS;
	func_05BF00(p_d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A76C(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_05A914();
	unk_10400C = 0x1Eu;
	unk_10400D = 0u;
	*p_a6 = picture_script_06fd52_ADDRESS;
	func_00C75C(p_d0, &ignored, p_d3, &d5, &ignored_2, p_a1, p_a2, &ignored_3, &ignored_4, p_a6);
	*p_a3 = object_list_070cc0_ADDRESS;
	func_05BF00(p_d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A796(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = 0;

	*p_a6 = picture_script_06fd88_ADDRESS;
	func_00C75C(p_d0, p_d2, p_d3, &d5, p_d6, p_a1, p_a2, p_a4, p_a5, p_a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A7A2(void)
{
	io_write8(TILES_603900, io_read8(TILES_603900) & ~3u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 2u);
	unk_106118 |= 4u;
	unk_106122 = unk_106012;
	unk_106164 = unk_106012;
	unk_10612E = 0u;
	unk_106130 = 0u;
	unk_106121 = 0x13u;
	unk_106163 = 1u;
	unk_1040F8 = 0x60000u;
	unk_10612A = 0x100u;
	unk_10612C = 0x300u;
}

void func_05A806(void)
{
}

void func_05A808(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d0 = 0;

	*p_a3 = object_list_069bc2_ADDRESS;
	func_05BF00(&d0, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	io_write8(TILES_603900, io_read8(TILES_603900) & 0xE7u);
	io_write8(TILES_603900, io_read8(TILES_603900) | 0x10u);
	unk_106119 |= 4u;
	unk_106126 = unk_10601A;
	unk_106168 = unk_10601A;
	unk_10612A = 0u;
	unk_10612C = 0u;
	unk_106121 = 7u;
	unk_106163 = 7u;
	unk_10611A = 4u;
	unk_10619E = 2u;
	unk_10611C = 4u;
	unk_106114 = 0x40u;
	unk_1061A0 = 0x20u;
	unk_106116 = 0x40u;
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
}

void func_05A88E(uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d5 = *p_d5;
	uint8_t d0 = 0;
	uint32_t ignored = 0;

	*p_a3 = object_list_069da6_ADDRESS;
	*p_a4 = SPRITE_RAM + 0x180u;
	*p_d6 = 4u;
	func_05BF08(&ignored, p_d2, p_d3, p_d4, p_d6, p_a3, p_a4, p_a5, p_a6);
	d0 = 0xA0u;
	io_write8(SPRITES_18000F, 0xA0u);
	io_write8(SPRITES_18008F, 0xA0u);
	io_write8(SPRITES_18010F, 0xA0u);
	io_write16(SPRITES_180070, 0xFF00u);
	io_write16(SPRITES_180072, 0xD0u);
	io_write8(SPRITES_18018F, 0xA0u);
	io_write8(SPRITES_18020F, 0xA0u);
	io_write8(SPRITES_18028F, 0xA0u);
	io_write16(SPRITES_1801F0, 0xFF80u);
	io_write16(SPRITES_1801F2, 0xE0u);
	io_write8(SPRITES_18030F, 0xA0u);
	io_write8(SPRITES_18038F, 0xA0u);
	io_write8(SPRITES_18040F, 0xA0u);
	io_write16(SPRITES_180370, 0x80u);
	io_write16(SPRITES_180372, 0xF0u);
	io_write8(SPRITES_18048F, 0xA0u);
	io_write8(SPRITES_18050F, 0xA0u);
	io_write8(SPRITES_18058F, 0xA0u);
	io_write16(SPRITES_1804F0, 0x100u);
	io_write16(SPRITES_1804F2, 0x100u);
	func_05CA0E(p_d4, &d5, p_a1, p_a2);
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05A914(void)
{
	uint16_t count = 0;
	uint32_t a4 = 0, d6 = 0, d7 = 0;
	uint16_t t1 = 0, t2 = 0;

	d6 = 0x7FFF7FFFu;
	d7 = 0u;
	a4 = PALETTE_RAM + 0xC00u;
	count = 0xFu;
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
	count = 7u;
	do
	{
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		a4 += 4u;
		io_write32(a4, d6);
		t2 = count - 1u;
		count = t2;
		a4 += 4u;
	} while (t2 != 0xFFFFu);
}

void func_05ABA4(uint8_t d7, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint8_t d1 = 0;
	uint32_t d0 = 0;

	if (d7 != 0u)
		func_05ABBC(d7, &d0, p_d5, p_d6, p_a6);
	else
	{
		*p_d6 = 0x1Bu;
		*p_d5 = 0x27u;
		*p_a6 = TILE_RAM + 0x118u;
		d0 = 0u;
		d1 = 0x90u;
		func_05ABE8((uint8_t)d0, d1, (uint16_t)*p_d5, p_d6, p_a6);
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | (d0 & 0xFFu);
}

void func_05ABBC(uint8_t d7, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t d5 = 0;

	if ((d7 & 0x80u) != 0u)
	{
		*p_d6 = 0x1Bu;
		d5 = 0x23u;
		*p_a6 = TILE_RAM + 0x11Cu;
		d0 = 0u;
		d1 = 0x10u;
		func_05ABE8(d0, d1, (uint16_t)d5, p_d6, p_a6);
	}
	else
	{
		*p_d6 = 0x17u;
		d5 = 0x23u;
		*p_a6 = TILE_RAM + 0x21Cu;
		d0 = 0u;
		d1 = 0x10u;
		func_05ABE8(d0, d1, (uint16_t)d5, p_d6, p_a6);
	}
	*p_d0 = (*p_d0 & 0xFFFFFF00u) | d0;
	*p_d5 = d5;
}

void func_05ABE8(uint8_t d0, uint8_t d1, uint16_t d5, uint32_t *p_count, uint32_t *p_a6)
{
	uint16_t count = (uint16_t)*p_count;
	uint32_t a6 = *p_a6;
	uint16_t count_2 = 0;
	uint16_t t1 = 0, t2 = 0;

	do
	{
		count_2 = (uint16_t)d5;
		do
		{
			io_write8(a6, d0);
			a6++;
			io_write8(a6, d1);
			t1 = count_2 - 1u;
			count_2 = t1;
			a6++;
		} while (t1 != 0xFFFFu);
		a6 += (int16_t)((0u - (d5 - 0x3Fu)) << 1);
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
	*p_count = (*p_count & 0xFFFF0000u) | count;
	*p_a6 = a6;
}

void func_05AC0E(uint32_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d6 = *p_d6;
	uint32_t a6 = 0, d4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	unk_1060AC = 1u;
	a6 = palette_record_00e084_ADDRESS;
	func_00D04E(a6, &d4, p_d5, &d7, &ignored, &ignored_2, p_a5);
	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	io_write8(TILES_603B00, 0x10u);
	io_write8(TILES_603E00, 0x32u);
	*p_a3 = func_05AE4E((uint16_t)d7);
	func_0024BA(p_d0, &ignored_3, &ignored_4);
	func_05AEC2(&ignored_3, &ignored_4, &ignored_5);
	a6 = tile_map_0a60da_ADDRESS;
	func_00C506(p_d0, p_d2, p_d3, &d4, p_d5, &d6, p_a1, p_a4, &a6);
	unk_1060AC = 0u;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a6 = a6;
}

void unreached_05ac64(void)
{
	uint8_t d1 = 0;
	uint16_t count = 0, count_2 = 0, d0 = 0;
	uint32_t a6 = 0;
	uint16_t t1 = 0, t2 = 0;

	a6 = TILE_RAM + 0x120u;
	d0 = 0x446u;
	count = 0x1Bu;
	do
	{
		count_2 = 0xFu;
		do
		{
			d1 = (uint8_t)(d0 >> 8);
			io_write8(a6, (d1 & 3u) | ((d1 & 4u) << 2) | ((d1 & 0x18u) >> 1));
			a6++;
			io_write8(a6, (uint8_t)d0);
			d0++;
			t1 = count_2 - 1u;
			count_2 = t1;
			a6++;
		} while (t1 != 0xFFFFu);
		a6 += 0x60u;
		t2 = count - 1u;
		count = t2;
	} while (t2 != 0xFFFFu);
	unk_1060AC = 0u;
}

void func_05ACA8(uint16_t d7, uint32_t *p_d6, uint32_t *p_a4, uint32_t *p_a6)
{
	uint8_t d6 = 0, d7_2 = 0;
	uint32_t a4 = 0, a6 = 0;

	d7 = (uint16_t)((uint32_t)d7 << 2);
	if ((d7 & 0x200u) != 0u)
	{
		a6 = TABLE32(data_019ad2, d7 & 0x1FFu);
		for (;;)
		{
			a4 = mem_read32(a6);
			a6 += 4u;
			d6 = mem_read8(a6);
			a6++;
			for (;;)
			{
				d7_2 = mem_read8(a6);
				a6++;
				if (d7_2 == 0x7Eu)
				{
					*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
					*p_a4 = a4;
					*p_a6 = a6;
					return;
				}
				if (d7_2 == 0x7Fu)
					break;
				mem_write8(a4, d6);
				a4++;
				mem_write8(a4, 0x10u);
				a4++;
			}
		}
	}
	a6 = TABLE32(data_019ad2, d7);
	for (;;)
	{
		a4 = mem_read32(a6);
		a6 += 4u;
		d6 = mem_read8(a6);
		a6++;
		for (;;)
		{
			d7_2 = mem_read8(a6);
			a6++;
			if (d7_2 == 0x7Eu)
			{
				*p_d6 = (*p_d6 & 0xFFFFFF00u) | d6;
				*p_a4 = a4;
				*p_a6 = a6;
				return;
			}
			if (d7_2 == 0x7Fu)
				break;
			mem_write8(a4, d6);
			a4++;
			mem_write8(a4, d7_2 - 0x30u);
			a4++;
		}
	}
}

void unreached_05acfa(void)
{
}

void func_05ACFC(uint16_t count, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write8(PRIORITY_5C0709, 0x2Cu);
	io_write8(PRIORITY_5C0707, 0x34u);
	io_write8(TILES_603B00, 0x70u);
	io_write8(TILES_603E00, 0x32u);
	*p_a3 = func_05AE4E(count);
	func_0024BA(p_d0, &ignored, &ignored_2);
	func_05AEC2(&ignored, &ignored_2, &ignored_3);
	*p_a6 = tile_map_0a56a4_ADDRESS;
	func_00C506(p_d0, &ignored, &ignored_2, &d4, &d5, &d6, &ignored_4, &ignored_5, p_a6);
	*p_a6 = tile_map_0a59f0_ADDRESS;
	func_00C506(p_d0, p_d2, p_d3, &d4, &d5, &d6, p_a1, p_a4, p_a6);
	unk_1060AC = 0u;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
}

void func_05AD4A(uint16_t d7, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a6)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7_2 = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	io_write8(PRIORITY_5C0709, 0x34u);
	io_write8(PRIORITY_5C0707, 0x2Cu);
	unk_105A0A = d7;
	unk_1058FC = 0x6000u;
	d7_2 = (uint16_t)(io_read16(PROTECTION_1C0800) * 6u);
	a1 = protection_map_records_ADDRESS + (int16_t)d7_2;
	io_write8(TILES_603B00, DATA8(a1));
	a1++;
	io_write8(TILES_603E00, DATA8(a1));
	stack = a1 + 1u;
	*p_a3 = func_05AE4E(d7_2);
	func_0024BA(p_d0, &ignored, &ignored_2);
	func_05AEC2(&ignored, &ignored_2, &ignored_3);
	*p_a6 = DATA32(stack);
	func_00C506(p_d0, p_d2, p_d3, &d4, &d5, &d6, &a1, p_a4, p_a6);
	unk_1060AC = 0u;
	*p_d4 = (*p_d4 & 0xFFFFFF00u) | (d4 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFFFF00u) | (d5 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
	*p_a1 = a1;
}

void func_05ADBA(uint16_t d7)
{
	d7 += 0x1400u;
	func_002666(d7);
	unk_1060AC = 1u;
}

void unreached_05adce(uint16_t d7)
{
	d7 += 0x1800u;
	func_002666(d7);
	unk_1060AC = 1u;
}
