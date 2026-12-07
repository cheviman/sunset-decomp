/**
 *    Name:        game_20.c
 *    Description: the game's functions, part 20 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    07-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_042324(uint32_t a0)
{
	io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) - 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	if (io_read8(a0 + 0xFu) < 8u)
		io_write16(a0 + 2u, 0u);
}

uint32_t func_04233C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_04235C(a0);
		break;
	case 4:
		func_04237A();
		break;
	}
	func_042348(a0);
	return d4;
}

void func_042348(uint32_t a0)
{
	uint32_t a6 = 0;

	a6 = box_0144b6_ADDRESS;
	func_014452(a0, a6);
}

uint32_t func_04235C(uint32_t a0)
{
	io_write8(a0 + 6u, 0x80u);
	return func_042362(a0);
}

uint32_t func_042362(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x4423Eu);
	a6 = type_51_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_04237A();
	return d4;
}

void func_04237A(void)
{
}

uint32_t func_04238C(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_0423A2(a0);
		break;
	case 4:
		func_04237A();
		break;
	}
	func_042348(a0);
	return d4;
}

uint32_t func_0423A2(uint32_t a0)
{
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 6u, 4u);
	return func_042362(a0);
}

uint32_t func_0423B0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_0423C6(a0);
		break;
	case 4:
		func_0423E8();
		break;
	}
	func_042348(a0);
	return d4;
}

uint32_t func_0423C6(uint32_t a0)
{
	uint32_t d4 = 0;

	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 6u, 2u);
	io_write8(a0 + 0x86u, 2u);
	d4 = func_042362(a0);
	io_write8(a0 + 3u, 0x80u);
	io_write8(a0 + 0x83u, 0x80u);
	return d4;
}

void func_0423E8(void)
{
	uint8_t d7 = 0;

	if ((unk_104176 & 0x3Fu) != 0u)
		return;
	d7 = 0x55u;
	func_00B18C(d7, 0u);
}

void func_042400(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_04242C(a0);
		break;
	case 4:
		func_04247C(a0);
		break;
	case 8:
		func_0424BE(a0);
		break;
	case 12:
		func_0424E2(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 16:
		func_042564(a0);
		break;
	}
	a6 = box_0144be_ADDRESS;
	func_014452(a0, a6);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_04242C(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 0x20u);
	io_write32(a0 + 0x4Cu, 0x44348u);
	d7 = unk_105850;
	unk_105850++;
	io_write8(a0 + 0x30u, (uint8_t)d7);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + (int8_t)data_04246c[d7]);
	a6 = part_records_042474_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_04247C(uint32_t a0)
{
	if (io_read8(a0 + 0x30u) == 0u && unk_106032 >= 0x6D8u)
		unk_105851 = 1u;
	if (unk_105851 != 0u)
	{
		io_write8(a0 + 0x30u, data_0424b6[io_read8(a0 + 0x30u)]);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		return;
	}
}

void func_0424BE(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0xCFu);
		io_write8(a0 + 0x6Eu, 1u);
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_0424E2(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d0 = 0, d1 = 0;
	uint32_t a6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint16_t stack = 0;

	d0 = 0u;
	d1 = 0xFFE0u;
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	d6 = (d6 & ~0xFFFFu) | d0;
	r46 &= ~0xFFFFu;
	d7 = d1;
	func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 >= 8u)
		r41 = d1;
	else if ((uint8_t)r44 == 6u || (uint8_t)r44 == 3u)
	{
		stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
		d6 = (d6 & ~0xFFFFu) | d0;
		r46 &= ~0xFFFFu;
		d7 = (uint16_t)(d1 - 8u);
		func_047226(d3, a0, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 != 3u)
		{
			d5 = (d5 & ~0xFFFFu) | stack;
			r45 = (r45 & ~0xFFFFu) | (d5 & 0xFFFFu);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			io_write16(a0 + 0x7Cu, 0xFF00u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write8(a0 + 0x30u, 0x10u);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			a6 = child_script_04255c_ADDRESS;
			func_013D4C(a0, a6, &ignored, &d3, p_d4, &d5, &d6, &ignored_2, &ignored_3, p_a5, &extend);
			r41 = d1;
		}
		else
		{
			d5 = (d5 & ~0xFFFFu) | stack;
			r45 = d5 & 0xFFFFu;
			r41 = d1;
		}
	}
	else
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write16(a0 + 0x7Cu, 0xFF00u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write8(a0 + 0x30u, 0x10u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		a6 = child_script_04255c_ADDRESS;
		func_013D4C(a0, a6, &ignored, &d3, p_d4, &d5, &d6, &ignored_2, &ignored_3, p_a5, &extend);
		r41 = d1;
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_042564(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
		io_write16(a0 + 2u, 0u);
}

uint32_t func_042570(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_042590(a0);
		break;
	case 4:
		func_0425B6(a0);
		break;
	}
	a6 = box_0144b6_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_042590(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 0x40u);
	io_write32(a0 + 0x4Cu, 0x44394u);
	a6 = part_records_0425ae_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_0425B6(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
		io_write16(a0 + 2u, 0u);
}

uint32_t func_0425C4(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_042600(a0);
		break;
	case 4:
		func_042650(a0);
		break;
	case 8:
		func_042666(a0);
		break;
	case 12:
		func_042692(a0);
		break;
	case 16:
		func_04269E(a0);
		break;
	}
	io_write8(a0 + 0x35u, 0u);
	io_write16(a0 + 0x40u, io_read16(a0 + 0x78u));
	io_write16(a0 + 0x42u, io_read16(a0 + 0x7Cu));
	a6 = box_0144c6_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_042600(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x44470u);
	a6 = part_records_042618_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_042650(uint32_t a0)
{
	if (unk_106032 >= 0x9C0u)
	{
		unk_105852 = a0;
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_042666(uint32_t a0)
{
	if (io_read8(a0 + 0x35u) == unk_1041A1)
	{
		unk_105856 = 1u;
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
		io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write16(a0 + 0x7Cu, 0xFF80u);
	}
}

void func_042692(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0x80u);
}

void func_04269E(uint32_t a0)
{
	uint8_t d7 = 0;

	if ((unk_104176 & 0x3Fu) == 0u)
	{
		d7 = 0x56u;
		func_00B18C(d7, 0u);
	}
	if (unk_106032 >= 0x1000u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
}

uint32_t func_0426C8(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		d4 = func_042708(a0);
		break;
	case 4:
		func_04272C(a0);
		break;
	case 8:
		func_04273E(a0);
		break;
	case 12:
		func_042750(a0);
		break;
	case 16:
		func_04276C(a0);
		break;
	case 20:
		func_042778(a0);
		break;
	}
	io_write8(a0 + 0x35u, 0u);
	io_write16(a0 + 0x40u, io_read16(a0 + 0x78u));
	io_write16(a0 + 0x42u, io_read16(a0 + 0x7Cu));
	a6 = box_0144c6_ADDRESS;
	func_014452(a0, a6);
	return d4;
}

uint32_t func_042708(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write32(a0 + 0x4Cu, 0x44470u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 0x30u, 3u);
	a6 = part_records_042618_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_04272C(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		io_write16(a0 + 0x7Cu, 0xFF00u);
	}
}

void func_04273E(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x30u, 2u);
	io_write16(a0 + 0x78u, 0x100u);
}

void func_042750(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read32(a0 + 0x54u) <= 0xB00000u)
	{
		t1 = io_read8(a0 + 0x30u);
		io_write8(a0 + 0x30u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
			io_write16(a0 + 0x7Cu, 0xFF80u);
		}
	}
}

void func_04276C(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0x80u);
}

void func_042778(uint32_t a0)
{
	if (unk_106032 >= 0x1000u)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
}

void func_04278C(uint16_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_0427B2(a0);
		break;
	case 4:
		func_042806();
		break;
	case 8:
		func_042808(a0);
		break;
	case 12:
		func_04283C(a0);
		break;
	case 16:
		func_04284E(a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	io_write16(a0 + 0x42u, 0u);
	io_write16(a0 + 0x40u, 0u);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

uint32_t func_0427B2(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x86u, 0x20u);
	io_write8(a0 + 0x106u, 0x20u);
	io_write8(a0 + 0x26u, 0xA0u);
	io_write8(a0 + 0xA6u, 0xA0u);
	io_write8(a0 + 0x126u, 0xA0u);
	io_write32(a0 + 0x4Cu, 0x445CEu);
	a6 = part_records_0427ee_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_042806(void)
{
}

void func_042808(uint32_t a0)
{
	if (io_read32(a0 + 0x40u) == 0u)
	{
		func_042810(a0);
		return;
	}
}

void func_042810(uint32_t a0)
{
	io_write8(a0 + 0x34u, 0u);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) | 0x30u);
	io_write8(a0 + 0x26u, 0xA0u);
	io_write8(a0 + 0xA6u, 0xA0u);
	io_write8(a0 + 0x126u, 0xA0u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, 1u);
}

void func_04283C(uint32_t a0)
{
	if (io_read32(a0 + 0x40u) == 0u)
	{
		func_042810(a0);
		return;
	}
	io_write8(a0 + 0x32u, 4u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_04284E(uint32_t a0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint8_t t1 = 0;

	if (io_read32(a0 + 0x40u) == 0u)
		func_042810(a0);
	else if (io_read8(a0 + 0x32u) == 0u)
	{
		a6 = child_script_table_0428a8[(uint8_t)(io_read8(a0 + 0x26u) + 8u) >> 4];
		func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
		if ((r40 & 0xFFu) != 0u)
		{
			io_write8(r50 + 0x61u, io_read8(a0 + 0x34u) & 0xFu);
			io_write8(r50 + 0x26u, io_read8(a0 + 0x26u));
			io_write8(a0 + 0x31u, 2u);
			io_write8(a0 + 0x13u, 1u);
			io_write8(a0 + 0x16u, 0u);
		}
	}
	else
	{
		t1 = io_read8(a0 + 0x32u);
		io_write8(a0 + 0x32u, t1 - 1u);
		if (t1 == 1u)
		{
			a6 = child_script_table_0428a8[(uint8_t)(io_read8(a0 + 0x26u) + 8u) >> 4];
			func_013D4C(a0, a6, &ignored, &d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_3, p_a5, &extend);
			if ((r40 & 0xFFu) != 0u)
			{
				io_write8(r50 + 0x61u, io_read8(a0 + 0x34u) & 0xFu);
				io_write8(r50 + 0x26u, io_read8(a0 + 0x26u));
				io_write8(a0 + 0x31u, 2u);
				io_write8(a0 + 0x13u, 1u);
				io_write8(a0 + 0x16u, 0u);
			}
		}
	}
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_042968(uint16_t d7, uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_042972, 0x4u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_042984_ADDRESS:
		*p_d4 = func_042984(a0);
		return;
	case func_0429B4_ADDRESS:
		func_0429B4(a0, p_d5, p_d6);
		return;
	case func_0429E4_ADDRESS:
		func_0429E4(a0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5);
		return;
	case func_042A5C_ADDRESS:
		func_042A5C(a0);
		return;
	}
}

uint32_t func_042984(uint32_t a0)
{
	uint8_t d0 = 0;
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 0x40u);
	io_write32(a0 + 0x4Cu, 0x454EAu);
	d0 = io_read8(a0 + 0x61u);
	a6 = type_60_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 0x61u, io_read8(a0 + 0x61u) | d0);
	return d4;
}

void func_0429B4(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint8_t d4 = 0, d7_2 = 0;
	uint16_t d5_2 = 0;
	uint32_t d7 = 0, ignored = 0;

	if (io_read8(a0 + 0x13u) == 0u)
		return;
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	d4 = io_read8(a0 + 0x26u);
	d5_2 = 0x400u;
	io_write16(a0 + 0x76u, 0x400u);
	func_014912(d4, d5_2, p_d6, &d7, &ignored);
	r46 = *p_d6 & ~0xFF00u;
	io_write16(a0 + 0x78u, (*p_d6 & ~0xFFu) | (r46 & 0xFFu));
	io_write16(a0 + 0x7Cu, d7);
	d7_2 = 0xAu;
	r45 = 0u;
	func_00B18C(d7_2, ignored);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5_2;
}

void func_0429E4(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0;
	uint8_t d0 = 0;
	uint16_t d7 = 0;

	if (io_read8(a0 + 0x13u) != 1u)
		return;
	if (io_read8(a0 + 0x33u) == 0xFFu)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	d0 = 0u;
	*p_d6 = 0u;
	r46 = 0u;
	d7 = 0u;
	func_05A04A(d0, d7, a0, p_d2, p_d3, p_d4, p_d5, p_d6, p_a5, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_d3 != 4u)
	{
		if ((uint8_t)*p_d3 == 3u)
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
			io_write8(a0 + 0x13u, 5u);
			io_write8(a0 + 0x16u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_042A5C(uint32_t a0)
{
	io_write16(a0 + 2u, 0u);
}

uint32_t func_042A62(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_042A76(a0);
	case 4:
		func_042A9C(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_042A76(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 4u);
	io_write32(a0 + 0x4Cu, 0x44812u);
	a6 = part_records_042a94_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_042A9C(uint32_t a0)
{
	if (unk_104317 != 0u)
		io_write16(a0 + 2u, 0u);
}

void func_042AAA(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t a6 = 0;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		*p_d4 = func_042ACA(a0);
		break;
	case 4:
		func_042B36(a0, &d5, p_d6);
		break;
	}
	a6 = box_0144ce_ADDRESS;
	func_014452(a0, a6);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

uint32_t func_042ACA(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 6u, 0x10u);
	io_write8(a0 + 0x86u, 0x10u);
	io_write8(a0 + 0x106u, 0x10u);
	io_write8(a0 + 0x186u, 0x10u);
	io_write8(a0 + 0x206u, 0x10u);
	io_write8(a0 + 0x286u, 0x10u);
	io_write32(a0 + 0x4Cu, 0x4483Eu);
	a6 = part_records_042b06_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_042B36(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t d6 = *p_d6;
	uint8_t d4 = 0;
	uint16_t d4_2 = 0, d5_2 = 0;
	uint32_t d7 = 0, ignored = 0;
	uint8_t t1 = 0;

	io_write16(a0 + 0x264u, 0x38u);
	io_write16(a0 + 0x266u, 8u);
	io_write16(a0 + 0x2E4u, 0x38u);
	io_write16(a0 + 0x2E6u, 8u);
	io_write16(a0 + 0x240u, io_read16(a0 + 0x258u));
	io_write16(a0 + 0x242u, io_read16(a0 + 0x25Au));
	io_write16(a0 + 0x2C0u, io_read16(a0 + 0x2D8u));
	io_write16(a0 + 0x2C2u, io_read16(a0 + 0x2DAu));
	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 > 1u)
		return;
	io_write8(a0 + 0x26u, io_read8(a0 + 0x26u) + 1u);
	if ((io_read8(a0 + 0x26u) & 3u) == 0u)
	{
		d4 = io_read8(a0 + 0x26u);
		d5_2 = 0x3800u;
		func_014912(d4, d5_2, &d6, &d7, &ignored);
		d6 = (int32_t)d6 >> 8;
		r46 = d6;
		d7 = (int32_t)d7 >> 8;
		d4_2 = (uint16_t)d6;
		d5 = (uint16_t)d7;
		d7 = (uint16_t)(d7 - 0x10u);
		io_write16(a0 + 0x268u, d6);
		io_write16(a0 + 0x26Au, d7);
		d7 = (uint16_t)(d7 + 8u);
		io_write16(a0 + 0x258u, d6);
		io_write16(a0 + 0x25Au, d7);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - io_read16(a0 + 0x240u));
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 << 8);
		r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
		io_write16(a0 + 0x240u, d6);
		io_write16(a0 + 0x242u, (d7 - io_read16(a0 + 0x242u)) << 8);
		d4_2 = (uint16_t)(0u - d4_2);
		d5 = (uint16_t)(0u - d5 - 0x10u);
		io_write16(a0 + 0x2E8u, d4_2);
		io_write16(a0 + 0x2EAu, d5);
		d5 += 8u;
		io_write16(a0 + 0x2D8u, d4_2);
		io_write16(a0 + 0x2DAu, d5);
		d4_2 = (uint16_t)((uint32_t)(d4_2 - io_read16(a0 + 0x2C0u)) << 8);
		r44 = d4_2;
		io_write16(a0 + 0x2C0u, d4_2);
		d5 = (uint16_t)((uint32_t)(d5 - io_read16(a0 + 0x2C2u)) << 8);
		r45 = d5;
		io_write16(a0 + 0x2C2u, d5);
		func_013638(a0);
	}
	io_write8(a0 + 0x30u, 2u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d6 = d6;
}

void func_0449EC(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0449f6, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_044A08_ADDRESS:
		func_044A08(a0);
		return;
	case func_044A34_ADDRESS:
		func_044A34(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_a5);
		return;
	case func_044AA2_ADDRESS:
		func_044AA2(a0);
		return;
	case func_044AB2_ADDRESS:
		func_044AB2();
		return;
	}
}

void func_044A08(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x44DF0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 2u, start_values_044a2e);
	io_write16(a0 + 0x60u, rom_044A30);
	io_write8(a0 + 0x6Eu, rom_044A32);
}

void func_044A34(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	if (io_read8(a0 + 0x13u) != 1u)
		return;
	*p_d0 = 0u;
	r40 = 0u;
	d6 = 0u;
	d7 = 0u;
	func_0125E8((uint16_t)d6, d7, a0, p_d3, p_d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
	if (carry && (uint8_t)*p_d3 != 0xBu && (uint8_t)*p_d3 != 0xFu)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	func_05A04A((uint8_t)*p_d0, d7, a0, p_d2, p_d3, p_d4, p_d5, &d6, p_a5, &carry);
	if (carry == 0u)
	{
		return;
	}
	if ((uint8_t)*p_d3 == 4u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	if ((uint8_t)*p_d3 == 3u)
	{
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
}

void func_044AA2(uint32_t a0)
{
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
}

void func_044AB2(void)
{
}

void func_044AB4(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044abe, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_044A34_ADDRESS:
		func_044A34(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_a5);
		return;
	case func_044AA2_ADDRESS:
		func_044AA2(a0);
		return;
	case func_044AB2_ADDRESS:
		func_044AB2();
		return;
	case func_044AD0_ADDRESS:
		func_044AD0(a0);
		return;
	}
}

void func_044AD0(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x44DF0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 2u, data_044af6);
	io_write16(a0 + 0x60u, rom_044AF8);
	io_write8(a0 + 0x6Eu, rom_044AFA);
}

void func_044AFC(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044b06, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_044AA2_ADDRESS:
		func_044AA2(a0);
		return;
	case func_044AB2_ADDRESS:
		func_044AB2();
		return;
	case func_044B18_ADDRESS:
		func_044B18(a0);
		return;
	case func_044B2A_ADDRESS:
		func_044B2A(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_a5);
		return;
	}
}

void func_044B18(uint32_t a0)
{
	io_write32(a0 + 0x4Cu, 0x44DF0u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 2u, start_values_044a2e);
	io_write16(a0 + 0x60u, rom_044A30);
	io_write8(a0 + 0x6Eu, rom_044A32);
}

void func_044B2A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d6 = 0;

	if (io_read8(a0 + 0x13u) == 1u)
	{
		*p_d0 = 0u;
		r40 = 0u;
		d6 = 0u;
		d7 = 0u;
		func_0125E8((uint16_t)d6, d7, a0, p_d3, p_d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
		if (carry && (uint8_t)*p_d3 != 0xBu)
		{
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
			io_write8(a0 + 0x13u, 2u);
			io_write8(a0 + 0x16u, 0u);
			return;
		}
		func_05A04A((uint8_t)*p_d0, d7, a0, p_d2, p_d3, p_d4, p_d5, &d6, p_a5, &carry);
		if (carry)
		{
			if ((uint8_t)*p_d3 == 4u)
			{
				io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
				io_write8(a0 + 0x13u, 3u);
				io_write8(a0 + 0x16u, 0u);
			}
			else if ((uint8_t)*p_d3 != 3u)
			{
				io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
				io_write8(a0 + 0x13u, 2u);
				io_write8(a0 + 0x16u, 0u);
				return;
			}
		}
	}
}

void func_044B6A(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044b74, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_044AA2_ADDRESS:
		func_044AA2(a0);
		return;
	case func_044AB2_ADDRESS:
		func_044AB2();
		return;
	case func_044B86_ADDRESS:
		func_044B86(a0);
		return;
	case func_044BC0_ADDRESS:
		func_044BC0(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_a5);
		return;
	}
}

void func_044B86(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write32(a0 + 0x4Cu, 0x45518u);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x30u, 0x1Au);
	io_write16(a0 + 2u, start_values_044a2e);
	io_write16(a0 + 0x60u, rom_044A30);
	io_write8(a0 + 0x6Eu, rom_044A32);
	d7 = 0x51u;
	func_00B18C(d7, 0u);
}

void func_044BC0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t d6 = 0, d7_2 = 0;

	if (io_read8(a0 + 0x13u) != 1u)
		return;
	d7 = io_read8(a0 + 0x26u);
	if (d7 <= 0x47u || d7 >= 0xB8u || io_read16(a0 + 0x54u) >= 0x80u)
	{
		*p_d5 = func_044C82(*p_d5, a0);
		return;
	}
	*p_d0 = 0u;
	r40 = 0u;
	d6 = io_read16(a0 + 0x68u);
	r46 = d6;
	d7_2 = io_read16(a0 + 0x6Au);
	d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
	func_0125E8((uint16_t)d6, (uint16_t)d7_2, a0, p_d3, p_d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_d3 == 0xAu || (uint8_t)*p_d3 == 3u)
	{
		func_05A02E(*p_d0, a0, p_d2, p_d3, p_d4, p_d5, &d6, &d7_2, p_a5, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_d5 = func_044C82(*p_d5, a0);
			return;
		}
		if ((uint8_t)*p_d3 != 4u)
		{
			if ((uint8_t)*p_d3 == 3u)
			{
				io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au));
				io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
				io_write8(a0 + 0x13u, 5u);
				io_write8(a0 + 0x16u, 0u);
				return;
			}
			io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au));
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
			io_write8(a0 + 0x13u, 2u);
			io_write8(a0 + 0x16u, 0u);
			return;
		}
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au));
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au));
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
}

uint32_t func_044C82(uint32_t d5, uint32_t a0)
{
	uint8_t d4 = 0, d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x30u);
	io_write8(a0 + 0x30u, t1 - 1u);
	if (t1 == 1u)
	{
		d4 = io_read8(a0 + 0x26u);
		r44 = (r44 & ~0xFFu) | d4;
		if (d4 == 0x80u)
			return d5;
		d7 = 1u;
		if ((int8_t)d4 < 0)
			d7 = (uint8_t)(0u - d7);
		d4 += d7;
		if (((d4 + 8u) & 0xF0u) != ((io_read8(a0 + 0x26u) + 8u) & 0xF0u))
			io_write8(a0 + 0x16u, 0u);
		io_write8(a0 + 0x26u, d4);
		func_0148FA(a0, &d5, &ignored);
		io_write8(a0 + 0x30u, 2u);
		if (io_read8(a0 + 0x20u) == 4u)
			io_write8(a0 + 0x30u, 1u);
	}
	return d5;
}

void func_044CD6(uint16_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_044ce0, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_044AA2_ADDRESS:
		func_044AA2(a0);
		return;
	case func_044AB2_ADDRESS:
		func_044AB2();
		return;
	case func_044CF2_ADDRESS:
		func_044CF2(a0);
		return;
	case func_044D40_ADDRESS:
		func_044D40(a0, p_d0, p_d2, p_d3, p_d4, p_d5, p_a5);
		return;
	}
}

void func_044CF2(uint32_t a0)
{
	uint8_t d7 = 0;

	io_write32(a0 + 0x4Cu, 0x4553Cu);
	io_write8(a0 + 0x13u, 1u);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write8(a0 + 0x30u, 0x1Au);
	if (io_read8(a0 + 0x20u) == 4u)
		io_write8(a0 + 0x30u, 1u);
	io_write16(a0 + 2u, data_044d3a);
	io_write16(a0 + 0x60u, rom_044D3C);
	io_write8(a0 + 0x6Eu, rom_044D3E);
	d7 = 0x51u;
	func_00B18C(d7, 0u);
}

void func_044D40(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a5)
{
	uint32_t zero = 0, negative = 0, overflow = 0, carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint16_t d7_3 = 0;
	uint32_t a6 = 0, d6 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x13u) != 1u)
		return;
	d7 = io_read8(a0 + 0x26u);
	if (d7 <= 0x47u || d7 >= 0xB8u || io_read16(a0 + 0x54u) >= 0x80u)
	{
		*p_d5 = func_044C82(*p_d5, a0);
		return;
	}
	*p_d0 = 0u;
	r40 = 0u;
	d6 = io_read16(a0 + 0x68u);
	r46 = (r46 & ~0xFFFFu) | d6;
	d7_2 = io_read16(a0 + 0x6Au);
	d6 = (d6 & ~0xFFu) | (r46 & 0xFFu);
	func_0125E8((uint16_t)d6, (uint16_t)d7_2, a0, p_d3, p_d5, p_a5, &zero, &negative, &overflow, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_d3 == 0xAu || (uint8_t)*p_d3 == 3u)
	{
		func_05A02E(*p_d0, a0, p_d2, p_d3, p_d4, p_d5, &d6, &d7_2, p_a5, &zero, &negative, &overflow, &carry, &extend);
		if (carry == 0u)
		{
			*p_d5 = func_044C82(*p_d5, a0);
			return;
		}
		if ((uint8_t)*p_d3 == 4u)
		{
			io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + io_read16(a0 + 0x68u));
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + io_read16(a0 + 0x6Au));
			io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
			io_write8(a0 + 0x13u, 3u);
			io_write8(a0 + 0x16u, 0u);
			return;
		}
		d6 = io_read16(a0 + 0x68u);
		io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d6);
		d7_3 = io_read16(a0 + 0x6Au);
		t1 = io_read16(a0 + 0x54u);
		carry = (uint16_t)(t1 + d7_3) < t1;
		extend = carry;
		io_write16(a0 + 0x54u, t1 + d7_3);
		io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		a6 = child_script_044de4_ADDRESS;
		func_013D4C(a0, a6, p_d0, p_d3, p_d4, p_d5, &d6, &ignored, &ignored_2, p_a5, &extend);
		return;
	}
	d6 = io_read16(a0 + 0x68u);
	io_write16(a0 + 0x50u, io_read16(a0 + 0x50u) + d6);
	d7_3 = io_read16(a0 + 0x6Au);
	t1 = io_read16(a0 + 0x54u);
	carry = (uint16_t)(t1 + d7_3) < t1;
	extend = carry;
	io_write16(a0 + 0x54u, t1 + d7_3);
	io_write8(a0 + 0x60u, io_read8(a0 + 0x60u) & 0x7Fu);
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
	a6 = child_script_044de4_ADDRESS;
	func_013D4C(a0, a6, p_d0, p_d3, p_d4, p_d5, &d6, &ignored, &ignored_2, p_a5, &extend);
}

void unreached_0456f0(uint32_t a0)
{
	mem_write8(a0 + 0x71u, mem_read8(a0 + 0x71u) + 1u);
}

void func_0456F6(uint32_t a0)
{
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + mem_read16(r50));
	io_write8(a0 + 0x70u, 0u);
	r50 += 2u;
}

uint32_t func_045702(uint32_t a0)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t r46_2 = 0, a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	io_write8(a0 + 0x2Bu, mem_read8(r50));
	d0 = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	r50 = a2 + 1u;
	io_write8(a0 + 0x13u, mem_read8(a2));
	r46_2 = 0u;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r41 = d1;
	r46 = count & 0xFFu;
	return count;
}

uint32_t func_045736(uint32_t a0)
{
	uint8_t d0 = 0, d1 = 0;
	uint32_t r46_2 = 0, a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 0x2Bu, mem_read8(r50));
	a2 = r50 + 2u;
	d1 = mem_read8(a2);
	a2++;
	io_write8(a0 + 0x2Au, mem_read8(a2));
	a2++;
	r50 = a2 + 2u;
	io_write16(a0 + 0x76u, mem_read16(a2));
	d0 = 0xC0u;
	if (io_read16(a0 + 0x50u) < 0x100u)
		d0 = 0x40u;
	r46_2 = 0u;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	unk_105804 |= 1u;
	r41 = d1;
	r46 = count & 0xFFu;
	return count;
}

void func_045786(uint32_t d7, uint32_t a0, uint32_t *p_d3, uint32_t *p_count)
{
	uint8_t d0 = 0, d1 = 0;
	uint16_t d2 = 0, d3 = 0, d4 = 0;
	uint32_t r46_2 = 0, a2 = 0, a4 = 0, count = 0;
	uint16_t t1 = 0;

	a2 = r50 + 1u;
	io_write8(a0 + 0x2Bu, mem_read8(r50));
	d0 = mem_read8(a2);
	a2++;
	d1 = mem_read8(a2);
	a2++;
	io_write8(a0 + 0x2Au, mem_read8(a2));
	a2++;
	d2 = mem_read16(a2);
	a2 += 2u;
	d3 = mem_read16(a2);
	a2 += 2u;
	r50 = a2 + 2u;
	d4 = mem_read16(a2);
	d7 = func_014526(d7);
	d7 = (uint32_t)(uint16_t)d7 * d4;
	d3 += (d7 << 16) | (d7 >> 16);
	if (io_read16(a0 + 0x50u) < 0x100u)
		d3 = (uint16_t)(0u - d3);
	d2 -= d3;
	io_write16(a0 + 0x76u, d2);
	r46_2 = 0u;
	count = io_read8(a0 + 0x21u);
	count = (uint16_t)(count - 1u);
	a4 = a0;
	do
	{
		io_write8(a4 + 0x26u, d0);
		io_write8(a4 + 0x27u, d0);
		io_write8(a4 + 0x28u, d0);
		io_write8(a4 + 6u, d1);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	unk_105804 |= 1u;
	r41 = d1;
	r42 = d2;
	r43 = d3 & 0xFF00u;
	r44 = d4;
	r46 = count & 0xFFu;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | d3;
	*p_count = count;
}

uint32_t func_0457E4(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;

	d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	if ((uint16_t)d6 < mem_read16(r50 + 2u) && mem_read16(r50) <= (uint16_t)d6)
	{
		d7 = io_read16(a0 + 0x54u);
		if (d7 < mem_read16(r50 + 6u) && mem_read16(r50 + 4u) <= d7)
			io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	}
	r46 = d6 & 0xFFu;
	return d6;
}

uint32_t func_045808(uint32_t d6, uint32_t a0)
{
	uint16_t d7 = 0;

	d6 = (d6 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	if ((uint16_t)d6 < mem_read16(r50 + 2u) && mem_read16(r50) <= (uint16_t)d6)
	{
		d7 = io_read16(a0 + 0x54u);
		if (d7 < mem_read16(r50 + 6u) && mem_read16(r50 + 4u) <= d7)
			io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	}
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r46 = d6 & 0xFFu;
	return d6;
}

void func_045830(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t a4 = 0, d7 = 0;

	d7 = mem_read16(r50);
	a4 = a0 + (int16_t)d7;
	r50 += 2u;
	func_0145F6(a0, a4, p_d0, p_d3, p_d4, &d5, &d6, &d7);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_045842(uint32_t a0)
{
	uint32_t a4 = 0;

	a4 = a0 + (int16_t)mem_read16(r50);
	r50 += 2u;
	if (io_read8(a4 + 0x12u) != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_045858(uint32_t a0, uint32_t *p_d5, uint32_t *p_count)
{
	uint32_t d5 = *p_d5;
	uint16_t count = (uint16_t)*p_count;
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a2 = 0, a4 = 0, a6 = 0, ignored = 0, ignored_2 = 0;
	uint16_t t1 = 0;

	a2 = r50 + 2u;
	a4 = a0 + (int16_t)mem_read16(r50);
	func_014696(a4, &ignored, &a6, &zero);
	if (zero == 0u)
	{
		func_01477E(a0, a4, a6, &d5, &ignored_2, &ignored);
		count = (uint16_t)(mem_read16(a2) - 1u);
		a6 = a4;
		d7 = io_read8(a4 + 0x28u);
		a2 += 2u;
		do
		{
			io_write8(a6 + 0x28u, d7);
			io_write8(a6 + 0x26u, d7);
			a6 += 0x80u;
			t1 = count - 1u;
			count = t1;
			r46 = count;
		} while (t1 != 0xFFFFu);
	}
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r50 = a2;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_count = (*p_count & 0xFFFF0000u) | count;
}

void func_04588C(uint32_t a0)
{
	uint16_t count = 0;
	uint32_t a4 = 0;
	uint16_t t1 = 0;

	count = (uint16_t)(io_read8(a0 + 0x21u) - 1u);
	a4 = a0;
	do
	{
		io_write8(a4 + 0x16u, io_read8(a4 + 0x16u) & ~4u);
		t1 = count - 1u;
		count = t1;
		a4 += 0x80u;
	} while (t1 != 0xFFFFu);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0458AA(uint32_t a0)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x16u + (int16_t)d7) & 4u) != 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0458BA(uint32_t a0)
{
	io_write8(a0 + 0x13u, (uint8_t)mem_read16(r50));
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
}

void func_0458CC(uint32_t a0)
{
	uint32_t t1 = 0;

	t1 = a0 + 0x39u + (int16_t)mem_read16(r50);
	io_write8(t1, io_read8(t1) | 0x10u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	r50 += 2u;
}

void func_0458DA(uint32_t a0)
{
	uint16_t d7 = 0;
	uint32_t t1 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x39u + (int16_t)d7) & 2u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		t1 = a0 + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & ~3u);
		unk_105804 |= 1u;
	}
	else if ((io_read8(a0 + 0x39u + (int16_t)d7) & 1u) != 0u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		t1 = a0 + 0x39u + (int16_t)d7;
		io_write8(t1, io_read8(t1) & ~3u);
		unk_105804 |= 1u;
		return;
	}
}

void func_045904(uint32_t a0)
{
	uint16_t d7 = 0;

	d7 = mem_read16(r50);
	r50 += 2u;
	if ((io_read8(a0 + 0x39u + (int16_t)d7) & 0x10u) == 0u)
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	unk_105804 |= 1u;
}

void func_045920(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;
	uint16_t d6 = (uint16_t)*p_d6;
	uint32_t a2 = 0, d7 = 0;
	uint16_t t1 = 0;

	if (io_read8(a0 + 0x73u) == 0u)
	{
		a2 = r50 + 2u;
		d6 = mem_read16(r50);
		r46 = d6;
		r50 = a2 + 2u;
		d7 = mem_read16(a2);
		d6 = (uint16_t)((d6 & ~0xFFu) | (r46 & 0xFFu));
		func_045946(d6, &d5, &d7);
		io_write16(a0 + 0x74u, d7);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
	t1 = io_read16(a0 + 0x74u);
	io_write16(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write8(a0 + 0x73u, 0u);
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_045946(uint16_t d6, uint32_t *p_d5, uint32_t *p_d7)
{
	uint32_t d7 = *p_d7;
	uint16_t d5 = 0;

	d7 = (uint16_t)(d7 - d6);
	d5 = (uint16_t)d7;
	d7 = func_014526(d7);
	d7 = (uint32_t)(uint16_t)d7 * d5;
	d7 = (d7 << 16) | (d7 >> 16);
	d7 = (d7 & ~0xFFFFu) | (uint16_t)(d7 + d6);
	r45 = d5 & 0xFFu;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_d7 = d7;
}

void func_045958(uint32_t a0)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x73u) == 0u)
	{
		io_write8(a0 + 0x72u, mem_read8(mem_read32(r50) + (uint16_t)((uint32_t)unk_104310 << 1)));
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		r50 += 4u;
	}
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		io_write16(a0 + 0x72u, 0u);
	}
}

void unreached_045984(uint32_t a0, uint32_t a2)
{
	uint16_t d7 = 0;

	mem_write8(a0 + 6u, (uint8_t)mem_read16(a2));
	d7 = 6u;
	func_01472C(d7, a0);
	mem_write8(a0 + 0x71u, mem_read8(a0 + 0x71u) + 1u);
}

void func_04599A(uint32_t a0, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = 0;

	io_write16(a0 + 0x76u, mem_read16(r50));
	r50 += 2u;
	func_0148FA(a0, &d5, p_d6);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0459AA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d2 = 0;

	d0 = (d0 & ~0xFFFFu) | box_0459d6;
	r40 = (r40 & ~0xFFFFu) | (d0 & 0xFFFFu);
	r41 = (r41 & ~0xFFFFu) | rom_0459D8;
	d2 = rom_0459DA;
	r42 = (r42 & ~0xFFFFu) | d2;
	d3 = (d3 & ~0xFFFFu) | rom_0459DC;
	r43 = (r43 & ~0xFFFFu) | (d3 & 0xFFFFu);
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		r42 = (r42 & ~0xFFFFu) | (uint16_t)(0u - d2);
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
	case 11:
	case 12:
	case 13:
		func_045A8E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 1:
		func_045CB8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 2:
		func_045E40((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 3:
		func_045FE6((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 4:
		func_0460E0((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 5:
		func_0461D8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 6:
		func_0464BE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 7:
		func_0466A6((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 8:
		func_0467A8((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 9:
		func_046ABA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 10:
		func_04727E(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 14:
		func_046C4E((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 15:
		func_046D1A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 16:
		func_046DDA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 17:
		func_046FBE((uint16_t)d0, a0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 18:
		func_0482EA(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 19:
		func_046F78((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 20:
		func_047478(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 21:
		func_0476E8(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 22:
		func_046400((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 23:
		func_046A0A((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 24:
	case 25:
	case 26:
		func_0477AE(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 27:
	case 29:
		func_047A9E(a0, &d0, &d3, p_d4, p_d5, p_d6);
		break;
	case 28:
		func_047D60(a0, &d0, &d3, p_d4, p_d5, p_d6);
		break;
	case 30:
	case 31:
		func_047F02((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 32:
	case 33:
		func_0485BE((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 34:
		func_0489BA((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 35:
		func_048ABA((uint8_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 36:
	case 37:
		func_048B30((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 38:
		func_0484D0((uint16_t)d0, d3, a0, p_d4, p_d5, p_d6, p_a5);
		break;
	case 39:
		func_047DCA(a0, &d0, &d3, p_d4, p_d5, p_d6);
		break;
	case 40:
		*p_d6 = func_048D30(*p_d6, a0);
		break;
	case 41:
		func_048E4A(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	case 42:
		func_048F8E(a0, p_d5, p_d6);
		break;
	case 43:
		func_048086(a0, &d0, &d3, p_d4, p_d5, p_d6, p_a5);
		break;
	}
	*p_d0 = d0;
	*p_d3 = d3;
}

void func_045A8E(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t d7 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller == 0u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_0470E4(d0, d1, d3, a0, &d4, p_d5, &d6, &d7, p_a5);
		if (io_read8(a0 + 0x73u) != 0u)
		{
			d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = 0x25u;
			func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = LINKED(r44, d4 & 0xFFFFu);
			if (carry == 0u || (uint8_t)r44 != 5u)
			{
				d6 = (uint16_t)r42;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
				func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = LINKED(r44, d4 & 0xFFFFu);
				if (carry == 0u)
					func_045B6A(a0);
				else if ((uint8_t)r44 != 3u)
				{
					d6 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					r46 = (r46 & ~0xFFFFu) | d6;
					d7 = (uint16_t)r41;
					func_047226(d3, a0, 0u, &d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
					r44 = LINKED(r44, d4 & 0xFFFFu);
					if (carry == 0u)
						func_045B56(a0);
					else
					{
						switch ((uint32_t)(int8_t)r44)
						{
						case 5:
							func_045B56(a0);
							break;
						case 3:
							d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
							d1 = (uint16_t)(r41 & 0xFFFFu);
							d2 = (uint16_t)(r42 & 0xFFFFu);
							d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
							func_045B7E(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
							break;
						case 1:
							func_045C1C(a0);
							break;
						case 2:
							func_045C4A(a0);
							break;
						case 4:
							func_045C52(a0);
							break;
						case 6:
							func_045C7A();
							break;
						case 0:
						case 7:
						case 9:
						case 10:
						case 11:
						case 12:
						case 13:
						case 14:
							func_045C7C(a0);
							break;
						case 8:
							func_045C90(a0);
							break;
						case 15:
							func_045CA4(a0);
							break;
						}
					}
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
					d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
					d1 = (uint16_t)(r41 & 0xFFFFu);
					d2 = (uint16_t)(r42 & 0xFFFFu);
					d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
					func_045B7E(d0, d1, d2, d3, a0, &d4, p_d5, &d6, p_a5);
				}
			}
			else
			{
				io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
				func_045C66(a0);
			}
		}
		else
		{
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			io_write8(a0 + 0x13u, 0u);
			io_write8(a0 + 0x16u, 0u);
			d7 = func_014526(d7);
			io_write8(a0 + 0x72u, ((uint8_t)d7 >> 4) + 1u);
		}
	}
	*p_d4 = d4;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_045B56(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 7u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045B6A(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 6u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045B7E(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	r46 = (r46 & ~0xFFFFu) | d6;
	d7 = (uint16_t)(d3 + 0x48u);
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u || (uint8_t)r44 != 3u)
	{
		io_write8(a0 + 0x2Au, 5u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
	}
	else
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = d1;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
			func_045B56(a0);
		else if ((r44 & 0x200u) != 0u)
		{
			io_write8(a0 + 0x2Au, 8u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else if ((r44 & 0x400u) != 0u)
		{
			io_write8(a0 + 0x2Au, 9u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
		else
		{
			d7_2 = (uint8_t)(0u - io_read8(a0 + 0x26u));
			io_write8(a0 + 0x26u, d7_2);
			io_write8(a0 + 0xA6u, d7_2);
			io_write8(a0 + 0x126u, d7_2);
			io_write8(a0 + 0x2Au, 1u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_045C1A(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) == 0u)
	{
		if ((d4 & 0x400u) != 0u)
		{
			io_write8(a0 + 0x2Au, 9u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x2Au, 5u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 8u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C1C(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C4A(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
	{
		io_write8(a0 + 0x2Au, 3u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C52(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C66(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x11u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C7A(void)
{
}

void func_045C7C(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 1u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045C90(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x26u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045CA4(uint32_t a0)
{
	io_write8(a0 + 0x2Au, 0x12u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

void func_045CB8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		func_045B6A(a0);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_045B56(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_045B6A(a0);
		return;
	case 12:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_045C1A((uint16_t)*p_d4, a0);
		return;
	case 4:
		func_045C1C(a0);
		return;
	case 8:
		func_045C4A(a0);
		return;
	case 16:
		func_045C52(a0);
		return;
	case 24:
		func_045C7A();
		return;
	case 28:
	case 32:
	case 36:
	case 40:
	case 52:
	case 56:
		func_045C7C(a0);
		return;
	case 60:
		func_045CA4(a0);
		return;
	case 0:
	case 44:
	case 48:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		*p_d6 = func_045D7C((uint16_t)*p_d4, *p_d6, d7_2, a0);
		return;
	}
}

uint32_t func_045D7C(uint16_t d4, uint32_t d6, uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	if ((uint8_t)d7 < 0x1Eu)
		return func_045DC0(d6, a0);
	d7 = func_014526(d7);
	if ((uint8_t)d7 >= 0x40u)
		return func_045DC0(d6, a0);
	if ((uint8_t)d7 >= 0x20u)
	{
		if ((d4 & 0x200u) == 0u)
			return func_045DC0(d6, a0);
		io_write8(a0 + 0x2Au, 8u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	if ((d4 & 0x400u) == 0u)
		return func_045DC0(d6, a0);
	if (unk_104300 == 2u && unk_10432B != 0u)
	{
		if ((d4 & 0x200u) == 0u)
			return func_045DC0(d6, a0);
		io_write8(a0 + 0x2Au, 8u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	io_write8(a0 + 0x2Au, 9u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_045DC0(uint32_t d6, uint32_t a0)
{
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0;
	uint8_t t1 = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry == 0u || unk_104318 != 0u)
	{
		if (unk_104318 != 0u || unk_10432B == 0u)
			return d6;
		d7 = 0x40u;
		if (io_read16(a0 + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(a0 + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(a0 + 0x26u))
					return d6;
				io_write8(a0 + 0x26u, d7);
				io_write8(a0 + 0xA6u, d7);
				io_write8(a0 + 0x126u, d7);
				io_write8(a0 + 0x2Au, 1u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				return d6;
			}
			return d6;
		}
		if (d7 == io_read8(a0 + 0x26u))
			return d6;
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	if (io_read8(a0 + 0x72u) == 0u)
	{
		io_write8(a0 + 0x2Au, 0x18u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		if (unk_104318 != 0u || unk_10432B == 0u)
			return d6;
		d7 = 0x40u;
		if (io_read16(a0 + 0x50u) >= 0x50u)
		{
			d7 = 0xC0u;
			if (io_read16(a0 + 0x50u) >= 0x1B0u)
			{
				if (d7 == io_read8(a0 + 0x26u))
					return d6;
				io_write8(a0 + 0x26u, d7);
				io_write8(a0 + 0xA6u, d7);
				io_write8(a0 + 0x126u, d7);
				io_write8(a0 + 0x2Au, 1u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				return d6;
			}
			return d6;
		}
		if (d7 == io_read8(a0 + 0x26u))
			return d6;
		io_write8(a0 + 0x26u, d7);
		io_write8(a0 + 0xA6u, d7);
		io_write8(a0 + 0x126u, d7);
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	io_write8(a0 + 0x2Au, 0x18u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_045E40(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_3 = 0;
	uint16_t d1 = 0, d7_2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored, &ignored_2);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = (r44 & ~0xFFFFu) | (*p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | io_read8(a0 + 0x26u);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		io_write8(a0 + 0x2Au, 6u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	if ((uint8_t)r44 == 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)(((d3 & ~0xFF00u) | (r43 & 0xFF00u)) + 0x48u);
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 != 3u)
		{
			io_write8(a0 + 0x2Au, 0x16u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		if ((r44 & 0x200u) == 0u)
		{
			if ((r44 & 0x400u) != 0u)
			{
				io_write8(a0 + 0x2Au, 9u);
				io_write8(a0 + 0x73u, 0u);
				io_write16(a0 + 0x7Au, 0u);
				io_write16(a0 + 0x78u, 0u);
				io_write16(a0 + 0x7Eu, 0u);
				io_write16(a0 + 0x7Cu, 0u);
				return;
			}
			d7_3 = (uint8_t)(0u - io_read8(a0 + 0x26u));
			io_write8(a0 + 0x26u, d7_3);
			io_write8(a0 + 0xA6u, d7_3);
			io_write8(a0 + 0x126u, d7_3);
			io_write8(a0 + 0x2Au, 2u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x2Au, 0x17u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		func_045B56(a0);
		return;
	}
	*p_d4 = (*p_d4 & ~0xFFu) | (r44 & 0xFFu);
	func_047070((uint8_t)*p_d4, a0, *p_a5);
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	d7_2 = (uint16_t)((uint32_t)(int8_t)r44 << 2);
	switch ((uint32_t)(int16_t)d7_2)
	{
	case 20:
		func_045B56(a0);
		return;
	case 4:
		func_045C1C(a0);
		return;
	case 8:
		func_045C4A(a0);
		return;
	case 24:
		func_045C7A();
		return;
	case 0:
	case 28:
	case 36:
	case 40:
	case 44:
	case 48:
	case 52:
	case 56:
	case 60:
		func_045C7C(a0);
		return;
	case 32:
		func_045C90(a0);
		return;
	case 12:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_045FB2((uint16_t)*p_d4, a0);
		return;
	case 16:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		*p_d6 = func_045FB4((uint16_t)*p_d4, *p_d6, d7_2, a0);
		return;
	}
}

void func_045FB2(uint16_t d4, uint32_t a0)
{
	if ((d4 & 0x200u) == 0u)
	{
		if ((d4 & 0x400u) != 0u)
		{
			io_write8(a0 + 0x2Au, 9u);
			io_write8(a0 + 0x73u, 0u);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			return;
		}
		io_write8(a0 + 0x2Au, 0x16u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return;
	}
	io_write8(a0 + 0x2Au, 0x17u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
}

uint32_t func_045FB4(uint16_t d4, uint32_t d6, uint32_t d7, uint32_t a0)
{
	d7 = (d7 & ~0xFFu) | io_read8(a0 + 0x51u);
	d7 = d7 & ~0xE0u;
	if ((uint8_t)d7 < 0x1Eu)
		return func_045DC0(d6, a0);
	d7 = func_014526(d7);
	if ((uint8_t)d7 >= 0x40u)
		return func_045DC0(d6, a0);
	if ((uint8_t)d7 >= 0x20u)
	{
		if ((d4 & 0x200u) == 0u)
			return func_045DC0(d6, a0);
		io_write8(a0 + 0x2Au, 0x17u);
		io_write8(a0 + 0x73u, 0u);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		return d6;
	}
	if ((d4 & 0x400u) == 0u)
		return func_045DC0(d6, a0);
	io_write8(a0 + 0x2Au, 9u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_045FE6(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 3u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | 0x20u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = *p_d4 & 0xFFFFu;
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = *p_d4 & 0xFFFFu;
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_045B56(a0);
		return;
	case 3:
		*p_d4 = (*p_d4 & ~0xFF00u) | (r44 & 0xFF00u);
		func_045C1A((uint16_t)*p_d4, a0);
		return;
	case 4:
		func_045C52(a0);
		return;
	case 6:
		func_045C7A();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_045C7C(a0);
		return;
	case 8:
		func_045C90(a0);
		return;
	case 1:
		*p_d6 = func_0460BA(*p_d6, a0);
		return;
	case 2:
		*p_d6 = func_0460D8(*p_d6, a0);
		return;
	}
}

uint32_t func_0460BA(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		return func_0460D4(d6, a0);
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_0460D4(uint32_t d6, uint32_t a0)
{
	return func_045DC0(d6, a0);
}

uint32_t func_0460D8(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		return func_0460D4(d6, a0);
	io_write8(a0 + 0x2Au, 4u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

void func_0460E0(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0, d2 = 0;
	uint32_t a4 = 0, d7 = 0, ignored = 0, ignored_2 = 0, left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_0470E4(d0, d1, d3, a0, p_d4, p_d5, p_d6, &ignored_2, &ignored);
	if (io_read8(a0 + 0x73u) == 0u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = (uint16_t)r41;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 4u);
		io_write8(a0 + 0x16u, 0u);
		*p_d4 = (*p_d4 & ~0xFFu) | 0x60u;
		if ((int8_t)io_read8(a0 + 0x26u) < 0)
			*p_d4 = (*p_d4 & ~0xFFu) | (uint8_t)(0u - *p_d4);
		a4 = a0;
		*p_d5 = (*p_d5 & ~0xFFFFu) | io_read16(a4 + 0x76u);
		r45 = *p_d5 & 0xFFFFu;
		*p_d6 = func_014904((uint8_t)*p_d4, (uint16_t)*p_d5, a4);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)r42;
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)((d3 & ~0xFF00u) | (r43 & 0xFF00u));
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, &ignored, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 3u)
	{
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
	*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
	d7 = (uint16_t)r41;
	func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	r44 = LINKED(r44, *p_d4 & 0xFFFFu);
	if (carry == 0u)
	{
		d1 = (uint16_t)(r41 - 8u);
		r41 = d1;
		*p_d6 = (*p_d6 & ~0xFFFFu) | (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		r46 = (r46 & ~0xFFFFu) | (*p_d6 & 0xFFFFu);
		d7 = d1;
		func_047226(d3, a0, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
		r44 = LINKED(r44, *p_d4 & 0xFFFFu);
		if (carry == 0u)
		{
			func_045B56(a0);
			return;
		}
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 8u);
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((*p_d5 & ~0xFFu) | (r45 & 0xFFu)));
	switch ((uint32_t)(int8_t)r44)
	{
	case 5:
		func_045B56(a0);
		return;
	case 3:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_045B7E(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_045C52(a0);
		return;
	case 6:
		func_045C7A();
		return;
	case 0:
	case 7:
	case 9:
	case 10:
	case 11:
	case 12:
	case 13:
	case 14:
	case 15:
		func_045C7C(a0);
		return;
	case 8:
		func_045C90(a0);
		return;
	case 1:
		*p_d6 = func_0461B4(*p_d6, a0);
		return;
	case 2:
		*p_d6 = func_0461CE(*p_d6, a0);
		return;
	}
}

uint32_t func_0461B4(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) < 0)
		return func_0461D4(d6, a0);
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_0461CE(uint32_t d6, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x26u) >= 0)
		return func_0461D4(d6, a0);
	io_write8(a0 + 0x2Au, 3u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	return d6;
}

uint32_t func_0461D4(uint32_t d6, uint32_t a0)
{
	return func_045DC0(d6, a0);
}

void func_0461D8(uint16_t d0, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint16_t d1 = 0, d2 = 0;
	uint32_t left_caller = 0;

	left_caller = 0u;
	left_caller = func_047098(a0, left_caller);
	if (left_caller != 0u)
		return;
	d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
	d1 = (uint16_t)(r41 & 0xFFFFu);
	func_047158(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_046204(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 1:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		d2 = (uint16_t)(r42 & 0xFFFFu);
		d3 = (d3 & ~0xFF00u) | (r43 & 0xFF00u);
		func_046278(d0, d1, d2, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	case 2:
		d0 = (uint16_t)((d0 & ~0xFF00u) | (r40 & 0xFF00u));
		d1 = (uint16_t)(r41 & 0xFFFFu);
		func_046374(d0, d1, d3, a0, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

void func_046204(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, d6_2 = 0, d7 = 0;

	d6 = (d6 & ~0xFFFFu) | (uint16_t)d0;
	r46 = (r46 & ~0xFFFFu) | (d6 & 0xFFFFu);
	d7 = d1;
	r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
	func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	r44 = (r44 & ~0xFFFFu) | (d4 & 0xFFFFu);
	if (carry == 0u)
		func_045B56(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
		io_write8(a0 + 0x13u, 5u);
		io_write8(a0 + 0x16u, 0u);
		d6_2 = d2;
		r46 = (r46 & ~0xFFFFu) | d6_2;
		d7 = (uint16_t)(d3 + 0x28u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6_2, &d7, p_a5, &carry, &extend);
		if (carry)
		{
			d4 = (d4 & ~0xFFu) | 8u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x640u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
		else
		{
			d4 = (d4 & ~0xFFu) | 8u;
			if ((int8_t)io_read8(a0 + 0x26u) < 0)
				d4 = (d4 & ~0xFFu) | (uint8_t)(0u - d4);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			d5 = (d5 & ~0xFFFFu) | 0x540u;
			r45 = d5 & 0xFFFFu;
			a4 = a0;
			d6 = func_014904((uint8_t)d4, (uint16_t)d5, a4);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = d6;
}

void func_046278(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d4 = *p_d4;
	uint32_t d5 = *p_d5;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0, ignored = 0;
	uint16_t stack = 0;

	func_0471C6(a0, &d6, &ignored, &carry);
	if (carry && io_read8(a0 + 0x72u) != 0u)
		io_write8(a0 + 0x72u, io_read8(a0 + 0x72u) - 1u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		d6 = (uint16_t)d0;
		r46 = (r46 & ~0xFFFFu) | d6;
		d7 = 0x25u;
		r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
		func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		r44 = d4 & 0xFFFFu;
		if (carry == 0u || (uint8_t)r44 != 5u)
		{
			d6 = d2;
			r46 = (r46 & ~0xFFFFu) | d6;
			d7 = (uint16_t)d3;
			r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
			func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
			r44 = d4 & 0xFFFFu;
			if (carry && (uint8_t)r44 == 3u)
				io_write16(a0 + 0x78u, 0u);
			if (unk_104300 != 4u || (int16_t)io_read16(a0 + 0x54u) >= 0x10)
			{
				d6 = (uint16_t)d0;
				r46 = (r46 & ~0xFFFFu) | d6;
				d7 = d1;
				r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
				func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
				r44 = d4 & 0xFFFFu;
				if (carry && (uint8_t)r44 != 5u)
				{
					if ((uint8_t)r44 != 3u)
					{
						io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
						io_write16(a0 + 0x7Au, 0u);
						io_write16(a0 + 0x78u, 0u);
						io_write16(a0 + 0x7Eu, 0u);
						io_write16(a0 + 0x7Cu, 0u);
						io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
						io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
					}
					else
					{
						stack = (d5 & ~0xFFu) | (r45 & 0xFFu);
						d6 = (uint16_t)d0;
						r46 = (r46 & ~0xFFFFu) | d6;
						d7 = (uint16_t)(d1 - 8u);
						r43 = (r43 & ~0xFF00u) | (d3 & 0xFF00u);
						func_047226(d3, a0, 0u, &d4, &d5, &d6, &d7, p_a5, &carry, &extend);
						r44 = d4 & 0xFFFFu;
						if (carry == 0u || (uint8_t)r44 != 3u)
						{
							d5 = (d5 & ~0xFFFFu) | stack;
							r45 = d5 & 0xFFFFu;
							io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
							io_write16(a0 + 0x7Au, 0u);
							io_write16(a0 + 0x78u, 0u);
							io_write16(a0 + 0x7Eu, 0u);
							io_write16(a0 + 0x7Cu, 0u);
							io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
							io_write8(a0 + 0x102u, io_read8(a0 + 0x102u) | 0x40u);
						}
						else
						{
							d5 = (d5 & ~0xFFFFu) | stack;
							r45 = d5 & 0xFFFFu;
						}
					}
				}
			}
			else
				func_0462EA(a0);
		}
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + ((d5 & ~0xFFu) | (r45 & 0xFFu)));
			func_045C66(a0);
		}
	}
	*p_d4 = d4;
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}
