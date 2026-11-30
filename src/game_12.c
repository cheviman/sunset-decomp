/**
 *    Name:        game_12.c
 *    Description: the game's functions, part 12 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

void func_0225D0(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0225F4(a0);
		return;
	case 1:
		func_022610(a0);
		return;
	case 2:
		func_022664(a0);
		return;
	case 3:
		func_022678(a0);
		return;
	}
}

void func_0225F4(uint32_t a0)
{
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x30u, 0u);
	io_write8(a0 + 0x72u, 1u);
}

void func_022610(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022620(a0);
	}
}

void func_022620(uint32_t a0)
{
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) & ~4u);
	io_write8(a0 + 0x96u, io_read8(a0 + 0x96u) & ~4u);
	io_write8(a0 + 0x116u, io_read8(a0 + 0x116u) & ~4u);
	io_write8(a0 + 0x196u, io_read8(a0 + 0x196u) & ~4u);
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) & ~4u);
	io_write8(a0 + 0x296u, io_read8(a0 + 0x296u) & ~4u);
	io_write8(a0 + 0x316u, io_read8(a0 + 0x316u) & ~4u);
	io_write8(a0 + 0x396u, io_read8(a0 + 0x396u) & ~4u);
	io_write8(a0 + 0x416u, io_read8(a0 + 0x416u) & ~4u);
	io_write8(a0 + 0x496u, io_read8(a0 + 0x496u) & ~4u);
	io_write8(a0 + 0x516u, io_read8(a0 + 0x516u) & ~4u);
}

void func_022664(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 1u);
	}
}

void func_022678(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, data_02269e[unk_104310]);
	}
}

void func_0226AE(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 1:
		func_022610(a0);
		return;
	case 2:
		func_022664(a0);
		return;
	case 3:
		func_022678(a0);
		return;
	case 0:
		func_0226D2(a0);
		return;
	}
}

void func_0226D2(uint32_t a0)
{
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 1u);
	io_write8(a0 + 0x30u, 1u);
}

void func_0226EE(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_02270A(a0);
		return;
	case 1:
		func_022726(a0);
		return;
	}
}

void func_02270A(uint32_t a0)
{
	io_write8(a0 + 0x13u, 2u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 1u);
	io_write8(a0 + 0x30u, 0u);
}

void func_022726(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
	}
}

void func_022738(uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 1:
		func_022726(a0);
		return;
	case 0:
		func_022754(a0);
		return;
	}
}

void func_022754(uint32_t a0)
{
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x72u, 1u);
	io_write8(a0 + 0x30u, 1u);
}

void func_022770(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0, d1 = 0, d2 = 0;

	d0 = data_02279a;
	d1 = rom_02279C;
	d2 = rom_02279E;
	d3 = (d3 & ~0xFFFFu) | rom_0227A0;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0227B6(a0);
		break;
	case 1:
		func_0227C6(d2, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 2:
		func_022812(d2, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 3:
		func_022860(d0, d1, d2, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 4:
		func_0228CA(a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0227B6(uint32_t a0)
{
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x13u, 4u);
	io_write8(a0 + 0x16u, 0u);
}

void func_0227C6(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint16_t d7 = 0;
	uint32_t d7_2 = 0;

	if ((io_read8(a0 + 0x316u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022620(a0);
		d7 = 0x200u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7 = (uint16_t)(0u - d7);
		io_write16(a0 + 0x78u, d7);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x7Eu, 0xFFB0u);
		d6 = d2;
		d7_2 = (uint16_t)(d3 + 0x48u);
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7_2, p_a5, &carry, &extend);
		if (carry)
		{
			io_write16(a0 + 0x7Cu, 0x880u);
			func_022842(a0);
		}
		else
		{
			io_write16(a0 + 0x7Cu, 0x780u);
			func_022842(a0);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_022812(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = d2;
	d7 = (uint16_t)d3;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		d7_2 = 0x200u;
		if (io_read8(a0 + 0x2Bu) != 0u)
			d7_2 = (uint16_t)(0u - d7_2);
		io_write16(a0 + 0x78u, d7_2);
	}
	else
		io_write16(a0 + 0x78u, 0u);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		func_022842(a0);
	else
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022620(a0);
		func_022842(a0);
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_022842(uint32_t a0)
{
	if (io_read8(a0 + 0x2Bu) != 0u)
	{
		if (io_read16(a0 + 0x50u) >= 0x90u)
			return;
		io_write16(a0 + 0x78u, 0u);
		return;
	}
	if (io_read16(a0 + 0x50u) >= 0x170u)
	{
		io_write16(a0 + 0x78u, 0u);
		return;
	}
}

void func_022860(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	d6 = d2;
	d7 = (uint16_t)d3;
	func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, &ignored, &carry, &extend);
	if (carry)
		io_write16(a0 + 0x78u, 0u);
	d6 = d0;
	d7 = d1;
	func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
		func_022842(a0);
	else if ((uint8_t)*p_d4 != 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022620(a0);
		func_022842(a0);
	}
	else
	{
		stack = d5;
		d6 = d0;
		d7 = (uint16_t)(d1 - 8u);
		func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry == 0u || (uint8_t)*p_d4 != 3u)
		{
			d5 = (d5 & ~0xFFFFu) | stack;
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			func_022620(a0);
			func_022842(a0);
		}
		else
			d5 = (d5 & ~0xFFFFu) | stack;
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0228CA(uint32_t a0)
{
	if ((io_read8(a0 + 0x316u) & 4u) != 0u)
	{
		io_write8(a0 + 0x2Au, 4u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, mem_read8(data_022900[unk_104310] + unk_1041A1));
	}
}

void func_0229A0(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0, d1 = 0, d2 = 0;

	d0 = data_02279a;
	d1 = rom_02279C;
	d2 = rom_02279E;
	d3 = (d3 & ~0xFFFFu) | rom_0227A0;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0227B6(a0);
		break;
	case 2:
		func_022812(d2, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 3:
		func_022860(d0, d1, d2, d3, a0, a2, p_d4, p_d5, &d6, p_a5);
		break;
	case 4:
		func_0228CA(a0);
		break;
	case 1:
		func_0229DE(a0);
		break;
	}
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | d2;
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_0229DE(uint32_t a0)
{
	uint16_t d7 = 0;

	if ((io_read8(a0 + 0x316u) & 4u) == 0u)
		return;
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_022620(a0);
	d7 = 0x200u;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d7 = (uint16_t)(0u - d7);
	io_write16(a0 + 0x78u, d7);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFB0u);
	io_write16(a0 + 0x7Cu, 0x500u);
	func_022842(a0);
}

void func_022A14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint16_t d1 = 0;
	uint32_t d2 = 0;

	d0 = (d0 & ~0xFFFFu) | data_022a62;
	d1 = rom_022A64;
	d2 = rom_022A66;
	d3 = (d3 & ~0xFFFFu) | rom_022A68;
	if (io_read8(a0 + 0x2Bu) != 0u)
		d2 = (uint16_t)(0u - d2);
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_022A6A(a0, &d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 1:
		func_022AD4((uint16_t)d2, d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 2:
		func_022B06((uint16_t)d0, d1, (uint16_t)d2, d3, a0, *p_a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case 3:
		*p_d5 = func_022B76(*p_d5, a0);
		break;
	case 4:
		func_022C16(a0, &d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, p_a5);
		break;
	case 5:
		func_022C54(a0);
		break;
	case 6:
		func_022CAE(a0);
		break;
	case 7:
		func_022CFC(a0);
		break;
	case 8:
		func_022D2A(a0);
		break;
	}
	*p_d0 = d0;
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_022A6A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0, extend = 0;
	uint8_t d7 = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x73u);
	carry = (uint8_t)(t1 + 1u) < t1;
	extend = carry;
	io_write8(a0 + 0x73u, t1 + 1u);
	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	d6 = (d6 & ~0xFFu) | io_read8(a0 + 0x6Fu);
	d6 = (d6 & ~0xFFu) | m68k_shift(M68K_ROL, (uint8_t)d6, 1u, extend, 8);
	d6 = d6 & ~0xFEu;
	d6 = d6 ^ 1u;
	io_write8(a0 + 0x2Bu, d6);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write16(a0 + 0x7Cu, 0x300u);
	a6 = child_script_022acc_ADDRESS;
	func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, &d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
	d7 = 9u;
	func_00B18C(d7, a6);
	d7 = 0xFEu;
	func_00B18C(d7, a6);
	func_022842(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
	*p_d6 = d6;
}

void func_022AD4(uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d7_2 = 0;
	uint32_t d6 = 0, d7 = 0;

	d6 = (uint16_t)(0u - d2);
	d7 = (uint16_t)d3;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry)
	{
		io_write16(a0 + 0x78u, 0u);
		if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022842(a0);
		*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
		return;
	}
	d7_2 = 0x100u;
	if (io_read8(a0 + 0x2Bu) == 0u)
		d7_2 = (uint16_t)(0u - d7_2);
	io_write16(a0 + 0x78u, d7_2);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	func_022842(a0);
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_022B06(uint16_t d0, uint16_t d1, uint16_t d2, uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d5 = *p_d5;
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0;
	uint16_t stack = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	d6 = d2;
	d7 = (uint16_t)d3;
	func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, &ignored, &carry, &extend);
	if (carry)
		io_write16(a0 + 0x78u, 0u);
	d6 = (uint16_t)d0;
	d7 = d1;
	func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
		func_022842(a0);
	else if ((uint8_t)*p_d4 != 3u)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
		io_write16(a0 + 0x7Au, 0u);
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_022620(a0);
		io_write8(a0 + 0x72u, 0x85u);
		func_022842(a0);
	}
	else
	{
		stack = d5;
		d6 = (uint16_t)d0;
		d7 = (uint16_t)(d1 - 8u);
		func_047226(d3, a0, a2, 0u, p_d4, &d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry == 0u || (uint8_t)*p_d4 != 3u)
		{
			d5 = (d5 & ~0xFFFFu) | stack;
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d5);
			io_write16(a0 + 0x7Au, 0u);
			io_write16(a0 + 0x78u, 0u);
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
			func_022620(a0);
			io_write8(a0 + 0x72u, 0x85u);
			func_022842(a0);
		}
		else
			d5 = (d5 & ~0xFFFFu) | stack;
	}
	*p_d5 = d5;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_022B76(uint32_t d5, uint32_t a0)
{
	uint32_t zero = 0;
	uint8_t d7 = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
		return d5;
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d5 = func_009728();
	d7 = 4u;
	if (unk_1041A7 != 3u || (io_read8(SPRITES_1825E0) & 0x80u) == 0u)
	{
		d7 = 3u;
		if (unk_1041A6 != 3u || (io_read8(SPRITES_1822E0) & 0x80u) == 0u)
		{
			d7 = 2u;
			if (unk_1041A5 != 3u || (io_read8(SPRITES_181FE0) & 0x80u) == 0u)
			{
				d7 = 1u;
				if (unk_1041A4 != 3u || (io_read8(SPRITES_181CE0) & 0x80u) == 0u)
					d7 = 0u;
			}
		}
	}
	io_write8(a0 + 0x12u, d7);
	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	if (zero == 0u)
	{
		io_write8(a0 + 0x2Bu, 0u);
		if (mem_read16(a6 + 0x50u) < io_read16(a0 + 0x50u))
			io_write8(a0 + 0x2Bu, 1u);
	}
	return d5;
}

void func_022C16(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a5)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;
	uint32_t carry = 0, extend = 0;
	uint32_t a6 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	if ((io_read8(a0 + 0x316u) & 4u) != 0u)
	{
		func_022620(a0);
		t1 = io_read8(a0 + 0x73u);
		carry = (uint8_t)(t1 + 1u) < t1;
		extend = carry;
		io_write8(a0 + 0x73u, t1 + 1u);
		a6 = child_script_022c4c_ADDRESS;
		func_013D4C(a0, a6, p_d0, &d2, &d3, p_d4, p_d5, p_d6, p_a2, &ignored, &ignored_2, p_a5, &extend);
		if (*p_d0 != 0u)
		{
			io_write8(*p_a2 + 0x12u, io_read8(a0 + 0x12u));
			io_write8(*p_a2 + 0x26u, m68k_shift(M68K_ROR, io_read8(a0 + 0x2Bu), 1u, extend, 8) + 0x40u);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_022C54(uint32_t a0)
{
	if ((io_read8(a0 + 0x316u) & 4u) != 0u)
	{
		func_022620(a0);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 6u, 0x80u);
		io_write8(a0 + 0x86u, 0x80u);
		io_write8(a0 + 0x106u, 0x80u);
		io_write8(a0 + 0x186u, 0x80u);
		io_write8(a0 + 0x206u, 0x80u);
		io_write8(a0 + 0x286u, 0x80u);
		io_write8(a0 + 0x306u, 0x80u);
		io_write8(a0 + 0x386u, 0x80u);
		io_write8(a0 + 0x406u, 0x80u);
		io_write8(a0 + 0x486u, 0x80u);
		io_write8(a0 + 0x506u, 0x80u);
	}
}

void func_022CAE(uint32_t a0)
{
	uint8_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x54u) >= 0x10)
		return;
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x20u);
	func_022620(a0);
	io_write16(a0 + 0x54u, 0x10u);
	io_write16(a0 + 0x7Cu, 0x280u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_105830 = 1u;
	d7 = 0x4Eu;
	func_00B18C(d7, 0u);
}

void func_022CFC(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x54u) < 0x10)
	{
		func_022620(a0);
		io_write16(a0 + 0x54u, 0x10u);
		io_write16(a0 + 0x7Eu, 0u);
		io_write16(a0 + 0x7Cu, 0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_022D2A(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x50u) < 0x48)
	{
		unk_104007++;
		io_write16(a0 + 2u, 0u);
	}
}

uint32_t func_022D3E(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_022D56(a0);
	case 4:
		func_022D96(a0);
		return d4;
	case 8:
		func_022DCC(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_022D56(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x33F12u);
	io_write8(a0 + 0x13u, 7u);
	io_write8(a0 + 0xFu, 0x30u);
	a6 = type_45_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x40u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x78u, 0xFF00u);
	io_write16(a0 + 0x7Cu, 0xE0u);
	return d4;
}

void func_022D96(uint32_t a0)
{
	if ((unk_104176 & 1u) != 0u)
	{
		io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) - 1u);
		if (io_read8(a0 + 0xFu) <= 0x20u)
		{
			io_write16(a0 + 0x7Au, 0xFFF8u);
			io_write16(a0 + 0x7Cu, 0x20u);
			io_write8(a0 + 6u, 8u);
			io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
		}
	}
}

void func_022DCC(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x78u) < -0x200)
	{
		io_write16(a0 + 0x78u, 0xFE00u);
		io_write16(a0 + 0x7Au, 0u);
	}
}

uint32_t func_022DE0(uint32_t d4, uint16_t d7, uint32_t a0)
{
	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		return func_022DF8(a0);
	case 4:
		func_022E2C(a0);
		return d4;
	case 8:
		func_022E68(a0);
		return d4;
	}
	unreachable();
}

uint32_t func_022DF8(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x33F12u);
	io_write8(a0 + 0x13u, 8u);
	a6 = type_46_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	return d4;
}

void func_022E2C(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x54u) < 0x10)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x20u);
		func_022620(a0);
		io_write16(a0 + 0x54u, 0x10u);
		io_write16(a0 + 0x7Cu, 0x300u);
		io_write16(a0 + 0x7Eu, 0xFFC0u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	}
}

void func_022E68(uint32_t a0)
{
	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int16_t)io_read16(a0 + 0x54u) < 0)
		io_write16(a0 + 2u, 0u);
}

void func_022E88(uint16_t d7, uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d5 = *p_d5;

	switch ((uint32_t)(int16_t)d7)
	{
	case 0:
		func_022E9C(a0, p_d4, &d5, p_d6);
		break;
	case 4:
		func_022ED6(a0, p_d4, &d5, p_d6);
		break;
	}
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_022E9C(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t a6 = 0, d5 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x33F12u);
	io_write8(a0 + 0x13u, 9u);
	a6 = type_47_parts_ADDRESS;
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 0x80u);
	io_write16(a0 + 0x76u, 0x280u);
	func_0148FA(a0, p_d4, &d5, p_d6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_022ED6(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6)
{
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t zero = 0;
	uint32_t a4 = 0, a6 = 0, ignored = 0;
	uint16_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	a4 = a0;
	func_014696(a4, &ignored, &a6, &zero);
	if (zero == 0u)
	{
		t1 = io_read16(a0 + 0x3Cu);
		t2 = mem_read16(a6 + 0x3Cu);
		d4 = (uint16_t)(t2 - t1);
		if (t2 < t1)
			d4 = (uint16_t)(0u - d4);
		if (io_read16(a0 + 0x64u) < d4)
		{
			func_014762(a0, a4, a6);
			io_write8(a0 + 0x26u, io_read8(a0 + 0x27u));
			d4 = io_read8(a4 + 0x26u);
			d5 = io_read16(a4 + 0x76u);
			func_014904(d5, a4, &d4, p_d6);
		}
		else
		{
			t3 = io_read16(a0 + 0x3Eu);
			t4 = mem_read16(a6 + 0x3Eu);
			d5 = (uint16_t)(t4 - t3);
			if (t4 < t3)
				d5 = (uint16_t)(0u - d5);
			if (io_read16(a0 + 0x66u) < d5)
			{
				func_014762(a0, a4, a6);
				io_write8(a0 + 0x26u, io_read8(a0 + 0x27u));
				d4 = io_read8(a4 + 0x26u);
				d5 = io_read16(a4 + 0x76u);
				func_014904(d5, a4, &d4, p_d6);
			}
			else
			{
				mem_write8(a6 + 0xD4u, 1u);
				io_write16(a0 + 2u, 0u);
			}
		}
	}
	*p_d4 = (*p_d4 & 0xFFFF0000u) | (d4 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
}

uint32_t func_022F22(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f2c, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_022F3E_ADDRESS:
		return func_022F3E(a0);
	case func_022F76_ADDRESS:
		func_022F76();
		return d4;
	}
	unreachable();
}

uint32_t func_022F3E(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x35284u);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	a6 = part_records_022f56_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	return d4;
}

void func_022F76(void)
{
}

uint32_t func_022F78(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022f82, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_022F76_ADDRESS:
		func_022F76();
		return d4;
	case func_022F94_ADDRESS:
		return func_022F94(a0);
	}
	unreachable();
}

uint32_t func_022F94(uint32_t a0)
{
	io_write8(a0 + 0x6Cu, 9u);
	io_write8(a0 + 0xECu, 9u);
	io_write8(a0 + 0x16Cu, 9u);
	return func_022F3E(a0);
}

uint32_t func_022FA8(uint32_t d4, uint16_t d7, uint32_t a0)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_022fb2, 0x8u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_022FC4_ADDRESS:
		return func_022FC4(a0);
	case func_023034_ADDRESS:
		func_023034(a0);
		return d4;
	case func_02303E_ADDRESS:
		func_02303E(a0);
		return d4;
	case func_02306A_ADDRESS:
		func_02306A();
		return d4;
	}
	unreachable();
}

uint32_t func_022FC4(uint32_t a0)
{
	uint32_t a6 = 0, d4 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x36948u);
	a6 = paco_loco_parts_ADDRESS;
	func_013CDC(a0, &d4, &ignored, &a6);
	func_013D08(a0, a6);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_020EDA(a0);
	return d4;
}

void func_023034(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = 0x91u;
	func_020EF0(d7, a0);
}

void func_02303E(uint32_t a0)
{
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	unk_104317 = 1u;
	unk_104308 = 1u;
	unk_104007++;
	io_write8(a0 + 0x2Au, 2u);
	io_write8(a0 + 0x73u, 0u);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	func_02306A();
}

void func_02306A(void)
{
}

void func_02306C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch (io_read8(a0 + 0x2Au))
	{
	case 0:
		*p_d5 = func_02308C(*p_d5, a0);
		return;
	case 1:
		*p_d6 = func_023176(*p_d6, a0);
		return;
	case 2:
		func_02333E(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	}
}

uint32_t func_02308C(uint32_t d5, uint32_t a0)
{
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0230B8(a0);
		return d5;
	case 1:
		func_0230CA(a0);
		return d5;
	case 2:
		return func_0230E2(d5, a0);
	case 3:
		func_02310A(a0);
		return d5;
	case 4:
		func_023144(a0);
		return d5;
	case 5:
		func_02315E(a0);
		return d5;
	}
	unreachable();
}

void func_0230B8(uint32_t a0)
{
	io_write8(a0 + 0x72u, 0x80u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 6u, 2u);
}

void func_0230CA(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		func_013638(a0);
		io_write8(a0 + 0x72u, 0x6Du);
	}
}

uint32_t func_0230E2(uint32_t d5, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 0x70u);
		io_write8(a0 + 0x13u, 1u);
		io_write8(a0 + 0x16u, 0u);
		d5 = func_009728();
	}
	return d5;
}

void func_02310A(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x26u, 0xA0u);
		io_write8(a0 + 0xA6u, 0xA0u);
		io_write8(a0 + 0x126u, 0xA0u);
		io_write8(a0 + 0x1A6u, 0xA0u);
		io_write8(a0 + 0x226u, 0xA0u);
		io_write8(a0 + 0x2A6u, 0xA0u);
		io_write8(a0 + 0x326u, 0xA0u);
		io_write8(a0 + 0x3A6u, 0xA0u);
		io_write8(a0 + 0x13u, 2u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_023144(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 1u);
		unk_104318 = 0u;
	}
}

void func_02315E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x2Au, 1u);
		io_write8(a0 + 0x73u, 0u);
		io_write8(a0 + 0x32u, 0x40u);
	}
}

uint32_t func_023176(uint32_t d6, uint32_t a0)
{
	if ((io_read8(a0 + 0x60u) & 2u) != 0u)
	{
		io_write8(a0 + 0x13u, 4u);
		io_write8(a0 + 0x16u, 0u);
	}
	switch ((uint32_t)(int8_t)io_read8(a0 + 0x73u))
	{
	case 0:
		func_0231B0(a0);
		return d6;
	case 1:
		return func_0231C2(d6, a0);
	case 2:
		func_0232E6(a0);
		return d6;
	case 3:
		func_02331A(a0);
		return d6;
	case 4:
		func_023328(a0);
		return d6;
	}
	unreachable();
}

void func_0231B0(uint32_t a0)
{
	io_write32(a0 + 0x48u, 0x158A8u);
	io_write8(a0 + 0x36u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

uint32_t func_0231C2(uint32_t d6, uint32_t a0)
{
	uint8_t d7_2 = 0;
	uint32_t a6 = 0, d7 = 0;
	uint16_t t1 = 0;

	d7 = io_read8(a0 + 0x74u);
	d6 = IN_PAGE(d6, io_read8(a0 + 0x75u));
	if ((d6 & 0x1Fu) == 0u)
	{
		d7 = func_014526(d7);
		d7 = d7 & 3u;
		io_write8(a0 + 0x74u, d7);
	}
	d6 = IN_PAGE(d6, io_read8(a0 + 0x75u));
	d6 = LINKED(d6, d6 & 0x1Fu);
	d6 = LINKED(d6, (uint16_t)d6 >> 3);
	d6 = (d6 & ~0xFFu) | mem_read8(data_023282[d7 & 0x3FFFu] + (uint16_t)d6);
	d6 = LINKED(d6, (uint16_t)(d6 << 2));
	a6 = data_0232a2[(uint16_t)d6 / 4u];
	d6 = IN_PAGE(d6, io_read8(a0 + 0x75u));
	d6 = LINKED(d6, d6 & 7u);
	d7_2 = data_0232de[mem_read8(a6 + (uint16_t)d6)];
	io_write8(a0 + 0x28u, d7_2);
	io_write8(a0 + 0x26u, d7_2);
	io_write8(a0 + 0xA6u, d7_2);
	io_write8(a0 + 0x126u, d7_2);
	io_write8(a0 + 0x1A6u, d7_2);
	io_write8(a0 + 0x226u, d7_2);
	io_write8(a0 + 0x2A6u, d7_2);
	io_write8(a0 + 0x326u, d7_2);
	io_write8(a0 + 0x3A6u, d7_2);
	io_write8(a0 + 0x13u, 3u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x216u, io_read8(a0 + 0x216u) | 1u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d6 = IN_PAGE(d6, io_read8(a0 + 0x75u));
	t1 = d6 & 7u;
	d6 = LINKED(d6, t1);
	if (t1 == 0u)
		io_write8(a0 + 0x37u, TABLE8(data_015a9c, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104310 << 1)));
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	return d6;
}

void func_0232E6(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x73u, 0u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	func_013638(a0);
	d7 = 0xAu;
	func_00B18C(d7, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02331A(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 0u);
}

void func_023328(uint32_t a0)
{
	if ((io_read8(a0 + 0x96u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, 2u);
		io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	}
}

void func_02333E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	switch (io_read8(a0 + 0x73u))
	{
	case 0:
		func_023386(a0);
		return;
	case 1:
		func_0233A8(a0);
		return;
	case 2:
		func_0233C8(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 3:
		func_023426(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		return;
	case 4:
		func_023464(a0);
		return;
	case 5:
		*p_d5 = func_023476(*p_d5, a0);
		return;
	case 6:
		func_02349E(a0);
		return;
	case 7:
		func_0234F6(a0);
		return;
	case 8:
		func_02352A(a0);
		return;
	case 9:
		func_023542(a0);
		return;
	case 10:
		func_023552(a0);
		return;
	case 11:
		func_02356E(a0);
		return;
	case 12:
		func_02357E();
		return;
	}
}

void func_023386(uint32_t a0)
{
	uint8_t d7 = 0;
	uint32_t ignored = 0;

	io_write8(a0 + 0x13u, 5u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	d7 = 0xFEu;
	func_00B18C(d7, 0u);
	d7 = 9u;
	func_00B18C(d7, ignored);
}

void func_0233A8(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 6u, 8u);
		io_write16(a0 + 0x7Eu, 0xFFE0u);
		io_write16(a0 + 0x78u, 0xFEC0u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

void func_0233C8(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint8_t d7_2 = 0;
	uint32_t a4 = 0, d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	*p_d6 = 0u;
	d7 = 0xFFDCu;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u || (uint8_t)*p_d4 == 3u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	func_013638(a0);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	*p_d4 &= ~0xFFu;
	*p_d5 = (*p_d5 & ~0xFFFFu) | 0x480u;
	a4 = a0;
	func_014904((uint16_t)*p_d5, a4, p_d4, p_d6);
	d7_2 = 0x4Eu;
	func_00B18C(d7_2, 0u);
}

void func_023426(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d7 = 0;

	if ((int16_t)io_read16(a0 + 0x7Cu) < -0x700)
	{
		io_write16(a0 + 0x7Cu, 0xF900u);
		io_write16(a0 + 0x7Eu, 0u);
	}
	if ((int8_t)io_read8(a0 + 0x7Cu) >= 0)
		return;
	*p_d6 = 0u;
	d7 = 0xFFDCu;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, p_a5, &carry, &extend);
	if (carry == 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + *p_d5);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x78u, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	func_013638(a0);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_023464(uint32_t a0)
{
	if (io_read8(a0 + 0x1Bu) != 0u)
	{
		io_write8(a0 + 0x72u, 0x78u);
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	}
}

uint32_t func_023476(uint32_t d5, uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write32(a0 + 0x48u, 0x158C4u);
		io_write8(a0 + 0x36u, 0u);
		io_write8(a0 + 0x75u, 0u);
		d5 = func_009728();
	}
	return d5;
}

void func_02349E(uint32_t a0)
{
	uint8_t d7 = 0;

	d7 = data_0234ee[io_read8(a0 + 0x75u) & 7u];
	io_write8(a0 + 0x28u, d7);
	io_write8(a0 + 0x26u, d7);
	io_write8(a0 + 0xA6u, d7);
	io_write8(a0 + 0x126u, d7);
	io_write8(a0 + 0x1A6u, d7);
	io_write8(a0 + 0x226u, d7);
	io_write8(a0 + 0x2A6u, d7);
	io_write8(a0 + 0x326u, d7);
	io_write8(a0 + 0x3A6u, d7);
	io_write8(a0 + 0x13u, 6u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	io_write8(a0 + 0x39u, io_read8(a0 + 0x39u) | 0x10u);
	io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
}

void func_0234F6(uint32_t a0)
{
	uint8_t d7 = 0;
	uint8_t t1 = 0, t2 = 0, t3 = 0;

	t1 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t1 & ~2u);
	if ((t1 & 2u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
		return;
	}
	t2 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t2 & ~1u);
	if ((t2 & 1u) == 0u)
		return;
	func_013638(a0);
	d7 = 0xAu;
	func_00B18C(d7, 0u);
	t3 = io_read8(a0 + 0x39u);
	io_write8(a0 + 0x39u, t3 & 0xEFu);
	if ((t3 & 0x10u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
}

void func_02352A(uint32_t a0)
{
	if ((io_read8(a0 + 0x196u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 2u);
		io_write8(a0 + 0x13u, 7u);
		io_write8(a0 + 0x16u, 0u);
	}
}

void func_023542(uint32_t a0)
{
	if ((io_read8(a0 + 0x196u) & 4u) != 0u)
		io_write8(a0 + 0x73u, 6u);
}

void func_023552(uint32_t a0)
{
	if ((io_read8(a0 + 0x16u) & 4u) != 0u)
	{
		io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
		io_write8(a0 + 0x72u, 0x80u);
		unk_105830 = 1u;
	}
}

void func_02356E(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x72u);
	io_write8(a0 + 0x72u, t1 - 1u);
	if (t1 != 1u)
	{
		func_02357E();
		return;
	}
	io_write8(a0 + 0x73u, io_read8(a0 + 0x73u) + 1u);
	unk_104007++;
	func_02357E();
}

void func_02357E(void)
{
}

void func_023580(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_02358a, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023754_ADDRESS:
		func_023754(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023856_ADDRESS:
		*p_a1 = func_023856(a0, *p_a1);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02388C_ADDRESS:
		func_02388C(a0, &ignored, p_a1);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
}

void func_0235AC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0235b6, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02376A_ADDRESS:
		func_02376A(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023856_ADDRESS:
		*p_a1 = func_023856(a0, *p_a1);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02388C_ADDRESS:
		func_02388C(a0, &ignored, p_a1);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
}

void func_0235D8(uint32_t d3, uint32_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint16_t d1 = 0;
	uint32_t a5 = 0, ignored = 0;

	func_023728(d3, a0, a2, p_d4, p_d5, p_d6, &d7, p_a1, &ignored);
	d1 = 0xFFEFu;
	func_047226(d3, a0, a2, 0u, p_d4, p_d5, p_d6, &d7, &a5, &carry, &extend);
	if (carry && (uint8_t)*p_d4 == 0xAu)
	{
		io_write16(a0 + 0x50u, (uint16_t)(io_read16(a5 + 0x50u) + 0x18u) + ((uint32_t)(int16_t)io_read16(a5 + 0x40u) << 8));
		io_write16(a0 + 0x54u, (uint16_t)(io_read16(a5 + 0x54u) - 0x10u) + ((uint32_t)(int16_t)io_read16(a5 + 0x42u) << 8));
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_a5 = a5;
}

void func_023620(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023620, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_02377E_ADDRESS:
		func_02377E(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023856_ADDRESS:
		*p_a1 = func_023856(a0, *p_a1);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02388C_ADDRESS:
		func_02388C(a0, &ignored, p_a1);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
}

void func_02364C(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023656, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_023792_ADDRESS:
		func_023792(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023856_ADDRESS:
		*p_a1 = func_023856(a0, *p_a1);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02388C_ADDRESS:
		func_02388C(a0, &ignored, p_a1);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
}

void func_023678(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023682, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0237BA_ADDRESS:
		func_0237BA(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023844_ADDRESS:
		func_023844(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02387C_ADDRESS:
		func_02387C(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_0236A4(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236ae, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0237CE_ADDRESS:
		func_0237CE(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023844_ADDRESS:
		func_023844(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02387C_ADDRESS:
		func_02387C(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_0236D0(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_0236da, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0237EA_ADDRESS:
		func_0237EA(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023844_ADDRESS:
		func_023844(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02387C_ADDRESS:
		func_02387C(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_0236FC(uint32_t d3, uint16_t d7, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t d1 = *p_d1;
	uint32_t ignored = 0;
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023706, 0x10u + (uint32_t)(int16_t)d7);
	switch (jump_target)
	{
	case func_0237FE_ADDRESS:
		func_0237FE(d3, a0, a2, p_d4, p_d5, p_d6, p_a5);
		break;
	case func_023844_ADDRESS:
		func_023844(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02387C_ADDRESS:
		func_02387C(d3, a0, a2, &d1, p_d4, p_d5, p_d6, p_a1, p_a5);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, &ignored, p_a1);
		break;
	}
	*p_d1 = (*p_d1 & 0xFFFF0000u) | (d1 & 0xFFFFu);
}

void func_023728(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a1, uint32_t *p_a5)
{
	uint32_t jump_target = 0;

	jump_target = TABLE32(state_handlers_023732, 0x10u + (uint32_t)(int16_t)*p_d7);
	switch (jump_target)
	{
	case func_0237A6_ADDRESS:
		func_0237A6(d3, a0, a2, p_d4, p_d5, p_d6, p_d7, p_a5);
		break;
	case func_023856_ADDRESS:
		*p_a1 = func_023856(a0, *p_a1);
		break;
	case func_023874_ADDRESS:
		func_023874();
		break;
	case func_023876_ADDRESS:
		func_023876(a0);
		break;
	case func_02387A_ADDRESS:
		func_02387A();
		break;
	case func_02388C_ADDRESS:
		func_02388C(a0, p_d7, p_a1);
		break;
	case func_023926_ADDRESS:
		func_023926(a0);
		break;
	case func_023942_ADDRESS:
		func_023942(a0, p_d7, p_a1);
		break;
	}
}

void func_023754(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xEu);
	io_write8(a0 + 0x6Cu, 0x54u);
	a6 = part_records_023834_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_02376A(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xFu);
	io_write8(a0 + 0x6Cu, 0x55u);
	a6 = part_records_023834_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_02377E(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xCu);
	io_write8(a0 + 0x6Cu, 0x52u);
	a6 = part_records_023834_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_023792(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xDu);
	io_write8(a0 + 0x6Cu, 0x54u);
	a6 = part_records_023834_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_0237A6(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t a6 = 0;

	io_write8(a0 + 0x43u, 0xBu);
	io_write8(a0 + 0x6Cu, 0x54u);
	a6 = part_records_023834_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, p_d7, p_a5);
}

void func_0237BA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xEu);
	io_write8(a0 + 0x6Cu, 0x52u);
	a6 = part_records_02383c_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_0237CE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0, ignored = 0;

	io_write8(a0 + 0x43u, 0xFu);
	io_write8(a0 + 0x6Cu, 0x53u);
	a6 = part_records_02383c_ADDRESS;
	func_0237E0(d3, a0, a2, a6, p_d4, p_d5, p_d6, &ignored, p_a5);
}

void func_0237E0(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a5)
{
	uint32_t ignored = 0;

	io_write32(a0 + 0x4Cu, 0x37416u);
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	*p_d6 = 0u;
	*p_d7 = 0xFFFFFFEFu;
	func_0470E8(d3, a0, a2, p_d4, p_d5, p_d6, p_d7, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_0237EA(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0;

	io_write8(a0 + 0x43u, 0xEu);
	io_write8(a0 + 0x6Cu, 0x52u);
	a6 = part_records_02383c_ADDRESS;
	func_023810(d3, a0, a2, a6, p_d4, p_d5, p_d6, p_a5);
}

void func_0237FE(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t a6 = 0;

	io_write8(a0 + 0x43u, 0xFu);
	io_write8(a0 + 0x6Cu, 0x53u);
	a6 = part_records_02383c_ADDRESS;
	func_023810(d3, a0, a2, a6, p_d4, p_d5, p_d6, p_a5);
}

void func_023810(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t a6, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t d7 = 0, ignored = 0;

	io_write32(a0 + 0x4Cu, 0x3F67Cu);
	func_013CDC(a0, p_d4, &ignored, &a6);
	io_write8(a0 + 6u, 8u);
	*p_d6 = 0u;
	d7 = 0xFFFFFFEFu;
	func_0470E8(d3, a0, a2, p_d4, p_d5, p_d6, &d7, p_a5);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
}

void func_023844(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint16_t d0 = 0, d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0;

	d0 = 0u;
	d1 = 0xFFEFu;
	func_047064(d0, d1, d3, a0, a2, 0u, p_d4, p_d5, &ignored, &ignored_2);
	func_0238E4(d3, a0, a2, p_d4, p_d5, &d6, p_a5);
	*p_a1 = func_023856(a0, *p_a1);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

uint32_t func_023856(uint32_t a0, uint32_t a1)
{
	uint16_t t1 = 0;

	a1 = func_0238A0(a0, a1);
	if (io_read16(a0 + 0x32u) != 0u)
	{
		t1 = io_read16(a0 + 0x32u);
		io_write16(a0 + 0x32u, t1 - 1u);
		if (t1 != 1u)
		{
			func_02387A();
			return a1;
		}
	}
	io_write8(a0 + 3u, io_read8(a0 + 3u) | 0x80u);
	io_write16(a0 + 0x32u, 0x3Cu);
	io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) + 1u);
	func_023874();
	return a1;
}

void func_023874(void)
{
}

void func_023876(uint32_t a0)
{
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	func_02387A();
}

void func_02387A(void)
{
}

void func_02387C(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d1, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5)
{
	uint16_t d0 = 0, d1 = 0;
	uint32_t d6 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = 0u;
	d1 = 0xFFEFu;
	func_047064(d0, d1, d3, a0, a2, 0u, p_d4, p_d5, &ignored, &ignored_2);
	func_0238E4(d3, a0, a2, p_d4, p_d5, &d6, p_a5);
	func_02388C(a0, &ignored_3, p_a1);
	*p_d1 = (*p_d1 & 0xFFFF0000u) | d1;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_02388C(uint32_t a0, uint32_t *p_d7, uint32_t *p_a1)
{
	uint16_t t1 = 0;

	*p_a1 = func_0238A0(a0, *p_a1);
	if (io_read16(a0 + 0x32u) == 0u)
		func_0239FE(a0, p_d7, p_a1);
	else
	{
		t1 = io_read16(a0 + 0x32u);
		io_write16(a0 + 0x32u, t1 - 1u);
		if (t1 != 1u)
			func_02387A();
		else
			func_0239FE(a0, p_d7, p_a1);
	}
}

uint32_t func_0238A0(uint32_t a0, uint32_t a1)
{
	uint8_t t1 = 0;

	if (io_read8(a0 + 0x72u) != 0u)
	{
		t1 = io_read8(a0 + 0x72u);
		io_write8(a0 + 0x72u, t1 - 1u);
		if (t1 == 1u)
		{
			io_write8(a0 + 0x2Au, io_read8(a0 + 0x2Au) + 1u);
			io_write8(a0 + 0x72u, 2u);
			a1 = scale_steps_0238d2_ADDRESS;
			io_write8(a0 + 0xFu, scale_steps_0238d2[io_read8(a0 + 0x2Au) & 0xFu]);
			io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
		}
		return a1;
	}
	io_write8(a0 + 0x2Au, io_read8(a0 + 0x2Au) + 1u);
	io_write8(a0 + 0x72u, 2u);
	a1 = scale_steps_0238d2_ADDRESS;
	io_write8(a0 + 0xFu, scale_steps_0238d2[io_read8(a0 + 0x2Au) & 0xFu]);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	return a1;
}

void func_0238E4(uint32_t d3, uint32_t a0, uint32_t a2, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a5)
{
	uint32_t carry = 0, extend = 0;
	uint32_t d6 = 0, d7 = 0;

	if (io_read8(a0 + 0x75u) != 0u)
	{
		func_01CAE4(a0);
		d6 = 0u;
		d7 = 0xFFEFu;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry)
		{
			io_write16(a0 + 0x7Eu, 0u);
			io_write16(a0 + 0x7Cu, 0u);
			io_write8(a0 + 0x75u, 0u);
		}
	}
	else
	{
		d6 = 0u;
		d7 = 0xFFEFu;
		func_047226(d3, a0, a2, 0u, p_d4, p_d5, &d6, &d7, p_a5, &carry, &extend);
		if (carry == 0u)
		{
			io_write16(a0 + 0x7Eu, 0xFFC0u);
			io_write8(a0 + 0x75u, io_read8(a0 + 0x75u) + 1u);
		}
	}
	*p_d6 = (*p_d6 & 0xFFFF0000u) | (d6 & 0xFFFFu);
}

void func_023926(uint32_t a0)
{
	uint8_t t1 = 0;

	io_write8(a0 + 0xFu, io_read8(a0 + 0xFu) + 1u);
	io_write8(a0 + 0x16u, io_read8(a0 + 0x16u) | 1u);
	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
	{
		io_write8(a0 + 0x74u, 0x10u);
		io_write8(a0 + 0x31u, io_read8(a0 + 0x31u) - 1u);
	}
}

void func_023942(uint32_t a0, uint32_t *p_d7, uint32_t *p_a1)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x74u);
	io_write8(a0 + 0x74u, t1 - 1u);
	if (t1 == 1u)
		func_0239FE(a0, p_d7, p_a1);
}

uint32_t func_02394C(uint32_t count, uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x31u) >= 0 && (io_read8(a0 + 0x60u) & 1u) == 0u)
		return count;
	if ((io_read8(a0 + 0x6Fu) & 0xFu) == 0xBu)
	{
		io_write32(a0 + 0x4Cu, 0x37416u);
		io_write8(a0 + 0x13u, 0x1Au);
		io_write8(a0 + 0x2Bu, 0u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 2u);
		return func_023A38(count, a0);
	}
	io_write8(a0 + 0x31u, 1u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	return count;
}

void func_023992(uint32_t a0)
{
	if ((int8_t)io_read8(a0 + 0x31u) >= 0 && (io_read8(a0 + 0x60u) & 1u) == 0u)
		return;
	if ((io_read8(a0 + 0x6Fu) & 0xFu) != 0xBu)
	{
		io_write8(a0 + 0x31u, 1u);
		io_write8(a0 + 0x60u, 0u);
		io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
		return;
	}
	io_write8(a0 + 0x13u, 0x1Du);
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 2u);
	io_write8(a0 + 0x31u, 0xFDu);
	io_write8(a0 + 0x8Fu, 8u);
	io_write8(a0 + 0x74u, 0x20u);
	io_write8(a0 + 0x16u, 0u);
	io_write8(a0 + 0x60u, 0u);
	io_write8(a0 + 0xECu, 0x3Fu);
	io_write8(a0 + 0x86u, 0x40u);
	io_write8(a0 + 0x83u, io_read8(a0 + 0x83u) & 0x7Fu);
}

void unreached_0239f6(uint32_t a0)
{
	uint32_t ignored = 0, ignored_2 = 0;

	if ((int8_t)mem_read8(a0 + 0x31u) >= 0)
		return;
	func_0239FE(a0, &ignored, &ignored_2);
}

void func_0239FE(uint32_t a0, uint32_t *p_count, uint32_t *p_a1)
{
	uint32_t a1 = 0, count = 0;
	uint16_t t1 = 0;

	a1 = a0;
	count = io_read8(a0 + 0x21u);
	count = (uint8_t)(count - 1u);
	do
	{
		io_write16(a1, 0u);
		io_write16(a1 + 2u, 0u);
		io_write16(a1 + 0x60u, 0u);
		io_write16(a1 + 6u, 0u);
		io_write16(a1 + 0x22u, 0u);
		t1 = count - 1u;
		count = t1;
		a1 += 0x80u;
	} while (t1 != 0xFFFFu);
	*p_count = count;
	*p_a1 = a1;
}

uint32_t func_023A26(uint32_t count, uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x1Cu);
	return func_023A34(count, a0);
}

uint32_t func_023A2E(uint32_t count, uint32_t a0)
{
	io_write8(a0 + 0x13u, 0x1Bu);
	return func_023A34(count, a0);
}

uint32_t func_023A34(uint32_t count, uint32_t a0)
{
	io_write8(a0 + 0x71u, io_read8(a0 + 0x71u) + 1u);
	return func_023A38(count, a0);
}
