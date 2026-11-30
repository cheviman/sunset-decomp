/**
 *    Name:        game_19.c
 *    Description: the game's functions, part 19 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

uint32_t func_041060(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0xA5u);
	io_write8(a0 + 0xECu, 0xA5u);
	return func_04100A(a0);
}

uint32_t func_04106E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041078, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_041034_ADDRESS:
		func_041034();
		break;
	case func_041036_ADDRESS:
		func_041036();
		break;
	case func_041096_ADDRESS:
		d4 = func_041096(a0);
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_041096(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0xA6u);
	io_write8(a0 + 0xECu, 0xA6u);
	return func_04100A(a0);
}

uint32_t func_0410A6(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410b0, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_041034_ADDRESS:
		func_041034();
		break;
	case func_041036_ADDRESS:
		func_041036();
		break;
	case func_0410CE_ADDRESS:
		d4 = func_0410CE(a0);
		break;
	}
	a6 = box_01448e_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_0410CE(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0xA7u);
	io_write8(a0 + 0xECu, 0xA7u);
	return func_04100A(a0);
}

uint32_t func_0410DE(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0410e8, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0410FA_ADDRESS:
		return func_0410FA(a0);
	case func_041124_ADDRESS:
		func_041124(d7, a0);
		return d4;
	case func_041142_ADDRESS:
		func_041142();
		return d4;
	}
	unreachable();
}

uint32_t func_0410FA(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x42D66u);
	a6 = type_9_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d7 = 0x11u;
	func_00B18C(d7, a6);
	return d4;
}

void func_041124(uint32_t d7, uint32_t a0)
{
	if (io_read8(a0 + 0x1Bu) != 0u)
	{
		io_write8(a0 + 0x1Bu, 0u);
		d7 = func_014526(d7);
		io_write8(a0 + 0x17u, (d7 & 3u) + 1u);
	}
}

void func_041142(void)
{
}

uint32_t func_041144(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_04114e, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_041124_ADDRESS:
		func_041124(d7, a0);
		return d4;
	case func_041142_ADDRESS:
		func_041142();
		return d4;
	case func_041160_ADDRESS:
		return func_041160(a0);
	}
	unreachable();
}

uint32_t func_041160(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 0x3Bu);
	return func_0410FA(a0);
}

uint32_t func_041168(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_041184(a0);
	case 4:
		func_0411AC(a0);
		return d4;
	case 8:
		func_0411D4(d7, a0);
		return d4;
	case 12:
		func_0411FC(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_041184(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x42E3Cu);
	a6 = type_31_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0411AC(uint32_t a0)
{
	uint8_t d7 = 0;

	if (unk_1060AD == 0u)
		return;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x30u, 0x48u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x16u, 0u);
	d7 = 0x13u;
	func_00B18C(d7, 0u);
}

void func_0411D4(uint32_t d7, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		d7 = func_014526(d7);
		io_write8(a0 + 0x30u, (d7 & 0x3Fu) + 0x40u);
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_0411FC(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, 1u);
}

uint32_t func_04120A(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_04121E(a0);
	case 4:
		func_041254();
		return d4;
	}
	unreachable();
}

uint32_t func_04121E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x42EB6u);
	a6 = type_35_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_041254(void)
{
}

void func_041256(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_04126A(a0);
		break;
	case 4:
		*p_d6 = func_0412C6(*p_d6, a0);
		break;
	}
}

uint32_t func_04126A(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x42F2Au);
	a6 = type_38_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	if ((unk_106009 & 1u) != 0u)
		io_write8(a0 + 0x13u, 1u);
	if (unk_1040F8 == 0u)
	{
		io_write8(a0 + 0x13u, 2u);
		if ((unk_106009 & 2u) != 0u)
			io_write8(a0 + 0x13u, 0u);
	}
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x32u, 0x1A0u);
	return d4;
}

uint32_t func_0412C6(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;
	uint8_t t2 = 0;
	uint16_t t1 = 0;

	if (unk_104007 != 0u || unk_10432B != 0u || unk_1060AD != 0u || unk_104318 != 0u)
	{
		io_write16(a0 + 2u, 0u);
		return d6;
	}
	t1 = io_read16(a0 + 0x32u);
	io_write16(a0 + 0x32u, t1 - 1u);
	if (t1 <= 1u)
	{
		io_write16(a0 + 2u, 0u);
		return d6;
	}
	t2 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t2 - 1u);
	if (t2 <= 1u)
	{
		d6 = io_read8(a0 + 0x35u);
		d7 = scale_table[mem_read8(scale_step_table_04133c[io_read8(a0 + 0x30u)] + d6)];
		io_write16(a0 + 0x10u, d7);
		io_write16(a0 + 0x14u, d7);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) & 0x1Fu);
		io_write8(a0 + 0x34u, 1u);
	}
	return d6;
}

void func_0413A8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		*p_d6 = func_0412C6(*p_d6, a0);
		break;
	case 0:
		*p_d4 = func_0413BC(a0);
		break;
	}
}

uint32_t func_0413BC(uint32_t a0)
{
	io_write8(a0 + 0x30u, 1u);
	return func_04126A(a0);
}

void func_0413C6(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		*p_d6 = func_0412C6(*p_d6, a0);
		break;
	case 0:
		*p_d4 = func_0413DA(a0);
		break;
	}
}

uint32_t func_0413DA(uint32_t a0)
{
	io_write8(a0 + 0x30u, 2u);
	return func_04126A(a0);
}

void func_0413E4(uint16_t d7, uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_041404(a0, p_d4, &d5, p_d6);
		break;
	case 4:
		func_041456(a0);
		break;
	case 8:
		func_041462(a0);
		break;
	case 12:
		func_041492(a0, &d1, &d2, &d3, p_d4, &d5, p_d6);
		break;
	case 16:
		func_0414D8(a0, &d1, &d2, &d3, p_d4, &d5, p_d6);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_041404(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t a6 = 0, d5 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x42F9Au);
	a6 = type_43_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x32u, 0u);
	io_write8(a0 + 0x34u, unk_104170);
	io_write8(a0 + 0x30u, 0x30u);
	io_write8(a0 + 0x29u, 4u);
	io_write16(a0 + 0x76u, 0x340u);
	io_write8(a0 + 0x26u, 0x60u);
	func_0148FA(a0, p_d4, &d5, p_d6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_041456(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_041462(uint32_t a0)
{
	uint8_t d7 = 0;

	do
	{
		d7 = io_read8(a0 + 0x32u);
		if (d7 >= 4u)
		{
			io_write8(a0 + 0x27u, 0x20u);
			io_write8(a0 + 0x31u, 4u);
			return;
		}
		io_write8(a0 + 0x32u, io_read8(a0 + 0x32u) + 1u);
	} while ((io_read8(a0 + 0x34u) & shl32(1u, (int)(d7 & 7u))) == 0u);
	io_write8(a0 + 0x12u, d7 + 1u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_041492(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint8_t d1 = (uint8_t)*p_d1;
	uint8_t d2 = (uint8_t)*p_d2;
	uint8_t d3 = (uint8_t)*p_d3;
	uint16_t d4 = (uint16_t)*p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t zero = 0;
	uint32_t a4 = 0, a6 = 0, d1_2 = 0, d2_2 = 0, d3_2 = 0, d4_2 = 0, d5_2 = 0, ignored = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	if (unk_104162 != 0u || (mem_read8(a6 + 2u) & 1u) == 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
		return;
	}
	func_014762(a0, a4, a6);
	func_0414B0(a0, a4, &d1_2, &d2_2, &d3_2, &d4_2, &d5_2, p_d6);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1_2 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2_2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3_2 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4_2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
}

void func_0414B0(uint32_t a0, uint32_t a4, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = 0;
	uint32_t d0 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0;

	d0 = io_read8(a4 + 0x26u);
	d1 = io_read8(a4 + 0x27u);
	d2 = io_read8(a4 + 0x29u);
	func_014D6E(&d0, &d1, &d2, &d3);
	io_write8(a4 + 0x26u, d0);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	d4 = io_read8(a4 + 0x26u);
	d5 = io_read16(a4 + 0x76u);
	func_014904(d5, a4, &d4, p_d6);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

void func_0414D8(uint32_t a0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t a4 = 0, a6 = 0, d1 = 0, d2 = 0, d3 = 0, d4 = 0, d5 = 0;

	a4 = a0;
	func_0414B0(a0, a4, &d1, &d2, &d3, &d4, &d5, p_d6);
	a6 = box_014486_ADDRESS;
	func_014452(a0, a6);
	*p_d1 = (*p_d1 & 0xFFFFFF00u) | (d1 & 0xFFu);
	*p_d2 = (*p_d2 & 0xFFFFFF00u) | (d2 & 0xFFu);
	*p_d3 = (*p_d3 & 0xFFFFFF00u) | (d3 & 0xFFu);
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0414E8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_0414FC(a0);
		break;
	case 4:
		*p_d6 = func_041530(*p_d6, a0);
		break;
	}
}

uint32_t func_0414FC(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4302Cu);
	io_write16(a0 + 0x10u, 0x40u);
	io_write16(a0 + 0x14u, 0x40u);
	a6 = part_records_041528_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

uint32_t func_041530(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0;

	if (unk_1060AD == 0u)
	{
		io_write16(a0 + 2u, 0u);
		return d6;
	}
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 <= 1u)
	{
		d6 = io_read8(a0 + 0x35u);
		d7 = scale_table[scale_steps_041348[d6]];
		io_write16(a0 + 0x10u, 0x40u);
		io_write16(a0 + 0x14u, d7);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) & 0x1Fu);
		io_write8(a0 + 0x34u, 2u);
	}
	return d6;
}

void func_04157E(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_041592(a0);
		break;
	case 4:
		*p_d6 = func_0415C4(*p_d6, a0);
		break;
	}
}

uint32_t func_041592(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4304Eu);
	io_write16(a0 + 0x10u, 0x40u);
	io_write16(a0 + 0x14u, 0x40u);
	a6 = part_records_041528_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x30u, 0x80u);
	return d4;
}

uint32_t func_0415C4(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;
	uint8_t t1 = 0, t2 = 0;

	if ((int16_t)io_read16(a0 + 0x50u) < 0x80)
	{
		io_write16(a0 + 2u, 0u);
		return d6;
	}
	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 2u, 0u);
		return d6;
	}
	t2 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t2 - 1u);
	if (t2 <= 1u)
	{
		d6 = io_read8(a0 + 0x35u);
		d7 = scale_table[scale_steps_041348[d6]];
		io_write16(a0 + 0x10u, 0x40u);
		io_write16(a0 + 0x14u, d7);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) & 0x1Fu);
		io_write8(a0 + 0x34u, 2u);
	}
	return d6;
}

uint32_t func_041618(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_041622, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_041640_ADDRESS:
		d4 = func_041640(a0);
		break;
	case func_0416A2_ADDRESS:
		func_0416A2();
		break;
	case func_0416A4_ADDRESS:
		func_0416A4();
		break;
	}
	a6 = box_014496_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_041640(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x43070u);
	a6 = type_17_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0416A2(void)
{
}

void func_0416A4(void)
{
}

void func_0416A6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		func_0416C2(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 1:
		func_041868(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0416C2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0416EC(a0);
		break;
	case 1:
		func_041704(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 2:
		func_041776(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 3:
		func_041782(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	func_041986(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	*p_d6 = func_041720(*p_d6, a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0416EC(uint32_t a0)
{
	io_write16(a0 + 0x78u, 0x380u);
	io_write16(a0 + 0xB0u, 0x33Au);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x206u, 8u);
}

void func_041704(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	if (io_read16(a0 + 0x50u) <= 0x160u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x78u, 0x400u);
		io_write8(a0 + 0x72u, 0x10u);
	}
	func_0417E6(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_041720(uint32_t d6, uint32_t a0)
{
	d6 = (d6 & ~0xFFu) | mem_read8(TABLE32(data_041752, (uint32_t)(int16_t)((uint32_t)(int8_t)io_read8(a0 + 0x30u) << 2)) + ((uint8_t)unk_104176 & 7u));
	io_write8(a0 + 0x5Du, d6);
	io_write8(a0 + 0x1DDu, d6);
	io_write8(a0 + 0x25Du, d6);
	io_write8(a0 + 0x2DDu, d6);
	return d6;
}

void func_041776(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_0417E6(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041782(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	func_041790(a0);
	func_0417E6(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	func_041846(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041790(uint32_t a0)
{
	uint16_t t1 = 0;

	if (io_read16(a0 + 0xB0u) == 0u)
		return;
	t1 = io_read16(a0 + 0xB0u);
	io_write16(a0 + 0xB0u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x78u, 0x480u);
		return;
	}
	if (io_read16(a0 + 0x50u) < 0x168u)
	{
		io_write16(a0 + 0x78u, 0x430u);
		return;
	}
	if (io_read16(a0 + 0x50u) <= 0x1A8u)
		return;
	io_write16(a0 + 0x78u, 0x3D0u);
}

void unreached_0417c6(uint32_t a0)
{
	if (mem_read16(a0 + 0x54u) < 0x30u)
	{
		mem_write16(a0 + 0x7Cu, 8u);
		return;
	}
	if (mem_read16(a0 + 0x54u) <= 0x38u)
		return;
	mem_write16(a0 + 0x7Cu, 0xFFF8u);
}

void func_0417E6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint16_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	if (io_read16(a0 + 0xB0u) == 0u || unk_105CA1 != 0u)
		return;
	d7 = (uint16_t)(int8_t)io_read8(a0 + 0x32u);
	d7 = (uint16_t)((d7 & ~0xFFu) | TABLE8(data_041826, (uint32_t)(int16_t)d7));
	if ((uint8_t)d7 == 0xFFu)
		return;
	a6 = TABLE32(child_script_table_04182a, (uint32_t)(int16_t)((uint32_t)d7 << 2));
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	io_write32(*p_a2 + 0x40u, a0);
	io_write8(a0 + 0x32u, io_read8(a0 + 0x32u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041846(uint32_t a0)
{
	uint16_t d7 = 0;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(a0 + 0x402u, io_read8(a0 + 0x402u) ^ 0x80u);
	d7 = 0x80u;
	if ((io_read8(a0 + 0x402u) & 0x80u) == 0u)
		d7 = 0xF0u;
	io_write16(a0 + 0x34u, d7);
}

void func_041868(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_041894(a0);
		break;
	case 1:
		func_0418AE(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 2:
		func_0418E0(a0);
		break;
	case 3:
		func_041942(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 4:
		func_041980(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d6 = func_041720(*p_d6, a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041894(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 0x72u, 0x60u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x402u, io_read8(a0 + 0x402u) & 0x7Fu);
	d7 = 0x4Du;
	func_00B18C(d7, 0u);
}

void func_0418AE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x382u, io_read8(a0 + 0x382u) & 0x77u);
	a6 = child_script_0419ee_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	io_write16(*p_a2 + 0x78u, io_read16(a0 + 0x78u));
	io_write8(a0 + 0x30u, io_read8(a0 + 0x30u) + 1u);
	io_write8(a0 + 0x72u, 0x20u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0418E0(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write16(a0 + 0x78u, 0x440u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write16(a0 + 0x7Au, 0xFFFBu);
		io_write16(a0 + 0x7Eu, 0xFFF8u);
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xEFu);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 6u, 0x10u);
		io_write8(a0 + 0x86u, 0x10u);
		io_write8(a0 + 0x106u, 0x10u);
		io_write8(a0 + 0x186u, 0x10u);
		io_write8(a0 + 0x206u, 0x10u);
		io_write8(a0 + 0x286u, 0x10u);
		io_write8(a0 + 0x306u, 0x10u);
		io_write8(a0 + 0x386u, 0x10u);
	}
}

void func_041942(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;

	if ((int16_t)io_read16(a0 + 0x54u) <= -0x30)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x7Eu, 0u);
		a6 = child_script_041966_ADDRESS;
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
		if ((int8_t)unk_10619D >= 0)
		{
			unk_10619D = 0x30u;
			unk_106184 = 1u;
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041980(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	func_013D5C(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041986(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	func_04199E(a0, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	if (io_read8(a0 + 0x30u) == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_04199E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;

	a4 = a0 + 0x300u;
	io_write8(a4 + 0x5Du, 0u);
	if ((io_read8(a4 + 0x60u) & 1u) != 0u)
		io_write8(a4 + 0x5Du, 0xFCu);
	func_014226(a4);
	if ((io_read8(a4 + 2u) & 8u) == 0u)
		return;
	io_write8(a0 + 0x30u, io_read8(a0 + 0x30u) + 1u);
	io_write8(a4 + 2u, io_read8(a4 + 2u) & 0x77u);
	io_write8(a4 + 0x5Du, 0u);
	a6 = child_script_0419e4_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	io_write16(*p_a2 + 0x78u, io_read16(a0 + 0x78u));
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0419F8(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_041A0C(a0);
		break;
	case 4:
		d6 = func_041A40(d6, a0);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFFFF00u) | (d6 & 0xFFu);
}

uint32_t func_041A0C(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4342Cu);
	a6 = type_18_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x7Au, 0xFFF4u);
	io_write16(a0 + 0x7Eu, 0xFFFAu);
	return d4;
}

uint32_t func_041A40(uint32_t d6, uint32_t a0)
{
	d6 = (d6 & ~0xFFu) | data_04175e[(uint8_t)unk_104176 & 7u];
	io_write8(a0 + 0x5Du, d6);
	return d6;
}

uint32_t func_041A5A(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_041A72(a0);
	case 4:
		func_041AA6(a0);
		return d4;
	case 8:
		func_041AE0();
		return d4;
	}
	unreachable();
}

uint32_t func_041A72(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4347Eu);
	a6 = type_21_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0x380u);
	io_write16(a0 + 0x7Eu, 0xFFE0u);
	return d4;
}

void func_041AA6(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x54u) < 0x48)
	{
		io_write16(a0 + 0x54u, 0x48u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x10u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_041AE0(void)
{
}

void func_041AE2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_041AF6(a0, p_d4, p_d6);
		break;
	case 4:
		*p_d6 = func_041B60(a0);
		break;
	}
}

void func_041AF6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	io_write32(a0 + 0x4Cu, 0x43660u);
	func_041AFE(a0, p_d4, p_d6);
}

void func_041AFE(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	uint32_t a6 = 0, ignored = 0;

	a6 = part_records_041b40_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 1u);
	io_write8(a0 + 0x86u, 1u);
	io_write8(a0 + 0x106u, 1u);
	io_write8(a0 + 0x186u, 1u);
	io_write16(a0 + 0x58u, 0xFF40u);
	io_write16(a0 + 0xD8u, 0xFFC0u);
	io_write16(a0 + 0x158u, 0x40u);
	io_write16(a0 + 0x1D8u, 0xC0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d6 = func_041B82(a0);
}

uint32_t func_041B60(uint32_t a0)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + unk_104112);
	d7 = unk_104110;
	t1 = io_read32(a0 + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 6));
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) & 0x1FFu);
	return func_041B82(a0);
}

uint32_t func_041B82(uint32_t a0)
{
	uint32_t a4 = 0, count = 0;
	uint16_t t1 = 0;

	a4 = a0;
	count = io_read8(a4 + 0x21u);
	count = (uint16_t)(count - 1u);
	do
	{
		io_write16(a4 + 0xCu, (io_read16(a0 + 0x50u) + io_read16(a4 + 0x58u)) & 0x1FFu);
		io_write16(a4 + 8u, io_read16(a0 + 0x54u) + io_read16(a4 + 0x5Au));
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	return count;
}

void func_041BB2(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_041BC6(a0, p_d4, p_d6);
		break;
	case 4:
		*p_d6 = func_041BD2(a0);
		break;
	}
}

void func_041BC6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d6)
{
	io_write32(a0 + 0x4Cu, 0x43688u);
	func_041AFE(a0, p_d4, p_d6);
}

uint32_t func_041BD2(uint32_t a0)
{
	uint32_t d7 = 0;
	uint32_t t1 = 0;

	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + unk_104116);
	d7 = unk_104114;
	t1 = io_read32(a0 + 0x50u) + (0u - ((int32_t)((d7 << 16) | (d7 >> 16)) >> 7));
	io_write16(a0 + 0x52u, t1);
	io_write16(a0 + 0x50u, t1 >> 16);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) & 0x1FFu);
	return func_041B82(a0);
}

uint32_t func_041BF6(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_041C16(a0);
		break;
	case 4:
		func_041C60();
		break;
	}
	a6 = box_0144a6_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_041C16(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x434E4u);
	a6 = type_22_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x86u, 0x80u);
	io_write8(a0 + 0x106u, 0x80u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0xFA00u);
	return d4;
}

void func_041C60(void)
{
}

uint32_t func_041C62(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_041C82(a0);
		break;
	case 4:
		func_041C60();
		break;
	}
	a6 = box_0144a6_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_041C82(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x434E4u);
	a6 = type_23_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x86u, 0x80u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0xFA00u);
	return d4;
}

uint32_t func_041CBE(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_041CDE(a0);
		break;
	case 4:
		func_041D64();
		break;
	}
	a6 = box_0144ae_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_041CDE(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4353Eu);
	io_write8(a0 + 0x18u, 1u);
	a6 = type_24_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	io_write8(a0 + 0x106u, 2u);
	if (io_read16(a0 + 0x54u) <= 0x90u)
	{
		io_write8(a0 + 6u, 0x20u);
		io_write8(a0 + 0x86u, 0x20u);
		io_write8(a0 + 0x106u, 0x20u);
		if (unk_104300 == 4u)
		{
			io_write8(a0 + 6u, 0x40u);
			io_write8(a0 + 0x86u, 0x40u);
			io_write8(a0 + 0x106u, 0x40u);
			io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
		}
	}
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_041D64(void)
{
}

void func_041D66(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_041D7A(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 4:
		func_041DF2(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041D7A(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write32(a0 + 0x4Cu, 0x43598u);
	a6 = type_25_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	if (unk_104300 == 4u)
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	a6 = child_script_041dbc_ADDRESS;
	func_013D4C(a0, a6, &ignored_2, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored_3, &ignored_4, p_a5, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_041DF2(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x33u) < 2u)
	{
		t1 = io_read8(a0 + 0x32u);
		io_write8(a0 + 0x32u, t1 - 1u);
		if (t1 <= 1u)
		{
			io_write8(a0 + 0x33u, io_read8(a0 + 0x33u) + 1u);
			io_write8(a0 + 0x32u, 0x38u);
			d7 = 0xCu;
			func_00B18C(d7, 0u);
		}
	}
	func_013D5C(a0, &ignored, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_041E1A(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_041E2E(a0);
	case 4:
		func_041E72();
		return d4;
	}
	unreachable();
}

uint32_t func_041E2E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x435A8u);
	a6 = type_26_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 2u);
	io_write16(a0 + 0x78u, 0xFE00u);
	if (unk_104300 == 4u)
	{
		io_write16(a0 + 0x78u, 0xFE00u);
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
	}
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_041E72(void)
{
}

void func_041E74(uint32_t d0, uint16_t d7, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_041E98(*p_a0);
		return;
	case 4:
		func_041F28(d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 8:
		func_041F66(d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 12:
		func_041F8E(d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 16:
		func_041FA2(d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	case 20:
		func_041FB4();
		return;
	}
}

uint32_t func_041E98(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x436C8u);
	io_write8(a0 + 0x18u, 1u);
	a6 = type_30_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	io_write8(a0 + 0x86u, 8u);
	io_write8(a0 + 0x106u, 8u);
	io_write8(a0 + 0x186u, 8u);
	io_write8(a0 + 0x206u, 8u);
	io_write8(a0 + 0x286u, 8u);
	io_write8(a0 + 0x306u, 8u);
	io_write8(a0 + 0x386u, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_041F28(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = *p_a0;

	if (unk_104318 == 0u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
		io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
		io_write8(a0 + 0x296u, io_read8(a0 + 0x296u) & ~4u);
		io_write8(a0 + 0x316u, io_read8(a0 + 0x316u) & ~4u);
		io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) & ~4u);
	}
	*p_a0 = a0;
	func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
}

void func_041F66(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t a0 = *p_a0;

	if (unk_104007 != 0u && io_read8(a0 + 0x1Au) == 0x48u && io_read8(a0 + 0x17u) == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
	*p_a0 = a0;
	func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
}

void func_041F8E(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	if ((io_read8(*p_a0 + 0x16u) & 4u) == 0u)
	{
		func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	}
	io_write8(*p_a0 + 0x31u, io_read8(*p_a0 + 0x31u) + 1u);
	io_write16(*p_a0 + 0x7Cu, 0x80u);
	func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
}

void func_041FA2(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	if (io_read16(*p_a0 + 0x54u) < 0x180u)
	{
		func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
		return;
	}
	io_write8(*p_a0 + 0x31u, io_read8(*p_a0 + 0x31u) + 1u);
	io_write16(*p_a0 + 0x7Cu, 0u);
	func_041FB6(d0, p_count, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a1, p_a2, p_a5);
}

void func_041FB4(void)
{
}

void func_041FB6(uint32_t d0, uint32_t *p_count, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a1, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t a0 = *p_a0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write32(a0 + 0x4Cu, 0x436C8u);
	func_013032(&d0, p_count, p_d2, p_d3, p_d4, p_d5, &d6, &a0, p_a1, p_a2, &ignored, &ignored_2, p_a5, &ignored_3);
	d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + io_read16(a0 + 0x68u));
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + unk_104110);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - io_read16(a0 + 0x3Cu));
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 << 8);
	io_write16(a0 + 0x40u, d6);
	io_write16(a0 + 0x42u, (uint32_t)(io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au) - unk_104112 - io_read16(a0 + 0x3Eu)) << 8);
	io_write16(a0 + 0x4Eu, 0u);
	io_write16(a0 + 0x4Cu, 0u);
	*p_d6 = d6;
	*p_a0 = a0;
}

void func_041FFA(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_042016(a0);
		break;
	case 4:
		func_0420CA(a0);
		break;
	case 8:
		func_0420CC(a0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 12:
		func_0420FC(a0);
		break;
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_042016(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x43FACu);
	a6 = type_39_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 4u);
	io_write8(a0 + 0x86u, 4u);
	io_write8(a0 + 0x106u, 4u);
	io_write8(a0 + 0x186u, 4u);
	io_write8(a0 + 0x206u, 4u);
	io_write8(a0 + 0x286u, 0x40u);
	io_write8(a0 + 0x306u, 0x40u);
	io_write8(a0 + 0x386u, 0x40u);
	io_write8(a0 + 0x406u, 0x40u);
	io_write8(a0 + 0x486u, 0x40u);
	io_write8(a0 + 0x118u, 1u);
	io_write8(a0 + 0x318u, 1u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_04210E(a0);
	return d4;
}

void func_0420CA(uint32_t a0)
{
	func_04210E(a0);
}

void func_0420CC(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, d0 = 0, ignored = 0, ignored_2 = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x7Au, 0xFFFEu);
	a6 = child_script_0420f4_ADDRESS;
	func_013D4C(a0, a6, &d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	if (d0 != 0u)
	{
		io_write16(*p_a2 + 0x50u, 0x100u);
		io_write16(*p_a2 + 0x54u, 0xA0u);
	}
	func_04210E(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_0420FC(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x78u) >= -0x200)
	{
		func_04210E(a0);
		return;
	}
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0xFE00u);
	func_04210E(a0);
}

void func_04210E(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x50u) <= -0x30)
		io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x40u, io_read16(a0 + 0x7Au) + io_read16(a0 + 0x78u));
	io_write16(a0 + 0x42u, io_read16(a0 + 0x7Eu) + io_read16(a0 + 0x7Cu));
}

void func_042134(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_042154(a0);
		break;
	case 4:
		func_042190(a0);
		break;
	case 8:
		func_0421A4(a0);
		break;
	case 12:
		func_0421B0(a0);
		break;
	case 16:
		func_0421EE(d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_042154(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	a6 = type_40_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x86u, 0x20u);
	io_write32(a0 + 0x4Cu, 0x440D6u);
	io_write16(a0 + 0x34u, 4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_042190(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x50u) < 0x160)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & ~2u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0421A4(uint32_t a0)
{
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x34u);
	io_write16(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_0421B0(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x30u);
	io_write32(a0 + 0x4Cu, 0x309CCu);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	unk_105801 = 0x20u;
	d7 = 3u;
	func_00B18C(d7, 0u);
	if ((int8_t)unk_10619D >= 0)
	{
		unk_10619D = 0x30u;
		unk_106184 = 1u;
	}
}

void func_0421EE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a5 = *p_a5;
	uint32_t carry = 0, extend = 0;
	uint32_t a5_2 = 0, d6_2 = 0, d7 = 0;

	if ((io_read8(a0 + 0x16u) & 4u) == 0u)
		return;
	d6_2 = 0u;
	d7 = 0xFFF6u;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6_2, &d7, &a5_2, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 0xCu && io_read8(a5_2 + 0x31u) == 1u)
		io_write8(a5_2 + 0x31u, io_read8(a5_2 + 0x31u) + 1u);
	io_write16(a0, 0u);
	io_write16(a0 + 2u, 0u);
	io_write16(a0 + 0x60u, 0u);
	io_write16(a0 + 6u, 0u);
	io_write16(a0 + 0x22u, 0u);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6_2 & 0xFFFFu);
	*p_a5 = a5_2;
}

uint32_t func_04222E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_042242(a0);
	case 4:
		func_042292();
		return d4;
	}
	unreachable();
}

uint32_t func_042242(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4412Au);
	a6 = type_41_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x86u, 0x80u);
	io_write8(a0 + 0x106u, 2u);
	io_write8(a0 + 0x18u, 2u);
	io_write16(a0 + 0x78u, 0xFE00u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_042292(void)
{
}

uint32_t func_042294(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 4:
		func_042292();
		return d4;
	case 0:
		return func_0422A8(a0);
	}
	unreachable();
}

uint32_t func_0422A8(uint32_t a0)
{
	io_write8(a0 + 0x13u, 1u);
	return func_042242(a0);
}

uint32_t func_0422B0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_0422CC(a0);
	case 4:
		func_0422FA(a0);
		return d4;
	case 8:
		func_042318(a0);
		return d4;
	case 12:
		func_042324(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_0422CC(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x441D2u);
	a6 = type_50_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0xFu, 8u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	return d4;
}

void func_0422FA(uint32_t a0)
{
	io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	if (io_read8(a0 + 0xFu) == 0x20u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write8(a0 + 0x30u, 0x28u);
	}
}

void func_042318(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}
