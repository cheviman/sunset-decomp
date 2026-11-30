/**
 *    Name:        game_30.c
 *    Description: the game's functions, part 30 (in the order of their 68000 addresses)
 *    Version:     0.1.0
 *    Created:     29-11-2026
 *    Modified:    30-11-2026
 *    Author:      Sebastian Toyos
 *
 *    Sunset Riders (arcade, Konami 1991): the game's 68000 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */
#include "game.h"

uint32_t func_056FF6(uint32_t d1, uint32_t a0)
{
	uint16_t d0 = 0;

	d0 = data_0682d6[io_read8(a0 + 0x20u) & 3u];
	io_write16(a0 + 0xE0u, d0);
	d1 = (d1 & ~0xFFFFu) | 0x200u;
	if (d0 < io_read16(a0 + 0x50u))
		d1 = (d1 & ~0xFFFFu) | 0xFE00u;
	io_write16(a0 + 0x78u, d1);
	io_write16(a0 + 0x7Au, 0u);
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0xD4u, 0u);
	io_write8(a0 + 0xE5u, 0u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB3FDu);
	return d1;
}

void func_057054(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;

	if ((int8_t)unk_10611E < 0)
		func_057082(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_a6);
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - io_read16(a0 + 0xE0u));
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 2u);
		if ((uint16_t)d0 < 4u)
		{
			io_write16(a0 + 0x78u, 0u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
	}
	*p_d0 = d0;
}

void func_057078(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	if ((int8_t)unk_10611E < 0)
		func_057082(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_count_3, p_a6);
}

void func_057082(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t carry = 0;
	uint32_t a0_2 = 0, a1 = 0, d0 = 0, d1_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write16(a0 + 0x1ECu, io_read16(a0 + 0xECu));
	io_write8(a0 + 0x3Bu, 1u);
	d0 = (uint16_t)(io_read16(a0 + 0xECu) - 0xCDu);
	if (d0 >= 8u)
	{
		d0 = (uint16_t)(d0 - 0x51u);
		if (d0 >= 8u)
			d0 = (uint16_t)(d0 - 0x11u);
	}
	d0 = (uint16_t)(d0 + 0x137u);
	d1 = (d1 & ~0xFFu) | io_read8(a0 + 0xAu);
	d1 = d1 & ~0xFF00u;
	func_055500(a0, &d0, &d1, p_d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, &d0, &d1, p_d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0xECu);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x137u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 1u);
	d0 = d0 & ~0xFFF8u;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 << 2);
	io_write32(a0 + 0x48u, steve_scripts_82_ADDRESS + (uint16_t)d0);
	io_write16(a0 + 0x78u, 0x600u);
	io_write16(a0 + 0xD4u, 0u);
	io_write8(a0 + 0xE5u, 0u);
	io_write8(a0 + 0x35u, 0x10u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xB3F5u);
	carry = func_054C78(a0);
	a1 = a0 + 0x100u;
	io_write8(a1 + 0x3Bu, 3u);
	io_write16(a1 + 0x22u, io_read16(a0 + 0x22u));
	io_write8(a1 + 0x35u, 0x11u);
	io_write16(a1 + 2u, io_read16(a0 + 2u));
	io_write8(a1 + 6u, 0x20u);
	io_write16(a1 + 0x10u, io_read16(a0 + 0x10u));
	io_write16(a1 + 0x14u, io_read16(a0 + 0x14u));
	io_write8(a1 + 0x38u, io_read8(a0 + 0x38u));
	io_write32(a1 + 0x4Cu, io_read32(a0 + 0x4Cu));
	io_write32(a1 + 0xA4u, io_read32(a0 + 0xA4u));
	io_write8(a1 + 0x20u, io_read8(a0 + 0x20u));
	io_write8(a1 + 0x2Du, io_read8(a0 + 0x2Du));
	io_write8(a0 + 0x2Cu, 0u);
	*p_d2 = func_050BDC(d0, d1, *p_d2, a0, a1);
	io_write16(a1 + 0x78u, 0x180u);
	io_write16(a1 + 0x7Au, 0u);
	io_write16(a1 + 0x7Cu, 0x400u);
	io_write16(a1 + 0x7Eu, 0xFFC0u);
	io_write16(a1 + 0xAEu, 0xFFDFu);
	io_write16(a1 + 0xB0u, 8u);
	a0_2 = a1;
	d0 = 0x14u;
	func_0554D4(a0_2, &d0, &ignored_5, p_d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_05022E(a0_2, &d0, &d1_2, p_d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_6, &ignored_3, &ignored_4, p_a6);
	io_write8(a0_2 + 0xBu, 0u);
	func_056F28(a0_2);
	*p_d0 = d0;
	*p_d1 = d1_2;
}

void func_05719E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (io_read16(a0 + 0x50u) < 0x1DCu)
		return;
	io_write16(a0 + 0x78u, 0u);
	count = 0x153u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	func_05992E(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0571C2(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_0573C4(a0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		return;
	func_055D36(a0);
	*p_d6 &= ~0xFFFFu;
	d7 = io_read16(a0 + 0xAEu);
	*p_d0 &= ~0xFFu;
	func_05A022(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a2, &ignored, &ignored_2, p_a6, &carry);
	if (carry == 0u)
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	func_054EBC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored_3, &ignored_2, p_a6);
	io_write8(a0 + 0x2Cu, 0u);
	io_write8(a0 + 0x34u, 2u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_01CCD6(a0);
	io_write16(a0 + 0xD4u, 0u);
	io_write8(a0 + 0xE5u, 0u);
	io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x2000u);
}

void func_05721A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	func_0573C4(a0);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x93FDu);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057240(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t a0 = *p_a0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0573C4(a0);
	if (io_read16(a0 - 0x88u) != 0u)
		return;
	a0 -= 0x100u;
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x81u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x68Bu);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0x3FFFu);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x3Bu, 5u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	io_write32(a0 + 0x50u, io_read32(a0 + 0x150u));
	io_write32(a0 + 0x54u, io_read32(a0 + 0x154u));
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, 0x2Du);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_a0 = a0;
}

void func_05728E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write16(a0 + 0xACu, *p_d6);
	d0 = (d0 & ~0xFFFFu) | 0x200u;
	d1 = 0u;
	if ((int16_t)io_read16(a0 + 0x50u) >= 0 && (uint16_t)*p_d6 < io_read16(a0 + 0x50u))
	{
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
		d1 = 0x10u;
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0xBu, d1);
	d0 = (d0 & ~0xFFFFu) | 0xAu;
	func_055216(a0, &d0, &d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d0 = (d0 & ~0xFFFFu) | 9u;
	if (io_read8(a0 + 0x20u) == 3u && unk_104300 == 4u && io_read8(a0 + 0xCDu) != 0u)
		d0 = (d0 & ~0xFFFFu) | 0x77u;
	func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, &ignored_2, p_a2, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0x35u, 0x14u);
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0572E8(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;

	func_05872A(a0, p_d0, &carry);
	if (carry)
		func_0573E0(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057342(uint32_t a0, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a1)
{
	uint16_t d4 = 0, d5 = 0;
	uint32_t a1 = 0;

	a1 = data_0682de_ADDRESS;
	if (unk_104300 == 6u)
		a1 = data_0682fe_ADDRESS;
	a1 += (uint16_t)((uint32_t)io_read8(a0 + 0x20u) << 3);
	d4 = DATA16(a1);
	io_write16(a0 + 0x50u, d4);
	a1 += 2u;
	d5 = DATA16(a1);
	io_write16(a0 + 0x54u, d5);
	a1 += 2u;
	*p_d4 = (*p_d4 & 0xFFFF0000u) | d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | d5;
	*p_a1 = a1;
}

void func_057398(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a2, uint32_t *p_a6, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint32_t zero = 0, negative = 0, overflow = 0, extend = 0;
	uint32_t d0 = 0, d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d6 = 8u;
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
		d6 = (uint16_t)(0u - d6);
	d7 = io_read16(a0 + 0xAEu);
	d0 = 0u;
	func_05A022(a0, &d0, &ignored, p_d2, p_d3, p_d4, p_d5, &d6, &d7, p_a2, &ignored_2, &ignored_3, p_a6, &carry);
	if (carry)
	{
		carry = (uint8_t)*p_d3 < 3u;
		if ((uint8_t)*p_d3 == 3u)
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry) & 0xFEu & 1u;
		else
			carry = ((extend << 4) | (negative << 3) | (zero << 2) | (overflow << 1) | carry | 1u) & 1u;
	}
	*p_d6 = d6;
	*p_carry = carry;
}

void func_0573C4(uint32_t a0)
{
	func_014346(0u, a0);
}

void func_0573CA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint16_t t1 = 0;

	t1 = io_read16(a0 + 0x54u);
	*p_d0 = (*p_d0 & ~0xFFFFu) | t1;
	if ((int16_t)t1 < 0 || (uint16_t)*p_d0 < io_read16(a0 + 0xACu))
	{
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0xACu));
	func_0573E0(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0573E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_0519C6(a0);
	func_01CCD6(a0);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	if (unk_104318 != 0u)
		carry = func_054C78(a0);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	func_057460(a0);
	if (unk_104318 == 0u)
	{
		io_write8(a0 + 0x6Cu, 1u);
		func_04F8BE(a0);
		func_057518(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_a6);
	}
	else
	{
		io_write8(a0 + 0x34u, 1u);
		if (io_read8(a0 + 0x35u) != 0x2Cu && unk_104300 == 1u && (uint16_t)(unk_106036 >> 16u) < 0x1480u)
		{
			io_write8(a0 + 0x34u, 0x30u);
			a3 = unk_106119_ADDRESS;
			unk_106119 &= ~2u;
			func_04E292(a3, p_d1, &d2, &ignored_5);
			func_0519C6(a0);
		}
		io_write8(a0 + 0x35u, 0x16u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void unreached_057458(uint32_t d4, uint32_t a0)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	mem_write8(a0 + 0x35u, 0x2Cu);
	func_0573E0(a0, &ignored, &ignored_2, &ignored_3, &ignored_4, &d4, &ignored_5, &ignored_6);
}

void func_057460(uint32_t a0)
{
	uint8_t d0 = 0, d1 = 0;

	d0 = io_read8(a0 + 0xBu) & 0x10u;
	io_write8(a0 + 0x25u, (d0 >> 2) + 2u);
	d1 = (uint8_t)(((uint32_t)d0 << 3) + 0x40u);
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xCCu, d1);
}

void func_057482(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_057490(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 2u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057490(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_d7, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint8_t d1 = 0;
	uint16_t d0 = 0;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint32_t stack = 0;

	a1 = func_0574EC();
	d0 = (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 3);
	a1 += d0;
	d1 = mem_read8(a1);
	a1++;
	io_write8(a0 + 0xBu, mem_read8(a1 + 1u + d0));
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xCCu, d1);
	io_write8(a0 + 0x25u, d1 >> 5);
	io_write8(a0 + 0xBu, mem_read8(a1));
	a1++;
	count = mem_read16(a1);
	stack = a1 + 2u;
	func_0554D4(a0, &count, &ignored, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	*p_d0 = mem_read32(stack);
	func_055532(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_d7, &ignored_6, &ignored_4, p_a5, p_a6, &carry);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0574D4(void)
{
}

void unreached_0574d6(uint32_t d4, uint32_t a0)
{
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0;

	a1 = func_0574EC();
	count = mem_read16(a1 + 2u + (uint16_t)((mem_read8(a0 + 0x20u) & 3u) << 2));
	func_0554D4(a0, &count, &ignored, &ignored_2, &ignored_3, &d4, &ignored_4, &ignored_5, &ignored_6, &ignored_7, &ignored_8);
}

uint32_t func_0574EC(void)
{
	uint32_t a1 = 0;

	a1 = data_06831e[unk_104300];
	return a1;
}

void func_057504(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	if (unk_104318 == 0u)
		func_05750C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05750C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	io_write8(a0 + 0x6Cu, 1u);
	func_0519C6(a0);
	func_057518(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057518(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x31u, 3u);
	io_write8(a0 + 0x6Cu, 1u);
	io_write8(a0 + 0x35u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x178u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
	io_write8(a0 + 0x12u, 0u);
	func_057460(a0);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write16(a0 + 0xB0u, 8u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057558(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d4 = *p_d4;
	uint16_t d5 = (uint16_t)*p_d5;
	uint32_t d6 = *p_d6;
	uint16_t d7 = 0;
	uint32_t a1 = 0, d5_2 = 0, d6_2 = 0;

	if (unk_1060AD == 0u)
		return;
	unk_10611E = 0u;
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 0x81u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x60Bu);
	io_write8(a0 + 0x35u, 0x14u);
	io_write8(a0 + 6u, 0x20u);
	io_write8(a0 + 0x3Bu, 5u);
	io_write16(a0 + 0x68u, 0u);
	io_write16(a0 + 0x6Au, 0u);
	func_057342(a0, &d4, &d5_2, &a1);
	d6_2 = mem_read16(a1);
	d7 = mem_read16(a1 + 2u);
	io_write16(a0 + 0xACu, d7);
	d4 = (d4 & ~0xFFFFu) | (uint16_t)(d4 + 0x10u);
	d6_2 = (uint16_t)(d6_2 + 0x10u - d4);
	d7 = (uint16_t)(d7 + 0x10u - (d5_2 + 0x10u));
	func_056BA6(d7, a0, p_d0, p_d1, &d2, p_d3, &d4, &d5_2, &d6_2, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5_2 & 0xFFFFu);
	*p_d6 = d6_2;
}

void func_057564(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x2Cu, 0u);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057574(void)
{
}

void func_057576(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t a1 = 0, d2 = 0;

	a1 = unk_106158;
	func_05757C(a0, a1, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05757C(uint32_t a0, uint32_t a1, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d1 = *p_d1;
	uint32_t carry = 0;
	uint16_t d0 = 0;
	uint32_t d2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	d0 = 0x180u;
	d1 &= ~0xFFu;
	d2 = mem_read16(a1 + 0x50u);
	if (d2 < io_read16(a0 + 0x50u))
	{
		d0 = (uint16_t)(0u - d0);
		d1 |= 0x10u;
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0xBu, d1);
	*p_d0 = 0x61u;
	func_055216(a0, p_d0, &d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	*p_d0 = 0x24u;
	func_05524C(a0, p_d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0575B2(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	a1 = unk_106158;
	d0 = (d0 & ~0xFFFFu) | mem_read16(a1 + 0x50u);
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - io_read16(a0 + 0x50u));
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 4u);
	if ((uint16_t)d0 < 5u)
	{
		io_write16(a0 + 0x50u, mem_read16(a1 + 0x50u) - 8u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x10u);
		io_write8(a0 + 0x34u, 0x10u);
		io_write16(a0 + 0x78u, 0u);
		io_write8(a0 + 0xBu, 0u);
		count = 0x21u;
		func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
		func_055526(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0575FE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	count = 0x154u;
	func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
	*p_d0 = 0x59u;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_6, &ignored_3, &ignored_4, p_a6, &carry);
	d7 = 0x43u;
	*p_a6 = func_00B18C(d7, *p_a6);
	io_write8(a0 + 0x34u, 0x4Eu);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05762C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0552D6(a0, p_d0, &d2, &d5, &ignored, &ignored_2, p_a6);
	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x155u;
	func_05552E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored, &ignored_2, p_a6);
	mem_write8(unk_106158 + 0x42u, 1u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_057654(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 0x31u) != 5u)
		return;
	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
	*p_d0 = 0x59u;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
	io_write8(a0 + 0xACu, 2u);
	io_write8(a0 + 0x34u, 0x42u);
	d7 = 0x44u;
	*p_a6 = func_00B18C(d7, *p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_05768C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0, t2 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		t2 = io_read8(a0 + 0xACu);
		io_write8(a0 + 0xACu, t2 - 1u);
		if (t2 == 1u)
		{
			mem_write8(unk_106158 + 0x42u, 1u);
			func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_7, &ignored_2, &ignored_3, p_a6);
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x10u);
			io_write8(a0 + 0x34u, 0x10u);
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		}
		else
		{
			io_write8(a0 + 0x34u, 0x54u);
			d7 = 0x45u;
			func_00B18C(d7, *p_a6);
			func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
			*p_d0 = 0x59u;
			func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
		}
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_0576DC(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		mem_write8(unk_106158 + 0x42u, 1u);
		io_write8(a0 + 0x35u, 0x1Bu);
	}
}

void func_0576F6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint16_t d2 = (uint16_t)*p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0, d2_2 = 0;

	func_05770E(a0, &a1, &carry);
	if (carry)
	{
		io_write32(a0 + 0xDCu, a1);
		io_write8(a0 + 0x35u, 0x25u);
		return;
	}
	func_05757C(a0, a1, p_d0, p_d1, &d2_2, p_d3, p_d4, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2_2 & 0xFFFFu);
}

void func_0576FE(uint32_t a0)
{
	uint32_t carry = 0;
	uint32_t a1 = 0;

	func_05770E(a0, &a1, &carry);
	if (carry)
	{
		io_write32(a0 + 0xDCu, a1);
		io_write8(a0 + 0x35u, 0x25u);
	}
}

void func_05770E(uint32_t a0, uint32_t *p_a1, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;

	*p_a1 = unk_10615C;
	carry = (uint16_t)(mem_read16(*p_a1 + 0x50u) - io_read16(a0 + 0x50u) + 0x20u) < 0x40u;
	*p_carry = carry;
}

void func_057726(uint32_t a0)
{
	if (mem_read8(io_read32(a0 + 0xDCu) + 0x31u) == 1u)
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
}

void func_057738(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_054CDC(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x35u, 0x2Bu);
}

void func_05774C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t ignored = 0, ignored_2 = 0;

	func_055F5A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, p_a6);
	if (io_read8(a0 + 0x35u) != 0x2Au)
		io_write16(a0 + 0x7Eu, 0xFFC0u);
}

void func_057762(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	func_055FC8(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_4, p_a6);
	if (io_read8(a0 + 0x35u) == 3u)
		io_write8(a0 + 0x35u, 0x2Cu);
	*p_a0 = a0;
}

void func_05777E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, 0x1Cu);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x93FDu);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05779C(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t d6 = *p_d6;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t d0_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0x3FFFu);
	func_053E66(a5, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7, &a0, &a2, p_a6);
	io_write8(a0 + 0xBu, 0u);
	io_write8(a0 + 0x25u, 2u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x40u);
	if ((io_read8(a0 + 0x23u) & 0x80u) == 0u)
	{
		func_053D2A(a0, &ignored, &carry);
		d0 = 0u;
		func_055216(a0, &d0, p_d1, p_d2, &ignored_2, p_d4, &d6, &ignored_3, &a2, &ignored_4, &ignored_5, p_a6);
		if (io_read8(a0 + 0x2Cu) == 0u)
		{
			d0 = 0x24u;
			func_05524C(a0, &d0, p_d1, p_d2, &d3, p_d4, &d6, &ignored_3, &a2, &ignored_4, &ignored_5, p_a6, &carry);
		}
		else if (io_read8(a0 + 0x17u) == 0xFFu)
		{
			io_write8(a0 + 0x75u, 8u);
			func_054346(a0, &d0, p_d1, p_d2, &d3, p_d4, &d6, &ignored_3, &a2, &ignored_4, &ignored_5, p_a6, &carry);
		}
		else
			func_055518(a0, &d0, p_d1, p_d2, &d3, p_d4, &d6, &ignored_3, &ignored_4, &ignored_5, p_a6);
	}
	func_057976(a0, &d0, &d6);
	io_write16(a0 + 0xACu, d6);
	if ((int16_t)io_read16(a0 + 0x50u) < 0)
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 0x100u);
	else
	{
		d0 = (d0 & ~0xFFFFu) | 0x180u;
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - io_read16(a0 + 0x50u));
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + 2u);
		if ((uint16_t)d6 >= 5u)
		{
			if ((int16_t)(d6 - 5u) < 0)
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - 0x100u);
			else
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 + 0x100u);
		}
	}
	io_write16(a0 + 0x78u, d0);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0x12u, 3u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8080u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDEFEu);
	if ((io_read8(a0 + 0x36u) & 0x10u) != 0u)
	{
		func_0578F4(a2, &d0, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &a0, p_a6);
		io_write16(a0 + 0x78u, io_read16(a0 + 0x78u) + 0x100u);
	}
	else
	{
		d6 = 0u;
		d7_2 = io_read16(a0 + 0xAEu);
		d0_2 = 0u;
		func_05A022(a0, &d0_2, p_d1, p_d2, &d3, p_d4, p_d5, &d6, &d7_2, &a2, &ignored_6, &ignored_5, p_a6, &carry);
		if (carry)
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7_2);
			d3 = d3 & ~0xF0u;
			if ((uint8_t)d3 == 1u)
				io_write8(a0 + 0x7Cu, io_read8(a0 + 0x78u));
		}
		d0 = func_0581D2((uint16_t)d3, a0);
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_d6 = d6;
	*p_a0 = a0;
}

void func_057880(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d3 = *p_d3;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	func_053E66(a5, p_d0, p_d1, p_d2, &d3, p_d4, p_d5, &ignored, &d7, &a0, &a2, p_a6);
	io_write16(a0 + 0x7Cu, 0u);
	*p_d6 = 8u;
	d7_2 = io_read16(a0 + 0xAEu);
	*p_d0 &= ~0xFFu;
	func_05A022(a0, p_d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &d7_2, &a2, &ignored_2, &ignored_3, p_a6, &carry);
	if (carry == 0u)
		func_0578F4(a2, p_d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &a0, p_a6);
	else
	{
		d3 = d3 & ~0xF0u;
		if ((uint8_t)d3 == 3u)
			func_0578F4(a2, p_d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &a0, p_a6);
		else
		{
			io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7_2);
			if ((uint8_t)d3 == 1u)
				io_write8(a0 + 0x7Cu, io_read8(a0 + 0x78u));
			*p_d0 = func_0581D2((uint16_t)d3, a0);
			func_05790C(a0, p_d0, p_d2, &d3, p_d4, p_d5, p_d6, p_a6);
			func_05872A(a0, p_d0, &carry);
			if (carry)
			{
				io_write16(a0 + 0x78u, 0x180u);
				if (io_read16(a0 + 0x7Cu) != 0u)
					io_write16(a0 + 0x7Cu, io_read16(a0 + 0x78u));
			}
			if (unk_1060AD != 0u)
			{
				unk_10611E = 0u;
				func_0578E0(p_d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &a0, p_a6);
			}
		}
	}
	*p_d3 = d3;
	*p_a0 = a0;
}

void func_0578E0(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t a2 = 0;

	*p_d6 = (*p_d6 & ~0xFFFFu) | io_read16(a0 + 0xACu);
	func_05728E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &a2, p_a6);
	io_write8(a0 + 0x35u, 0x2Fu);
	*p_a0 = a0;
	func_05799A(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
}

void func_0578F4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	func_057BE0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
	io_write16(a0 + 0x78u, 0x100u);
	io_write8(a0 + 0x35u, 0x31u);
	*p_a0 = a0;
}

void func_05790C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t a1 = 0, a2 = 0, d1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if (io_read8(a0 + 0x75u) == 0u)
	{
		func_0552D6(a0, &d0, &d2, &d5, &ignored, &ignored_2, p_a6);
		d0 = LINKED(d0, io_read16(a0 + 0xECu));
		d0 = LINKED(d0, (uint16_t)(d0 - 5u));
		if ((uint8_t)d0 < 6u)
		{
			a1 = data_06837e_ADDRESS;
			a2 = steve_scripts_36_ADDRESS;
			if (io_read8(a0 + 0x20u) == 2u && (io_read8(a0 + 0x27u) & 2u) != 0u)
			{
				a1 = data_06838a_ADDRESS;
				a2 = bob_scripts_37_ADDRESS;
			}
			d2 = (uint16_t)(d0 + 1u);
			if (d2 == 6u)
				d2 = 0u;
			d2 = (uint16_t)(d2 << 2);
			io_write32(a0 + 0xC8u, a2 + (int16_t)d2);
			d0 = LINKED(d0, (uint16_t)(d0 << 1));
			d0 = LINKED(d0, DATA16(a1 + (int16_t)d0));
			d1 = io_read8(a0 + 0xAu);
			func_05553E(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored, &ignored_2, p_a6, &carry);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_057976(uint32_t a0, uint32_t *p_d0, uint32_t *p_d6)
{
	uint16_t d0 = 0, d6 = 0;

	d0 = (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 2);
	d6 = mem_read16(TABLE32(data_067a16, (uint32_t)(int16_t)((uint32_t)(int8_t)unk_104300 << 2)) + d0);
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_d6 = (*p_d6 & 0xFFFF0000u) | d6;
}

void func_05799A(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint16_t d6_2 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_05872A(a0, &d0, &carry);
	if (carry)
		func_0573E0(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_a6);
	else
	{
		if (io_read16(a0 + 0x78u) == 0u)
		{
			d6_2 = io_read16(a0 + 0xACu);
			d0 = (d0 & ~0xFFFFu) | 0x200u;
			d1 = 0u;
			if ((int16_t)io_read16(a0 + 0x50u) >= 0 && d6_2 < io_read16(a0 + 0x50u))
			{
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
				d1 = 0x10u;
			}
			io_write16(a0 + 0x78u, d0);
			io_write8(a0 + 0xBu, d1);
		}
		func_057398(a0, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, p_a6, &carry);
		if (carry == 0u)
		{
			func_0510DA(&d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
			func_057BE0(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_a6);
			d0 = (d0 & ~0xFFFFu) | 0x200u;
			if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
				d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
			io_write16(a0 + 0x78u, d0);
			io_write8(a0 + 0x35u, 0x34u);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_a0 = a0;
}

void func_0579D6(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_a0 = a0;
	func_0579E2(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
}

void func_0579E2(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDFFFu);
	io_write16(a0 + 0x78u, io_read16(a0 + 0xB2u));
	io_write16(a0 + 0x7Cu, io_read16(a0 + 0xB4u));
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
	d7 = 0x1Cu;
	*p_a6 = func_00B18C(d7, *p_a6);
	func_055A2E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_5, &ignored_2, &ignored_4, p_a6, &carry);
	*p_a0 = a0;
}

void func_057A16(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
			func_0519AC(ignored, a0);
			func_057A3A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		}
	}
	*p_a0 = a0;
}

void func_057A3A(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint8_t d7 = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	func_054EBC(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, p_a6);
	io_write8(a0 + 0x34u, 2u);
	func_01CCD6(a0);
	io_write16(a0 + 0xD4u, 0u);
	io_write8(a0 + 0xE5u, 0u);
	io_write8(a0 + 0xFu, 0u);
	io_write16(a0 + 0xB6u, io_read16(a0 + 0x36u));
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x2000u);
	d7 = 0x10u;
	*p_a6 = func_00B18C(d7, *p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057A70(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x35u, 0x2Du);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x927Du);
	io_write16(a0 + 0x78u, 0x180u);
	*p_a0 = a0;
	func_05779C(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
}

void func_057A92(uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x927Du);
	*p_a0 = a0;
	func_0578E0(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
}

void func_057AA8(uint32_t d7, uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint8_t d7_2 = 0;
	uint16_t d0_2 = 0;
	uint32_t a1 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint32_t stack = 0;

	a1 = io_read32(a0 + 0xDCu);
	if (mem_read8(a1 + 0x31u) == 0xFCu)
	{
		stack = a1;
		func_059EA2(a0, &ignored, &carry);
		a1 = stack;
		d0_2 = 0xAu;
		if ((mem_read8(a1 + 0x26u) & 0x80u) != 0u)
			d0_2 = (uint16_t)(0u - d0_2);
		io_write16(a0 + 0x50u, mem_read16(a1 + 0x50u) + d0_2);
		d7 = func_014526(d7);
		d7 = (d7 & 0x20u) >> 5;
		if ((io_read8(a0 + 0x27u) & shl32(1u, (int)(d7))) != 0u)
			d7 = d7 ^ 1u;
		mem_write8(a1 + 0x43u, d7);
		stack = d7;
		count = 0x157u;
		func_0554D4(a0, &count, p_d1, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
		*p_d0 = 0x5Au;
		func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_3, &ignored_7, &ignored_4, &ignored_5, &ignored_6, &carry);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		d7_2 = (uint8_t)stack;
		if ((io_read8(a0 + 0x27u) & shl32(1u, (int)(d7_2))) != 0u)
		{
			mem_write8(io_read32(a0 + 0xDCu) + 0x43u, 2u);
			func_059E0C(a0, p_d3, p_d4, p_a6);
		}
		else if (d7_2 == 0u)
			func_059D54(a0, p_d3, p_d4, p_a6);
		else
			func_059DB0(a0, p_d3, p_d4, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057B3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t a1 = 0, d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	if (io_read8(a0 + 0x17u) == 0u)
	{
		a1 = io_read32(a0 + 0xDCu);
		mem_write8(a1 + 0x42u, 1u);
		d0_2 = 2u;
		if (mem_read8(a1 + 0x43u) != 0u)
		{
			d0_2 = 3u;
			if (mem_read8(a1 + 0x43u) == 2u)
				d0_2 = 1u;
		}
		func_051E70(a0, &d0_2, &ignored, &d2, &ignored_2, p_d4, p_d5, p_d6, &ignored_3, &ignored_4, &ignored_5, p_a6);
		func_059E68(a0);
		carry = func_054C78(a0);
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0x2Cu, 0u);
		io_write16(a0 + 0x22u, 0u);
		io_write8(a0 + 0x12u, 0u);
		func_057460(a0);
		io_write8(a0 + 0x6Cu, 1u);
		func_04F8BE(a0);
		io_write8(a0 + 0x31u, 3u);
		io_write8(a0 + 0x35u, 0u);
		func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_6, &ignored_7, &ignored_3, &ignored_5, p_a6);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057BAC(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	d1 = (d1 & ~0xFFFFu) | 0x1A0u;
	d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - d0);
	d0 = (d0 & ~0xFFFFu) | unk_106032;
	d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - d1);
	if ((uint16_t)d0 >= 0x4D0u)
	{
		io_write8(a0 + 2u, io_read8(a0 + 2u) & 0xDFu);
		func_0510DA(&d0, &d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		func_057BE0(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		io_write8(a0 + 0x35u, 0x3Au);
		io_write8(a0 + 6u, 0x20u);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_a0 = a0;
}

void func_057BE0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 0x22u, io_read8(a0 + 0x22u) & 0x7Fu);
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
		func_054DDE(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	else
		func_054D9A(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8000u);
}

void func_057C04(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	carry = func_054C78(a0);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x40u);
	io_write8(a0 + 0x25u, 2u);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x137Du);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x100u);
	io_write8(a0 + 0x31u, 3u);
	io_write8(a0 + 0x6Cu, 1u);
	func_04F8BE(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057C54(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	d0 = (d0 & ~0xFFFFu) | 0xAu;
	func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d0 = (d0 & ~0xFFFFu) | 9u;
	func_05524C(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0xBu, 0u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x28u);
	io_write16(a0 + 0xACu, 0x140u);
	io_write16(a0 + 0x78u, 0x200u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_057C88(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, p_a6);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057C88(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;

	func_05872A(a0, p_d0, &carry);
	if (carry)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x14u);
		io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x14u);
		count = 0x21u;
		func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5);
		func_055526(a0, &ignored_6, p_d1, &d2, p_d3, p_d4, p_d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &carry);
		io_write8(a0 + 0x34u, 6u);
		*p_a6 = child_script_057cc8_ADDRESS;
		a4 = a0;
		func_013D4E(a4, p_d0, &d2, p_d3, p_d4, p_d5, p_d6, &ignored_2, &ignored_7, &ignored_3, &ignored_4, p_a6, &extend);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057CD0(uint32_t a0)
{
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
}

void func_057CDC(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t d0_2 = 0, d2_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_053D2A(a0, &d0, &carry);
	io_write16(a0 + 0xAEu, 0xFFDFu);
	d0 = (d0 & ~0xFFFFu) | 0xAu;
	func_055216(a0, &d0, &d1, &d2, &ignored, p_d4, &d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d0 = (d0 & ~0xFFFFu) | 9u;
	func_05524C(a0, &d0, &d1, &d2, p_d3, p_d4, &d6, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &carry);
	*p_a6 = data_057d6a_ADDRESS;
	d6 = (d6 & ~0xFFFFu) | data_057d6a[io_read8(a0 + 0x20u) & 3u];
	io_write16(a0 + 0xACu, d6);
	d0_2 = 0u;
	d1 = (d1 & ~0xFFu) | 0x40u;
	d2_2 = 0x200u;
	if ((uint16_t)d6 < io_read16(a0 + 0x50u))
	{
		d0_2 = 0x10u;
		d1 = (d1 & ~0xFFu) | (uint8_t)(0u - d1);
		d2_2 = (uint16_t)(0u - d2_2);
	}
	io_write8(a0 + 0xBu, d0_2);
	io_write8(a0 + 0x26u, d1);
	io_write8(a0 + 0xCCu, d1);
	io_write16(a0 + 0x78u, d2_2);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	func_057D3E(a0, &d0_2, &d1, &d2_2, p_d3, p_d4, &d6, p_a6);
	*p_d0 = d0_2;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2_2 & 0xFFFFu);
	*p_d6 = d6;
}

void func_057D3E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t count = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	func_05872A(a0, p_d0, &carry);
	if (carry)
	{
		io_write16(a0 + 0x78u, 0u);
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) - 0x14u);
		io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) + 0x14u);
		count = 0x21u;
		func_0554D4(a0, &count, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6);
		func_055526(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057D72(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 2u) != 0u)
		return;
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + 0x14u);
	io_write16(a0 + 0xAEu, io_read16(a0 + 0xAEu) - 0x14u);
	d0 = (d0 & ~0xFFFFu) | 0xAu;
	func_055216(a0, &d0, p_d1, &d2, &ignored, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, &ignored_6);
	d0 = (d0 & ~0xFFFFu) | 9u;
	func_05524C(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6, &carry);
	io_write8(a0 + 0xBu, 0u);
	io_write8(a0 + 0x26u, 0x40u);
	io_write8(a0 + 0xCCu, 0x28u);
	io_write16(a0 + 0x78u, 0x200u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057DBA(uint32_t a0)
{
	if (io_read16(a0 + 0x50u) >= 0x1B0u)
		io_write8(a0 + 0x35u, 0x28u);
}

void func_057DCA(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	if ((int16_t)io_read16(a0 + 0x78u) > 0x200)
		io_write16(a0 + 0x78u, 0x200u);
	d0 = IN_PAGE(d0, io_read8(a0 + 0x20u));
	d0 = LINKED(d0, d0 & 3u);
	d0 = LINKED(d0, (uint16_t)(d0 << 1));
	d0 = LINKED(d0, data_057e4e[(uint16_t)d0 / 2u]);
	d1 = (d1 & ~0xFFFFu) | unk_106032;
	d2 = (d2 & ~0xFFFFu) | 0x1A0u;
	d2 = (d2 & ~0xFFFFu) | (uint16_t)(d2 - io_read16(a0 + 0x50u));
	d1 = (d1 & ~0xFFFFu) | (uint16_t)(d1 - d2);
	if ((uint16_t)d0 <= (uint16_t)d1)
	{
		func_01CCD6(a0);
		func_0501E6(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, &ignored_3, &ignored_6, &ignored_5, &ignored_2, p_a6);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	}
	else if (io_read16(a0 + 0x50u) < 0x140u)
	{
		*p_d6 = (*p_d6 & ~0xFFFFu) | 8u;
		d7 = io_read16(a0 + 0xAEu);
		func_05A022(a0, &d0, &d1, &d2, p_d3, p_d4, p_d5, p_d6, &d7, &a2, &ignored, &ignored_2, p_a6, &carry);
		if (carry == 0u || (uint8_t)*p_d3 == 3u)
		{
			io_write8(a0 + 0x31u, 3u);
			carry = func_054C78(a0);
			func_054D9A(a0, &d0, &d1, &d2, p_d3, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_2, p_a6, &carry);
			io_write8(a0 + 0xBu, 0u);
		}
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = d2;
}

void func_057E56(uint32_t a0)
{
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	io_write16(a0 + 0x50u, data_057e4e[io_read8(a0 + 0x20u) & 3u] - unk_106032 + 0x1A0u);
}

void func_057E80(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	func_054D8C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write8(a0 + 0x35u, 0x47u);
}

void func_057E94(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x35u, 0x47u);
}

void func_057EB4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t a5 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		func_0510DA(&d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			io_write8(a0 + 0x36u, io_read8(a0 + 0x36u) & 0xEFu);
			func_055C4E(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_4, p_a6);
			io_write8(a0 + 0x35u, 0x48u);
			unk_106118 &= 0x7Fu;
			unk_106119 &= 0x7Fu;
			a5 = io_read32(a0 + 0xDCu);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - mem_read16(a5 + 0xCu));
			io_write8(a0 + 0xC2u, d0);
			d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(d0 - mem_read16(a5 + 8u));
			io_write8(a0 + 0xC3u, d0);
		}
	}
	*p_d0 = d0;
	*p_a0 = a0;
}

void func_057F14(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		func_057F3E(a0);
	else
	{
		io_write8(a0 + 0x13u, 0u);
		io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
		func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
		io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
		io_write8(a0 + 0x12u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x937Du);
		func_057F3E(a0);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_057F3E(uint32_t a0)
{
	uint32_t a5 = 0;

	a5 = io_read32(a0 + 0xDCu);
	io_write16(a0 + 0x50u, (int8_t)io_read8(a0 + 0xC2u) + mem_read16(a5 + 0xCu));
	io_write16(a0 + 0x54u, (int8_t)io_read8(a0 + 0xC3u) + mem_read16(a5 + 8u));
}

void func_057F60(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	if (unk_106032 < 0x7B0u)
	{
		func_057F3E(a0);
		return;
	}
	func_054C3E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	io_write8(a0 + 0x35u, 0x4Bu);
	unk_106118 &= 0xDFu;
}

void func_057F86(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		func_055D9E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6);
		io_write8(a0 + 0x35u, 0x4Bu);
	}
	*p_a0 = a0;
}

void func_057FA6(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read16(a0 + 0xD4u);
	*p_d3 = (*p_d3 & ~0xFFFFu) | t1;
	if (t1 == 0u)
	{
		*p_d6 = 0u;
		d7 = 0x2Du;
		*p_d0 &= ~0xFFFFu;
		func_055E9E((uint8_t)*p_d0, a0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a2, &ignored_5, &ignored_4, p_a6, &carry);
		if (carry == 0u)
		{
			return;
		}
	}
	io_write16(a0 + 0x7Eu, 0u);
	io_write16(a0 + 0x7Cu, 0u);
	io_write16(a0 + 0xB6u, *p_d3);
	*p_d0 = 2u;
	func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
}

void func_057FC8(uint32_t a0, uint32_t *p_d2, uint32_t *p_d3)
{
	uint32_t d2 = *p_d2;
	uint32_t d3 = *p_d3;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	func_055EB6(a0, &d2, &d3);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d3 = (*p_d3 & 0xFFFF0000u) | (d3 & 0xFFFFu);
}

void func_057FD4(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_3, &ignored_5, &ignored_4, p_a6, &carry);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_4, p_a6);
			io_write8(a0 + 0x35u, 0x4Eu);
		}
	}
	else if (io_read16(a0 + 0x7Cu) == 0u)
	{
		*p_d0 = 3u;
		func_055216(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
		io_write8(a0 + 0x24u, 0u);
		io_write8(a0 + 6u, 8u);
	}
	*p_a0 = a0;
}

void func_058018(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
		func_058024(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058024(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0x3FFFu);
	io_write8(a0 + 2u, io_read8(a0 + 2u) & ~2u);
	carry = func_054C78(a0);
	io_write8(a0 + 0x13u, 0u);
	unk_104318 = 0u;
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
	func_057460(a0);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	io_write8(a0 + 0x35u, 0u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x178u);
	io_write8(a0 + 0xFAu, 0u);
	io_write8(a0 + 0x31u, 3u);
	io_write8(a0 + 0x6Cu, 1u);
	func_0519C6(a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058076(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	io_write16(a0 + 0x78u, 0xFE00u);
	d0 = (d0 & ~0xFFFFu) | 0x80u;
	if ((int16_t)io_read16(a0 + 0x50u) < 0)
	{
		if ((uint16_t)d0 >= 4u)
			io_write16(a0 + 0x50u, 0xC0u);
		io_write8(a0 + 0x31u, 3u);
		carry = func_054C78(a0);
		func_054DDE(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		io_write8(a0 + 0xBu, 0x10u);
	}
	else
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		t1 = d0;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(t1 - 0xC0u);
		if (t1 < 0xC0u)
		{
			d0 = (d0 & ~0xFFFFu) | (uint16_t)(0u - d0);
			if ((uint16_t)d0 >= 4u)
				io_write16(a0 + 0x50u, 0xC0u);
			io_write8(a0 + 0x31u, 3u);
			carry = func_054C78(a0);
			func_054DDE(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
			io_write8(a0 + 0xBu, 0x10u);
		}
	}
	*p_d0 = d0;
}

void func_0580BE(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint16_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	io_write16(a0 + 0x78u, 0x200u);
	if ((int16_t)io_read16(a0 + 0x50u) >= 0)
	{
		d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		t1 = d0;
		d0 = (d0 & ~0xFFFFu) | (uint16_t)(t1 - 0xA0u);
		if (t1 >= 0xA0u)
		{
			if ((uint16_t)d0 >= 4u)
				io_write16(a0 + 0x50u, 0xA0u);
			carry = func_054C78(a0);
			func_054D9A(a0, &d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
			io_write8(a0 + 0xBu, 0u);
			io_write16(a0 + 0x78u, 0x180u);
			io_write8(a0 + 0x35u, 0x52u);
		}
	}
	*p_d0 = d0;
}

void func_058104(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	func_0559E2(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_5, &ignored_2, &ignored_4, p_a6, &carry);
	io_write16(a0 + 0x7Eu, 0xFFC0u);
	io_write8(a0 + 0x35u, 0x52u);
	*p_a0 = a0;
}

void func_05812A(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	if ((int16_t)io_read16(a0 + 0x7Cu) < 0)
	{
		func_055D36(a0);
		func_0510DA(p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &ignored, &a0, &a2, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
		if ((io_read8(a0 + 0x37u) & 0x40u) != 0u)
		{
			func_055C4E(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_4, p_a6);
			io_write8(a0 + 0x35u, 0x53u);
		}
	}
	*p_a0 = a0;
}

void func_058158(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0x13u, 0u);
	io_write8(a0 + 0xC0u, io_read8(a0 + 0xC0u) & 0x80u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x9379u);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058184(uint32_t a0)
{
	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
}

void func_05818C(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d6 = 0, d7 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	d6 = 0u;
	d7 = io_read16(a0 + 0xAEu);
	func_05A022(a0, p_d0, &ignored, p_d2, p_d3, p_d4, p_d5, &d6, &d7, &a2, &ignored_2, &ignored_3, p_a6, &carry);
	if (carry == 0u)
	{
		*p_d0 = func_0581D2((uint16_t)*p_d3, a0);
		return;
	}
	io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	*p_d3 = *p_d3 & ~0xF0u;
	if ((uint8_t)*p_d3 != 1u)
	{
		*p_d0 = func_0581D2((uint16_t)*p_d3, a0);
		return;
	}
	io_write8(a0 + 0x34u, ((io_read8(a0 + 0x20u) & 3u) << 3) - 0x70u);
	io_write16(a0 + 0x78u, 0x180u);
	io_write16(a0 + 0x7Cu, 0x180u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	*p_d0 = func_0581D2((uint16_t)*p_d3, a0);
}

uint32_t func_0581D2(uint16_t d3, uint32_t a0)
{
	uint8_t d6 = 0;
	uint32_t d0 = 0;

	d0 = 1u;
	if ((d3 & 0x100u) != 0u)
		d0 = (uint8_t)(d0 + 1u);
	io_write8(a0 + 0x38u, d0);
	io_write8(a0 + 3u, io_read8(a0 + 3u) & 0xCFu);
	d0 = 0x20u;
	d6 = 0x10u;
	if ((d3 & 0x800u) != 0u)
	{
		d0 = 8u;
		d6 = 0x20u;
	}
	io_write8(a0 + 6u, d0);
	io_write8(a0 + 3u, io_read8(a0 + 3u) | d6);
	return d0;
}

void func_058206(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t d7 = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	io_write8(a0 + 2u, io_read8(a0 + 2u) | 2u);
	*p_d6 &= ~0xFFFFu;
	d7 = io_read16(a0 + 0xAEu);
	func_05A022(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7, &a2, &ignored, &ignored_2, p_a6, &carry);
	if (carry)
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7);
	*p_d0 = func_0581D2((uint16_t)*p_d3, a0);
	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 == 1u)
	{
		unk_106118 &= 0xEFu;
		func_01CCD6(a0);
		func_058024(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
	}
}

void func_05823A(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t a2_2 = 0, d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0, ignored_8 = 0, ignored_9 = 0;

	if ((unk_106119 & 0x20u) == 0u)
	{
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDF78u);
		func_01CCD6(a0);
		func_05750C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
		return;
	}
	func_053E66(a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, &ignored, &d7, &a0, &a2, &ignored_2);
	io_write8(a0 + 0xBu, 0x10u);
	io_write8(a0 + 0x25u, 6u);
	io_write8(a0 + 0x26u, 0xC0u);
	io_write8(a0 + 0xCCu, 0xC0u);
	func_053D2A(a0, &ignored_3, &carry);
	*p_d0 = 0u;
	func_055216(a0, p_d0, p_d1, p_d2, &ignored_4, p_d4, &ignored, &ignored_5, &ignored_6, &ignored_7, &ignored_8, &ignored_2);
	if (io_read8(a0 + 0x2Cu) == 0u)
	{
		*p_d0 = 0x24u;
		func_05524C(a0, p_d0, p_d1, p_d2, p_d3, p_d4, &ignored, &ignored_5, &a2_2, &ignored_7, &ignored_8, p_a6, &carry);
	}
	else
	{
		io_write8(a0 + 0x75u, 8u);
		func_054346(a0, &ignored_3, p_d1, p_d2, p_d3, p_d4, &ignored, &ignored_5, &a2_2, &ignored_7, &ignored_8, p_a6, &carry);
	}
	io_write16(a0 + 0x78u, 0xFE80u);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	io_write8(a0 + 0x12u, 7u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) | 0x8080u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDEFEu);
	io_write16(a0 + 0x36u, io_read16(a0 + 0x36u) & 0x3FFFu);
	*p_d6 = 0u;
	d7_2 = io_read16(a0 + 0xAEu);
	*p_d0 = 0u;
	func_05A022(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &d7_2, &a2_2, &ignored_9, &ignored_8, p_a6, &carry);
	if (carry)
	{
		io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7_2);
		*p_d3 = *p_d3 & ~0xF0u;
		if ((uint8_t)*p_d3 == 1u)
			io_write8(a0 + 0x7Cu, io_read8(a0 + 0x78u));
	}
	*p_d0 = func_0581D2((uint16_t)*p_d3, a0);
	*p_a0 = a0;
}

void func_0582D8(uint32_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d3 = *p_d3;
	uint32_t a0 = *p_a0;
	uint32_t carry = 0;
	uint32_t d7_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_053E66(a5, &d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &d7, &a0, &a2, p_a6);
	io_write16(a0 + 0x7Cu, 0u);
	if ((int16_t)io_read16(a0 + 0x50u) < 0 || io_read16(a0 + 0x50u) < 0xA0u)
	{
		func_0501E6(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_2, p_a6);
		func_01CCD6(a0);
		if ((unk_106119 & 0x20u) == 0u)
		{
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDF78u);
			func_01CCD6(a0);
			func_05750C(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
		}
	}
	else
	{
		*p_d6 = 0xFFFFFFF8u;
		d7_2 = io_read16(a0 + 0xAEu);
		d0 &= ~0xFFu;
		func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &d7_2, &a2, &ignored, &ignored_2, p_a6, &carry);
		if (carry == 0u)
		{
			func_0510DA(&d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &ignored_3, &a0, &a2, &ignored_5, &ignored, &ignored_2, p_a6, &carry);
			func_057BE0(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
			io_write8(a0 + 0x35u, 0x59u);
		}
		else
		{
			d3 = d3 & ~0xF0u;
			if ((uint8_t)d3 == 3u)
			{
				func_0501E6(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_2, p_a6);
				func_01CCD6(a0);
				if ((unk_106119 & 0x20u) == 0u)
				{
					io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDF78u);
					func_01CCD6(a0);
					func_05750C(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
				}
			}
			else
			{
				*p_d6 = 0u;
				d7_2 = io_read16(a0 + 0xAEu);
				d0 &= ~0xFFu;
				func_05A022(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &d7_2, &a2, &ignored, &ignored_2, p_a6, &carry);
				if (carry == 0u)
				{
					func_0510DA(&d0, p_d1, p_d2, &d3, p_d4, p_d5, p_d6, &ignored_3, &a0, &a2, &ignored_5, &ignored, &ignored_2, p_a6, &carry);
					func_057BE0(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
					io_write8(a0 + 0x35u, 0x59u);
				}
				else
				{
					io_write16(a0 + 0x54u, io_read16(a0 + 0x54u) + d7_2);
					if ((uint8_t)d3 == 1u)
						io_write8(a0 + 0x7Cu, io_read8(a0 + 0x78u));
					d0 = func_0581D2((uint16_t)d3, a0);
					func_05790C(a0, &d0, p_d2, &d3, p_d4, p_d5, p_d6, p_a6);
					io_write16(a0 + 0x78u, 0xFE80u);
					if (io_read16(a0 + 0x7Cu) == 0u)
					{
						if ((unk_106119 & 0x20u) == 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDF78u);
							func_01CCD6(a0);
							func_05750C(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
						}
					}
					else
					{
						io_write16(a0 + 0x7Cu, io_read16(a0 + 0x78u));
						if ((unk_106119 & 0x20u) == 0u)
						{
							io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDF78u);
							func_01CCD6(a0);
							func_05750C(a0, &d0, p_d1, p_d2, &d3, p_d4, p_d6, p_a6);
						}
					}
				}
			}
		}
	}
	*p_d0 = d0;
	*p_d3 = d3;
	*p_a0 = a0;
}

void func_058380(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0x35u, 0x57u);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x9279u);
	*p_a0 = a0;
	func_0582D8(d7, a2, a5, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, p_a0, p_a6);
}

void func_05839C(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d4 = *p_d4;
	uint32_t d6 = *p_d6;
	uint16_t d0 = 0, d7 = 0;
	uint32_t d5 = 0;

	d0 = (uint16_t)((io_read8(a0 + 0x20u) & 3u) << 2);
	d6 = (d6 & ~0xFFFFu) | data_067a06[d0 / 2u];
	d7 = rom_067A08[d0 / 2u];
	io_write16(a0 + 0xACu, d7);
	d4 = (d4 & ~0xFFFFu) | io_read16(a0 + 0x50u);
	d5 = io_read16(a0 + 0x54u);
	d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - d4);
	d7 -= d5;
	if (io_read8(a0 + 0x20u) != 1u)
		func_056BA6(d7, a0, p_d0, p_d1, &d2, p_d3, &d4, &d5, &d6, p_a6);
	else
	{
		io_write16(a0 + 0x78u, 0xFF00u);
		io_write16(a0 + 0x7Cu, 0x20u);
		func_056BBA(a0, p_d0, p_d1, &d2, p_d3, &d4, &d6, p_a6);
	}
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d4 = d4;
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
	*p_d6 = d6;
}

void func_0583E0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x54u);
	if (io_read16(a0 + 0xACu) <= (uint16_t)d0)
		func_0583EA(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d5, p_d6, &ignored, &ignored_2, &ignored_3, p_a6);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_0583EA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_d7, uint32_t *p_a2, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t carry = 0, extend = 0;
	uint32_t a4 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	io_write8(a0 + 0xBu, 0u);
	func_01CCD6(a0);
	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x72u;
	func_055216(a0, p_d0, p_d1, &d2, &ignored, p_d4, p_d6, &ignored_2, p_a2, &ignored_3, &ignored_4, &ignored_5);
	func_055526(a0, &ignored_6, p_d1, &d2, p_d3, p_d4, p_d6, p_d7, &ignored_3, &ignored_4, &ignored_5, &carry);
	io_write8(a0 + 0x35u, io_read8(a0 + 0x35u) + 1u);
	a4 = a0;
	*p_a6 = child_script_058418_ADDRESS;
	func_013D4E(a4, p_d0, &d2, p_d3, p_d4, p_d5, p_d6, p_d7, p_a2, &ignored_3, p_a5, p_a6, &extend);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058420(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (mem_read8(unk_106158 + 0x31u) < 4u)
		return;
	d0 = (d0 & ~0xFFFFu) | 0x45u;
	func_0554D4(a0, &d0, &ignored, &d2, &ignored_2, p_d4, p_count_3, &ignored_3, &ignored_4, &ignored_5, p_a6);
	d0 = (d0 & ~0xFFFFu) | 0x172u;
	func_05552E(a0, &d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_3, &ignored_6, &ignored_4, &ignored_5, p_a6);
	io_write8(a0 + 0x35u, 0x1Bu);
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05844A(uint16_t d7, uint32_t a2, uint32_t a5, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint16_t t1 = 0;
	uint32_t jump_target = 0;

	*p_d0 = LINKED(*p_d0, io_read16(*p_a0 + 0x22u));
	*p_d1 = (*p_d1 & ~0xFFFFu) | (uint16_t)*p_d0;
	t1 = *p_d0 & 0x7E26u;
	*p_d0 = LINKED(*p_d0, t1);
	if (t1 != 0u)
	{
		func_058768();
		return;
	}
	*p_d0 = IN_PAGE(*p_d0, io_read8(*p_a0 + 0xCDu));
	*p_d0 = LINKED(*p_d0, *p_d0 & 0x7Fu);
	*p_d0 = LINKED(*p_d0, (uint16_t)(*p_d0 << 2));
	jump_target = code_table_05846a[(uint16_t)*p_d0 / 4u];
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

void func_0584C6(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t d2 = *p_d2;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	func_0519C6(a0);
	io_write8(a0 + 0x70u, 0u);
	io_write8(a0 + 0x71u, 0u);
	d0 = (d0 & ~0xFFu) | io_read8(a0 + 0xBu);
	d0 = d0 & ~0xEFu;
	d1 = (d1 & ~0xFFu) | (uint8_t)d0;
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 << 3);
	d0 = (d0 & ~0xFFu) | (uint8_t)(d0 + 0x40u);
	io_write8(a0 + 0x26u, d0);
	d1 = (d1 & ~0xFFu) | ((uint8_t)d1 >> 2);
	d1 = (d1 & ~0xFFu) | (uint8_t)(d1 + 2u);
	io_write8(a0 + 0x25u, d1);
	if ((io_read8(a0 + 0x23u) & 0x10u) != 0u)
	{
		carry = func_054D2A(a0);
		carry = func_054C78(a0);
	}
	else
	{
		func_053D2A(a0, &ignored, &carry);
		if (unk_104300 == 5u)
		{
			io_write8(a0 + 0x75u, 0u);
			func_0501E6(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
			io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 2u);
		}
		else if (io_read8(a0 + 0x75u) != 0u)
		{
			d0 = 1u;
			func_0554D4(a0, &d0, &d1, &d2, &ignored_6, p_d4, p_count_3, &ignored_2, &ignored_4, &ignored_5, p_a6);
			func_055518(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_4, &ignored_5, p_a6);
		}
		else
			func_0501E6(a0, &d0, &d1, &d2, p_d3, p_d4, p_count_3, &ignored_2, &ignored_3, &ignored_4, &ignored_5, p_a6);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x81u);
		func_01CCD6(a0);
		unk_106157 = 1u;
		io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	}
	*p_d0 = d0;
	*p_d1 = d1;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05855C(uint32_t a0)
{
	if (unk_104300 != 7u && io_read8(a0 + 0x2Cu) == 0u)
		io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
}

void func_058572(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d1 = *p_d1;
	uint32_t carry = 0;
	uint32_t a1 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;

	if ((io_read8(a0 + 3u) & 0x20u) != 0u)
		func_054CDC(a0, &d0, &d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, &ignored_3, &ignored_4, p_a6, &carry);
	if (unk_104300 != 4u || io_read8(a0 + 0x20u) != 3u)
		io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	else
	{
		d0 = 0u;
		a1 = func_0585C2(a0);
		d1 = (d1 & ~0xFFFFu) | io_read16(a0 + 0x50u);
		if (io_read16(a1 + 0x50u) <= (uint16_t)d1)
			d0 = 0x10u;
		io_write8(a0 + 0xBu, d0);
		d0 = (uint8_t)(d0 << 3);
		d0 = (uint8_t)(d0 + 0x40u);
		io_write8(a0 + 0x26u, d0);
		io_write8(a0 + 0xCCu, d0);
		io_write8(a0 + 0xCDu, 0xAu);
	}
	*p_d0 = d0;
	*p_d1 = d1;
}

uint32_t func_0585C2(uint32_t a0)
{
	uint32_t a1 = 0;

	a1 = SPRITE_RAM + 0xC00u;
	if (io_read8(SPRITES_180C02) == 0u || io_read8(a0 + 0x20u) != 0x2Cu)
	{
		do
		{
			a1 += 0x80u;
		} while (a1 < SPRITE_RAM + 0x1C80u);
	}
	return a1;
}

void func_0585E4(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;

	if (io_read8(a0 + 0x75u) == 0u && (unk_104300 != 5u || mem_read8(unk_10615C + 0x73u) >= 2u))
		func_058602(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058602(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;
	uint32_t d6 = *p_d6;
	uint32_t carry = 0;
	uint32_t d0_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	d0 = IN_PAGE(d0, unk_104300);
	d0 = LINKED(d0, (uint16_t)(int8_t)d0);
	d0 = LINKED(d0, (uint16_t)(d0 << 2));
	*p_a6 = TABLE32(data_05866c, (uint32_t)(int16_t)d0);
	d0 = IN_PAGE(d0, io_read8(a0 + 0x20u));
	d0 = LINKED(d0, d0 & 3u);
	d0 = LINKED(d0, (uint16_t)(d0 << 1));
	d6 = (d6 & ~0xFFFFu) | mem_read16(*p_a6 + (uint16_t)d0);
	d6 = func_058648(d6);
	d0 = IN_PAGE(d0, io_read8(a0 + 0x35u));
	stack = d0;
	func_05728E(a0, &d0, p_d1, &d2, p_d3, p_d4, &d6, &ignored, p_a6);
	d0_2 = stack;
	io_write8(a0 + 0x35u, d0_2);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	func_05872A(a0, &d0_2, &carry);
	if (carry)
		func_0586C0(a0, &d0_2, p_d1, &d2, p_d3, p_d4, &d6, &ignored_2, &ignored_3, p_a6);
	*p_d0 = d0_2;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d6 = d6;
}

uint32_t func_058648(uint32_t d6)
{
	if (unk_104300 == 5u && mem_read16(unk_10615C + 0x50u) < 0x100u)
	{
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 - 0x1A0u);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(0u - d6);
		d6 = (d6 & ~0xFFFFu) | (uint16_t)(d6 + 0x60u);
	}
	return d6;
}

void func_0586BC(uint32_t a0, uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0;

	func_05872A(a0, p_d0, &carry);
	if (carry)
	{
		func_0586C0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, &ignored, &ignored_2, p_a6);
		return;
	}
	func_057398(a0, p_d2, p_d3, p_d4, p_d5, p_d6, &a2, p_a6, &carry);
	if (carry)
	{
		return;
	}
	func_057BE0(a0, p_d0, p_d1, p_d2, p_d3, p_d4, p_d6, p_a6);
	*p_d0 = (*p_d0 & ~0xFFFFu) | 0x200u;
	if ((io_read8(a0 + 0xBu) & 0x10u) != 0u)
		*p_d0 = (*p_d0 & ~0xFFFFu) | (uint16_t)(0u - *p_d0);
	io_write8(a0 + 0x35u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDE7Du);
	io_write16(a0 + 0x78u, *p_d0);
	io_write8(a0 + 0xCDu, 8u);
}

void func_0586C0(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a1, uint32_t *p_a5, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0;

	func_01CCD6(a0);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & ~0x80u);
	func_0501E6(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, &ignored, p_a1, &ignored_2, p_a5, p_a6);
	*p_d0 = func_0586D2(*p_d0, a0);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

uint32_t func_0586D2(uint32_t d0, uint32_t a0)
{
	uint32_t d0_2 = 0;

	if (unk_104300 == 5u)
	{
		io_write8(a0 + 0xCDu, 0xDu);
		return d0;
	}
	d0_2 = 0u;
	if (io_read16(a0 + 0x50u) >= 0x120u)
		d0_2 = 0x10u;
	io_write8(a0 + 0xBu, d0_2);
	io_write8(a0 + 0xCDu, 5u);
	return d0_2;
}

void func_05872A(uint32_t a0, uint32_t *p_d0, uint32_t *p_carry)
{
	uint32_t carry = *p_carry;
	uint16_t d0 = 0;

	d0 = (uint16_t)(io_read16(a0 + 0x50u) - io_read16(a0 + 0xACu) + 2u);
	carry = d0 < 4u;
	*p_d0 = (*p_d0 & 0xFFFF0000u) | d0;
	*p_carry = carry;
}

void func_05873C(uint32_t a0, uint32_t *p_d0, uint32_t *p_a6)
{
	uint8_t d7 = 0;

	if (unk_105830 != 0u)
	{
		*p_d0 = func_05876A(a0);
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
}

void func_058768(void)
{
}

uint32_t func_05876A(uint32_t a0)
{
	uint32_t d0 = 0;

	d0 = 0u;
	if ((unk_105810 & 1u) != 0u)
	{
		d0 = (uint8_t)(d0 + 1u);
		if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
			io_write8(a0 + 0xC1u, 1u);
		return d0;
	}
	if ((unk_105810 & 2u) != 0u)
	{
		d0 = (uint8_t)(d0 + 1u);
		d0 = (uint8_t)(d0 + 1u);
		if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
			io_write8(a0 + 0xC1u, 1u);
		return d0;
	}
	if ((unk_105810 & 4u) == 0u)
	{
		if ((unk_105810 & 8u) != 0u)
			d0 = (uint8_t)(d0 + 1u);
		else
		{
			if (io_read8(SPRITES_181C82) != 0u)
			{
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
					io_write8(a0 + 0xC1u, 1u);
				return d0;
			}
			if (io_read8(SPRITES_181F82) != 0u)
			{
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
					io_write8(a0 + 0xC1u, 1u);
				return d0;
			}
			if (io_read8(SPRITES_182282) == 0u)
			{
				if (io_read8(SPRITES_182582) == 0u)
				{
					io_write8(a0 + 0xCDu, 6u);
					func_058768();
					return d0;
				}
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				d0 = (uint8_t)(d0 + 1u);
				if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
					io_write8(a0 + 0xC1u, 1u);
				return d0;
			}
		}
	}
	d0 = (uint8_t)(d0 + 1u);
	d0 = (uint8_t)(d0 + 1u);
	d0 = (uint8_t)(d0 + 1u);
	if ((uint8_t)(io_read8(a0 + 0xFFu) + 1u) == d0)
		io_write8(a0 + 0xC1u, 1u);
	return d0;
}

void func_0587E0(uint32_t a2, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_d6, uint32_t *p_a0, uint32_t *p_a6)
{
	uint32_t a0 = *p_a0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		func_058768();
	else
	{
		io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
		func_0579E2(a2, p_d0, p_d1, p_d2, p_d3, p_d4, p_d5, p_d6, &a0, p_a6);
		io_write8(a0 + 0x35u, 0u);
		io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDFFDu);
	}
	*p_a0 = a0;
}

void func_0587FA(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d0 = *p_d0;
	uint32_t d2 = *p_d2;

	d0 = (d0 & ~0xFFFFu) | io_read16(a0 + 0x7Eu);
	io_write16(a0 + 0x7Cu, io_read16(a0 + 0x7Cu) + d0);
	if ((int16_t)io_read16(a0 + 0x7Cu) >= 0)
		func_058768();
	else
	{
		func_055D36(a0);
		if ((io_read8(a0 + 0x37u) & 0x40u) == 0u)
			func_058768();
		else
		{
			io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
			func_057A3A(a0, &d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
			io_write8(a0 + 0x35u, 0u);
			io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0xDFFDu);
		}
	}
	*p_d0 = d0;
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_05882E(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d6, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0, ignored_7 = 0;
	uint8_t t1 = 0;

	t1 = io_read8(a0 + 0x34u);
	io_write8(a0 + 0x34u, t1 - 1u);
	if (t1 != 1u)
		return;
	io_write8(a0 + 0xCDu, 3u);
	func_0501E6(a0, p_d0, &ignored, &d2, &ignored_2, p_d4, p_d6, &ignored_3, &ignored_4, &ignored_5, &ignored_6, &ignored_7);
	io_write8(a0 + 0x12u, 0u);
	io_write16(a0 + 0x22u, io_read16(a0 + 0x22u) & 0x93FDu);
	func_058602(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_d6, p_a6);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
}

void func_058850(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0;

	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, p_a6);
	*p_d0 = 0x49u;
	func_05552E(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_4, &ignored_5, &ignored_2, &ignored_3, p_a6);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_058864(uint32_t a0, uint32_t *p_d0, uint32_t *p_d1, uint32_t *p_d2, uint32_t *p_d3, uint32_t *p_d4, uint32_t *p_d5, uint32_t *p_count_3, uint32_t *p_a6)
{
	uint32_t d2 = *p_d2;
	uint32_t d5 = *p_d5;
	uint32_t carry = 0;
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, ignored_5 = 0, ignored_6 = 0;

	if (io_read8(a0 + 0xD4u) == 0u)
		return;
	func_0552D6(a0, &ignored, &d2, &d5, &ignored_2, &ignored_3, &ignored_4);
	*p_d0 = 0x2Du;
	func_05524C(a0, p_d0, p_d1, &d2, p_d3, p_d4, p_count_3, &ignored_5, &ignored_6, &ignored_2, &ignored_3, p_a6, &carry);
	io_write8(a0 + 0x2Cu, 0u);
	io_write8(a0 + 0x75u, 0u);
	io_write8(a0 + 0xCDu, io_read8(a0 + 0xCDu) + 1u);
	*p_d2 = (*p_d2 & 0xFFFF0000u) | (d2 & 0xFFFFu);
	*p_d5 = (*p_d5 & 0xFFFF0000u) | (d5 & 0xFFFFu);
}

void func_058886(uint32_t a0)
{
	if (io_read8(a0 + 0x17u) == 0u)
		io_write8(a0 + 0xCDu, 3u);
}
