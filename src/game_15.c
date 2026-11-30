/**
 *    Name:        game_15.c
 *    Description: the game's functions, part 15 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_025C34(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c3e, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025CAA_ADDRESS:
		func_025CAA(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025C4C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025c56, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025CB8_ADDRESS:
		func_025CB8(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025D06_ADDRESS:
		*p_a1 = func_025D06(a0, *p_a1);
		break;
	}
}

void func_025C64(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0xFu, 0x20u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025C72(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0xFu, 0x1Cu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025C80(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0xFu, 0x18u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025C8E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0xFu, 0x14u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025C9C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0xFu, 0x10u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025CAA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0xFu, 0x24u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025CB8(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0xFu, 0x28u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_025cfe_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025CDC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d0 = 0;
	uint32_t d7 = 0;

	*p_d6 = 0u;
	d7 = 0xFFDCu;
	func_0470E8(d3, a0, a2, p_d4, p_d5, p_d6, &d7, p_a5);
	d0 = 0x10u;
	if ((io_read8(a0 + 3u) & 0x20u) == 0u)
		d0 = 0x40u;
	io_write8(a0 + 6u, d0);
}

uint32_t func_025D06(uint32_t a0, uint32_t a1)
{
	uint32_t ignored = 0;

	if ((int16_t)(io_read16(a0 + 0x50u) + 0x10u) < 0)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

void func_025DD8(uint32_t a0)
{
	if (io_read8(a0 + 0x31u) == 3u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_025DE6(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x74u) == 0u)
	{
		io_write8(a0 + 0x74u, 0xCu);
		return;
	}
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void unreached_025e00(uint32_t a0)
{
	mem_write16(a0 + 0x50u, mem_read16(a0 + 0x50u) - 0x50u);
	mem_write8(a0 + 0x71u, mem_read8(a0 + 0x71u) + 1u);
	unk_105804 |= 1u;
}

void func_025E14(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025e1a, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025EA2_ADDRESS:
		func_025EA2(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_025EEC_ADDRESS:
		func_025EEC(d3, a0, a2, p_d4, p_d5, p_d6, &a1, p_a5);
		break;
	case func_025FFE_ADDRESS:
		a1 = func_025FFE(a0, a1);
		break;
	case func_026016_ADDRESS:
		a1 = func_026016(a0, a1);
		break;
	case func_026028_ADDRESS:
		a1 = func_026028(a0, a1);
		break;
	}
	a6 = box_025e2c_ADDRESS;
	func_014452(a0, a6);
	*p_a1 = a1;
}

void func_025E48(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_025e52, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025E6C_ADDRESS:
		*p_d4 = func_025E6C(a0);
		break;
	case func_025EEA_ADDRESS:
		func_025EEA();
		break;
	case func_025EFA_ADDRESS:
		func_025EFA(d3, a0, a2, p_d4, p_d5, p_d6, &a1, p_a5);
		break;
	case func_025FFE_ADDRESS:
		a1 = func_025FFE(a0, a1);
		break;
	case func_026016_ADDRESS:
		a1 = func_026016(a0, a1);
		break;
	case func_026028_ADDRESS:
		a1 = func_026028(a0, a1);
		break;
	}
	*p_a1 = a1;
}

uint32_t func_025E6C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = type_minus_49_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_025EA2(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	a6 = part_records_025eda_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x3AB8Au);
	io_write16(a0 + 0x78u, 0xFE80u);
	io_write16(a0 + 0x7Cu, 0x480u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_025ED0(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
}

void func_025ED0(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d0 = 0;
	uint32_t d7 = 0;

	*p_d6 = 0u;
	d7 = 0xFFF7u;
	func_0470E8(d3, a0, a2, p_d4, p_d5, p_d6, &d7, p_a5);
	d0 = 0x10u;
	if ((io_read8(a0 + 3u) & 0x20u) == 0u)
		d0 = 0x40u;
	io_write8(a0 + 6u, d0);
}

void func_025EEA(void)
{
}

void func_025EEC(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_025ED0(d3, a0, a2, p_d4, p_d5, &ignored, &ignored_2);
	if (io_read16(a0 + 0x7Cu) != 0u)
	{
		func_025EFA(d3, a0, a2, p_d4, p_d5, p_d6, p_a1, p_a5);
		return;
	}
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	func_025EFA(d3, a0, a2, p_d4, p_d5, p_d6, p_a1, p_a5);
}

void func_025EFA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d0 = 0, d7 = 0;
	uint16_t t2 = 0;
	uint32_t t1 = 0;

	func_01CAE4(a0);
	*p_d6 = 0u;
	d7 = 0xFFF7u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	t1 = io_read32(a0 + 0x40u);
	d0 = t1;
	if (t1 == 0u)
	{
		if ((uint8_t)*p_d4 == 0xBu)
		{
			return;
		}
		t2 = *p_d4 & 0x800u;
		*p_d4 = (*p_d4 & ~0xFFFFu) | t2;
		if (t2 != 0u)
		{
			return;
		}
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
	}
	else
	{
		*p_a1 = d0;
		if ((mem_read8(*p_a1 + 3u) & 0x20u) == 0u)
		{
			if ((uint8_t)*p_d4 == 0xBu)
			{
				return;
			}
			t2 = *p_d4 & 0x800u;
			*p_d4 = (*p_d4 & ~0xFFFFu) | t2;
			if (t2 != 0u)
			{
				return;
			}
			io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
		}
		else
		{
			io_write16(a0 + 0x42u, 0u);
			io_write16(a0 + 0x40u, 0u);
			if ((uint8_t)*p_d4 != 0xBu)
				io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
			else
			{
				io_write32(a0 + 0x40u, *p_a5);
				io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
				io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x20u);
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 4u);
				io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
				*p_d6 = func_04719A(*p_d6, a0);
				io_write8(a0 + 2u, io_read8(a0 + 2u) & ~4u);
			}
		}
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x18u);
	if ((io_read8(a0 + 2u) & 4u) != 0u)
		func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 4u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x80u);
	io_write8(a0 + 0x6Eu, 3u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x10u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x62u, 0xFFFFu);
	io_write16(a0 + 0xAu, 0xFFFFu);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x80u);
	d7_2 = 0x15u;
	func_00B18C(d7_2, 0u);
	*p_d6 = (*p_d6 & ~0xFFFFu) | 0x38u;
	d7 = 0x50u;
	func_045946((uint16_t)*p_d6, p_d5, &d7);
	io_write8(a0 + 0x34u, d7);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_a1 = func_025FDC(a0, *p_a1);
}

uint32_t func_025FDC(uint32_t a0, uint32_t a1)
{
	uint32_t d0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read32(a0 + 0x40u);
	d0 = t1;
	if (t1 != 0u)
	{
		a1 = d0;
		t2 = io_read32(a0 + 0x50u) + ((uint32_t)(int16_t)mem_read16(a1 + 0x40u) << 8);
		io_write16(a0 + 0x52u, t2);
		io_write16(a0 + 0x50u, t2 >> 16);
		t3 = io_read32(a0 + 0x54u) + ((uint32_t)(int16_t)mem_read16(a1 + 0x42u) << 8);
		io_write16(a0 + 0x56u, t3);
		io_write16(a0 + 0x54u, t3 >> 16);
	}
	return a1;
}

uint32_t func_025FFE(uint32_t a0, uint32_t a1)
{
	uint8_t t1 = 0;

	a1 = func_025FDC(a0, a1);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x13u, 0x11u);
		io_write8(a0 + 0x16u, 0u);
	}
	return a1;
}

uint32_t func_026016(uint32_t a0, uint32_t a1)
{
	a1 = func_025FDC(a0, a1);
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		func_028D66(a0);
	return a1;
}

uint32_t func_026028(uint32_t a0, uint32_t a1)
{
	uint8_t t1 = 0;

	if (io_read32(a0 + 0x4Cu) != 0x38F64u)
	{
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xBFu);
		io_write8(a0 + 0x31u, 2u);
		return a1;
	}
	if (io_read8(a0 + 0x13u) == 0x11u)
		return func_026016(a0, a1);
	a1 = func_025FDC(a0, a1);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x13u, 0x11u);
		io_write8(a0 + 0x16u, 0u);
	}
	return a1;
}

void func_026062(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t a1 = *p_a1;
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02606c, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_025FFE_ADDRESS:
		a1 = func_025FFE(a0, a1);
		break;
	case func_026016_ADDRESS:
		a1 = func_026016(a0, a1);
		break;
	case func_026028_ADDRESS:
		a1 = func_026028(a0, a1);
		break;
	case func_02608A_ADDRESS:
		func_02608A(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	a6 = box_025944_ADDRESS;
	func_014452(a0, a6);
	*p_a1 = a1;
}

void func_02608A(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0;

	a6 = type_minus_93_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 0x13u, 0x10u);
	d6 = 0x40u;
	d7 = 0x60u;
	func_045946(d6, p_d5, &d7);
	io_write8(a0 + 0x34u, d7 + ((unk_104310 & 0xFu) << 2));
	io_write8(a0 + 6u, 0x40u);
	func_025CDC(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void stream_handler_0260dc(uint32_t a4)
{
	io_write8(a4 + 0x60u, io_read8(a4 + 0x60u) & 0x7Fu);
}

void func_0260E4(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_026124(a0);
		break;
	case 4:
		func_02617C(a0);
		break;
	case 8:
		func_026190(a0);
		break;
	case 12:
		func_0261B0(a0);
		break;
	case 16:
		func_0261C4(a0);
		break;
	case 20:
		func_0261E0(a0);
		break;
	case 24:
		func_0261EE(a0);
		break;
	case 28:
		func_026222(a0);
		break;
	case 32:
		func_02623E(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 36:
		func_026256();
		break;
	}
	a6 = box_014496_ADDRESS;
	func_014452(a0, a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_026124(uint32_t a0)
{
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) - 2u);
	io_write8(a0 + 0x13u, 0xAu);
	return func_02613C(a0);
}

uint32_t func_026130(uint32_t a0)
{
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x13u, 0xCu);
	return func_02613C(a0);
}

uint32_t func_02613C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, d7 = 0;

	a6 = part_records_02616c_ADDRESS;
	func_013CDC(a0, &d4, &d7, &a6);
	d7 = func_014526(d7);
	io_write8(a0 + 0x43u, ((uint8_t)d7 >> 3) & 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_02617C(uint32_t a0)
{
	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_026190(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		d7 = 5u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0261B0(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write16(a0 + 0x32u, 0x14u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0261C4(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		d7 = 4u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0261E0(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_0261EE(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) == 0u)
		return;
	if (io_read8(a0 + 0x42u) != 1u)
	{
		io_write16(a0 + 0x32u, 0xB4u);
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		return;
	}
	io_write8(a0 + 0x42u, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	d7 = 5u;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 2u);
}

void func_026222(uint32_t a0)
{
	uint8_t d7 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		d7 = 5u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_02623E(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		func_026256();
	else
	{
		a6 = child_script_026260_ADDRESS;
		func_013D4C(a0, a6, &ignored, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored_2, &ignored_3, p_a5, &extend);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		func_026256();
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_026256(void)
{
}

void func_026268(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_026130(a0);
		break;
	case 4:
		func_02617C(a0);
		break;
	case 8:
		func_0262A0(a0);
		break;
	case 12:
		func_0261B0(a0);
		break;
	case 16:
		func_0262C6(a0);
		break;
	case 20:
		func_0262D2(a0);
		break;
	case 24:
		func_026300(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 28:
		func_026256();
		break;
	}
	a6 = box_014496_ADDRESS;
	func_014452(a0, a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0262A0(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		d7 = 0x3Cu;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0262C6(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_0262D2(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 6u, 1u);
		io_write8(a0 + 0x86u, 1u);
		d7 = 0x3Cu;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_026300(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	a6 = child_script_02631a_ADDRESS;
	func_013D4C(a0, a6, &ignored, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored_2, &ignored_3, p_a5, &extend);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_026322(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_026346(a0);
		break;
	case 4:
		func_0262A0(a0);
		break;
	case 8:
		func_026388(a0);
		break;
	}
	a6 = box_014496_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_026346(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = type_minus_30_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x13u, 0xFu);
	unk_10615C = a0;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_026388(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x13u, 0xCu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	}
}

uint32_t func_0263A0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_026256();
		return d4;
	case 0:
		return func_0263C8(a0);
	}
	unreachable();
}

uint32_t func_0263B4(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_026256();
		return d4;
	case 0:
		return func_0263D0(a0);
	}
	unreachable();
}

uint32_t func_0263C8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 4u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_0264ca_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x13u, 9u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_0263D0(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 6u, 1u);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_0264ca_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x13u, 9u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_0263F6(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_026256();
		return d4;
	case 0:
		return func_02640A(a0);
	}
	unreachable();
}

uint32_t func_02640A(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_0264ca_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x13u, 0xBu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_026430(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 8:
	case 16:
		func_0261E0(a0);
		break;
	case 0:
		func_02645C(a0, p_d4, p_a1);
		break;
	case 4:
		func_0264E2(a0, &d1, p_d2, p_d3, p_d4, p_d5, &d6, p_a2, p_a5);
		break;
	case 12:
		func_026568(a0);
		break;
	case 20:
		func_026586(a0);
		break;
	case 24:
		func_0265A2(a0);
		break;
	case 28:
		func_0265AC();
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02645C(uint32_t a0, uint32_t *p_count, uint32_t *p_a1)
{
	uint32_t a6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_0264ca_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x106u, 4u);
	io_write8(a0 + 0x13u, 0xDu);
	io_write16(a0 + 0x50u, 0x120u);
	io_write16(a0 + 0x54u, 0x70u);
	io_write16(a0 + 0xD4u, 0x70u);
	io_write16(a0 + 0x78u, 0xFF00u);
	io_write16(a0 + 0xFCu, 0xFE00u);
	io_write16(a0 + 0x17Cu, 0x500u);
	io_write16(a0 + 0x17Eu, 0xFFC0u);
	*p_a1 = unk_10615C;
	mem_write8(*p_a1 + 0x42u, 1u);
	unk_106158 = a0;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_0264E2(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint8_t d0 = 0, d7_2 = 0;
	uint32_t d1 = 0, d6 = 0, d7 = 0;
	uint32_t t1 = 0;

	io_write16(a0 + 0x17Cu, io_read16(a0 + 0x17Cu) + io_read16(a0 + 0x17Eu));
	io_write16(a0 + 0x154u, io_read16(a0 + 0x154u) + io_read16(a0 + 0x17Cu));
	if ((int16_t)io_read16(a0 + 0x154u) < 0)
		io_write16(a0 + 0x154u, 0u);
	t1 = io_read32(a0 + 0xD4u) + ((uint32_t)(int16_t)io_read16(a0 + 0xFCu) << 8);
	io_write16(a0 + 0xD6u, t1);
	io_write16(a0 + 0xD4u, t1 >> 16);
	io_write32(a0 + 0x54u, ((uint32_t)(int16_t)io_read16(a0 + 0x154u) << 8) + io_read32(a0 + 0xD4u));
	d6 = 0u;
	d7 = 0xFFE7u;
	d0 = 0u;
	func_05A028(d0, a0, &d1, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, p_a5, &carry);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 6u, 0x40u);
		io_write8(a0 + 0x86u, 0x40u);
		io_write8(a0 + 0x106u, 0x40u);
		io_write8(a0 + 0x13u, 0xEu);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d7_2 = 0x4Eu;
		func_00B18C(d7_2, 0u);
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_026568(uint32_t a0)
{
	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void unreached_026584(void)
{
}

void func_026586(uint32_t a0)
{
	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0265A2(uint32_t a0)
{
	if (io_read8(a0 + 0x42u) == 0u)
	{
		func_0265AC();
		return;
	}
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_0265AC();
}

void func_0265AC(void)
{
}

void func_0265AE(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_0265D6(a0, p_d4, p_a1);
		break;
	case 4:
		func_02666C(a0);
		break;
	case 8:
		func_0266AE(a0);
		break;
	case 12:
		func_0266E6(a0);
		break;
	case 16:
		func_026710(a0);
		break;
	case 20:
		d6 = func_026726(d6, a0);
		break;
	case 24:
		func_0267A0();
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
}

void func_0265D6(uint32_t a0, uint32_t *p_count, uint32_t *p_a1)
{
	uint16_t d0 = 0;
	uint32_t a6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = part_records_0264ca_ADDRESS;
	func_013CDC(a0, p_count, &ignored, &a6);
	io_write8(a0 + 6u, 1u);
	io_write8(a0 + 0x86u, 1u);
	io_write8(a0 + 0x106u, 1u);
	io_write8(a0 + 0x26u, 0xC0u);
	io_write8(a0 + 0xA6u, 0xC0u);
	io_write8(a0 + 0x126u, 0xC0u);
	io_write8(a0 + 0x13u, 0x13u);
	io_write16(a0 + 0x50u, 0x138u);
	io_write16(a0 + 0x54u, 0x90u);
	io_write16(a0 + 0x78u, 0xFF00u);
	io_write8(a0 + 0x43u, unk_106185);
	d0 = io_read8(a0 + 0x43u);
	if (d0 == 2u)
		unk_106158 = a0;
	d0 = (uint16_t)((uint32_t)(int8_t)d0 << 1);
	*p_a1 = data_026664_ADDRESS;
	io_write8(a0 + 0x72u, TABLE8(data_026664, (uint32_t)(int16_t)d0));
	io_write8(a0 + 0x6Cu, TABLE8(data_026664, 0x1u + (uint32_t)(int16_t)d0));
	io_write8(a0 + 0xECu, io_read8(a0 + 0x6Cu));
	io_write8(a0 + 0x16Cu, io_read8(a0 + 0x6Cu));
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_02666C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0x26u, 0x40u);
		io_write8(a0 + 0xA6u, 0x40u);
		io_write8(a0 + 0x126u, 0x40u);
		io_write8(a0 + 6u, 4u);
		io_write8(a0 + 0x86u, 4u);
		io_write8(a0 + 0x106u, 4u);
		io_write8(a0 + 0x13u, 0x14u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x42u, 2u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0266AE(uint32_t a0)
{
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	t1 = io_read8(a0 + 0x42u);
	io_write8(a0 + 0x42u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		return;
	}
	io_write8(a0 + 0x26u, 0xC0u);
	io_write8(a0 + 0xA6u, 0xC0u);
	io_write8(a0 + 0x126u, 0xC0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
}

void func_0266E6(uint32_t a0)
{
	if (io_read8(a0 + 0x43u) != 2u)
	{
		io_write8(a0 + 0x13u, 0x16u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 2u);
	}
	else
	{
		io_write8(a0 + 0x13u, 0x17u);
		io_write8(a0 + 0x72u, 0x40u);
	}
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_026710(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x34u, 0x2D0u);
		io_write8(a0 + 0x33u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

uint32_t func_026726(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d0 = 0, d7 = 0;
	uint32_t a6 = 0, ignored = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	d0 = io_read8(a0 + 0x33u);
	carry = d0 == 0u;
	if (d0 == 1u)
	{
		if (io_read16(a0 + 0x34u) == 0x258u)
			unk_106157 = 2u;
		t1 = io_read16(a0 + 0x34u);
		io_write16(a0 + 0x34u, t1 - 1u);
		if (t1 != 1u)
		{
			func_0267A0();
			return d6;
		}
		io_write8(a0 + 0x13u, 0x16u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x72u, 0x40u);
		io_write8(a0 + 0x33u, io_read8(a0 + 0x33u) + 1u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		return d6;
	}
	if (carry == 0u)
	{
		t2 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t2 - 1u);
		if (t2 != 1u)
		{
			func_0267A0();
			return d6;
		}
		a6 = rose_secret_text_ADDRESS;
		func_008D40(&d6, &ignored, &a6);
		unk_106185++;
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		func_0267A0();
		return d6;
	}
	io_write8(a0 + 0x13u, 0x15u);
	io_write8(a0 + 0x16u, 0u);
	d7 = 0x49u;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x33u, io_read8(a0 + 0x33u) + 1u);
	a6 = rose_secret_text_ADDRESS;
	func_008D06(&d6, &ignored, &a6, &extend);
	return d6;
}

void func_0267A0(void)
{
}

void func_0267A2(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d6 = *p_d6;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0267ac, 0x14u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0267CA_ADDRESS:
		func_0267CA(d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case func_026830_ADDRESS:
		func_026830(a0);
		break;
	case func_02684E_ADDRESS:
		func_02684E(a0);
		break;
	case func_026876_ADDRESS:
		func_026876(a0);
		break;
	case func_026894_ADDRESS:
		d1 = func_026894(d1, a0);
		break;
	case func_0268BC_ADDRESS:
		d1 = func_0268BC(d1, a0);
		break;
	case func_026902_ADDRESS:
		func_026902();
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0267CA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint8_t d0 = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, d6 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x38F64u);
	a6 = type_minus_48_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	d6 = 0u;
	d7 = 0xFFEBu;
	func_04715C(d3, d7, a0, a2, p_d4, p_d5, &d6, p_a5);
	io_write8(a0 + 6u, 1u);
	io_write8(a0 + 0x86u, 1u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 4u);
	d0 = 0x40u;
	if (io_read16(a0 + 0x50u) >= 0x120u)
		d0 = 0xC0u;
	io_write8(a0 + 0x26u, d0);
	io_write8(a0 + 0xA6u, d0);
	io_write8(a0 + 0x13u, 0x18u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_026830(uint32_t a0)
{
	if (unk_104317 != 0u || io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x31u, 0xFFu);
	}
}

void func_02684E(uint32_t a0)
{
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write16(a0 + 0x7Cu, 0x380u);
	io_write8(a0 + 0x13u, 0x19u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0xCu);
	io_write16(a0 + 0x40u, io_read16(a0 + 0x54u));
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_026876(uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = io_read16(a0 + 0x40u);
	if (io_read16(a0 + 0x54u) <= d0)
	{
		io_write16(a0 + 0x54u, d0);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	}
}

uint32_t func_026894(uint32_t d1, uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return d1;
	if (unk_104317 != 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		return func_0268C2(d1, a0);
	}
	io_write8(a0 + 2u, io_read8(a0 + 2u) & 0x7Fu);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) & 0x7Fu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	return d1;
}

uint32_t func_0268BC(uint32_t d1, uint32_t a0)
{
	if (io_read8(a0 + 0x42u) == 0u)
	{
		func_026902();
		return d1;
	}
	return func_0268C2(d1, a0);
}

uint32_t func_0268C2(uint32_t d1, uint32_t a0)
{
	uint16_t d0 = 0;

	io_write8(a0 + 0x13u, 0x13u);
	io_write8(a0 + 0x16u, 0u);
	d0 = 0xFF00u;
	d1 = (d1 & ~0xFFu) | 0xC0u;
	if (io_read16(a0 + 0x50u) >= 0x120u)
	{
		d0 = (uint16_t)(0u - d0);
		d1 = (d1 & ~0xFFu) | 0x40u;
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xA6u, d1);
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x80u);
	io_write8(a0 + 0x82u, io_read8(a0 + 0x82u) | 0x80u);
	io_write8(a0 + 0x42u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	func_026902();
	return d1;
}

void func_026902(void)
{
}

void unreached_026904(uint32_t a0)
{
	mem_write8(a0 + 0x42u, mem_read8(a0 + 0x42u) - 1u);
	stream_handler_026908(0u, a0);
}

uint32_t stream_handler_026908(uint32_t d0, uint32_t a0)
{
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0x26u);
	d0 = d0 ^ 0x80u;
	io_write8(a0 + 0x26u, d0);
	io_write8(a0 + 0xA6u, d0);
	io_write8(a0 + 0x126u, d0);
	return d0;
}

void func_0269BE(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_a1, uint32_t *p_a2)
{
	uint32_t d1 = *p_d1;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_0269DE(a0);
		break;
	case 4:
		func_026A5A(a0, &d1, p_a1, p_a2);
		break;
	case 8:
		*p_a2 = func_026AAA(a0, *p_a2);
		break;
	case 12:
		func_026B00(a0);
		break;
	case 16:
		func_026B14();
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
}

uint32_t func_0269DE(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3E9D6u);
	io_write8(a0 + 0x2Bu, 1u);
	a6 = type_minus_66_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 8u);
	io_write8(a0 + 0x106u, 8u);
	io_write8(a0 + 0x186u, 8u);
	io_write8(a0 + 0x13u, 0xCu);
	io_write16(a0 + 0x50u, 0x1A0u);
	io_write16(a0 + 0x54u, 0x38u);
	io_write16(a0 + 0x78u, 0xFE80u);
	unk_106158 = a0;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x72u, 3u);
	return d4;
}

void func_026A5A(uint32_t a0, uint32_t *p_d1, uint32_t *p_a1, uint32_t *p_a2)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint32_t zero = 0;
	uint32_t a1 = 0;

	*p_a2 = func_026AB4(a0, *p_a2);
	a1 = unk_10615C;
	if ((uint16_t)(io_read16(a0 + 0x50u) - mem_read16(a1 + 0x50u) + 2u) < 5u)
	{
		io_write16(a0 + 0x50u, mem_read16(a1 + 0x50u));
		io_write8(a0 + 0x2Bu, mem_read8(a1 + 0x2Bu));
		io_write16(a0 + 0x78u, 0u);
		func_05B110(&a1, &zero);
		d1 = 0xAu;
		if (io_read16(a0 + 0x50u) < io_read16(a1 + 0x50u))
			d1++;
		io_write8(a0 + 0x13u, d1);
		io_write8(a0 + 0x40u, d1);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | d1;
	*p_a1 = a1;
}

uint32_t func_026AAA(uint32_t a0, uint32_t a2)
{
	a2 = func_026AB4(a0, a2);
	if ((int8_t)io_read8(a0 + 0x72u) < 0)
	{
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		return a2;
	}
	return a2;
}

uint32_t func_026AB4(uint32_t a0, uint32_t a2)
{
	uint8_t d7 = 0;
	uint32_t a2_2 = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x74u) != 0u)
	{
		t1 = io_read8(a0 + 0x74u);
		io_write8(a0 + 0x74u, t1 - 1u);
		if (t1 == 1u)
		{
			if ((int8_t)io_read8(a0 + 0x72u) >= 0)
			{
				a2_2 = 0x26B17u + (int16_t)((int8_t)io_read8(a0 + 0x72u) * 0xCu);
				io_write8(a0 + 0x74u, DATA8(a2_2));
				a2_2++;
				d7 = (uint8_t)DATA16(a2_2);
				stack = a2_2 + 2u;
				func_00B18C(d7, 0u);
				a2 = stack;
				io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 1u);
			}
		}
		return a2;
	}
	if ((int8_t)io_read8(a0 + 0x72u) >= 0)
	{
		a2_2 = 0x26B17u + (int16_t)((int8_t)io_read8(a0 + 0x72u) * 0xCu);
		io_write8(a0 + 0x74u, DATA8(a2_2));
		a2_2++;
		d7 = (uint8_t)DATA16(a2_2);
		stack = a2_2 + 2u;
		func_00B18C(d7, 0u);
		a2 = stack;
		io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 1u);
	}
	return a2;
}

void func_026B00(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x13u, io_read8(a0 + 0x40u));
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_026B14();
}

void func_026B14(void)
{
}

void func_026B46(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_026B5E(a0);
		break;
	case 4:
		func_026BBC(a0, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a5);
		break;
	case 8:
		func_026C46();
		break;
	}
}

uint32_t func_026B5E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_10615C = a0;
	a6 = type_minus_72_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x106u, 4u);
	io_write8(a0 + 0x186u, 4u);
	io_write8(a0 + 0x13u, 0x1Fu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_026BBC(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0, d5_2 = 0, d6_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0x40u) == 0u)
	{
		func_026C46();
		return;
	}
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	io_write8(a0 + 0x186u, 0x40u);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + 0x40u);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x40u);
	a6 = data_026c48_ADDRESS;
	d6_2 = 0xFFC0u;
	d7 = 0x20u;
	d5_2 = 1u;
	func_0242F2(d7, a0, &ignored, &ignored_2, &ignored_3, &ignored_4, &d5_2, &d6_2, &ignored_5, &ignored_6, &a6);
	a6 = data_026c56_ADDRESS;
	d6_2 = 0xFFE0u;
	d7 = 0xE0u;
	d5_2 = 1u;
	func_0242F2(d7, a0, &ignored, &ignored_2, &ignored_3, &ignored_4, &d5_2, &d6_2, &ignored_5, &ignored_6, &a6);
	a6 = data_026c5c_ADDRESS;
	*p_d6 = 0xFFA0u;
	d7 = 0xE0u;
	*p_d5 = 0u;
	func_0242F2(d7, a0, &ignored, p_d1, p_d2, p_d3, p_d5, p_d6, p_a1, p_a5, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_026C46();
}

void func_026C46(void)
{
}

void func_026C62(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_026C7E(a0);
		break;
	case 4:
		func_026CC6(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 8:
		*p_a1 = func_026D26(a0, *p_a1);
		break;
	case 12:
		func_028D5E(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_026C7E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_106158 = a0;
	a6 = type_minus_74_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x13u, 0x21u);
	io_write16(a0 + 0x72u, 0xF0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_026CC6(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x72u);
	io_write16(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	d7 = 3u;
	func_00B18C(d7, 0u);
	io_write32(a0 + 0x4Cu, 0x30CCEu);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	unk_105801 = 0x20u;
	io_write8(a0 + 0x72u, 8u);
	a6 = child_script_026d16_ADDRESS;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_3, p_a2, &ignored_4, &ignored_5, &a6, &extend);
	a6 = 0x26D1Eu;
	a4 = a0;
	func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_3, p_a2, &ignored_4, p_a5, &a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_026D26(uint32_t a0, uint32_t a1)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		a1 = unk_10615C;
		mem_write8(a1 + 0x40u, 1u);
	}
	return a1;
}

uint32_t func_026D3E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_026D5E(a0);
	case 4:
		func_026DA0(a0);
		return d4;
	case 8:
		func_026DC6(a0);
		return d4;
	case 12:
		func_026DD4(a0);
		return d4;
	case 16:
		func_026DF8();
		return d4;
	}
	unreachable();
}

uint32_t func_026D5E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	unk_10615C = a0;
	a6 = type_minus_76_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x13u, 0x22u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_026DA0(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) != 0u)
	{
		io_write8(a0 + 0x42u, 0u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		d7 = 4u;
		func_00B18C(d7, 0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_026DC6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_026DD4(uint32_t a0)
{
	uint8_t d7 = 0;

	if (io_read8(a0 + 0x42u) == 0u)
	{
		func_026DF8();
		return;
	}
	io_write8(a0 + 0x42u, 0u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	d7 = 5u;
	func_00B18C(d7, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_026DF8();
}

void func_026DF8(void)
{
}

void func_026DFA(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_a1)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_026E0E(a0);
		break;
	case 4:
		*p_a1 = func_026E66(a0, *p_a1);
		break;
	}
}

uint32_t func_026E0E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = type_minus_83_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x38F64u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x106u, 0x40u);
	io_write8(a0 + 0x186u, 0x40u);
	io_write8(a0 + 0x13u, 0x2Bu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_026E66(uint32_t a0, uint32_t a1)
{
	uint32_t ignored = 0;

	if (unk_1060AD != 0u || (int16_t)(io_read16(a0 + 0x50u) + 0x30u) < 0)
		func_0239FE(a0, &ignored, &a1);
	return a1;
}

void func_026E82(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_026EA6(a0, &d1, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 4:
		func_02705A(a0, &d3, p_d6, p_a5);
		break;
	case 8:
		func_02706E(a0, p_d6, p_a1);
		break;
	case 12:
		func_02712C(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a1, p_a2, p_a5);
		break;
	case 16:
		func_0272E4(a0, &d1, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 20:
		func_0272FC(a0, &d3, p_d6, p_a1, p_a5);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_026EA6(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	unk_106158 = a0;
	io_write8(a0 + 0xFu, 0x28u);
	io_write8(a0 + 0x72u, 2u);
	a6 = type_minus_98_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x37416u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, 0x12u);
	io_write16(a0 + 0x50u, 0xB0u);
	io_write16(a0 + 0x54u, 0x60u);
	io_write16(a0 + 0x78u, 0x6Au);
	io_write16(a0 + 0x7Cu, 0x2Du);
	io_write16(a0 + 0x32u, 0x10Eu);
	a6 = fade_06f1a6_ADDRESS;
	func_05C292(a6, &d1, &d3, p_d4, p_d5, p_d6, &ignored_2);
	a4 = a0;
	a6 = child_script_026fe2_ADDRESS;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x26FEAu;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x26FF2u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x26FFAu;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27002u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x2700Au;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27012u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x2701Au;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27022u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x2702Au;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27032u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x2703Au;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27042u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x2704Au;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, &ignored_2, &a6, &extend);
	a4 = a0;
	a6 = 0x27052u;
	func_013D4E(a4, &ignored_3, &d2, &d3, p_d4, p_d5, p_d6, &ignored, p_a2, &ignored_4, p_a5, &a6, &extend);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_02705A(uint32_t a0, uint32_t *p_count, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t count = *p_count;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;

	func_027098(a0);
	io_write16(a0 + 0x32u, io_read16(a0 + 0x32u) - 1u);
	func_00CD40(&count, &d6, p_a5, &carry);
	if (carry)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02706E(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t carry = 0;
	uint16_t t1 = 0;

	func_027098(a0);
	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x40u, 1u);
	io_write8(a0 + 0x33u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(PRIORITY_5C0713, 0x3Cu);
	io_write8(PRIORITY_5C0715, 0x36u);
	func_0270BE(a0, p_d6, p_a1, &carry);
}

void func_027098(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0xFu) != 0x20u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) - 1u);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
			io_write8(a0 + 0x72u, 2u);
		}
	}
}

void func_0270B8(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x32u);
	carry = t1 == 0u;
	io_write8(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	else
		func_0270BE(a0, p_d6, p_a1, &carry);
	*p_carry = carry;
}

void func_0270BE(uint32_t a0, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint16_t count = 0;
	uint32_t a4 = 0, d6 = 0;
	uint16_t t1 = 0;

	*p_a1 = data_02711c_ADDRESS;
	d6 = data_02711c[io_read8(a0 + 0x33u)];
	a4 = PALETTE_RAM + 0xC00u;
	count = 0x1Fu;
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
	io_write8(a0 + 0x33u, io_read8(a0 + 0x33u) + 1u);
	if (io_read8(a0 + 0x33u) == 4u)
	{
		io_write8(PRIORITY_5C0713, 4u);
		io_write8(PRIORITY_5C0715, 0x3Fu);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
	}
	else
	{
		carry = 0u;
		io_write8(a0 + 0x32u, 2u);
		carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_d6 = d6;
	*p_carry = carry;
}

void func_02712C(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0270B8(a0, p_d6, p_a1, &carry);
	if (carry == 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		a4 = a0;
		a6 = child_script_02724c_ADDRESS;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x27254u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x2725Cu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x27264u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x2726Cu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x27274u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x2727Cu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x27284u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x2728Cu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x27294u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x2729Cu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272A4u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272ACu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272B4u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272BCu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272C4u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272CCu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272D4u;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &a6, &extend);
		a4 = a0;
		a6 = 0x272DCu;
		func_013D4E(a4, &ignored, &d2, &d3, p_d4, p_d5, p_d6, &ignored_2, p_a2, &ignored_3, p_a5, &a6, &extend);
		io_write16(a0 + 0x32u, 0x90u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0272E4(uint32_t a0, uint32_t *p_d1, uint32_t *p_count, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t count = *p_count;
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a6 = 0, d6_2 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 != 1u)
		return;
	a6 = fade_06f1c2_ADDRESS;
	func_05C292(a6, &d1, &count, &d4, &d5, &d6_2, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | (count & 0xFFFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
}

void func_0272FC(uint32_t a0, uint32_t *p_d3, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t ignored = 0;

	func_00CD40(&d3, &d6, p_a5, &carry);
	if (carry)
		func_0239FE(a0, &ignored, p_a1);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02730A(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_027322(a0, p_d4, &d5, &d6);
		break;
	case 4:
		*p_a1 = func_027368(a0);
		break;
	case 8:
		func_02737A(a0, &d5, &d6, p_a1);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_027322(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t a6 = 0, d5 = 0, d6 = 0, ignored = 0;

	a6 = part_records_027360_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write32(a0 + 0x4Cu, 0x37416u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x13u, 0x13u);
	io_write16(a0 + 0x78u, 0xFFC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_02734C(a0, &d5, &d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02734C(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d6 = 0;
	uint32_t d5 = 0, d7 = 0;

	d6 = 0x30u;
	d7 = 0x58u;
	func_045946(d6, &d5, &d7);
	io_write8(a0 + 0x74u, d7);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}
