/**
 *    Name:        game_18.c
 *    Description: the game's functions, part 18 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_029AD0(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = 0x92u;
	func_020EF0(d7, a0);
	func_029ADA();
}

void func_029ADA(void)
{
}

void func_029ADC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	if (io_read8(a0 + 0x32u) != 0u)
		io_write8(a0 + 0x32u, io_read8(a0 + 0x32u) - 1u);
	if (io_read8(a0 + 0x74u) != 0u)
		io_write8(a0 + 0x74u, io_read8(a0 + 0x74u) - 1u);
	*p_d0 &= ~0xFFFFu;
	*p_d1 = (*p_d1 & ~0xFFFFu) | 0xFFDFu;
	*p_d2 = (*p_d2 & ~0xFFFFu) | 0x10u;
	*p_d3 = (*p_d3 & ~0xFFFFu) | 0xFFDFu;
	if (io_read8(a0 + 0x2Bu) != 0u)
		*p_d2 = (*p_d2 & ~0xFFFFu) | (uint16_t)(0u - *p_d2);
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_029B58(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	case 1:
		func_029DFA(a0, *p_a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a5);
		return;
	case 2:
		func_02A158(*p_d3, a0, *p_a2, p_d0, p_d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		return;
	case 3:
		func_02A384(a0, *p_a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a5);
		return;
	case 4:
		func_02A5C2(a0, *p_a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	case 14:
		func_02A68A((uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 5:
		func_02A714((uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 6:
		func_02A7A8((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 7:
		func_02A80C((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 8:
		func_02A860((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 9:
		func_02A952((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 10:
		func_02AA36((uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 11:
		func_02AA70(*p_d3, a0, *p_a2, p_d0, p_d1, p_d4, p_d5, p_d6, p_a5);
		return;
	case 12:
		func_02AB9E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	case 13:
		func_02AF72(*p_d3, a0, *p_a2, p_d0, p_d1, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_029B58(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		*p_a1 = func_029B90(a0, *p_a1);
		return;
	case 1:
		*p_a1 = func_029BAA(a0);
		return;
	case 2:
		func_029C06(a0);
		return;
	case 3:
		func_029C32(a0);
		return;
	case 4:
		func_029C48(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		return;
	case 5:
		*p_a1 = func_029C84(a0, *p_a1);
		return;
	case 6:
		*p_a1 = func_029CE6(a0);
		return;
	case 7:
		func_029D30(a0);
		return;
	case 8:
		func_029D8E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	}
}

uint32_t func_029B90(uint32_t a0, uint32_t a1)
{
	if (unk_1060AD != 0u)
	{
		a1 = unk_10615C;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return a1;
}

uint32_t func_029BAA(uint32_t a0)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x96u) & 4u) != 0u)
	{
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		io_write8(a0 + 0x106u, 0x20u);
		io_write8(a0 + 0x186u, 0x20u);
		io_write8(a0 + 0x206u, 0x20u);
		io_write8(a0 + 0x286u, 0x20u);
		io_write8(a0 + 0x306u, 0x20u);
		io_write8(a0 + 0x386u, 0x20u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return a1;
}

void func_029C06(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
	{
		io_write8(a0 + 0x72u, 0x42u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029C32(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029C48(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;

	if ((io_read8(a0 + 0x96u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	a4 = a0;
	a6 = child_script_029c7c_ADDRESS;
	func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_029C84(uint32_t a0, uint32_t a1)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
	{
		a1 = unk_10615C;
		mem_write8(a1 + 0x42u, 1u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 6u, 8u);
		io_write8(a0 + 0x86u, 8u);
		io_write8(a0 + 0x106u, 8u);
		io_write8(a0 + 0x186u, 8u);
		io_write8(a0 + 0x206u, 8u);
		io_write8(a0 + 0x286u, 8u);
		io_write8(a0 + 0x306u, 8u);
		io_write8(a0 + 0x386u, 8u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return a1;
}

uint32_t func_029CE6(uint32_t a0)
{
	uint32_t a1 = 0;

	a1 = unk_10615C;
	if ((mem_read8(a1 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
		io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) & 0x7Fu);
		io_write8(a0 + 0x202u, io_read8(a0 + 0x202u) & 0x7Fu);
		io_write8(a0 + 0x282u, io_read8(a0 + 0x282u) & 0x7Fu);
		io_write8(a0 + 0x302u, io_read8(a0 + 0x302u) & 0x7Fu);
		io_write8(a0 + 0x382u, io_read8(a0 + 0x382u) & 0x7Fu);
		io_write8(a0 + 0x72u, 0x30u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	return a1;
}

void func_029D30(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
		io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
		io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x80u);
		io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) | 0x80u);
		io_write8(a0 + 0x202u, io_read8(a0 + 0x202u) | 0x80u);
		io_write8(a0 + 0x282u, io_read8(a0 + 0x282u) | 0x80u);
		io_write8(a0 + 0x302u, io_read8(a0 + 0x302u) | 0x80u);
		io_write8(a0 + 0x382u, io_read8(a0 + 0x382u) | 0x80u);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x60u);
		io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xEFu);
		io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x20u);
		io_write16(a0 + 0x7Cu, 0xFF00u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_029D8E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0;

	func_047158((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, &ignored);
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)*p_d0;
	d7 = (uint16_t)*p_d1;
	func_047226(*p_d3, a0, *p_a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	io_write16(a0 + 0x7Cu, 0u);
	unk_104318 = 0u;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	a6 = data_029df2_ADDRESS;
	*p_d6 = 0x68u;
	d7 = 0x20u;
	func_00C382(a6, p_d0, p_d1, p_d2, p_d3, p_d5, p_d6, &d7, p_a1, p_a2, p_a5);
	func_029DCA(d7, a0);
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
}

uint32_t func_029DCA(uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	d7 = d7 & ~0xE0u;
	io_write8(a0 + 0x32u, d7);
	d7 = (d7 & ~0xFFu) | unk_104310;
	d7 = d7 & ~0xF0u;
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0xFu);
	d7 = (d7 & ~0xFFu) | (uint8_t)(0u - d7);
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + 8u);
	io_write8(a0 + 0x32u, d7);
	return d7;
}

void func_029DFA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint16_t d7 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_0470E4((uint16_t)*p_d0, (uint16_t)d1, *p_d3, a0, a2, p_d4, p_d5, &d6, &ignored, p_a5);
	if ((io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			func_029FB8(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, &d6, p_a1);
			break;
		case 4:
			func_02A0C0(d7, a0, p_d0, p_a1);
			break;
		case 8:
			d6 = func_02A110(d6, a0);
			break;
		}
	}
	else
	{
		d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
		switch ((uint32_t)(int16_t)d7)
		{
		case 0:
			func_029E44(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, &d6, p_a1);
			break;
		case 4:
			func_029F5A(d7, a0, a2, p_d0, &d1, &d2, p_d3, p_d4, p_d5, &d6, p_a1, p_a5);
			break;
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_029E44(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0;
	uint32_t a4 = 0, a6 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x41u) == 0u)
		d0 = func_029EFC(d0, a0);
	else if (io_read8(a0 + 0x41u) == 1u)
	{
		io_write8(a0 + 0x2Bu, 0u);
		io_write8(a0 + 0x2Au, 9u);
		func_01CCD2(a0);
	}
	else
	{
		d0 |= io_read16(a0 + 0x50u);
		t1 = d0;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
		if (t1 < 0x60u)
		{
			io_write8(a0 + 0x2Bu, 0u);
			io_write8(a0 + 0x2Au, 9u);
			func_01CCD2(a0);
		}
		else
		{
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x20u);
			if ((uint16_t)d0 >= 0x100u)
			{
				io_write8(a0 + 0x2Bu, 0u);
				io_write8(a0 + 0x2Au, 9u);
				func_01CCD2(a0);
			}
			else
			{
				func_02B0E2(a0, &d0, p_a1, &carry);
				if (carry)
					func_029EB8(d7, a0);
				else
				{
					func_02B12A(a0, &d0, &d1, p_a1, &carry);
					if (carry)
					{
						if (io_read8(a0 + 0x40u) == 0u)
							func_029EB8(d7, a0);
						else
						{
							func_0145F4(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
							if (io_read8(a4 + 0x12u) == 0u)
								func_029EB8(d7, a0);
							else
							{
								a4 = a0;
								func_014696(a4, &d7, &a6, &zero);
								if ((mem_read8(a6 + 3u) & 0x20u) == 0u)
									func_029EB8(d7, a0);
								else
								{
									io_write8(a0 + 0x2Au, 3u);
									func_01CCD2(a0);
								}
							}
						}
					}
					else if (io_read8(a0 + 0x74u) == 0u)
						d0 = func_029EFC(d0, a0);
					else
						d0 = func_029E7E(a0);
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_029E7E(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = 0u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_029E8E((uint8_t)d0, a0);
	return d0;
}

void func_029E8E(uint8_t d0, uint32_t a0)
{
	io_write8(a0 + 0x2Bu, d0);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xA6u, 0x40u);
	io_write8(a0 + 0x126u, 0x40u);
	io_write8(a0 + 0x1A6u, 0x40u);
	io_write8(a0 + 0x226u, 0x40u);
	io_write8(a0 + 0x2A6u, 0x40u);
	io_write8(a0 + 0x326u, 0x40u);
	io_write8(a0 + 0x3A6u, 0x40u);
}

void func_029EB8(uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	d7 = d7 & ~0xF0u;
	if ((uint8_t)d7 < 8u)
	{
		io_write8(a0 + 0x2Bu, 0u);
		io_write8(a0 + 0x2Au, 9u);
		func_01CCD2(a0);
		return;
	}
	func_029DCA(d7, a0);
	io_write8(a0 + 0x2Au, 4u);
	func_01CCD2(a0);
}

uint32_t func_029EFC(uint32_t d0, uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	func_01CCD2(a0);
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	d0 = (d0 & ~0xFFu) | 0x40u;
	if ((uint8_t)d0 != io_read8(a0 + 0x26u))
	{
		io_write8(a0 + 0x2Bu, 0u);
		return d0;
	}
	if (io_read8(a0 + 0x2Bu) != 0u)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
	io_write8(a0 + 0x26u, d0);
	io_write8(a0 + 0xA6u, d0);
	io_write8(a0 + 0x126u, d0);
	io_write8(a0 + 0x1A6u, d0);
	io_write8(a0 + 0x226u, d0);
	io_write8(a0 + 0x2A6u, d0);
	io_write8(a0 + 0x326u, d0);
	io_write8(a0 + 0x3A6u, d0);
	io_write8(a0 + 0x2Bu, 0u);
	return d0;
}

void func_029F5A(uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t a4 = 0, a6 = 0;

	func_02B0E2(a0, p_d0, p_a1, &carry);
	if (carry)
		func_029EB8(d7, a0);
	else if (io_read8(a0 + 0x74u) == 0u)
		*p_d0 = func_029EFC(*p_d0, a0);
	else
	{
		d6 = (uint16_t)d2;
		d7 = (uint16_t)d3;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry == 0u)
		{
			io_write8(a0 + 0x2Bu, 0u);
			io_write8(a0 + 0x2Au, 9u);
			func_01CCD2(a0);
		}
		else if ((uint8_t)d3 != 3u)
		{
			func_029DCA(d7, a0);
			io_write8(a0 + 0x2Au, 4u);
			func_01CCD2(a0);
		}
		else
		{
			func_0145F4(a0, p_d0, &d1, &d2, &d3, p_d4, p_d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) == 0u)
				func_029EB8(d7, a0);
			else
			{
				a4 = a0;
				func_014696(a4, &d7, &a6, &zero);
				if ((mem_read8(a6 + 3u) & 0x20u) == 0u)
					func_029EB8(d7, a0);
				else
				{
					io_write8(a0 + 0x2Au, 6u);
					func_01CCD2(a0);
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = d3;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_029fa6(void)
{
}

void func_029FB8(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0;
	uint32_t a4 = 0, a6 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d0 |= io_read16(a0 + 0x50u);
	t1 = d0;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	else
	{
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x20u);
		if ((uint16_t)d0 >= 0x100u)
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		else
		{
			func_02B0E2(a0, &d0, p_a1, &carry);
			if (carry)
				d0 = func_02A018(d0, d7, a0);
			else
			{
				func_0145F4(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
				if (io_read8(a4 + 0x12u) == 0u)
				{
					func_02B12A(a0, &d0, &d1, p_a1, &carry);
					if (carry)
					{
						d7 = func_014526(d7);
						d7 = d7 & ~0xF8u;
						if ((uint8_t)d7 < 5u)
							d0 = func_029EFC(d0, a0);
						else
						{
							func_029DCA(d7, a0);
							io_write8(a0 + 0x2Au, 5u);
							func_01CCD2(a0);
						}
					}
					else if (io_read8(a0 + 0x74u) == 0u)
						d0 = func_029EFC(d0, a0);
					else if (io_read8(a0 + 0x32u) != 0u)
						io_write8(a0 + 0x73u, 2u);
					else
					{
						func_029DCA(d7, a0);
						io_write8(a0 + 0x2Au, 4u);
						func_01CCD2(a0);
					}
				}
				else
				{
					a4 = a0;
					func_014696(a4, &d7, &a6, &zero);
					if ((mem_read8(a6 + 3u) & 0x20u) != 0u)
					{
						func_02B12A(a0, &d0, &d1, p_a1, &carry);
						if (carry)
						{
							d7 = func_014526(d7);
							d7 = d7 & ~0xF8u;
							if ((uint8_t)d7 < 5u)
								d0 = func_029EFC(d0, a0);
							else
							{
								func_029DCA(d7, a0);
								io_write8(a0 + 0x2Au, 5u);
								func_01CCD2(a0);
							}
						}
						else if (io_read8(a0 + 0x74u) == 0u)
							d0 = func_029EFC(d0, a0);
						else if (io_read8(a0 + 0x32u) != 0u)
							io_write8(a0 + 0x73u, 2u);
						else
						{
							func_029DCA(d7, a0);
							io_write8(a0 + 0x2Au, 4u);
							func_01CCD2(a0);
						}
					}
					else
					{
						func_02B12A(a0, &d0, &d1, p_a1, &carry);
						if (carry == 0u)
						{
							if (io_read8(a0 + 0x74u) == 0u)
								d0 = func_029EFC(d0, a0);
							else if (io_read8(a0 + 0x32u) != 0u)
							{
								d7 = func_014526(d7);
								if ((d7 & 0x10u) == 0u)
								{
									io_write8(a0 + 0x2Au, 5u);
									func_01CCD2(a0);
								}
								else
									io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							}
							else
							{
								d7 = func_029DCA(d7, a0);
								d7 = func_014526(d7);
								t2 = d7 & 4u;
								d7 = (d7 & ~0xFFu) | t2;
								if (t2 == 0u)
									io_write8(a0 + 0x73u, 2u);
								else
								{
									func_029DCA(d7, a0);
									io_write8(a0 + 0x2Au, 4u);
									func_01CCD2(a0);
								}
							}
						}
						else if (io_read8(a0 + 0x40u) == 0u)
						{
							if (io_read8(a0 + 0x32u) != 0u)
								io_write8(a0 + 0x73u, 2u);
							else
							{
								func_029DCA(d7, a0);
								io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							}
						}
						else if (io_read8(a0 + 0x74u) == 0u)
						{
							io_write8(a0 + 0x2Au, 3u);
							func_01CCD2(a0);
						}
						else if (io_read8(a0 + 0x32u) != 0u)
							io_write8(a0 + 0x73u, 2u);
						else
						{
							func_029DCA(d7, a0);
							io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						}
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_02A018(uint32_t d0, uint32_t d7, uint32_t a0)
{
	d7 = func_014526(d7);
	d7 = d7 & ~0xF8u;
	if ((uint8_t)d7 < 2u)
	{
		io_write8(a0 + 0x73u, 2u);
		return d0;
	}
	if ((uint8_t)d7 < 4u)
	{
		func_029DCA(d7, a0);
		io_write8(a0 + 0x2Au, 4u);
		func_01CCD2(a0);
		return d0;
	}
	if ((uint8_t)d7 < 6u)
		return func_029EFC(d0, a0);
	io_write8(a0 + 0x2Au, 5u);
	func_01CCD2(a0);
	return d0;
}

void func_02A0C0(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t d0_2 = 0;

	func_02B0E2(a0, &d0, p_a1, &carry);
	if (carry)
		d0 = func_02A018(d0, d7, a0);
	else
	{
		d0_2 = 0u;
		if (io_read16(a0 + 0x50u) >= 0x100u)
			d0_2 = (uint8_t)(d0_2 + 1u);
		func_029E8E((uint8_t)d0_2, a0);
		d0 = 0u;
		if ((int16_t)io_read16(a0 + 0x50u) >= 0 && io_read16(a0 + 0x50u) >= 0x100u)
			d0 = 1u;
		io_write8(a0 + 0x2Bu, d0);
		io_write8(a0 + 0x2Au, 0xBu);
		func_01CCD2(a0);
	}
	*p_d0 = d0;
}

void unreached_02a0fc(uint32_t a0)
{
	if (mem_read8(a0 + 0x40u) == 0u || mem_read8(a0 + 0x74u) != 0u)
	{
		mem_write8(a0 + 0x73u, mem_read8(a0 + 0x73u) + 1u);
		return;
	}
	mem_write8(a0 + 0x2Au, 3u);
	func_01CCD2(a0);
}

uint32_t func_02A110(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;

	func_02A130(a0, &d6, &carry);
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 0xEu);
		func_01CCD2(a0);
		return d6;
	}
	io_write8(a0 + 0x2Bu, 0u);
	io_write8(a0 + 0x2Au, 8u);
	func_01CCD2(a0);
	return d6;
}

void func_02A130(uint32_t a0, uint32_t *p_d6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t d6 = 0;

	d6 = io_read16(a0 + 0x50u);
	carry = d6 < 0xA0u;
	if (d6 < 0xA0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else if (d6 < 0xF0u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	else
	{
		carry = d6 < 0x118u;
		if (d6 < 0x118u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		else
		{
			carry = d6 < 0x150u;
			if (d6 < 0x150u)
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
			else
				carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
	*p_carry = carry;
}

void func_02A158(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d6 = 0;

	func_047158((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
	if (io_read8(a0 + 0x41u) != 2u)
		io_write8(a0 + 0x386u, 0x20u);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02A194(a0, &d0, &d1);
		break;
	case 1:
		func_02A1E4(a0, &d0, p_d5, &d6, p_a1);
		break;
	case 2:
		func_02A2E0(a0);
		break;
	case 3:
		func_02A310(a0);
		break;
	case 4:
		func_02A32C(a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A194(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint16_t d0 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x50u);
	d0 = (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
	}
	else
	{
		d0 -= 0x20u;
		if (d0 >= 0x100u)
		{
			io_write8(a0 + 0x2Au, 1u);
			io_write8(a0 + 0x73u, 0u);
		}
		else
		{
			io_write32(a0 + 0x48u, 0x15300u);
			io_write8(a0 + 0x12u, 1u);
			d0 = (uint16_t)((d0 & ~0xFFu) | unk_104310);
			d0 = (uint16_t)(d0 & ~0xF0u);
			d1 = (uint8_t)d0;
			d0 = (uint16_t)((d0 & ~0xFFu) | ((uint8_t)d0 >> 1));
			d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(0u - d0));
			d0 = (uint16_t)((d0 & ~0xFFu) | (uint8_t)(d0 + 0xBu));
			io_write8(a0 + 0x74u, (uint8_t)d0);
			d1 = (uint8_t)((d1 >> 2) + 6u);
			io_write8(a0 + 0x75u, d1);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x39u, 0u);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
}

void func_02A1E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x74u) == 0u)
		func_02A26E(a0, &d5, &d6);
	else
	{
		t1 = io_read8(a0 + 0x74u);
		io_write8(a0 + 0x74u, t1 - 1u);
		if (t1 == 1u)
			func_02A26E(a0, &d5, &d6);
		else if (io_read8(a0 + 0x41u) != 2u)
		{
			a4 = a0;
			func_014696(a4, &ignored, &a6, &zero);
			if (mem_read8(a6 + 2u) == 0u)
				func_02A32C(a0);
			else
				func_02A212(a0, a4, a6, &d5, &d6);
		}
		else
		{
			func_02B0E2(a0, &d0, p_a1, &carry);
			if (carry)
			{
				io_write8(a0 + 0x2Au, 1u);
				io_write8(a0 + 0x73u, 0u);
			}
			else
			{
				a4 = a0;
				func_014696(a4, &ignored, &a6, &zero);
				if (mem_read8(a6 + 2u) == 0u)
					func_02A32C(a0);
				else
					func_02A212(a0, a4, a6, &d5, &d6);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A212(uint32_t a0, uint32_t a4, uint32_t a6, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d7 = 0;
	uint32_t d5 = 0, d6 = 0, ignored = 0;

	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = io_read8(a0 + 0x28u);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x226u, d7);
	io_write8(a0 + 0x2A6u, d7);
	io_write8(a0 + 0x326u, d7);
	io_write8(a0 + 0x3A6u, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) | 1u);
	io_write8(a0 + 0x296u, io_read8(a0 + 0x296u) | 1u);
	io_write8(a0 + 0x316u, io_read8(a0 + 0x316u) | 1u);
	io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) | 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A26E(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	if (mem_read8(a6 + 2u) == 0u || (mem_read8(a6 + 0x60u) & 0x40u) == 0u)
	{
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
		func_02A32C(a0);
	}
	else if ((io_read8(a0 + 3u) & 0x20u) == 0u)
	{
		if ((mem_read8(a6 + 3u) & 0x20u) != 0u)
		{
			func_02A212(a0, a4, a6, &d5, &d6);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
		}
		else if ((mem_read8(a6 + 0x23u) & 1u) != 0u)
		{
			io_write32(a0 + 0x48u, 0x1531Cu);
			io_write8(a0 + 0x13u, 4u);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x2Au, 3u);
			io_write8(a0 + 0x73u, 1u);
			io_write8(a0 + 0x39u, 0u);
			func_02A4AA(a0, &d5, &d6);
		}
		else
		{
			func_02A212(a0, a4, a6, &d5, &d6);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
		}
	}
	else if ((mem_read8(a6 + 3u) & 0x20u) != 0u)
	{
		if ((mem_read8(a6 + 0x23u) & 1u) != 0u)
		{
			io_write32(a0 + 0x48u, 0x1531Cu);
			io_write8(a0 + 0x13u, 4u);
			io_write8(a0 + 0x16u, 0u);
			io_write8(a0 + 0x2Au, 3u);
			io_write8(a0 + 0x73u, 1u);
			io_write8(a0 + 0x39u, 0u);
			func_02A4AA(a0, &d5, &d6);
		}
		else
		{
			func_02A212(a0, a4, a6, &d5, &d6);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
		}
	}
	else
	{
		func_02A212(a0, a4, a6, &d5, &d6);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A2E0(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) & ~4u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) & 0xEFu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02A310(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	if (io_read8(a0 + 0x75u) != 0u)
		io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) - 1u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02A32C(uint32_t a0)
{
	io_write8(a0 + 0x12u, io_read8(a0 + 0x12u) + 1u);
	if (io_read8(a0 + 0x12u) >= 5u)
		io_write8(a0 + 0x12u, 1u);
	if (io_read8(a0 + 0x75u) == 0u)
	{
		io_write8(a0 + 0x74u, TABLE8(rank_pairs_01540c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	io_write8(a0 + 0x73u, 1u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

void func_02A384(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	func_047158((uint16_t)*p_d0, (uint16_t)d1, *p_d3, a0, a2, p_d4, p_d5, &d6, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02A3C2(d7, a0, p_d0, &d1, &d2, p_d3, p_d4, p_d5, &d6);
		break;
	case 4:
	case 20:
		func_02A402(a0, p_d0, &d1, p_d5, &d6, p_a1);
		break;
	case 8:
	case 24:
		func_02A558(a0);
		break;
	case 12:
		func_02A57A(a0);
		break;
	case 16:
		func_02A588(a0);
		break;
	case 28:
		func_02A5A4(a0);
		break;
	case 32:
		func_02A5B4(a0);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A3C2(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	d0 |= io_read16(a0 + 0x50u);
	t1 = d0;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(t1 - 0x60u);
	if (t1 < 0x60u)
		func_02A5B4(a0);
	else
	{
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x20u);
		if ((uint16_t)d0 >= 0x100u)
			func_02A5B4(a0);
		else
		{
			io_write32(a0 + 0x48u, 0x1531Cu);
			io_write8(a0 + 0x13u, 4u);
			io_write8(a0 + 0x16u, 0u);
			func_0145F4(a0, &d0, &d1, &d2, p_d3, p_d4, &d5, &d6, &d7, &a4);
			if (io_read8(a4 + 0x12u) == 0u)
				func_02A422(a0, &d1, &d5, &d6);
			else
			{
				io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
				io_write8(a0 + 0x39u, 0u);
			}
		}
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A402(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x41u) != 2u)
	{
		if (io_read8(a0 + 0x74u) == 0u)
			func_02A4AA(a0, &d5, &d6);
		else
		{
			t1 = io_read8(a0 + 0x74u);
			io_write8(a0 + 0x74u, t1 - 1u);
			if (t1 == 1u)
				func_02A4AA(a0, &d5, &d6);
			else
				func_02A422(a0, &d1, &d5, &d6);
		}
	}
	else
	{
		func_02B0E2(a0, &d0, p_a1, &carry);
		if (carry)
			func_02A5B4(a0);
		else if (io_read8(a0 + 0x74u) == 0u)
			func_02A4AA(a0, &d5, &d6);
		else
		{
			t1 = io_read8(a0 + 0x74u);
			io_write8(a0 + 0x74u, t1 - 1u);
			if (t1 == 1u)
				func_02A4AA(a0, &d5, &d6);
			else
				func_02A422(a0, &d1, &d5, &d6);
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A422(uint32_t a0, uint32_t *p_d1, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint32_t zero = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, d7 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &d7);
	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x28u);
	d7 = (d7 & ~0xFFu) | (uint8_t)(d7 - 0x30u);
	if ((uint8_t)d7 < 0x20u)
	{
		d7_2 = 0x40u;
		func_02A454(d7_2, a0);
	}
	else
	{
		d7 = (d7 & ~0xFFu) | (uint8_t)(d7 + 0x80u);
		if ((uint8_t)d7 >= 0x20u)
		{
			if (io_read8(a0 + 0x41u) != 2u)
			{
				io_write32(a0 + 0x48u, 0x15300u);
				d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
				io_write8(a0 + 0x75u, d1);
				io_write8(a0 + 0x2Au, 2u);
				io_write8(a0 + 0x73u, 1u);
				io_write8(a0 + 0x39u, 0u);
				io_write8(a0 + 0x13u, 3u);
				io_write8(a0 + 0x16u, 0u);
				func_02A26E(a0, &d5, &d6);
			}
			else
			{
				d7 = func_014526(d7);
				if ((d7 & 0x20u) == 0u)
				{
					if ((io_read8(a0 + 3u) & 0x20u) != 0u)
					{
						io_write8(a0 + 0x2Bu, 0u);
						io_write8(a0 + 0x2Au, 9u);
						func_01CCD2(a0);
					}
					else
					{
						io_write8(a0 + 0x2Au, 5u);
						func_01CCD2(a0);
					}
				}
				else
				{
					io_write32(a0 + 0x48u, 0x15300u);
					d1 = (uint8_t)(((unk_104310 & 0xFu) >> 2) + 6u);
					io_write8(a0 + 0x75u, d1);
					io_write8(a0 + 0x2Au, 2u);
					io_write8(a0 + 0x73u, 1u);
					io_write8(a0 + 0x39u, 0u);
					io_write8(a0 + 0x13u, 3u);
					io_write8(a0 + 0x16u, 0u);
					func_02A26E(a0, &d5, &d6);
				}
			}
		}
		else
		{
			d7_2 = 0xC0u;
			func_02A454(d7_2, a0);
		}
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A454(uint8_t d7, uint32_t a0)
{
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x226u, d7);
	io_write8(a0 + 0x2A6u, d7);
	io_write8(a0 + 0x326u, d7);
	io_write8(a0 + 0x3A6u, d7);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) | 1u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) | 1u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) | 1u);
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) | 1u);
	io_write8(a0 + 0x296u, io_read8(a0 + 0x296u) | 1u);
	io_write8(a0 + 0x316u, io_read8(a0 + 0x316u) | 1u);
	io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) | 1u);
}

void func_02A4AA(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	func_01477E(a0, a4, a6, &d5, &d6, &ignored);
	d7 = 0x40u;
	if (io_read8(a0 + 0x28u) >= 0x80u)
		d7 = 0xC0u;
	func_02A454(d7, a0);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void unreached_02a530(uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d7 = 0x40u;
	if (mem_read8(a0 + 0x28u) >= 0x80u)
		d7 = 0xC0u;
	func_02A454(d7, a0);
	func_02B12A(a0, &ignored, &ignored_2, &ignored_3, &carry);
	if (carry == 0u)
	{
		func_029EFC(ignored, a0);
		return;
	}
	if (mem_read8(a0 + 0x40u) == 0u)
	{
		func_02A5B4(a0);
		return;
	}
	mem_write8(a0 + 0x73u, 0u);
}

void func_02A558(uint32_t a0)
{
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x73u, 8u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) & 0xEFu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02A57A(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02A588(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x74u, TABLE8(rank_pairs_01540c, 0x1u + (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
}

void func_02A5A4(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 8u);
}

void func_02A5B4(uint32_t a0)
{
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
}

void func_02A5C2(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint16_t d7 = 0;
	uint32_t ignored = 0;

	func_0470E4((uint16_t)*p_d0, (uint16_t)d1, *p_d3, a0, a2, p_d4, p_d5, p_d6, &ignored, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02A5E4(d7, a0, p_d4, p_d5, p_d6);
		break;
	case 4:
		func_02A62E(a0, a2, p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_02A5E4(uint32_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t a4 = 0, d4 = 0;

	d7 = func_014526(d7);
	io_write8(a0 + 0x72u, (d7 & 0xFu) + 0x20u);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xA6u, 0x40u);
	io_write8(a0 + 0x126u, 0x40u);
	io_write8(a0 + 0x1A6u, 0x40u);
	io_write8(a0 + 0x226u, 0x40u);
	io_write8(a0 + 0x2A6u, 0x40u);
	io_write8(a0 + 0x326u, 0x40u);
	io_write8(a0 + 0x3A6u, 0x40u);
	d4 = io_read8(a0 + 0x26u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	func_014904(d5, a4, &d4, p_d6);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A62E(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t zero = 0, carry = 0, extend = 0;
	uint32_t a4 = 0, a6 = 0, d7 = 0, ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x50u);
	d4 = (d4 & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0)
		func_02A5B4(a0);
	else
	{
		d4 = (d4 & ~0xFFFFu) | (uint16_t)(d4 - 0x80u);
		if ((uint16_t)d4 >= 0x101u)
			func_02A5B4(a0);
		else
		{
			t2 = io_read8(a0 + 0x72u);
			io_write8(a0 + 0x72u, t2 - 1u);
			if (t2 == 1u)
				func_02A5B4(a0);
			else
			{
				d6 = (uint16_t)*p_d0;
				d7 = (uint16_t)d1;
				func_047226(*p_d3, a0, a2, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
				if (carry == 0u || (uint8_t)d4 == 3u)
				{
					if ((io_read8(a0 + 3u) & 0x20u) == 0u)
					{
						io_write8(a0 + 0x2Au, 6u);
						func_01CCD2(a0);
					}
					else
					{
						func_0145F4(a0, p_d0, &d1, &d2, p_d3, &d4, p_d5, &d6, &d7, &a4);
						if (io_read8(a4 + 0x12u) == 0u)
						{
							io_write8(a0 + 0x2Bu, 0u);
							io_write8(a0 + 0x2Au, 9u);
							func_01CCD2(a0);
						}
						else
						{
							a4 = a0;
							func_014696(a4, &ignored, &a6, &zero);
							if ((mem_read8(a6 + 3u) & 0x20u) != 0u)
							{
								io_write8(a0 + 0x2Bu, 0u);
								io_write8(a0 + 0x2Au, 9u);
								func_01CCD2(a0);
							}
							else
							{
								io_write8(a0 + 0x2Au, 6u);
								func_01CCD2(a0);
							}
						}
					}
				}
			}
		}
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A68A(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0;

	func_0470E4((uint16_t)*p_d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, &ignored, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02A6AC(a0, p_d0, p_d4, p_d5, p_d6);
		return;
	case 1:
		func_02A6F4(a0, p_d4, p_d6);
		return;
	}
}

void func_02A6AC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t a4 = 0, d0 = 0, d4 = 0;

	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xA6u, 0x40u);
	io_write8(a0 + 0x126u, 0x40u);
	io_write8(a0 + 0x1A6u, 0x40u);
	io_write8(a0 + 0x226u, 0x40u);
	io_write8(a0 + 0x2A6u, 0x40u);
	io_write8(a0 + 0x326u, 0x40u);
	io_write8(a0 + 0x3A6u, 0x40u);
	d0 = 0u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(a0 + 0x2Bu, d0);
	d4 = io_read8(a0 + 0x26u);
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (uint8_t)(0u - d4);
	a4 = a0;
	d5 = io_read16(a4 + 0x76u);
	func_014904(d5, a4, &d4, p_d6);
	*p_d0 = d0;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A6F4(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint16_t d4 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x50u);
	d4 = t1;
	if ((int16_t)t1 < 0)
		func_02A5B4(a0);
	else
	{
		d4 -= 0x80u;
		if (d4 >= 0x101u)
			func_02A5B4(a0);
		else
		{
			func_02A130(a0, &d6, &carry);
			if (carry)
			{
				io_write8(a0 + 0x2Bu, 0u);
				io_write8(a0 + 0x2Au, 8u);
				func_01CCD2(a0);
			}
		}
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A714(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0;

	func_0470E4((uint16_t)*p_d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, &ignored, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		*p_d0 = func_02A73A(a0);
		return;
	case 1:
		func_02A74A(a0, p_d4, p_d5, p_d6);
		return;
	case 2:
		func_02A778((uint16_t)*p_d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

uint32_t func_02A73A(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = func_029E7E(a0);
	io_write8(a0 + 0x13u, 9u);
	io_write8(a0 + 0x16u, 0u);
	return d0;
}

void func_02A74A(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d4 = 0x20u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (uint8_t)(0u - d4);
		d5 = 0x640u;
		func_020172(d5, a0, &d4, p_d6);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A778(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		d6 = (uint16_t)d0;
		d7 = (uint16_t)d1;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry && (uint8_t)*p_d4 != 3u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write8(a0 + 0x2Au, 0xAu);
			func_01CCD2(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A7A8(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0;

	func_0470E4(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, &ignored, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		func_02A778(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_02A7CE(a0);
		return;
	case 1:
		func_02A7DE(a0, p_d4, p_d5, p_d6);
		return;
	}
}

void func_02A7CE(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 9u);
	io_write8(a0 + 0x16u, 0u);
}

void func_02A7DE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d4 = 8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (uint8_t)(0u - d4);
		d5 = 0x640u;
		func_020172(d5, a0, &d4, p_d6);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A80C(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t ignored = 0;

	func_0470E4(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, &ignored, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 2:
		func_02A778(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 0:
		func_02A7CE(a0);
		return;
	case 1:
		func_02A832(a0, p_d4, p_d5, p_d6);
		return;
	}
}

void func_02A832(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d4 = 8u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d4 = (uint8_t)(0u - d4);
		d5 = 0x280u;
		func_020172(d5, a0, &d4, p_d6);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A860(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02A7CE(a0);
		return;
	case 1:
		func_02A888(a0);
		return;
	case 2:
		func_02A8AC(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_02A8E6(a0, p_d4, p_d5, p_d6);
		return;
	case 4:
		func_02A91A(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_02A888(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
		io_write16(a0 + 0x7Cu, 0x400u);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02A8AC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	func_047158(d0, d1, d3, a0, a2, p_d4, p_d5, &ignored, &ignored_2);
	d6 = (uint16_t)d0;
	d7 = 0x28u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry && (*p_d4 & 0x800u) != 0u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A8E6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;

	*p_d6 = func_04719A(*p_d6, a0);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		d4 = 0u;
		d5 = 0x640u;
		func_020172(d5, a0, &d4, p_d6);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A91A(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		d6 = func_04719A(d6, a0);
	else
	{
		func_047158(d0, d1, d3, a0, a2, p_d4, p_d5, &ignored, &ignored_2);
		func_01CAE4(a0);
		d6 = (uint16_t)d0;
		d7 = (uint16_t)d1;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry && (uint8_t)*p_d4 != 3u)
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
			func_029DCA(d7, a0);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write8(a0 + 0x2Au, 0xAu);
			func_01CCD2(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02A952(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02A7CE(a0);
		return;
	case 1:
		func_02A972(a0, p_d4, p_d5, p_d6);
		return;
	case 2:
		func_02A9CE(d0, d1, d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_02A972(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;

	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
		d4 = 0u;
		d5 = 0x400u;
		func_020172(d5, a0, &d4, p_d6);
		io_write8(a0 + 0x13u, 6u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
		io_write8(a0 + 0x186u, 0x10u);
		io_write8(a0 + 0x206u, 0x10u);
		io_write8(a0 + 0x286u, 0x10u);
		io_write8(a0 + 0x306u, 0x10u);
		io_write8(a0 + 0x386u, 0x10u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_02A9CE(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d6_2 = 0, d7 = 0;

	if (io_read16(a0 + 0x7Cu) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		func_047158(d0, d1, d3, a0, a2, p_d4, p_d5, &d6_2, p_a5);
	}
	else if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		func_047158(d0, d1, d3, a0, a2, p_d4, p_d5, &d6_2, p_a5);
	else
	{
		func_04719A(d6, a0);
		func_01CAE4(a0);
		d6_2 = (uint16_t)d0;
		d7 = (uint16_t)d1;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6_2, &d7, p_a5, &carry, &extend);
		if (carry && (uint8_t)*p_d4 != 3u && (*p_d4 & 0x800u) == 0u)
		{
			func_029DCA(d7, a0);
			if (io_read8(a0 + 0x41u) == 1u)
			{
				io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
				io_write8(a0 + 0x41u, io_read8(a0 + 0x41u) + 1u);
			}
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write8(a0 + 0x2Au, 0xAu);
			func_01CCD2(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_02AA36(uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint16_t d7 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_0470E4((uint16_t)d0, d1, d3, a0, a2, p_d4, p_d5, &d6, &ignored, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02A7CE(a0);
		break;
	case 4:
		d0 = func_02AA58(d0, d7, a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_02AA58(uint32_t d0, uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d0;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	func_029DCA(d7, a0);
	return func_029EFC(d0, a0);
}

void func_02AA70(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint16_t d7 = 0;
	uint32_t d6 = 0, ignored = 0;

	func_0470E4((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, &ignored, p_a5);
	d7 = (uint16_t)((uint32_t)(int8_t)io_read8(a0 + 0x73u) << 2);
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_02A7CE(a0);
		break;
	case 4:
		*p_d4 = func_02AAA2(*p_d4, a0);
		break;
	case 8:
		func_02AAE2((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 12:
		func_02AB2A(a0);
		break;
	case 16:
		func_02AB40(a0, &d0, &d1);
		break;
	case 20:
		d0 = func_02AB84(d0, d7, a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_02AAA2(uint32_t d4, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d4;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
	d4 = (d4 & ~0xFFFFu) | 0x300u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d4 = (d4 & ~0xFFFFu) | (uint16_t)(0u - d4);
	io_write16(a0 + 0x7Cu, 0x340u);
	io_write16(a0 + 0x78u, d4);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x13u, 8u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x1D4u, io_read16(a0 + 0x54u));
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	return d4;
}

void func_02AAE2(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	func_02AB58(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		d6 = (uint16_t)d0;
		d7 = (uint16_t)d1;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry && (uint8_t)*p_d4 != 3u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
			io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02AB2A(uint32_t a0)
{
	func_02AB58(a0);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x72u, 0xCu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02AB40(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint32_t d0 = 0, d1 = 0;
	uint8_t t1 = 0;

	func_02AB66(a0, &d0, &d1);
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_02AB58(uint32_t a0)
{
	io_write16(a0 + 0x18Cu, io_read16(a0 + 0x50u));
	io_write16(a0 + 0x188u, 0x18u);
}

void func_02AB66(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint16_t d0 = 0, d1 = 0;

	d0 = io_read16(a0 + 0x50u);
	d1 = 0xFFE0u;
	if (io_read8(a0 + 0x2Bu) == 0u)
		d1 = (uint16_t)(0u - d1);
	d0 += d1;
	io_write16(a0 + 0x18Cu, d0);
	io_write16(a0 + 0x188u, 0x20u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
}

uint32_t func_02AB84(uint32_t d0, uint32_t d7, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d0;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	io_write16(a0 + 0x78u, 0u);
	func_029DCA(d7, a0);
	return func_029EFC(d0, a0);
}

void func_02AB9E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	func_047158((uint16_t)*p_d0, (uint16_t)*p_d1, *p_d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02ABDC(a0, p_d0, p_d1, p_d6);
		return;
	case 1:
		func_02AC4C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a1, p_a5);
		return;
	case 2:
		func_02ADAE(a0, p_d1, p_a1, p_a2);
		return;
	case 3:
		func_02ADF4(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		return;
	case 4:
		func_02AE28(a0);
		return;
	case 5:
		func_02AE64(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		return;
	case 6:
		func_02AE7E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a5);
		return;
	case 7:
		func_02AF5E(a0);
		return;
	case 8:
		func_02AF70();
		return;
	}
}

void func_02ABDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d6)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	unk_105805 = 1u;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xAu);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	d1 = 1u;
	d0 = 0x180u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x2Bu, d1);
	io_write16(a0 + 0x7Cu, 0x680u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x32u, 0x18u);
	func_02AC28(p_d0, p_d6);
	*p_d1 = d1;
}

void func_02AC28(uint32_t *p_count, uint32_t *p_d6)
{
	uint32_t a4 = 0, count = 0, d6 = 0;
	uint16_t t1 = 0;

	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
	d6 = 0x7FFF7FFFu;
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
		t1 = count - 1u;
		count = t1;
		a4 += 4u;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_d6 = d6;
}

void func_02AC4C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t a1 = *p_a1;
	uint32_t a0_2 = 0, a1_2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	func_01CAE4(a0);
	func_02B0BE(a0);
	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	unk_1061A2 = 1u;
	io_write8(a0 + 0x43u, 1u);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
	io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) & 0x7Fu);
	io_write8(a0 + 0x202u, io_read8(a0 + 0x202u) & 0x7Fu);
	io_write8(a0 + 0x282u, io_read8(a0 + 0x282u) & 0x7Fu);
	io_write8(a0 + 0x302u, io_read8(a0 + 0x302u) & 0x7Fu);
	io_write8(a0 + 0x382u, io_read8(a0 + 0x382u) & 0x7Fu);
	a1_2 = unk_10615C;
	mem_write8(a1_2 + 2u, mem_read8(a1_2 + 2u) & 0x7Fu);
	mem_write8(a1_2 + 0x82u, mem_read8(a1_2 + 0x82u) & 0x7Fu);
	unk_104211 = 0u;
	unk_104212 = 4u;
	unk_104251 = 0u;
	unk_104252 = 4u;
	unk_104291 = 0u;
	unk_104292 = 4u;
	unk_1042D1 = 0u;
	unk_1042D2 = 4u;
	stack = a0;
	a0_2 = SPRITE_RAM + 0x1C80u;
	func_02AD24(a0_2, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1_2, p_a5);
	a0_2 = SPRITE_RAM + 0x1F80u;
	func_02AD24(a0_2, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1_2, p_a5);
	a0_2 = SPRITE_RAM + 0x2280u;
	func_02AD24(a0_2, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1_2, p_a5);
	a0_2 = SPRITE_RAM + 0x2580u;
	func_02AD24(a0_2, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1_2, p_a5);
	io_write8(PRIORITY_5C0713, 4u);
	io_write8(PRIORITY_5C0715, 0x3Fu);
	io_write8(stack + 0x73u, io_read8(stack + 0x73u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a1 = a1_2;
}

void func_02AD24(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	if (io_read8(a0 + 2u) == 0u)
		return;
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) & 0x7Fu);
	io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) & 0x7Fu);
	io_write8(a0 + 0x202u, io_read8(a0 + 0x202u) & 0x7Fu);
	io_write8(a0 + 0x282u, io_read8(a0 + 0x282u) & 0x7Fu);
	io_write16(a0 + 0x22u, 0x8100u);
	io_write8(a0 + 0xCDu, 4u);
	func_0586C0(a0, &ignored, &ignored_2, &d2, &ignored_3, p_d4, p_d6, &ignored_4, &ignored_5, &ignored_6);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0x31u, 3u);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x2Cu, 0u);
	count = 0x153u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored_3, p_d4, p_d6, &ignored_7, &ignored_8, &ignored_5, &ignored_6);
	func_055526(a0, &d0_2, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_7, &ignored_8, p_a5, &ignored_6, &carry);
	d0_2 = IN_PAGE(d0_2, io_read8(a0 + 0x20u));
	d0_2 = LINKED(d0_2, d0_2 & 3u);
	d0_2 = LINKED(d0_2, (uint16_t)(d0_2 << 1));
	*p_a1 = data_0586b4_ADDRESS;
	io_write16(a0 + 0x50u, data_0586b4[(uint16_t)d0_2 / 2u]);
	io_write16(a0 + 0x54u, 0x38u);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x10u);
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_02ADAE(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t a1 = 0, a2 = 0;
	uint32_t t1 = 0, t2 = 0;

	func_02ADDA(a0);
	d0 = 0u;
	d1 = 0x31u;
	a1 = TILE_RAM + 0x2000u;
	a2 = TILE_RAM + 0x1000u;
	do
	{
		io_write8(a1, d0);
		t1 = a2;
		a2++;
		io_write8(t1, d0);
		a1++;
		io_write8(a1, d1);
		t2 = a2;
		a2++;
		io_write8(t2, d1);
		a1++;
	} while (a1 != TILE_RAM + 0x3000u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_a1 = a1;
	*p_a2 = a2;
}

void func_02ADDA(uint32_t a0)
{
	func_02B0BE(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0 && io_read16(a0 + 0x54u) < 0x38u)
		func_01CCD6(a0);
}

void func_02ADF4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_02ADDA(a0);
	a6 = palette_record_06f120_ADDRESS;
	func_00D04E(a6, p_d4, p_d5, &ignored, &ignored_2, &ignored_3, &ignored_4);
	a4 = a0;
	a6 = child_script_02ae20_ADDRESS;
	func_013D4E(a4, p_d0, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_2, p_a5, &a6, &extend);
	io_write8(a0 + 0x32u, 0x60u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x33u, 0u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02AE28(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0;

	func_02ADDA(a0);
	t1 = io_read8(a0 + 0x32u);
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x33u, io_read8(a0 + 0x33u) + 1u);
	if (io_read8(a0 + 0x33u) == 1u)
	{
		d7 = 0x37u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x32u, 0x68u);
		return;
	}
	d7 = 0x38u;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x32u, 0x48u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02AE64(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	func_02ADDA(a0);
	*p_a1 = unk_106158;
	if (mem_read8(*p_a1 + 2u) == 0u)
	{
		func_02B236(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_02AE7E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t a1 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x54u, 0x38u);
	a6 = palette_record_010d9e_ADDRESS;
	func_00D04E(a6, p_d4, p_d5, &ignored, &ignored_2, &ignored_3, p_a5);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x80u);
	io_write8(a0 + 0x182u, io_read8(a0 + 0x182u) | 0x80u);
	io_write8(a0 + 0x202u, io_read8(a0 + 0x202u) | 0x80u);
	io_write8(a0 + 0x282u, io_read8(a0 + 0x282u) | 0x80u);
	io_write8(a0 + 0x302u, io_read8(a0 + 0x302u) | 0x80u);
	io_write8(a0 + 0x382u, io_read8(a0 + 0x382u) | 0x80u);
	a1 = unk_10615C;
	mem_write8(a1 + 2u, mem_read8(a1 + 2u) | 0x80u);
	mem_write8(a1 + 0x82u, mem_read8(a1 + 0x82u) | 0x80u);
	a1 = SPRITE_RAM + 0x1C80u;
	func_02AF1C(p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1, p_a5);
	a1 = SPRITE_RAM + 0x1F80u;
	func_02AF1C(p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1, p_a5);
	a1 = SPRITE_RAM + 0x2280u;
	func_02AF1C(p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1, p_a5);
	a1 = SPRITE_RAM + 0x2580u;
	func_02AF1C(p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1, p_a5);
	unk_105805 = 0u;
	unk_1061A2 = 0u;
	unk_105830 = 1u;
	io_write8(a0 + 0x34u, 0x18u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a1 = a1;
}

void func_02AF1C(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t a1 = *p_a1;
	uint32_t a0 = 0, a1_2 = 0, ignored = 0;

	if (io_read8(a1 + 2u) == 0u)
		return;
	a0 = a1;
	io_write8(a1 + 2u, io_read8(a1 + 2u) | 0x80u);
	io_write8(a1 + 0x82u, io_read8(a1 + 0x82u) | 0x80u);
	io_write8(a1 + 0x102u, io_read8(a1 + 0x102u) | 0x80u);
	io_write8(a1 + 0x182u, io_read8(a1 + 0x182u) | 0x80u);
	io_write8(a1 + 0x202u, io_read8(a1 + 0x202u) | 0x80u);
	io_write8(a1 + 0x282u, io_read8(a1 + 0x282u) | 0x80u);
	func_0586C0(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &a1_2, p_a5, &ignored);
	func_0519C6(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a1 = a1_2;
}

void func_02AF5E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		unk_104007++;
	}
}

void func_02AF70(void)
{
}

void func_02AF72(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d6 = 0;

	func_047158((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02AF9C(a0, &d0, &d1);
		break;
	case 1:
		func_02AFDC((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 2:
		func_02B038((uint16_t)d0, (uint16_t)d1, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 3:
		func_02B08E(a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_d1 = d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02AF9C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1)
{
	uint16_t d0 = 0;
	uint32_t d1 = 0;

	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x3Fu);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 0xEu);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	d1 = 1u;
	d0 = 0x180u;
	if (io_read16(a0 + 0x50u) >= 0x100u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (uint8_t)(d1 - 1u);
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x2Bu, d1);
	io_write16(a0 + 0x7Cu, 0x600u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = d1;
}

void func_02AFDC(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	func_02B0BE(a0);
	if (io_read16(a0 + 0x7Cu) == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
	}
	else if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		d6 = (uint16_t)d0;
		d7 = (uint16_t)(d1 + 0x10u);
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry && (*p_d4 & 0x800u) == 0u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write16(a0 + 0x7Cu, 0x300u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
			io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
			io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02B038(uint16_t d0, uint16_t d1, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		d6 = (uint16_t)d0;
		d7 = (uint16_t)(d1 + 0x10u);
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry && (*p_d4 & 0x800u) == 0u)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x10u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			func_01CCD6(a0);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
			io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
			io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
			io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
			io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02B08E(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x40u);
	io_write8(a0 + 0x31u, 2u);
	io_write16(a0 + 0xAu, io_read16(a0 + 0x62u));
	io_write8(a0 + 0xC3u, 1u);
	unk_104317 = 0u;
	unk_104308 = 0u;
	func_02A5B4(a0);
}

void func_02B0BE(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) < 0x80u)
	{
		if ((int16_t)io_read16(a0 + 0x78u) >= 0)
			return;
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		return;
	}
	if (io_read16(a0 + 0x50u) < 0x180u || (int16_t)io_read16(a0 + 0x78u) < 0)
		return;
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
}

void func_02B0E2(uint32_t a0, uint32_t *p_d0, uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t a1 = 0, d0 = 0;

	a1 = SPRITE_RAM + 0x1C80u;
	func_02B106(a0, a1, &d0, &carry);
	if (carry == 0u)
	{
		a1 = SPRITE_RAM + 0x1F80u;
		func_02B106(a0, a1, &d0, &carry);
		if (carry == 0u)
		{
			a1 = SPRITE_RAM + 0x2280u;
			func_02B106(a0, a1, &d0, &carry);
			if (carry == 0u)
			{
				a1 = SPRITE_RAM + 0x2580u;
				func_02B106(a0, a1, &d0, &carry);
			}
		}
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | (d0 & 0xFFFFu);
	*p_a1 = a1;
	*p_carry = carry;
}

void func_02B106(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(a0 + 0x54u) - io_read16(a1 + 0x54u) + 0x28u);
	carry = d0 < 0x51u;
	if (d0 < 0x51u)
	{
		d0 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(a1 + 0x50u) + 0x28u);
		carry = d0 < 0x51u;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_02B12A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_carry)
{
	uint16_t d0 = (uint16_t)*p_d0;
	uint16_t d1 = (uint16_t)*p_d1;
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t a1 = 0;
	uint8_t t1 = 0;

	a1 = SPRITE_RAM + 0x2880u;
	do
	{
		if (io_read8(a1 + 2u) != 0u)
		{
			d0 = (uint16_t)(io_read16(a1 + 0x50u) - io_read16(a0 + 0x3Cu) + 0x38u);
			if (d0 < 0x70u)
			{
				d1 = (uint16_t)(io_read16(a1 + 0x54u) - io_read16(a0 + 0x3Eu) + 0x38u);
				if (d1 < 0x70u)
				{
					io_write8(a0 + 0x40u, 0u);
					carry = d1 < 0x38u;
					if (d1 >= 0x38u)
					{
						t1 = io_read8(a0 + 0x40u);
						carry = (uint8_t)(t1 + 1u) < t1;
						io_write8(a0 + 0x40u, t1 + 1u);
					}
					carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
					break;
				}
			}
		}
		a1 += 0x80u;
		carry = a1 < SPRITE_RAM + 0x3880u;
	} while (a1 < SPRITE_RAM + 0x3880u);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_a1 = a1;
	*p_carry = carry;
}

void func_02B17C(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_02B198(a0);
		break;
	case 4:
		func_02B1D8(a0);
		break;
	case 8:
		*p_a1 = func_02B1FE(a0);
		break;
	case 12:
		*p_a1 = func_02B222(a0);
		break;
	}
}

uint32_t func_02B198(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3F80Au);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x13u, 0xDu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0x180u);
	io_write16(a0 + 0x7Cu, 0x400u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	a6 = type_minus_77_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_02B1D8(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		if (io_read16(a0 + 0x54u) < 0x41u)
		{
			io_write16(a0 + 0x54u, 0x40u);
			io_write16(a0 + 0x7Cu, 0x100u);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		}
	}
}

uint32_t func_02B1FE(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_01CAE4(a0);
		if (io_read16(a0 + 0x54u) < 0x41u)
		{
			io_write16(a0 + 0x54u, 0x40u);
			func_01CCD6(a0);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			return func_02B222(a0);
		}
	}
	return func_02B222(a0);
}

uint32_t func_02B222(uint32_t a0)
{
	uint32_t a1 = 0, ignored = 0;

	a1 = unk_106158;
	if (mem_read8(a1 + 0x43u) != 0u)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

void func_02B236(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = 0, d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	unk_106000 = 0u;
	unk_106002 = 0u;
	unk_106004 = 0u;
	unk_106006 = 0u;
	unk_104302 = 0u;
	unk_1060AC = 1u;
	unk_10609A = unk_106012;
	unk_10609E = unk_10601A;
	unk_1060AB = unk_106008;
	unk_106008 = (unk_106008 | 0x11u) & 0x7Fu;
	d1 = 0x40000u;
	unk_1060AA = 0x58u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 1u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_106012 += d2;
	unk_106012 &= ~0x1FFFFFu;
	unk_1040F8 = d1;
	d1 = 0x40000u;
	d2 = 0xFEA00000u;
	if ((unk_106009 & 4u) != 0u)
	{
		d1 = 0u - d1;
		d2 = 0u - d2;
	}
	unk_10601A += d2;
	unk_10601A &= ~0x1FFFFFu;
	unk_104100 = d1;
	unk_1060AD = 0u;
	func_04E8D6(p_d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a1, p_a2, &ignored, &ignored_2, p_a5, &ignored_3);
	unk_1060AD = 1u;
	*p_d1 = d1;
	*p_d2 = d2;
}

void stream_handler_02b314(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a3, uint32_t *p_a4, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0;

	a6 = child_script_02b32a_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a3, p_a4, p_a5, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02B332(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_02B34A(a0);
		break;
	case 4:
		func_02B37E(d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 8:
		func_02B3B6(a0);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_02B34A(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3F80Au);
	a6 = type_minus_109_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x13u, 0xFu);
	io_write8(a0 + 6u, 0x40u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_02B37E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	func_01CAE4(a0);
	d6 = 0u;
	d7 = 0xFFF7u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
		io_write8(a0 + 6u, 0x40u);
		io_write16(a0 + 0x7Cu, 0x300u);
		io_write16(a0 + 0x78u, 0x80u);
		io_write8(a0 + 0x13u, 0x10u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02B3B6(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
		func_01CAE4(a0);
}

uint32_t func_040FE2(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_040fec, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_04100A_ADDRESS:
		d4 = func_04100A(a0);
		break;
	case func_041034_ADDRESS:
		func_041034();
		break;
	case func_041036_ADDRESS:
		func_041036();
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_04100A(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x42C02u);
	a6 = type_2_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_041034(void)
{
}

void func_041036(void)
{
}

uint32_t func_041038(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041042, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_041034_ADDRESS:
		func_041034();
		break;
	case func_041036_ADDRESS:
		func_041036();
		break;
	case func_041060_ADDRESS:
		d4 = func_041060(a0);
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}
